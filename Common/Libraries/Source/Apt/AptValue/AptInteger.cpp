// (c) 2004 Electronic Arts Inc.

#include "_Apt.h"
#include "AptValue/AptInteger.h"
#include "AptValue/AptValueVector.h"
#include "AptGlobal.h"
#include "MainInline.h"

AptInteger *    AptInteger::spFirstFree = NULL;

// class-specific operator new
void *AptInteger::operator new(size_t size)
{
    return APT_NONGC_NEW(size);
}

// class-specific operator delete
void AptInteger::operator delete(void *p, size_t size)
{
    APT_NONGC_DELETE(p, size);
}

// class-specific operator new[]
void *AptInteger::operator new[](size_t size)
{
    return AptNonGCAllocSaveSize( size );
}

// class-specific operator delete[]
void AptInteger::operator delete[](void *p)
{
    AptValueNoGC::VerifyAptValueNoGC();
    AptNonGCFreeSavedSize(p);
}

AptInteger *    AptInteger::Create(const int nValue)
{

    if (spFirstFree)
    {
        AptInteger *    pNewInt = spFirstFree; // Re-read inside the lock.
        if(pNewInt)
        {
            //  The type should be Integer
            APT_ASSERT(pNewInt->getVtblIndex() == AptVFT_Integer);
            //  The refCount should be equal to zero
            APT_ASSERT(pNewInt->getRefCount() == 0);

            // May not have been deleted from the deferred vector. Set Release At End flag.
            pNewInt->SetReleaseAtEnd();

            //  Push the value on the release vector
            //  So it will be recycled if possible
            gpValuesToRelease->PushValue(pNewInt);

            spFirstFree = pNewInt->mpNextFree;

            pNewInt->mnValue = nValue;

            return  (pNewInt);
        }
    }

    return  (new AptInteger(nValue));
}

void    AptInteger::Destroy()
{
    {
        //  Add to the free pool
        mpNextFree = spFirstFree;
        spFirstFree = this;
    }
}

void    AptInteger::ClearPool()
{
    {
        while (spFirstFree != NULL)
        {
            AptInteger *    pNext = spFirstFree->mpNextFree;
            spFirstFree->DestroyGCPointers();
            delete  spFirstFree;    // The only place where we do a real destruction
            spFirstFree = pNext;
        }
    }
}
