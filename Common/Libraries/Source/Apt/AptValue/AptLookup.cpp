// (c) 2004 Electronic Arts Inc.

#include "AptLookup.h"

#include "MainInline.h"
#include "_Apt.h"       // for gAptInitParms

AptLookup * AptLookup::s_LookupArray = NULL ;

int32_t      AptLookup::s_nMaxLookups = 0 ;

// Sets up the global true false AptBooleans
void AptLookup::Initialize()
{
    s_nMaxLookups = gAptInitParms.iLookupArraySize ;
    if (s_LookupArray == NULL)
    {
        // we need to allocate some AptLookup objects and initialize them
        s_LookupArray = new AptLookup[s_nMaxLookups];
        for (int32_t i = 0 ; i < s_nMaxLookups; i ++)
        {
            s_LookupArray[i].nLookup = i ;
        }
    }
}

// Delete the global true false AptBooleans
void AptLookup::Shutdown()
{
    if (s_LookupArray != NULL)
    {
        // we need to first delete all Lookups and then delete array
        delete [] s_LookupArray ;
        s_LookupArray = NULL ;
    }
}

// Create a AptLookup object
//
// Returns from the global array.
AptLookup * AptLookup::Create(int32_t nVal)
{
    if (s_LookupArray != NULL)
    {
        APT_ASSERT(nVal < s_nMaxLookups && "Apt- Please increase the iLookupArraySize member in AptInitParmsT while calling initializing Apt") ;
        if (nVal < s_nMaxLookups)
        {
            return (&s_LookupArray[nVal]) ;
        }
        else
        {
            return NULL ;
        }
    }
    else
    {
        return NULL ;
    }
}
