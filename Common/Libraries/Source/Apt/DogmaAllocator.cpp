// (c) 2004 Electronic Arts Inc.

// Summary:
//
// Dogma is short for Dynamically Organized General-purpose Memory Allocator.
//
// It is technically an allocator in and of itself, but more realistically it is a buffering
// system for the actual system allocator. It just takes medium sized memory chucks and
// partitions them among the hopeful threads and relatives based on allocation size.
// Internally it maintains link lists of free memory for each allocatable size (in multiples of DOGMA_ALLOCATION_GRANULARITY).
//
// Dogma is optimized for speed and to not waste memory when possible. All in all it is very
// efficient in what it does. At the same time it requires little in the way of configuration.
// It is better to set the main pool size so as to minimize use of overflow pools but it is
// not required.
//
// Details:
//
// The Pool Manager manages the pools that are allocated, for performance reasons there are
// two types of pools, a single main pool, and a number of overflow pools. If a given request
// cannot be fulfilled by an existing pool an overflow pool is created. The idea is to have a
// larger main pool and then as more memory is requested overflow pools are created as needed.
//
// Internally to a pool, memory is dished out sequentially. So as memory is allocated from the
// pool, the start of free space is incremented accordingly, and the size of the free space at
// the end of the pool is decreased. Once allocated, when the memory is released, the block is
// added to a linked list of free blocks of that size. Each allocatable size has a head pointer
// for it's linked list, and the linked list itself is maintained within the free memory.
//
// So with that said, when an allocation is made we first check the linked list head for the
// requested size to see if a block is available. Typically after an initialization period
// this becomes the most common case. If the free list for that size is empty, we try to take
// it from the free space at the end of the pool. Should the rest of the pool be unable to
// fulfill the request an overflow pool is created it's free space is consumed.
//
// Restricitons:
//
// This allocator does have a limitation however: All deallocations must have a size. This
// allocator is unable to calculate the size of a block when it is deallocated. This means that
// it is probably unsuitable for a number of purposes. Fortunately For C++ objects the size
// of the object is always know at the time of deletion and is maintained by the compiler,
// which makes this allocator ideal for C++ new and delete operators. On the other hand,
// other users will need to maintain the size of the allocation so that it can be furnished
// at the time of deletion. This although it sounds bad is actually not too bad a of a request
// because most places that allocate a block of memory store the size of that block anyway
// for the purpose of making sure the buffer is not overrun. so in practice this limitation is
// usually not a major problem, but mileage may vary based on the design of the code using it.

#include <string.h>
#include "Apt.h"
#include "_Apt.h"
#include "AptDefine.h"
#include "DogmaAllocator.h"
#include "MainInline.h"

extern AptUserFunctions gAptFuncs;

// returns the poitner to the next pool.
struct _DOGMA_MemPool * DOGMA_MemPool::GetNextPool() const
{
    return mpNextPool;
}

void *DOGMA_PoolManager::operator new(size_t size)
{
    return gAptFuncs.pfnMemAlloc( size );
}
void DOGMA_PoolManager::operator delete(void *p, size_t size)
{
    gAptFuncs.pfnMemFreeSize( p, size);
}
void *DOGMA_PoolManager::operator new[](size_t size)
{
    APT_ASSERT(false && "Garbage collected Objects should never be created in Arrays!!!");
    return gAptFuncs.pfnMemAlloc( size ) ;
}
void DOGMA_PoolManager::operator delete[](void *p)
{
    APT_ASSERT(false && "Garbage collected Objects should never be created in Arrays!!!");
    gAptFuncs.pfnMemFree(p);
}

DOGMA_PoolManager::DOGMA_PoolManager(  size_t mainPoolSizeBytes,
        size_t overflowPoolSizeBytes,
        size_t minSizeAllocation,
        size_t maxSizeAllocation,
        uint8_t  nOffsetToStoreNextInFreeItem,
        bool bStoreFreeBlockSize, uint8_t nOffsetToStoreSizeInFreeItem,
        bool bTrackOusideAllocations):
    mpaFirstFreeBySize(NULL),
    mpFirstPool(NULL),
    mnOverflowPoolSize(overflowPoolSizeBytes),
    mnMaxSizeAllocation(maxSizeAllocation),
    mnMinimumAllocationSize(static_cast<uint32_t>(minSizeAllocation)),
    mbStoreFreeBlockSize(bStoreFreeBlockSize),
    mbTrackOutsideAllocations(bTrackOusideAllocations),
    mpFirstOutSideAllocation(NULL)
{
    // Make sure the minimum allocation size has space to store the
    // next pointer and size if needed given the offsets requested
    unsigned int minSizeForNextPtrAndSize = nOffsetToStoreNextInFreeItem + sizeof(uintptr_t);
    if(bStoreFreeBlockSize)
    {
        unsigned int minSizeForSize = nOffsetToStoreSizeInFreeItem + sizeof(uintptr_t);
        if(minSizeForSize > minSizeForNextPtrAndSize)
        {
            minSizeForNextPtrAndSize = minSizeForSize;
        }
    }
    if(mnMinimumAllocationSize < minSizeForNextPtrAndSize)
    {
        mnMinimumAllocationSize = minSizeForNextPtrAndSize;
    }
    APT_ASSERT(mnMaxSizeAllocation >= mnMinimumAllocationSize);

    mnBytesAllocatedInDogma   = 0;
    mnBytesAllocatedOutsideDogma   = 0;
    mnItemsAllocated = 0;

    mpaFirstFreeBySize = (uintptr_t **)  gAptFuncs.pfnMemAlloc( ((mnMaxSizeAllocation / DOGMA_ALLOCATION_GRANULARITY) * sizeof(void*)) + sizeof(uintptr_t) ); // div by sizeof(void*) (work in multiples of DOGMA_ALLOCATION_GRANULARITY bytes) then mult by sizeof void* (each element is a pointer)
    mpFirstPool        = (DOGMA_MemPool*)gAptFuncs.pfnMemAlloc( mainPoolSizeBytes );
    memset( mpaFirstFreeBySize, 0, ((mnMaxSizeAllocation / DOGMA_ALLOCATION_GRANULARITY) * sizeof(void*)) + sizeof(uintptr_t));

    mnOffsetToStoreNext = nOffsetToStoreNextInFreeItem/sizeof(void*);
    mnOffsetToStoreSize = nOffsetToStoreSizeInFreeItem/sizeof(void*);

    mpFirstPool->SetupPool(NULL, mainPoolSizeBytes);
}

DOGMA_PoolManager::~DOGMA_PoolManager()
{
    gAptFuncs.pfnMemFreeSize( mpaFirstFreeBySize , ((mnMaxSizeAllocation / DOGMA_ALLOCATION_GRANULARITY) * sizeof(void*)) + sizeof(uintptr_t) );

    {
        DOGMA_MemPool * pPool     = mpFirstPool;
        DOGMA_MemPool * pNextPool = NULL;

        do {
            pNextPool = pPool->GetNextPool();

            gAptFuncs.pfnMemFree( pPool );

            pPool = pNextPool;
        } while(pPool);
    }

    if(mbTrackOutsideAllocations)
    {
        OutsideAllocationT * pCurrent = mpFirstOutSideAllocation;
        while(pCurrent != NULL)
        {
            OutsideAllocationT * pNext = pCurrent->pNext;
            gAptFuncs.pfnMemFree( pCurrent);
            pCurrent = pNext;
        }
    }

    mpaFirstFreeBySize = NULL;
    mpFirstPool = NULL;
    mpFirstOutSideAllocation = NULL;
}

// DOGMA_PoolManager::GetMaxAllocatedInBucket
//
// request info about the contents of each bucket

// Returns the first allocation in our list of objects allocates directly from the heap/
void * DOGMA_PoolManager::GetFirstOutsideAllocation()
{
    if(!mbTrackOutsideAllocations)
        return NULL;

    OutsideAllocationT * pHead = mpFirstOutSideAllocation;

    if(pHead == NULL)
        return NULL;

    return pHead->GetReturnedPointer();
}
void * DOGMA_PoolManager::GetNextOutsideAllocation(const void * pCurrent)
{
    OutsideAllocationT *poa = OutsideAllocationT::GetStructPointerFromReturnedPointer(pCurrent)->pNext;

    if(poa == NULL)
        return NULL;

    return poa->GetReturnedPointer();
}

// Return some memory, duh.
//
// This function is optimized in a such a way that the most commonly used sections are placed
// before less common sections.
//
// It Looks for free memory in the following order:
// 1. Look in the size list for a free pointer (assumed to be by far the most common path after init.)
// 2. Look in the pools for a large enough unused block (should be rare after init.)
// 3. Allocate a new overflow pool (should only happen a few times).
void *DOGMA_PoolManager::Allocate(size_t nAllocatedSize)
{
    void * pReturn = NULL ;
    uint32_t nSize = static_cast<uint32_t>(ToNextValidSize(nAllocatedSize));

    mnItemsAllocated++;  // One More item is allocated

    if(nSize > mnMaxSizeAllocation)
    {
        mnBytesAllocatedOutsideDogma +=nSize;
        if(!mbTrackOutsideAllocations)
        {
            return gAptFuncs.pfnMemAlloc( nAllocatedSize );
        }
        else
        {
            nAllocatedSize += OutsideAllocationT::GetStructOverHead();
            OutsideAllocationT * poa = (OutsideAllocationT *) gAptFuncs.pfnMemAlloc( nAllocatedSize );
            poa->pPrev = NULL;
            poa->nSize = nAllocatedSize;

            // Must acquire a lock to mess with the overflow linked list.
            poa->pNext = mpFirstOutSideAllocation;
            if(poa->pNext != NULL)
            {
                poa->pNext->pPrev = poa;
            }
            mpFirstOutSideAllocation = poa;

            pReturn = poa->GetReturnedPointer();
            return (pReturn) ;
        }
    }

    mnBytesAllocatedInDogma +=nSize;

    {
        // Look in the first free size array for an open slot.
        pReturn = ConsumeFreeBlockBySize(nSize);

        if (pReturn)
        {
            return (pReturn) ;
        }
    }

    // If we get this far we need to start excluding, because we don't want two threads each creating an overflow pool...

    {
        // Look for free memory at the end of a pool.
        DOGMA_MemPool * pPool = mpFirstPool;

        do {
            if(pPool->CanFitBytes( nSize ) )
            {
                pReturn = pPool->ConsumeBytes(nSize);

                return (pReturn);
            }

            pPool = pPool->GetNextPool();
        } while(pPool);
    }

    {
        // Create a new Pool, if we have passed in a size for them.
        if(mnOverflowPoolSize > 0)
        {
            DOGMA_MemPool * pPool = (DOGMA_MemPool *) gAptFuncs.pfnMemAlloc( mnOverflowPoolSize );

            // Don't insert a pool until after we have consumed the bytes.
            pPool->SetupPool( mpFirstPool, mnOverflowPoolSize);
            APT_ASSERT( pPool->CanFitBytes( nSize ) );
            pReturn = pPool->ConsumeBytes( nSize );
            mpFirstPool = pPool;
        }
        else
        {
            // The caller will probably crash on this failed allocation, so name the reason here.
            pReturn = NULL;

            APT_ASSERT( false && "Attempting to allocate a overflow pool of 0 bytes" );
        }

        return (pReturn) ;
    }
}

// frees a pointer that was allocated from this pool manager.
//
// This just makes this the new head of the free list for that size of object.
bool DOGMA_PoolManager::Deallocate(void *pNowFree, size_t nAllocatedSize)
{
    // delete of a NULL pointer may get here.
    if (pNowFree == NULL)
    {
        return true;
    }

    uint32_t nSize = static_cast<uint32_t>(ToNextValidSize(nAllocatedSize));

    mnItemsAllocated--;  // One Less item is allocated

    if(nSize > mnMaxSizeAllocation)
    {
        mnBytesAllocatedOutsideDogma -= nSize;
        if(!mbTrackOutsideAllocations)
        {
            gAptFuncs.pfnMemFreeSize(pNowFree, nAllocatedSize);
        }
        else
        {
            nAllocatedSize += OutsideAllocationT::GetStructOverHead();

            OutsideAllocationT * poa = OutsideAllocationT::GetStructPointerFromReturnedPointer(pNowFree);

            if(poa->pNext)
                poa->pNext->pPrev = poa->pPrev;
            if(poa->pPrev)
                poa->pPrev->pNext = poa->pNext;

            if(mpFirstOutSideAllocation == poa)
                mpFirstOutSideAllocation = poa->pNext;

            gAptFuncs.pfnMemFreeSize(poa, nAllocatedSize);
        }
        return false;
    }

    mnBytesAllocatedInDogma -= nSize;

    // Add the block to the free pool for that size.
    AddFreeBlockBySize(pNowFree, nSize);

    return true;
}

// consumes (returns) a block from the free list of this size.
//
// This internally updates the linked list of free items of that size.
void *DOGMA_PoolManager::ConsumeFreeBlockBySize(size_t nSize)
{
    size_t     nArrayIndex = (nSize/DOGMA_ALLOCATION_GRANULARITY); // We have entries in our array for sizes % 4
    uintptr_t *pReturn;

    pReturn = mpaFirstFreeBySize[ nArrayIndex ];

    // Memory? We ain't got no stinkin' memory here.
    if(pReturn == NULL)
        return NULL;

    uintptr_t *pNextBuffer = (uintptr_t*) pReturn[mnOffsetToStoreNext];

    mpaFirstFreeBySize[ nArrayIndex ] = pNextBuffer;

    if(mbStoreFreeBlockSize)
    {
        APT_ASSERT(pReturn[mnOffsetToStoreSize] == (nSize));
    }

    // If Storing the size of the buffers

    return (void*)pReturn;
}

// Adds the block to the free list of that sized objects.
//
// Internally this updated the linked list of objects with that size. It also conditionally writes
// requested data to the free area including the size of the free block, and or doubly links the
// list.
void DOGMA_PoolManager::AddFreeBlockBySize(void * pNowFree, size_t nSize)
{
    APT_ASSERT(pNowFree != NULL && "Attempting to Deallocate a NULL Pointer!");
    size_t     nArrayIndex = nSize / DOGMA_ALLOCATION_GRANULARITY;
    uintptr_t * pNewHead = (uintptr_t *)pNowFree;
    uintptr_t * pOldHead;

    pOldHead    = mpaFirstFreeBySize[ nArrayIndex ];
    pNewHead[mnOffsetToStoreNext] = (uintptr_t)pOldHead;

    // Be sure to put finish with the block before we link it into the list.
    if(mbStoreFreeBlockSize)
    {
        pNewHead[mnOffsetToStoreSize] = (nSize);
    }

    mpaFirstFreeBySize[ nArrayIndex ] = pNewHead;

    return;
}

// aligns and rounds up to the next valid size.
//
// Basically This just enforces the minimum size requirements and alignes the request to a 4 byte
// boundary.
size_t DOGMA_PoolManager::ToNextValidSize( size_t nSize)
{
    // Align the block to the next 4-byte boundary.
    if( nSize & (DOGMA_ALLOCATION_GRANULARITY-1))
    {
        nSize &= ~(DOGMA_ALLOCATION_GRANULARITY-1);
        nSize +=  DOGMA_ALLOCATION_GRANULARITY;
    }

    if(nSize < mnMinimumAllocationSize)
    {
        nSize = mnMinimumAllocationSize;
    }
    return nSize;
}

// returns the total size of memory used by its pools
//
// Note that this does not include any overhead. this is entirely object allocations.
// Also note that this memory is probably split across multiple pools.
size_t DOGMA_PoolManager::GetTotalBytesUsed()
{
    // instead of looking for number of bytes used from pools and subtracting mnBytesInFreeLists lets just
    // return mnBytesAllocatedInDogma
    return (mnBytesAllocatedInDogma);
}

// returns the total size of external memory allocations that are *NOT* a part of
// the normal Apt heap
//
// Includes tracking overhead for external blocks.
size_t DOGMA_PoolManager::GetExternalBytesUsed()
{
    return (mnBytesAllocatedOutsideDogma);
}

// Returns the number of overflow pools present.  Ideally you want to see this be 0.
// Useful for debugging or metrics purposes.
int32_t DOGMA_PoolManager::GetNumOverflowPools()
{
    int32_t count = 0;
    for ( DOGMA_MemPool * pool = mpFirstPool; pool; pool = pool->GetNextPool() )
    {
        ++count;
    }
    return (count > 0) ? (count-1) : 0;  // don't count the main pool
}

// Returns the size of each overflow pool. Useful for debugging or metrics purposes.
size_t DOGMA_PoolManager::GetOverflowPoolSize() const
{
    return mnOverflowPoolSize;
}
