// (c) 2004 Electronic Arts Inc.

#include "_Apt.h"
#include "AptValue/AptFloat.h"
#include "AptValue/AptValueVector.h"
#include "AptGlobal.h"
#include "MainInline.h"

AptFloat *  AptFloat::spFirstFree = NULL;

// class-specific operator new
void *AptFloat::operator new(size_t size)
{
    return APT_NONGC_NEW(size);
}

// class-specific operator delete
void AptFloat::operator delete(void *p, size_t size)
{
    APT_NONGC_DELETE(p, size);
}

// class-specific operator new[]
void *AptFloat::operator new[](size_t size)
{
    return AptNonGCAllocSaveSize( size );
}

// class-specific operator delete[]
void AptFloat::operator delete[](void *p)
{
    AptValueNoGC::VerifyAptValueNoGC();
    AptNonGCFreeSavedSize(p);
}

AptFloat *    AptFloat::Create(const float fValue)
{

    if (spFirstFree != NULL)
    {
        AptFloat *  pNewFloat = spFirstFree; // Re-read inside the lock.
        if(pNewFloat)
        {
            //  The type should be float
            APT_ASSERT(pNewFloat->getVtblIndex() == AptVFT_Float);
            //  The refCount should be equal to zero
            APT_ASSERT(pNewFloat->getRefCount() == 0);
            // May not have been deleted from the deferred vector. Set Release At End flag.
            pNewFloat->SetReleaseAtEnd();

            //  Push the value on the release vector
            //  So it will be recycled if possible
            gpValuesToRelease->PushValue(pNewFloat);

            spFirstFree = pNewFloat->mpNextFree;

            pNewFloat->mfValue = fValue;

            return  (pNewFloat);
        }
    }

    return  (new AptFloat(fValue));
}

void    AptFloat::Destroy()
{
    {
        //  Add to the free pool
        mpNextFree = spFirstFree;
        spFirstFree = this;
    }
}

void    AptFloat::ClearPool()
{
    {
        while (spFirstFree != NULL)
        {
            AptFloat *      pNext = spFirstFree->mpNextFree;
            spFirstFree->DestroyGCPointers();
            delete  spFirstFree;    // The only place where we do a real destruction
            spFirstFree = pNext;
        }
    }
}
