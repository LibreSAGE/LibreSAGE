// (c) 2004 Electronic Arts Inc.

// Summary:
//
// The Apt Value GC Allocator takes advantage of the dogma allocator architecture to be able
// to provide traceability to AptValue Derived Objects. This traceability is needed for
// garbage collection purposes and used for other debug / informational purposes. Basically
// this provides the ability to walk the list of allocated AptValueGC objects at any time,
// without having to maintain a linked list of them (which was previously using 8 bytes of
// memory for each object). To achieve this the this class has been slightly coupled with
// AptValue Class and as such certain modifications to the AptValue Class can break this.
// It is recommended that anyone looking to modify either this pool manager or AptValueGC
// be aware of this coupling.
//
// Details:
//
// Basically This pool manager starts at the base of the first pool and looks at the
// first 4 bytes of it's memory. These 4 bytes may be allocated to apt with an AptValue,
// or could be deallocated and inside of one of the free lists. In order to discern which, we
// have created a bit in AptValue that is reserved for the allocator's purposes. This bit is
// never modified by the Apt Value itself. Thus using this bit the pool manager can tell if the
// block of memory is allocated or not just by reading those four bytes. If the memory is allocated
// we call AptGetSizeOfAptValue to return the size of the AptValue Object (which gives us the
// location of the next object in memory to repeat the process). If the memory is free, we
// retrieve the size of the free block from the free block itself (it is stored when the object
// is deallocated.) In either case we are able to a: detect if it is allocated, and b: Detect
// where the next block of memory starts to repeat the check. This process it used to return each
// and every Allocated value to the garbage collector (or any one else that want to see what is
// out there).
//
// The other benefit of this system (above the removal of the traceable object linked list)
// is that we use the CPU's cache very efficiently. I.e. walking the blocks in the pools
// travels up memory linearly, how CPU caches work best. Because of this the allocator
// can be much faster then the previous implementation that trashed the cache by
// wondering randomly through memory.

#include <stdio.h>
#include <stdlib.h>
#include "_Apt.h"    // -- Include after stdio and stdlib.
#include "Display/AptDisplayListState.h"
#include "AptValue/AptValueVector.h"
#include "AptExtObject.h"
#include "AptFrameStack.h"
#include "MainInline.h"
#include "DogmaAllocator.h"
#include "AptValueGCAllocator.h"

uint8_t    AptValueGC_PoolManager::snOffsetToStoreNext;
uint8_t    AptValueGC_PoolManager::snOffsetToStoreSize;
uint8_t    AptValueGC_PoolManager::snMinAllocation;
uint32_t   AptValueGC_PoolManager::snMaxAllocation;

// Allocate a mem block and condition it to work with our AptValueGC_MemItem logic.
AptValueGC *AptValueGC_PoolManager::AllocateAptValueGC(size_t nAllocatedSize)
{
    AptValueGC* pValue = (AptValueGC *)DOGMA_PoolManager::Allocate(nAllocatedSize);
    AptValueGC_MemItem * pItem  = (AptValueGC_MemItem   *)pValue;

    pItem->SetIsAllocated(snOffsetToStoreSize, true);      // Set Allocated as Free Item
    APT_ASSERT(pValue->mValueBitfield.mbIsAllocated == true);  // Verify as AptValue

    return pValue;
}

// Does some Debug Checking and Calls the DOGMA_PoolManager Deallocate the memory.
//
// It also clears the AptValueGC_MemItem allocated flag.
void AptValueGC_PoolManager::DeallocateAptValueGC(AptValueGC *pNowFree, size_t nAllocatedSize)
{
    DOGMA_PoolManager::Deallocate(pNowFree, nAllocatedSize);

    // Code used to do some post processing, but that assumed the value wasn't re-allocated already!
    // This is obviously an error. Besides we were clearing the allocated flag, but since the
    // allocated flag is in the freed size, the bit should automatically be cleared then the size
    // is inserted.
}

// Gets the next allocated AptValue from the list of pools.
//
// uses the size of the object passed and then advances though the pool free items until we
// find the next allocated item.
AptValue* AptValueGC_PoolManager::GetNextAptValue(const AptValue *pPrevious)
{
    DOGMA_MemPool * pPool = mpFirstPool;

    // Find the pool we are in.
    do {
        if( pPool->PtrIsInThisPool(pPrevious) )
            break;
    } while( (pPool = pPool->GetNextPool()) != NULL);

    // if pPool is null already, then the passed pointer was not allocated internally
    if(pPool == NULL)
    {
        return (AptValue*)GetNextOutsideAllocation(pPrevious);
    }
    else
    {
        // Start looking for the next Allocated Block (But First Advance Past this one.
        AptValueGC_MemItem * pItem     = (AptValueGC_MemItem * )pPrevious;
        uintptr_t            nItemSize;

        if(pItem->IsAllocated(snOffsetToStoreSize))
            nItemSize = AptGetSizeOfAptValue((AptValue*)pItem);
        else
            nItemSize = pItem->GetSize(snOffsetToStoreSize);
        nItemSize = static_cast<uint32_t>(ToNextValidSize(nItemSize));

        uintptr_t temp = ((uintptr_t)pItem) + nItemSize;
        pItem = (AptValueGC_MemItem * )temp;

        if( !pPool->PtrIsInThisPool(pItem) )
        {
            pPool = pPool->GetNextPool();
            if(pPool)
            {
                pItem =  (AptValueGC_MemItem * )pPool->GetFirstItem();
            }
        }

        while(pPool != NULL)
        {
            // Start looking for the next item.
            while( pPool->PtrIsInThisPool(pItem) )
            {
                uintptr_t nItemSize;
                if(pItem->IsAllocated(snOffsetToStoreSize))
                {
                    return (AptValue*)pItem;
                }
                else
                {
                    nItemSize = pItem->GetSize(snOffsetToStoreSize);
                }
                nItemSize = static_cast<uint32_t>(ToNextValidSize(nItemSize));
                uintptr_t temp = ((uintptr_t)pItem) + nItemSize;
                pItem = (AptValueGC_MemItem * )temp;
            }

            pPool = pPool->GetNextPool();
            if (pPool)
            {
                pItem =  (AptValueGC_MemItem * )pPool->GetFirstItem();
            }
        }
    }

    // OK The passed pointer WAS an internal allocation, but it was the last one. Start passing back outside allocations
    return (AptValue*)GetFirstOutsideAllocation();
}

// Returns the first Allocated Item from the first Pool.
//
// This just walks the items starting at the begining until it finds an allocated item and returns it
AptValue* AptValueGC_PoolManager::GetFirstAptValue()
{
    DOGMA_MemPool * pPool = mpFirstPool;

    do {
        AptValueGC_MemItem * pItem = (AptValueGC_MemItem * )pPool->GetFirstItem();

        while( pPool->PtrIsInThisPool(pItem) )
        {
            uint32_t nItemSize;
            if(pItem->IsAllocated(snOffsetToStoreSize))
            {
                return (AptValue*)pItem;
            }
            else
            {
                nItemSize = pItem->GetSize(snOffsetToStoreSize);
            }

            uintptr_t temp = ((uintptr_t)pItem) + nItemSize;
            pItem = (AptValueGC_MemItem * )temp;
        }
    } while( (pPool = pPool->GetNextPool()) != NULL);

    return (AptValue*)GetFirstOutsideAllocation();
}

AptValue ** AptValueGC_PoolManager::GetAllAllocatedAptValues()
{
    AptValue ** pAptValuesArray = (AptValue **)gAptFuncs.pfnMemAlloc( mnItemsAllocated * sizeof(AptValue *) );
    APT_ASSERT(pAptValuesArray != NULL);

    memset((void *) pAptValuesArray, 0, mnItemsAllocated * sizeof(AptValue *));
    // now walk thru all the pools and collect all the values in the array.

    int32_t    nArrayIndex = 0;

    DOGMA_MemPool * pPool = mpFirstPool;
    do {
        AptValueGC_MemItem * pItem = (AptValueGC_MemItem * )pPool->GetFirstItem();

        while( pPool->PtrIsInThisPool(pItem) )
        {
            uint32_t nItemSize;
            if(pItem->IsAllocated(snOffsetToStoreSize))
            {
                pAptValuesArray[nArrayIndex++] = (AptValue*)pItem;
                nItemSize = AptGetSizeOfAptValue((AptValue*)pItem);
            }
            else
            {
                nItemSize = pItem->GetSize(snOffsetToStoreSize);
            }
            nItemSize = static_cast<uint32_t>(ToNextValidSize(nItemSize));
            uintptr_t temp = ((uintptr_t)pItem) + nItemSize;
            pItem = (AptValueGC_MemItem * )temp;
        }
    } while( (pPool = pPool->GetNextPool()) != NULL);

    AptValue * pOutsideValues = (AptValue*)GetFirstOutsideAllocation();
    if (pOutsideValues != NULL)
    {
        while(pOutsideValues != NULL)
        {
            pAptValuesArray[nArrayIndex++] = (AptValue *)pOutsideValues;
            pOutsideValues = (AptValue *) GetNextOutsideAllocation(pOutsideValues);
        }
    }

    APT_ASSERT(nArrayIndex == (int32_t) mnItemsAllocated);

    return pAptValuesArray;
}

void AptValueGC_PoolManager::ReleaseAllocatedAptValuesArray(AptValue ** pAptValuesArray, int32_t nItemsInArray)
{
    if (pAptValuesArray)
    {
        gAptFuncs.pfnMemFreeSize( pAptValuesArray , nItemsInArray * sizeof(AptValue *) );
    }
}

// Walks the List to verify that it is all intact. This is for debugging purposes.
void  AptValueGC_PoolManager::VerifyList()
{
    uint32_t nItemsFound = 0;

    AptValue * pValue = GetFirstAptValue();

    while(pValue != NULL)
    {
        nItemsFound++;
        pValue = GetNextAptValue(pValue);
    }

    APT_ASSERT(nItemsFound == mnItemsAllocated);
    return;
}

// Sets up all static variables for this class.
//
// Must be called prior to instantiating any objects of this type.
//
// Internally this hides some rather wacky things problems that would otherwise complicate our
// lives. The main problem is that some compilers put the vtable (table of virtual functions) for
// Apt Value at the beginning of the memory region, while other compilers put is at the end...
// This seems benign, other then the fact that we need to share a bit with AptValue (the allocated
// bit). Which means that the bit is in a different location depending on the compiler. To
// re-simplify our lives this function gets the the address of the bit location and stores the offset.
// This offset is then used throughout the process instead of nasty #defines for each compiler
// everywhere.
void AptValueGC_PoolManager::StaticInitialize( )
{
    extern const uint8_t AptValueSizesByVType[APT_VALUESIZES_ARRAYSIZE];

    // Only its address is used.
    alignas(AptValue) static char aStorage[sizeof(AptValue)];
    const AptValue * pTemp = reinterpret_cast<const AptValue *>(aStorage);

    // Gotta find out where that darn vtable is. (would use the offsetof macro, but it doesn't seem reliable across platforms...)
    if(  (uintptr_t)&pTemp->mnValueData - (uintptr_t)pTemp == 0)
    {
        // vtable is at the end, so shared dword is at the beginning
        snOffsetToStoreNext = sizeof(void*);
        snOffsetToStoreSize = 0;
    }
    else if (  (uintptr_t)&pTemp->mnValueData - (uintptr_t)pTemp == sizeof(void*))
    {
        // Vtable is at the beginning, if we want to share a dword with the apt value, we'll need to move up a little
        snOffsetToStoreNext = 0;
        snOffsetToStoreSize = sizeof(void*);
    }

    // Dynamically Set the Minimum and Maximum Size.
    uint32_t maxSizeSoFar = 0;
    uint32_t minSizeSoFar = 1000000;

    for(int i = (AptVFT_xxx+1); i < AptVFT_NumVFTs; i++)
    {
        if( AptValueSizesByVType[i] > maxSizeSoFar )
        {
            maxSizeSoFar = AptValueSizesByVType[i];
        }

        if( AptValueSizesByVType[i] < minSizeSoFar )
        {
            minSizeSoFar = AptValueSizesByVType[i];
        }
    }

    snMaxAllocation = maxSizeSoFar;
    APT_ASSERT(minSizeSoFar < 0xFF);
    snMinAllocation = static_cast<uint8_t>(minSizeSoFar);
}
