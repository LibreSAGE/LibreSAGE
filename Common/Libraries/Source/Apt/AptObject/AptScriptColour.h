// (c) 2004 Electronic Arts Inc.

#ifndef __APTSCRIPTCOLOUR_H__
#define __APTSCRIPTCOLOUR_H__

#include "_Apt.h"

class AptScriptColour : public AptObject
{
public:
    APT_VALUE_GC_NEW_DELETE_OPERATORS

    AptCIH *    pSprite;

    AptScriptColour(AptValue * const pMovie);

    virtual AptValue *  objectMemberLookup(AptValue * const pContext, const AptNativeString * const pName) const;

    // members overrided from superclass.
    virtual void    RegisterReferences();
    virtual void    DestroyGCPointers();

    static void CleanNativeFunctions();

protected:
    virtual ~AptScriptColour();

private:
    AptScriptColour();
    AptScriptColour(const AptScriptColour & other);
    AptScriptColour &   operator=(const AptScriptColour & other);

    NATIVE_MEMBER_FUNCTION_DECL(setRGB);
    NATIVE_MEMBER_FUNCTION_DECL(getRGB);
    NATIVE_MEMBER_FUNCTION_DECL(getTransform);
    NATIVE_MEMBER_FUNCTION_DECL(setTransform);
};

#endif
