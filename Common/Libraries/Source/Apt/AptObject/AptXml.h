// (c) 2004 Electronic Arts Inc.

#ifndef __APTXML_H__
#define __APTXML_H__

#include "AptObject/AptXmlNode.h"

class AptXml : public AptXmlNode
{
public:
    APT_VALUE_GC_NEW_DELETE_OPERATORS

    AptXml(IAptXmlNode * pIXmlParam);
    explicit AptXml(AptValue * pszSource = NULL);

    virtual void    PreDestroy();

    virtual AptValue *  objectMemberLookup(AptValue * const pContext, const AptNativeString * const pName) const;

    NATIVE_MEMBER_FUNCTION_DECL(getBytesTotal) ;
    NATIVE_MEMBER_FUNCTION_DECL(getBytesLoaded) ;
    NATIVE_MEMBER_FUNCTION_DECL(load) ;
    NATIVE_MEMBER_FUNCTION_DECL(parseXml) ;

    static void     CleanNativeFunctions();
protected:
    virtual ~AptXml();
};
#endif
