// (c) 2004 Electronic Arts Inc.

// This source contains the methods definition to create Apt Value Factory.
#include <stdarg.h>
#include <stdio.h>
#include <string.h>

#include "_Apt.h"
#include "AptValueFactory.h"
#include "MainInline.h"

AptValue * AptValueFactory::CreateString(const char *szValue)
{
    APT_ASSERT(szValue != NULL);

    AptValue *pValue = AptString::Create(szValue);

    return pValue;
}

AptValue * AptValueFactory::CreateInteger(int nValue)
{
    AptInteger *pValue = AptInteger::Create(nValue);

    return pValue;
}

AptValue * AptValueFactory::CreateFloat( float fValue)
{
    AptValue *pValue = (AptValue *) AptFloat::Create(fValue);

    return pValue;
}

AptValue * AptValueFactory::CreateBoolean( bool bValue)
{
    AptValue *pValue = AptBoolean::Create(bValue);

    return pValue;
}

AptValue * AptValueFactory::CreateArray(int nElements, AptValue ** pAptValue)
{
    if (nElements)
    {
        APT_ASSERT(pAptValue != NULL);
    }

    AptValue *pValue = new AptArray(nElements, pAptValue);

    return pValue;
}

// Create and return an empty array
AptValue * AptValueFactory::CreateArray()
{
    return new AptArray();
}

// Create and return an empty object
AptValue * AptValueFactory::CreateObject()
{
    return (new AptObject(AptVFT_Object));
}

// To be added later
AptValue * AptValueFactory::CreateStringFormatted(const char *szFormat, ...)
{
    APT_ASSERT(szFormat != NULL);

    AptString *pValue = AptString::Create("");

    va_list Args;

    va_start(Args, szFormat);   // Initialize variable arguments.

    AptNativeString *ans = pValue->GetInternalString();
    ans->vsFormat(szFormat, Args);

    va_end(Args);
    return pValue;
}

// This function will return an AptValue * which points to gpUndefinedValue
//
// Game code might want to pass back an UndefinedValue in some cases to Apt.
// #FR862 AptValueFactory - need to create undefined Value
AptValue * AptValueFactory::CreateUndefined()
{
    return gpUndefinedValue ;
}
