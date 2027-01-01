// (c) 2005 Electronic Arts Inc.

// This file implements functions for the AptRenderItem classes.

#include "AptRenderItem.h"
#include "AptCIH.h"
#include "TextFormat.h"
#include "MainInline.h"
#include "Display/AptRenderingContext.h"

AptRenderItem::AptRenderItem(AptCharacter * pCharacter, AptCharacterType eType):
    mpCharacter(pCharacter),
    mpPositionMatrix(NULL),
    mpColorMatrix(NULL),
    mpMaskPositionMatrix(NULL),
    mnDepth(-1),
    mnClipDepth(-1),
    mbIsVisible(true),
    mbIsMask(false),
    mbCreatedDynamic(false), /* This will be set later if true. */
    meCharacterType(static_cast<uint8_t>(eType)),
    mpMask(NULL),
    mnReferenceCount(0)
{
}

AptRenderItem::~AptRenderItem()
{
    SetHasMask(false, NULL);

    delete mpMaskPositionMatrix;
    delete mpPositionMatrix;
    delete mpColorMatrix;
}

AptRenderItem * AptRenderItem::CreateItem(AptCharacter * pCharacter)
{
    if (pCharacter == NULL)
    {
        return new AptRenderItemLevel();
    }

    switch(pCharacter->eType)
    {
        case AptCharacterType_Sprite:           return new AptRenderItemSprite(pCharacter);
        case AptCharacterType_Text:             return new AptRenderItemDynamicText(pCharacter);
        case AptCharacterType_StaticText:       return new AptRenderItemStaticText(pCharacter);
        case AptCharacterType_Shape:            return new AptRenderItemShape(pCharacter);
        case AptCharacterType_Morph:            return new AptRenderItemMorph(pCharacter);
        case AptCharacterType_Animation:        return new AptRenderItemAnimation(pCharacter);
        case AptCharacterType_Button:           return new AptRenderItemButton(pCharacter);
        default:
            break;
    }

    APT_FAIL("Uncertain what kind of RenderItem to create");
    return NULL;
}

AptMatrix * AptRenderItem::GetPositionMatrixWritable()
{
    if(mpPositionMatrix == NULL)
    {
        mpPositionMatrix = new AptMatrix();
        mpPositionMatrix->AptMatrixCopy(&gIdentityMatrix);
    }
    return mpPositionMatrix;
}

AptCXForm * AptRenderItem::GetColorMatrixWritable()
{
    if(mpColorMatrix == NULL)
    {
        mpColorMatrix = new AptCXForm(&gIdentityCXForm);
    }
    return mpColorMatrix;
}

void AptRenderItem::SetIsMask(bool bIsMask, AptMatrix *pMatrix)
{
    SetMaskMatrix(bIsMask ? pMatrix : NULL);
    mbIsMask = bIsMask;
}

void AptRenderItem::SetHasMask(bool newState, AptRenderItem *pMask)
{
    AptRenderItem *pNewMask = newState ? pMask : NULL;
    APT_ASSERT(pNewMask != this);

    if (pNewMask != NULL)
    {
        pNewMask->AddReference();
    }
    if (mpMask != NULL)
    {
        mpMask->ReleaseReference();
    }
    mpMask = pNewMask;
}

void AptRenderItem::SetMaskMatrix(const AptMatrix *pMatrix)
{
    if(pMatrix == NULL)
    {
        delete mpMaskPositionMatrix;
        mpMaskPositionMatrix = NULL;
        return;
    }

    if(mpMaskPositionMatrix == NULL)
    {
        mpMaskPositionMatrix = new AptMatrix();
    }
    mpMaskPositionMatrix->AptMatrixCopy(pMatrix);
}

void AptRenderItem::CopyRenderDataFrom(const AptRenderItem * pModel)
{
    if(pModel->mpPositionMatrix != NULL || mpPositionMatrix != NULL)
    {
        GetPositionMatrixWritable()->AptMatrixCopy(pModel->GetPositionMatrixConst());
    }

    if(pModel->mpColorMatrix != NULL || mpColorMatrix != NULL)
    {
        GetColorMatrixWritable()->AptCXFormCopy(pModel->GetColorMatrixConst());
    }
    mnClipDepth = pModel->mnClipDepth;
    mbIsVisible = pModel->mbIsVisible;
}

void AptRenderItem::PushRenderData(AptRenderingContext *pRenderingContext) const
{
    pRenderingContext->pushColourTransform();
    pRenderingContext->appendColourTransform(GetColorMatrixConst());
    pRenderingContext->pushVertexMatrix();
    pRenderingContext->appendVertexMatrix(GetPositionMatrixConst());
}

void AptRenderItem::PushRenderDataAbsolute(AptRenderingContext *pRenderingContext) const
{
    pRenderingContext->pushColourTransform();
    pRenderingContext->pushVertexMatrix();
    pRenderingContext->setVertexMatrix(GetMaskPositionMatrixConst() != NULL ? GetMaskPositionMatrixConst() : &gIdentityMatrix);
}

void AptRenderItem::PopRenderData(AptRenderingContext *pRenderingContext) const
{
    pRenderingContext->popColourTransform();
    pRenderingContext->popVertexMatrix();
}

// Levels, movie clips and buttons show nothing themselves, only their children do.
void AptRenderItem::Render(AptRenderingContext *pRenderingContext, AptMaskRenderOperation eMaskOperation, int32_t nMaskDepth, const AptCIH *pCIH) const
{
}

// Takes the place of the item of a movie clip that turned out to be a custom control.
AptRenderItemCustomControl::AptRenderItemCustomControl(AptRenderItemSprite * pSprite)
    : AptRenderItemSprite(pSprite->GetCharacterWritable(), AptCharacterType_CustomControl)
{
    CopyRenderDataFrom(pSprite);
    SetDepth(pSprite->GetDepth());
    SetCreatedDynamic(pSprite->GetCreatedDynamic());
}

void AptRenderItemCustomControl::Render(AptRenderingContext *pRenderingContext, AptMaskRenderOperation eMaskOperation, int32_t nMaskDepth, const AptCIH *pCIH) const
{
    const AptCIH *pRectangle = pCIH->GetFirstChild();
    if (pRectangle == NULL)
    {
        return;
    }
    const AptRenderItem *pChild = pRectangle->GetCharacterInst()->GetRenderItem();

    PushRenderData(pRenderingContext);
    pChild->PushRenderData(pRenderingContext);

    pRenderingContext->apply();
    gAptFuncs.pfnCustomControlRender(m_szType.c_str(), m_szTarget.c_str(), pChild->GetCharacterConst()->shape.pRenderUnit, m_szProperties.c_str(), eMaskOperation, nMaskDepth);

    pChild->PopRenderData(pRenderingContext);
    PopRenderData(pRenderingContext);
}

AptRenderItemDynamicText::AptRenderItemDynamicText(AptCharacter * pCharacter) :
        AptRenderItem(pCharacter, AptCharacterType_Text),
        mTextValue(),
        mVarValue(),
        mzString(NULL),
        mnColour(pCharacter->text.nColour),
        mnScroll(1),
        mnBackColor(0x00ffffff),
        mbBackground(0),
        meAlignment(pCharacter->text.eAlignment),
        mnBorderColor(0x00000000),
        mbBorder(0),
        mbMouseWheelEnabled(bDefaultMouseWheel),
        meBoxAlignment(AptStringAlignment_None),
        mbWordWrap(0),
        mbMultiline(0),
        mrBounds(pCharacter->text.rBounds),
        mfFontSize(pCharacter->text.fFontHeight),
        mnFontID(pCharacter->text.nFontID),
        mpMyTextFormat(NULL),
        meFlags(APT_TEXTFIELD_DIRTY),
        mnLeading(TextFormat::UNDEFINED_LEADING_VALUE)
{
}

AptRenderItemDynamicText::~AptRenderItemDynamicText()
{
    // If there was a setTextFormat call done, delete the pMyTextFormat object
    delete mpMyTextFormat;
    SetZID(NULL);
}

void AptRenderItemDynamicText::SetTextFormat(TextFormat * pNewFormat)
{
    delete mpMyTextFormat;
    mpMyTextFormat = pNewFormat;
}

// Takes over a string of the game, and gives the old one back.
void AptRenderItemDynamicText::SetZID(AptAssetString newValue)
{
    AptAssetString zOld = mzString;
    mzString = newValue;
    if (zOld != NULL && zOld != newValue && zOld != &AptCIH::sEmptyAssetString)
    {
        gAptFuncs.pfnDeallocateString(zOld, APT_TEXTFIELD_FUPDATE);
    }
}

void AptRenderItemDynamicText::Render(AptRenderingContext *pRenderingContext, AptMaskRenderOperation eMaskOperation, int32_t nMaskDepth, const AptCIH *pCIH) const
{
    if (mzString == NULL || mzString == &AptCIH::sEmptyAssetString || ((GetStateFlags() & APT_TEXTFIELD_NONE) == 0) )
    {
        AptCIH *pTmp = const_cast<AptCIH *>(pCIH);
        pTmp->EnsureStringAllocated(pTmp->GetDisplayListParent());
    }

    if (mzString != NULL && mzString != &AptCIH::sEmptyAssetString)
    {
        PushRenderData(pRenderingContext);
        pRenderingContext->apply();
        gAptFuncs.pfnDrawString(mzString, eMaskOperation, nMaskDepth);
        PopRenderData(pRenderingContext);
    }
}

void AptRenderItemStaticText::Render(AptRenderingContext *pRenderingContext, AptMaskRenderOperation eMaskOperation, int32_t nMaskDepth, const AptCIH *pCIH) const
{
    const AptCharacter * pCharacter = GetCharacterConst();

    AptMatrix translate = gIdentityMatrix;
    float fXOffset = -99999999.f, fYOffset = -99999999.f, fAdvance = 0.f, fScale = 1.f;
    PushRenderData(pRenderingContext);
    pRenderingContext->pushVertexMatrix();
    pRenderingContext->appendVertexMatrix(&pCharacter->statictext.matrix);

    for (int i = 0; i < pCharacter->statictext.nFontRecords; i++)
    {
        pRenderingContext->pushColourTransform();
        AptCXForm tmpCXForm;
        tmpCXForm.AptFloatArrayCXFormCopy(&(pCharacter->statictext.aRecords[i].cxform));
        pRenderingContext->appendColourTransform(&tmpCXForm);

        AptCharacter *pFont = pCharacter->pParentAnim->animation.apCharacters[pCharacter->statictext.aRecords[i].nFontID];
        APT_ASSERT(pFont->eType == AptCharacterType_Font);
        APT_ASSERT(pFont->font.apGlyphs);

        if (FLOAT_NOT_EQUALS(fXOffset, pCharacter->statictext.aRecords[i].fXOffset)
            || FLOAT_NOT_EQUALS(fYOffset, pCharacter->statictext.aRecords[i].fYOffset))
        {
            fAdvance = 0.f;
            fScale = 1.f;
        }

        fXOffset = pCharacter->statictext.aRecords[i].fXOffset;
        fYOffset = pCharacter->statictext.aRecords[i].fYOffset;
        fScale = pCharacter->statictext.aRecords[i].fScale;

        for (int j = 0; j < pCharacter->statictext.aRecords[i].nGlyphs; j++)
        {
            translate.tx = fXOffset + fAdvance;
            translate.ty = fYOffset;
            translate.a = fScale;
            translate.d = fScale;

            AptCharacterGlyphEntry *pGlyphEntry = &pCharacter->statictext.aRecords[i].aGlyphs[j];
            APT_ASSERT(pGlyphEntry->nIndex < pFont->font.nGlyphs);
            pRenderingContext->pushVertexMatrix();
            pRenderingContext->appendVertexMatrix(&translate);
            pFont->font.apGlyphs[pGlyphEntry->nIndex]->render(pRenderingContext, eMaskOperation, nMaskDepth);
            pRenderingContext->popVertexMatrix();
            fAdvance += pGlyphEntry->nAdvance / 20.f;
        }

        pRenderingContext->popColourTransform();
    }
    pRenderingContext->popVertexMatrix();
    PopRenderData(pRenderingContext);
}

// Fades from the start shape to the end shape.
void AptRenderItemMorph::Render(AptRenderingContext *pRenderingContext, AptMaskRenderOperation eMaskOperation, int32_t nMaskDepth, const AptCIH *pCIH) const
{
    const AptCharacter * pCharacter = GetCharacterConst();
    PushRenderData(pRenderingContext);
    pRenderingContext->curCXForm.scale.SetValuef(AptColorHelper::Alpha, AptColorHelperScale::SCALE_FACTOR - (fRatio * AptColorHelperScale::SCALE_FACTOR));
    pCharacter->morph.pStartCharacter->render(pRenderingContext, eMaskOperation, nMaskDepth);
    pRenderingContext->curCXForm.scale.SetValuef(AptColorHelper::Alpha, fRatio * AptColorHelperScale::SCALE_FACTOR);
    pCharacter->morph.pEndCharacter->render(pRenderingContext, eMaskOperation, nMaskDepth);
    PopRenderData(pRenderingContext);
}

void AptRenderItemShape::Render(AptRenderingContext *pRenderingContext, AptMaskRenderOperation eMaskOperation, int32_t nMaskDepth, const AptCIH *pCIH) const
{
    PushRenderData(pRenderingContext);
    GetCharacterConst()->render(pRenderingContext, eMaskOperation, nMaskDepth);
    PopRenderData(pRenderingContext);
}
