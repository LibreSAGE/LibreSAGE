// (c) 2004 Electronic Arts Inc.

// This file defines a the actionscript "Mouse" object handlers.

#ifndef __APTMOUSE_H__
#define __APTMOUSE_H__

#include "AptObject/AptObject.h"

class AptMouse : public AptObject
{
public:
    APT_VALUE_GC_NEW_DELETE_OPERATORS

    AptMouse() : AptObject(AptVFT_Mouse, APT_OBJECTHASHSIZE)
    {
        setGCRoot(1);
    }

    NATIVE_MEMBER_FUNCTION_DECL(addListener);
    NATIVE_MEMBER_FUNCTION_DECL(removeListener);

    static void CleanNativeFunctions();

    virtual AptValue *  objectMemberLookup(AptValue * const pContext, const AptNativeString * const pName) const;

protected:
    APT_INLINE
        virtual ~AptMouse()
    {
        //  Do nothing...
    }

private:
};

#endif
