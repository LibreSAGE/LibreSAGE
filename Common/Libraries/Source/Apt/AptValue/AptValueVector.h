// (c) 2004 Electronic Arts Inc.

#ifndef __APTVALUEVECTOR_H__
#define __APTVALUEVECTOR_H__

#include "AptDefine.h"
#include "Apt.h"

class AptValue;

class AptValueVector
{
public:
    AptValueVector(const int32_t iSize);
    ~AptValueVector();

    void        PushValue(AptValue * const pValue);
    APT_INLINE
    AptValue *  PopValue();
    APT_INLINE
    int32_t     GetNumValues() const;

    void        ReleaseValues();
    APT_INLINE
    int32_t    IsVectorFull() const ;
    APT_INLINE
    AptValue *GetAt(const int32_t iPos)
    {
        APT_ASSERT(iPos >= 0 && iPos < mCurrentNum);
        return mpValues[iPos];
    }
    APT_INLINE
    void SetAt(const int32_t iPos, AptValue *pVal)
    {
        APT_ASSERT(iPos >= 0 && iPos < mCurrentNum);
        mpValues[iPos] = pVal;
    }
    APT_INLINE
    void RemoveAt(const int32_t iPos)
    {
        APT_ASSERT(iPos >= 0 && iPos < mCurrentNum);
        mCurrentNum--;
        if (mCurrentNum && iPos != mCurrentNum)
        {
            memmove(&mpValues[iPos], &mpValues[iPos+1], sizeof(AptValue *) * (mCurrentNum - iPos));
        }
        mpValues[mCurrentNum] = NULL;
    }
private:
    AptValueVector();
    explicit AptValueVector(const AptValueVector & Other);
    AptValueVector & operator=(const AptValueVector & Other);

    int32_t     mCapacity;
    int32_t     mCurrentNum;
    AptValue ** mpValues;

    APT_NEW_DELETE_OPERATORS
};

#endif
