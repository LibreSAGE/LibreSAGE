// (c) 2004 Electronic Arts Inc.

#include "AptRegister.h"

#include "MainInline.h"
#include "_Apt.h"       // for gAptInitParms

AptRegister *  AptRegister::s_RegisterArray = NULL ;

int32_t      AptRegister::s_nMaxRegisters = 0 ;

// Sets up the global AptRegisters
void AptRegister::Initialize()
{
    s_nMaxRegisters = gAptInitParms.iRegArraySize ;
    if (s_RegisterArray == NULL)
    {
        // we need to allocate some AptRegister objects and initialize them
        s_RegisterArray = new AptRegister[s_nMaxRegisters];
        for (int32_t i = 0 ; i < s_nMaxRegisters; i ++)
        {
            s_RegisterArray[i].nVal = i ;
        }
    }
}

// Delete the global AptRegisters
void AptRegister::Shutdown()
{
    if (s_RegisterArray != NULL)
    {
        // we need to first delete all AptRegisters and then delete array
        delete [] s_RegisterArray ;
        s_RegisterArray = NULL ;
    }
}

// Create a AptRegister object
//
// Returns from the global array.
AptRegister * AptRegister::Create(int32_t nVal)
{
    if (s_RegisterArray != NULL)
    {
        if (nVal < s_nMaxRegisters)
        {
            return (&s_RegisterArray[nVal]) ;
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
