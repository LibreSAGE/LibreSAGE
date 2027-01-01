// (c) 2004 Electronic Arts Inc.

#include "AptXml.h"
#include "AptObject/AptNativeFunction.h"
#include "AptXmlInterfaces.h"
#include "_Apt.h"
#include "AptXmlAttributes.h"

#include "AptObject/AptXmlConst.h"
#include "MainInline.h"

// IAptXmlImpl::operator new
//
// new operator, with lock to protect access to Dogma pools
void *IAptXmlImpl::operator new(size_t size)
{
    return  APT_NONGC_NEW(size);
}

// IAptXmlImpl::operator delete
//
// delete operator, with lock to protect access to Dogma pools
void IAptXmlImpl::operator delete(void *p, size_t size)
{
    APT_NONGC_DELETE(p, size);
}

// IAptXmlImpl::operator new[]
//
// new[] operator, with lock to protect access to Dogma pools
void *IAptXmlImpl::operator new[](size_t size)
{
    return AptNonGCAllocSaveSize( size );
}

// IAptXmlImpl::operator delete[]
//
// delete[] operator, with lock to protect access to Dogma pools
void IAptXmlImpl::operator delete[](void *p)
{
    AptNonGCFreeSavedSize(p);
}

// AptXmlAttributePair::operator new
//
// new operator, with lock to protect access to Dogma pools
void *AptXmlAttributePair::operator new(size_t size)
{
    return  APT_NONGC_NEW(size);
}

// AptXmlAttributePair::operator delete
//
// delete operator, with lock to protect access to Dogma pools
void AptXmlAttributePair::operator delete(void *p, size_t size)
{
    APT_NONGC_DELETE(p, size);
}

// AptXmlAttributePair::operator new[]
//
// new[] operator, with lock to protect access to Dogma pools
void *AptXmlAttributePair::operator new[](size_t size)
{
    return AptNonGCAllocSaveSize( size );
}

// AptXmlAttributePair::operator delete[]
//
// delete[] operator, with lock to protect access to Dogma pools
void AptXmlAttributePair::operator delete[](void *p)
{
    AptNonGCFreeSavedSize(p);
}

// Destructor
AptXml::~AptXml()
{
    //  Do nothing...
}

void    AptXml::CleanNativeFunctions()
{
    NATIVE_MEMBER_FUNCTION_DESTROY(getBytesTotal) ;
    NATIVE_MEMBER_FUNCTION_DESTROY(getBytesLoaded) ;
    NATIVE_MEMBER_FUNCTION_DESTROY(load) ;
    NATIVE_MEMBER_FUNCTION_DESTROY(parseXml) ;
}

// Constructor
AptXml::AptXml(IAptXmlNode * pIXmlParam)
:
AptXmlNode(AptVFT_Xml, pIXmlParam)
{
    //  Do nothing...
}

AptXml::AptXml(AptValue * pszSource)
:
AptXmlNode(AptVFT_Xml, NULL)
{
    IAptXml *pNewAptXml;
    if (gpAptXmlImpl == NULL)
    {
        APT_ASSERT(gpAptXmlImpl);
    }
    // call IAptXmlImpl->createNewAptXml to get the new IAptXml *
    pNewAptXml = NULL;
    if (pszSource->isString())
    {
        pNewAptXml = gpAptXmlImpl->createNewAptXml(pszSource->c_string()->GetInternalString()->c_str());
    }
    else
    {
        pNewAptXml = gpAptXmlImpl->createNewAptXml();
    }
    if (pNewAptXml)
    {
        this->pIXmlNode = pNewAptXml;
    }
}

void    AptXml::PreDestroy()
{
    delete pIXmlNode;
    pIXmlNode = NULL;
}

AptValue *    AptXml::objectMemberLookup(AptValue * const pContext, const AptNativeString * const pName) const
{
    AptValue * pValueFromXmlNode = NULL;
    APT_ASSERT(pContext);
    if(pContext)
    {
        pContext->setVtblIndex(AptVFT_XmlNode) ;
        pValueFromXmlNode = AptXmlNode::objectMemberLookup(pContext, pName) ;
        pContext->setVtblIndex(AptVFT_Xml) ;
    }
    if ( (pValueFromXmlNode) && pValueFromXmlNode->getIsDefined())
    {
        return pValueFromXmlNode ;
    }
    XmlMembers *pProp = pContext ? XmlMemberIndex::in_word_set(pName->c_str(), pName->Size()) : NULL;
    if (pProp)
    {
        AptXmlNode * pXml = c_xml() ;
        IAptXml * pIXml = (IAptXml *) pXml->pIXmlNode ;
        switch(pProp->nIndex)
        {
            case AptXml_contentType :
            {
                AptString *pString = AptString::Create();
                pString->cpy(*StringPool::GetString(SC_null)) ;
                if (pXml->pIXmlNode)
                {
                    char * szNodeValue = NULL ;
                    szNodeValue = pIXml->contentType() ;
                    if (szNodeValue)
                    {
                        pString->cpy(szNodeValue);
                    }
                }
                return pString;
            }
            break;
            case AptXml_createElement:

            {
            }
            break;
            case AptXml_createTextNode:

            {
            }
            break;
            case AptXml_docTypeDecl:

            {
                AptString *pString = AptString::Create();
                pString->cpy(*StringPool::GetString(SC_null)) ;
                if (pXml->pIXmlNode)
                {
                    char * szDocTypeDecl = NULL ;
                    szDocTypeDecl = pIXml->docTypeDecl() ;
                    if (szDocTypeDecl)
                    {
                        pString->cpy(szDocTypeDecl);
                    }
                }
                return pString;
            }
            break;
            case AptXml_getBytesTotal:

            {
                NATIVE_MEMBER_FUNCTION_DISPATCH(getBytesTotal);
            }
            break;
            case AptXml_getBytesLoaded:

            {
                NATIVE_MEMBER_FUNCTION_DISPATCH(getBytesLoaded);
            }
            break;
            case AptXml_ignoreWhite:

            {
                return AptBoolean::Create(pIXml->isIgnoreWhite() != 0);
            }
            break;
            case AptXml_load:

            {
                NATIVE_MEMBER_FUNCTION_DISPATCH(load);
            }
            break;
            case AptXml_loaded:

            {
                // read-only property
                return AptBoolean::Create(pIXml->isLoaded() != 0);
            }
            break;
            case AptXml_parseXml:

            {
                NATIVE_MEMBER_FUNCTION_DISPATCH(parseXml);
            }
            break;
            case AptXml_send:

            {
            }
            break;
            case AptXml_sendAndLoad:

            {
            }
            break;
            case AptXml_status:

            {
                return AptInteger::Create(pIXml->status()) ;
            }
        }
    }
    return 0;
}

NATIVE_MEMBER_FUNCTION(AptXml, getBytesTotal)
{
    int iBytesTotal = 0 ;
    if (pThis->isXml())
    {
        AptXmlNode * pXml = pThis->c_xml() ;
        IAptXml * pIXml = (IAptXml *) pXml->pIXmlNode ;
        if (pIXml)
            iBytesTotal = pIXml->getBytesTotal() ;
    }
    return AptInteger::Create(iBytesTotal) ;
}
NATIVE_MEMBER_FUNCTION(AptXml, getBytesLoaded)
{
    int iBytesLoaded = 0 ;
    if (pThis->isXml())
    {
        AptXmlNode * pXml = pThis->c_xml() ;
        IAptXml * pIXml = (IAptXml *) pXml->pIXmlNode ;
        if (pIXml)
            iBytesLoaded = pIXml->getBytesLoaded() ;
    }
    return AptInteger::Create(iBytesLoaded) ;
}
NATIVE_MEMBER_FUNCTION(AptXml, load)
{
    if (nParams < 1)
        return gpUndefinedValue;

    if (pThis->isXml())
    {
        AptValue *pUrl = gAptActionInterpreter.stackAt(0);
        if (pUrl->isString())
        {
            AptNativeString sBuf;
            pUrl->toString(sBuf);
            IAptXml * pIXml = (IAptXml *) pThis->c_xml()->pIXmlNode ;
            if (pIXml)
                pIXml->load(sBuf.ConstRawPtr()) ;
        }
    }
    return gpUndefinedValue ;
}
NATIVE_MEMBER_FUNCTION(AptXml, parseXml)
{
    if (nParams < 1)
        return gpUndefinedValue;

    if (pThis->isXml())
    {
        AptValue *pSource = gAptActionInterpreter.stackAt(0);
        if (pSource->isString())
        {
            AptNativeString sBuf;
            pSource->toString(sBuf);
            AptXmlNode * pXml = pThis->c_xml() ;
            IAptXml * pIXml = (IAptXml *) pXml->pIXmlNode ;
            if (pIXml)
                pIXml->parseXml(sBuf.ConstRawPtr()) ;
        }
    }
    return gpUndefinedValue ;
}
