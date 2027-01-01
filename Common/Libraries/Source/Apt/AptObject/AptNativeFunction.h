// (c) 2004 Electronic Arts Inc.

#ifndef __APTNATIVEFUNCTION_H__
#define __APTNATIVEFUNCTION_H__

#include "AptObject/AptObject.h"

typedef AptValue *(*AptNativeFunctionPointer)(AptValue *pThis, int nParams);
class AptNativeFunction : public AptObject
{
public:
    APT_VALUE_GC_NEW_DELETE_OPERATORS

    AptNativeFunction(AptNativeFunctionPointer _pFunc) : AptObject(AptVFT_NativeFunction), mFunc(_pFunc)
    {
        // Native Functions don't need to be put on the deferred vector.
        SetAllowDelayedDeletion(false);
    }

    virtual AptValue* Call(AptValue* pContext, int nParams)
    {
        return mFunc(pContext, nParams);
    }

protected:
    AptNativeFunctionPointer mFunc;

    virtual ~AptNativeFunction()
    {
        //  Do nothing...
    }
};

#endif
