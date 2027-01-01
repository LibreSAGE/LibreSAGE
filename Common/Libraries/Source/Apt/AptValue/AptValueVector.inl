// (c) 2004 Electronic Arts Inc.

#ifndef __APTVALUEVECTOR_INL__
#define __APTVALUEVECTOR_INL__

#include "AptValue/AptValueVector.h"

AptValue *    AptValueVector::PopValue()
{
    APT_ASSERT(mCurrentNum > 0);
    return (mpValues[--mCurrentNum]);
}

int32_t    AptValueVector::GetNumValues() const
{
    return mCurrentNum;
}

// This returns if the vector is full.
int32_t    AptValueVector::IsVectorFull() const
{
    if (mCurrentNum >= mCapacity)
    {
        return (true);
    }
    return (false);
}

#endif
