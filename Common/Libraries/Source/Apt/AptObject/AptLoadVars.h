// (c) 2004 Electronic Arts Inc.

// This file defines a the actionscript "LoadVars" object handlers.

#ifndef __APTLOADVARS_H__
#define __APTLOADVARS_H__

#include "AptObject/AptObject.h"

class AptLoadVars : public AptObject
{
public:
    APT_VALUE_GC_NEW_DELETE_OPERATORS
        int iIsLoaded ;

    AptLoadVars() : AptObject(AptVFT_LoadVars)
    {
        iIsLoaded = 0 ;
    }
    NATIVE_MEMBER_FUNCTION_DECL(load);
    NATIVE_MEMBER_FUNCTION_DECL(send) ;
    NATIVE_MEMBER_FUNCTION_DECL(sendAndLoad) ;
    NATIVE_MEMBER_FUNCTION_DECL(getBytesTotal) ;
    NATIVE_MEMBER_FUNCTION_DECL(getBytesLoaded) ;
    NATIVE_MEMBER_FUNCTION_DECL(toString) ;

    virtual AptValue *  objectMemberLookup(AptValue * const pContext, const AptNativeString * const pName) const;

    static void CleanNativeFunctions();

protected:
    virtual ~AptLoadVars() ;
};

#endif
