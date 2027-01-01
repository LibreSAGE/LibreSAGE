// (c) 2004 Electronic Arts Inc.

#ifndef _AptGlobalExtensionObject_inl
#define _AptGlobalExtensionObject_inl

#include "_Apt.h"
#include "AptObject/AptGlobalExtensionObject.h"

void AptGlobalExtensionObject::Set(const AptNativeString * const pKey, AptValue * const pValue)
{
    mNativeHash.Set(pKey, pValue);
}

void AptGlobalExtensionObject::UnSet(const AptNativeString * const pKey)
{
    mNativeHash.Unset(pKey);
}
AptValue *AptGlobalExtensionObject::Lookup(const AptNativeString * const pKey)
{
    return (mNativeHash.Lookup(pKey));
}

#endif
