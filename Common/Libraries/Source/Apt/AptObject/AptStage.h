// (c) 2004 Electronic Arts Inc.

// This file defines a the actionscript "Stage" object handlers.

#ifndef __APTSTAGE_H__
#define __APTSTAGE_H__

#include "AptObject/AptObject.h"

class AptStage : public AptObject
{
public:

    APT_VALUE_GC_NEW_DELETE_OPERATORS

        AptStage() : AptObject(AptVFT_Stage, APT_OBJECTHASHSIZE)
    {
        setGCRoot(1) ;
    }

    NATIVE_MEMBER_FUNCTION_DECL(addListener);
    NATIVE_MEMBER_FUNCTION_DECL(removeListener);
    virtual AptValue *  objectMemberLookup(AptValue * const pContext, const AptNativeString * const pName) const;
    static void CleanNativeFunctions();

protected:
    APT_INLINE
        virtual ~AptStage()
    {
        //  Do nothing...
    }

private:
};

#endif
