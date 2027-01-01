// (c) 2004 Electronic Arts Inc.

// This file defines a the actionscript "Sound" object handlers.

#ifndef __APTSOUND_H__
#define __APTSOUND_H__

#include "AptObject/AptObject.h"

class AptSound : public AptObject
{
public:
    APT_VALUE_GC_NEW_DELETE_OPERATORS

        const AptCharacter *pParentAnim;
    AptAssetSound zID;
    const char *  szName ;

    AptSound(AptCIH *pParent);

    NATIVE_MEMBER_FUNCTION_DECL(attachSound);
    NATIVE_MEMBER_FUNCTION_DECL(stop);
    NATIVE_MEMBER_FUNCTION_DECL(start);

    virtual AptValue *  objectMemberLookup(AptValue * const pContext, const AptNativeString * const pName) const;

    static void CleanNativeFunctions();

protected:
    APT_INLINE
        virtual ~AptSound()
    {
        //  Do nothing...
    }
};

#endif
