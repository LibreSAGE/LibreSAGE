// (c) 2004 Electronic Arts Inc.

// Defines the AptBoolean class. Note, only two instances ever exist: one for true, and one for false.

#include "AptValue/AptBoolean.h"
#include "_AptInternalDefines.h"
#include "MainInline.h"

AptBoolean *    AptBoolean::spBooleanFalse  = NULL;
AptBoolean *    AptBoolean::spBooleanTrue   = NULL;

// class-specific operator new
void *AptBoolean::operator new(size_t size)
{
    return APT_NONGC_NEW(size);
}

// class-specific operator delete
void AptBoolean::operator delete(void *p, size_t size)
{
    APT_NONGC_DELETE(p, size);
}

// class-specific operator new[]
void *AptBoolean::operator new[](size_t size)
{
    return AptNonGCAllocSaveSize( size );
}

// class-specific operator delete[]
void AptBoolean::operator delete[](void *p)
{
    AptValueNoGC::VerifyAptValueNoGC();
    AptNonGCFreeSavedSize(p);
}

// Sets up the global true false AptBooleans
void AptBoolean::Initialize()
{
    if(spBooleanFalse == NULL || spBooleanTrue == NULL)
    {
        spBooleanFalse = new AptBoolean(false);
        spBooleanTrue  = new AptBoolean(true);
    }
}

// Simple factory function to create an AptBoolean
AptBoolean * AptBoolean::Create(const bool value)
{
    return value ? spBooleanTrue : spBooleanFalse;
}

// Delete the global true false AptBooleans
void AptBoolean::Shutdown()
{
    if(spBooleanFalse != NULL)
    {
        spBooleanFalse->ForceDelete();
        spBooleanFalse = NULL;
    }
    if(spBooleanTrue != NULL)
    {
        spBooleanTrue->ForceDelete();
        spBooleanTrue = NULL;
    }
}
