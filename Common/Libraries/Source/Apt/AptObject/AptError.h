// (c) 2004 Electronic Arts Inc.

// This file defines a the actionscript "Error" object handlers.

#ifndef __APTERROR_H__
#define __APTERROR_H__

#include "AptObject/AptObject.h"

// Implements Native Error Class in Actionscript.
class AptError : public AptObject
{
public:
    APT_VALUE_GC_NEW_DELETE_OPERATORS
        AptNativeString msMessage;
    AptNativeString msName;

    AptError() : AptObject(AptVFT_Error), msMessage("Error"), msName("Error")
    {
    }

    AptError(AptNativeString sMessage) : AptObject(AptVFT_Error), msMessage(sMessage), msName("Error")
    {
    }

    NATIVE_MEMBER_FUNCTION_DECL(toString);

    virtual AptValue *   objectMemberLookup(AptValue * const pContext, const AptNativeString * const pName) const;
    virtual bool         objectMemberSet(AptValue * const pContext, const AptNativeString * const pName, AptValue * const pValue);

    static void CleanNativeFunctions();

protected:
    virtual ~AptError() ;
};

#endif
