// (c) 2004 Electronic Arts Inc.

#ifndef __APTXMLNODE_H__
#define __APTXMLNODE_H__

#include "AptObject/AptObject.h"
#include "_AptInternalDefines.h"

class IAptXmlNode;
class AptArray;

class AptXmlNode : public AptObject
{
public:

    AptXmlNode(AptVirtualFunctionTable_Indices eType, IAptXmlNode * pIXmlNodeParam = NULL);

    virtual void        PreDestroy();

    virtual AptValue *  objectMemberLookup(AptValue * const pContext, const AptNativeString * const pName) const;
    virtual bool        objectMemberSet(AptValue * const pContext, const AptNativeString * const pName, AptValue * const pValue);

    NATIVE_MEMBER_FUNCTION_DECL(appendChild) ;
    NATIVE_MEMBER_FUNCTION_DECL(cloneNode) ;
    NATIVE_MEMBER_FUNCTION_DECL(hasChildNodes) ;
    NATIVE_MEMBER_FUNCTION_DECL(insertBefore) ;
    NATIVE_MEMBER_FUNCTION_DECL(removeNode) ;
    NATIVE_MEMBER_FUNCTION_DECL(toString) ;

    IAptXmlNode *   pIXmlNode;      // this object could be pointing to IAptXml also
    AptArray *      paChildNodes;
    static void         CleanNativeFunctions();
protected:
    virtual ~AptXmlNode();

    APT_VALUE_GC_NEW_DELETE_OPERATORS
};

#endif
