// (c) 2004 Electronic Arts Inc.

// has the inline functions of AptString.cpp

#include "AptString.h"

APT_INLINE bool AptString::IsConstantString()
{
    return str.IsConstantString();
}
