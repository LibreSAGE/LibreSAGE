// (c) 2004 Electronic Arts Inc.

#ifndef __APTXMLATTRIBUTES_H__
#define __APTXMLATTRIBUTES_H__

#include "AptObject/AptObject.h"
#include "_AptInternalDefines.h"

class IAptXmlNode;

class AptXmlAttributes : public AptObject
{
public:
    explicit AptXmlAttributes(AptVirtualFunctionTable_Indices eType, IAptXmlNode * pIXmlNodeParam = NULL );

    virtual void    PreDestroy();

    virtual bool        objectMemberSet(AptValue * const pContext, const AptNativeString * const pName, AptValue * const pValue);

public:
    IAptXmlNode * pIXmlNode ;       // this object could be pointing to IAptXml also
protected:
    virtual ~AptXmlAttributes();

public: // because AptXmlNode calls our operator new
    APT_VALUE_GC_NEW_DELETE_OPERATORS
private:
};

#endif
