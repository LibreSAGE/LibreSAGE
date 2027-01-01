// (c) 2004 Electronic Arts Inc.

#include "AptObject/AptScriptColour.h"

#include "MainInline.h"

// Constructor
// fusionchange - modifying the implementation so that it lines up with the header, otherwise we get a link error
// with the snc linker.
AptScriptColour::AptScriptColour(AptValue *const pMovie)
:
AptObject(AptVFT_ScriptColour)
{
    if(pMovie != NULL && pMovie->isCIH())
    {
        AptCIH * pCih = pMovie->c_cih();
        if(pCih->IsSpriteInst() || pCih->IsDynamicTextInst())
        {
            pSprite = pCih;
            APT_INC(pSprite);
        }
        else
        {
            pSprite = 0;
        }
    }

    else
    {
        pSprite = 0;
    }
}
// Destructor
//
// Do not touch any garbage collected objects over here.
AptScriptColour::~AptScriptColour()
{
    pSprite = NULL;
}

void    AptScriptColour::CleanNativeFunctions()
{
    NATIVE_MEMBER_FUNCTION_DESTROY(setRGB);
    NATIVE_MEMBER_FUNCTION_DESTROY(getRGB);
    NATIVE_MEMBER_FUNCTION_DESTROY(getTransform);
    NATIVE_MEMBER_FUNCTION_DESTROY(setTransform);
}

AptValue *    AptScriptColour::objectMemberLookup(AptValue * const pContext, const AptNativeString * const pName) const
{
    if (pName->CompareNoCase(*StringPool::GetString(SC_setRGB)) == 0)
    {
        NATIVE_MEMBER_FUNCTION_DISPATCH(setRGB);
    }
    else if (pName->CompareNoCase(*StringPool::GetString(SC_getRGB)) == 0)
    {
        NATIVE_MEMBER_FUNCTION_DISPATCH(getRGB) ;
    }
    else if (pName->CompareNoCase(*StringPool::GetString(SC_getTransform)) == 0)
    {
        NATIVE_MEMBER_FUNCTION_DISPATCH(getTransform) ;
    }
    else if (pName->CompareNoCase(*StringPool::GetString(SC_setTransform)) == 0)
    {
        NATIVE_MEMBER_FUNCTION_DISPATCH(setTransform) ;
    }

    return  (NULL);
}

NATIVE_MEMBER_FUNCTION(AptScriptColour, setRGB)
{
    AptValue *pParam = gAptActionInterpreter.stackAt(0);
    AptCIH *pSprite = pThis->c_scriptcolour()->pSprite;
    if (pSprite)
    {
        int nInt = pParam->toInteger();
        AptCXForm *cxform = pSprite->GetColorMatrixWritable() ;
        cxform->translate.SetValuef(AptColorHelper::Red, (nInt >> 16) & 0xFF );
        cxform->translate.SetValuef(AptColorHelper::Green, (nInt >> 8) & 0xFF );
        cxform->translate.SetValuef(AptColorHelper::Blue, (nInt >> 0) & 0xFF );

        cxform->scale.SetValuef(AptColorHelper::Red, 0.f );
        cxform->scale.SetValuef(AptColorHelper::Green, 0.f );
        cxform->scale.SetValuef(AptColorHelper::Blue, 0.f );
        pSprite->SetASChanged(true);
    }
    return gpUndefinedValue;
}

NATIVE_MEMBER_FUNCTION(AptScriptColour, getRGB)
{
    AptCIH *pSprite = pThis->c_scriptcolour()->pSprite;
    if (pSprite)
    {
        const AptColorHelperTranslate& vColorAdd4 = pSprite->GetColorMatrixConst()->translate;
        float fSrcR = vColorAdd4.GetValuef( AptColorHelper::Red );
        float fSrcG = vColorAdd4.GetValuef( AptColorHelper::Green );
        float fSrcB = vColorAdd4.GetValuef( AptColorHelper::Blue );

        if ( fSrcR < 0.f ) fSrcR = 0.0f;
        if ( fSrcG < 0.f ) fSrcG = 0.0f;
        if ( fSrcB < 0.f ) fSrcB = 0.0f;

        if ( fSrcR > 255.f ) fSrcR = 255.0f;
        if ( fSrcG > 255.f ) fSrcG = 255.0f;
        if ( fSrcB > 255.f ) fSrcB = 255.0f;

        uint32_t uDst = 0;
        uDst |= ((uint32_t)fSrcR) << 16;
        uDst |= ((uint32_t)fSrcG) << 8;
        uDst |= ((uint32_t)fSrcB) << 0;
        return AptInteger::Create((int)uDst);
    }
    return gpUndefinedValue;
}

NATIVE_MEMBER_FUNCTION(AptScriptColour, getTransform)
{
    if (nParams > 0)
        return gpUndefinedValue;

    AptScriptColour *pTemp = pThis->c_scriptcolour();
    APT_ASSERT(pTemp);
    AptCIH *pSprite = pTemp->pSprite;
    // Issue 113434: Flash admits undefined parameters here

    if (pSprite && pSprite->getIsDefined())
    {
        AptCharacterInst *pCharInst = pSprite->GetCharacterInst();
        AptObject * pObject = new AptObject(AptVFT_Object);

        const AptCXForm *cxform = pCharInst->GetColorMatrixConst();

        AptValue* pRA = AptInteger::Create((cxform->scale.GetValue(AptColorHelper::Red)));
        AptValue* pGA = AptInteger::Create((cxform->scale.GetValue(AptColorHelper::Green)));
        AptValue* pBA = AptInteger::Create((cxform->scale.GetValue(AptColorHelper::Blue)));
        AptValue* pAA = AptInteger::Create((cxform->scale.GetValue(AptColorHelper::Alpha)));
        AptValue* pRB = AptInteger::Create((cxform->translate.GetValue(AptColorHelper::Red)));
        AptValue* pGB = AptInteger::Create((cxform->translate.GetValue(AptColorHelper::Green)));
        AptValue* pBB = AptInteger::Create((cxform->translate.GetValue(AptColorHelper::Blue)));
        AptValue* pAB = AptInteger::Create((cxform->translate.GetValue(AptColorHelper::Alpha)));
        pObject->Set(StringPool::GetString(SC_ra), pRA);
        pObject->Set(StringPool::GetString(SC_ga), pGA);
        pObject->Set(StringPool::GetString(SC_ba), pBA);
        pObject->Set(StringPool::GetString(SC_aa), pAA);
        pObject->Set(StringPool::GetString(SC_rb), pRB);
        pObject->Set(StringPool::GetString(SC_gb), pGB);
        pObject->Set(StringPool::GetString(SC_bb), pBB);
        pObject->Set(StringPool::GetString(SC_ab), pAB);

        return pObject ;
    }
    return gpUndefinedValue;
}

NATIVE_MEMBER_FUNCTION(AptScriptColour, setTransform)
{
    if (nParams <= 0)
        return gpUndefinedValue;

    AptValue *pParam = gAptActionInterpreter.stackAt(0);
    // Issue 113434: Flash admits undefined parameters here
    if(pParam->isUndefined())
    {
        return gpUndefinedValue;
    }
    AptScriptColour *pTemp = pThis->c_scriptcolour();
    APT_ASSERT(pTemp);
    AptCIH *pSprite = pTemp->pSprite;
    APT_ASSERT(pSprite);

    if (pSprite == NULL || pSprite->isUndefined())
        return gpUndefinedValue;

    if (pParam->getIsDefined() && pParam->isObject())
    {
        AptCharacterInst *pCharInst = pSprite->GetCharacterInst();
        AptObject * pObject = pParam->c_object();

        AptCXForm *cxform = pCharInst->GetColorMatrixWritable() ;

        AptValue * pRA = pObject->Lookup(StringPool::GetString(SC_ra));
        if(pRA != NULL)
        {
            cxform->scale.SetValue(AptColorHelper::Red, pRA->toInteger());
        }

        AptValue * pRB = pObject->Lookup(StringPool::GetString(SC_rb));
        if(pRB != NULL)
        {
            cxform->translate.SetValue(AptColorHelper::Red, pRB->toInteger());
        }

        AptValue * pGA = pObject->Lookup(StringPool::GetString(SC_ga));
        if(pGA != NULL)
        {
            float val;
            val = pGA->toFloat();
            val += .0f;

            cxform->scale.SetValue(AptColorHelper::Green, pGA->toInteger());
        }

        AptValue * pGB = pObject->Lookup(StringPool::GetString(SC_gb));
        if(pGB != NULL)
        {
            cxform->translate.SetValue(AptColorHelper::Green, pGB->toInteger());
        }

        AptValue * pBA = pObject->Lookup(StringPool::GetString(SC_ba));
        if(pBA != NULL)
        {
            cxform->scale.SetValue(AptColorHelper::Blue, pBA->toInteger());
        }

        AptValue * pBB = pObject->Lookup(StringPool::GetString(SC_bb));
        if(pBB != NULL)
        {
            cxform->translate.SetValue(AptColorHelper::Blue, pBB->toInteger());
        }

        AptValue * pAA = pObject->Lookup(StringPool::GetString(SC_aa));
        if(pAA != NULL)
        {
            cxform->scale.SetValue(AptColorHelper::Alpha, pAA->toInteger());
        }

        AptValue * pAB = pObject->Lookup(StringPool::GetString(SC_ab));
        if(pAB != NULL)
        {
            cxform->translate.SetValue(AptColorHelper::Alpha, pAB->toInteger());
        }

        if ( pRA || pRB || pGA || pGB || pBA || pBB || pAA || pAB )
            pSprite->SetASChanged(true);
    }

    return gpUndefinedValue;
}

// Registers all garbage collected references with global macro.
void AptScriptColour::RegisterReferences()
{

    AptObject::RegisterReferences();

    APT_REGISTER_REFERENCE_SAFE(pSprite,    "CIH", APT_REFREG_IS_APTCIH);
    return;
}

// Does work of removing references to GC objects in script function
void    AptScriptColour::DestroyGCPointers()
{
    APT_DECSAFE(pSprite);
    pSprite = NULL;
    AptObject::DestroyGCPointers();
}
