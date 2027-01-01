// (c) 2005 Electronic Arts Inc.

#include <float.h>

#include "AptCIH.h"
#include "_AptSet.h"
#include "_Apt.h"
#include "AptTarget.h"
#include "AptAnimationTarget.h"
#include "Display/AptDisplayListState.h"
#include "AptValue/AptValueVector.h"
#include "AptFrameStack.h"
#include "Display/AptRenderingContext.h"
#include "AptObject/AptTextFormat.h"
#include "AptObject/AptGlobalExtensionObject.h"
#include "AptObject/AptGlobalObject.h"
#include "TextFormat.h"
#include "AptValue/AptTextMembers.h"
#include "AptSpriteMembersConsts.h"
#include "Display/AptRenderingContext.h"
#include "Display/AptDisplayListState.h"
#include "MainInline.h"
#include "AptGlobal.h"

uint32_t  (*AptCIH::sCIHProcessCb) (AptCIH * pCIH, void * pVoid)= NULL;
uint32_t  (*AptCIH::sCIHProcessCb1) (AptCIH * pCIH, void * pVoid)= NULL;
uint32_t  (*AptCIH::sCIHProcessCb2) (AptCIH * pCIH, void * pVoid) = NULL;
uint32_t  (*AptCIH::sCIHButtonProcessCb) (AptCIH * pCIH, void * pVoid) = NULL;
bool AptCIH::bEarlyReturn = true;       // default is set to true as we do want to return early
int32_t AptCIH::nTreeDepth = 0 ;

int AptCIH::sEmptyAssetString = -1;
#define TODEGREES           57.2957795f
#define TORADIANS           0.01745329f
#define FLASH_SCALE_LIMIT   1.13225728740063f

// XXX more events has to added to this like rollover, dragout etc.
// removed static because this is accessed from other files.
// hardcoded the array size as it was getting difficult to access it from other files.
// static ClipEventType _aClipEvents[] =
ClipEventType _aClipEvents[] =
{
    { AptEventActionFlag_EnterFrame,        SC_onEnterFrame },
    { AptEventActionFlag_Press,             SC_onPress },
    { AptEventActionFlag_Release,           SC_onRelease },
    { AptEventActionFlag_ReleaseOutside,    SC_onReleaseOutside },
    { AptEventActionFlag_MouseDown,         SC_onMouseDown },
    { AptEventActionFlag_MouseUp,           SC_onMouseUp },
    { AptEventActionFlag_MouseMove,         SC_onMouseMove },
    { AptEventActionFlag_KeyUp,             SC_onKeyUp },
    { AptEventActionFlag_KeyDown,           SC_onKeyDown },
    { AptEventActionFlag_OnLoad,            SC_onLoad },
    { AptEventActionFlag_Unload,            SC_onUnload },
    { AptEventActionFlag_Data,              SC_onData },
    { AptEventActionFlag_RollOver,          SC_onRollOver },
    { AptEventActionFlag_RollOut,           SC_onRollOut },
    { AptEventActionFlag_DragOver,          SC_onDragOver },
    { AptEventActionFlag_DragOut,           SC_onDragOut },
    { AptEventActionFlag_Wheel,             SC_onMouseWheel},
};
#define APTACTION_CLIP_EVENT_ARRAY_SIZE   17

// assert for not-a-number float values in AptCIH matrix
#define    APT_ASSERT_NOT_NAN( x )           APT_ASSERT( (x) == (x) )
#define    APT_ASSERT_NOT_NAN_MATRIX( m )  APT_ASSERT_NOT_NAN( ((m)->a) );  APT_ASSERT_NOT_NAN( ((m)->b) ); \
                                           APT_ASSERT_NOT_NAN( ((m)->c) );  APT_ASSERT_NOT_NAN( ((m)->d) );

// Destructor
AptCIH::~AptCIH()
{
    APT_ASSERT(mpCharacterInst == NULL);

    if(fRot)
    {
        APT_FREE_ARRAY(fRot, float, 1);
    }
    mpPrev = NULL;
    mpNext = NULL;
    mpParent = NULL;
    fRot = NULL;
}

// Acts as the gotoFrame instruction in actionscript.
//
// This function sets the frame number and state of the sprite for a GotoAndPlay/GotoAndStop call in actionscript.

AptValue *AptCIH::_gotoAndX(AptValue *pThis, int nParams, int bPlay)
{
    if (nParams < 1) return gpUndefinedValue;
    AptValue *pFrame = gAptActionInterpreter.stackAt(0);
    int nFrame;

    if (pThis->c_cih()->IsLevelInst()) return gpUndefinedValue;

    if (pFrame->isString())
    {
       nFrame = pThis->c_cih()->GetSpriteInstBase()->GetCharacterConst()->sprite.movie.labelToFrame(pFrame->c_string()->GetInternalString()) + 1;
    }
    else
    {
        nFrame = pFrame->toInteger();
    }

    // Added if condition for gotoAndPlay frame < 0, or to a label which isn't defined, it would reset mbIsPlaying to true... bad!
    if(nFrame - 1 >= 0)
    {
        pThis->c_cih()->jumpToFrame(nFrame - 1);
        pThis->c_cih()->SetIsPlaying(bPlay ? 1 : 0);
    }
    return gpUndefinedValue;
}

// For TextFields, this will take a TextFormat object and copy the desired setting to the TextField.
//
// We only create a TextFormat object in the AptCharacterTextInst when setTextFormat is called, otherwise we don't need one.
APT_CIH_NATIVE_MEMBER_FUNCTION(AptCIH, setTextFormat)
{
    if (nParams > 3)
    {
        return gpUndefinedValue;
    }
    AptValue *pParam = gAptActionInterpreter.stackAt(0);

    if (pParam->getIsDefined() && pParam->isTextFormat())
    {
        AptCharacterTextInst *pTextInst = pThis->c_cih()->GetDynamicTextInst();
        AptTextFormat *pTextFormat = pParam->c_textformat();

        // The code in this function only makes sense if the AptRenderItem is castable to AptRenderItemDynamicText (due to calling GetTextFormatConst),
        // so we'll skip all the logic below in all other cases. This prevents a crash that can occur when calling setTextFormat from action script code,
        // even when the function is not defined in the object.
        if (pTextInst->GetRenderItem()->GetCharacterType() != AptCharacterType_Text)
        {
            return gpUndefinedValue;
        }

        // Created Temporary FontStyle to keep track of pMyTextFormat->nFontStyle before it gets overwritten
        unsigned int nTempFontStyle;

        // Create a new TextFormat Obj, or copy it to the text inst
        if(pTextInst->GetTextFormatConst() == NULL)
        {
            pTextInst->SetTextFormat(new TextFormat(pTextFormat->GetTextFormat()));
            nTempFontStyle = pTextInst->GetTextFormatConst()->nFontStyle | pTextFormat->GetTextFormat()->nFontStyle;
        }
        else
        {
            nTempFontStyle = pTextInst->GetTextFormatConst()->nFontStyle | pTextFormat->GetTextFormat()->nFontStyle;
            pTextInst->GetTextFormatWritable()->copyTextFormatObj(pTextFormat->GetTextFormat());
        }

        pTextInst->GetTextFormatWritable()->nFontStyle = nTempFontStyle;

        if(pTextFormat->GetTextFormat()->pFontName.IsEmpty() == false)
        {
            // Update the font name in the text format object so we can pass it back to the aux libs.
            pTextInst->GetTextFormatWritable()->pFontName = pTextFormat->GetTextFormat()->pFontName;
        }

        // Now copy other info over to the TextInst
        if(pTextFormat->GetTextFormat()->nColor != -1)
        {
            if(pTextInst->GetTextColor() != (uint32_t)pTextFormat->GetTextFormat()->nColor)
            {
                pTextInst->SetTextColor(pTextFormat->GetTextFormat()->nColor);
            pTextInst->ClearStateFlags(APT_TEXTFIELD_NONE);
                pTextInst->SetStateFlags( APT_TEXTFIELD_FONTSIZE | APT_TEXTFIELD_DIRTY | APT_TEXTFIELD_TEXTCOLOR);
            }
        }
        if(pTextFormat->GetTextFormat()->fSize != -1)
        {
            if(pTextFormat->GetTextFormat()->fSize <= 0)                  // if the font size is zero, set it to one.
            {
                pTextFormat->GetTextFormat()->fSize = 1.f;
            }

            if(pTextInst->GetFontSize() != pTextFormat->GetTextFormat()->fSize)
            {
            pTextInst->SetFontSize( pTextFormat->GetTextFormat()->fSize );
            pTextInst->ClearStateFlags(APT_TEXTFIELD_NONE);
                pTextInst->SetStateFlags(APT_TEXTFIELD_FONTSIZE | APT_TEXTFIELD_DIRTY | APT_TEXTFIELD_TEXTWIDTH);
        }
        }
        if(pTextFormat->GetTextFormat()->eAlignment != AptStringAlignment_None)
        {
            if(pTextInst->GetAlignment() != pTextFormat->GetTextFormat()->eAlignment)
            {
            pTextInst->SetAlignment( pTextFormat->GetTextFormat()->eAlignment );
            pTextInst->ClearStateFlags(APT_TEXTFIELD_NONE);
                pTextInst->SetStateFlags(APT_TEXTFIELD_ALIGNCHANGE | APT_TEXTFIELD_DIRTY | APT_TEXTFIELD_TEXTWIDTH);
        }
        }

        // only wipe the font if we were passed in a new font name, this fixes the issue where actionscript
        // uses the setTextFormat call to change properties other then the font name.
        if(pTextFormat->GetTextFormat()->pFontName.IsEmpty() == false)
        {
        // Avoiding that getTextFormat recover the FontName using the ID
        int nFontID = pTextInst->GetCharacterConst()->text.nFontID;
        if ( nFontID > 0 )
        {
            pTextInst->GetCharacterWritable()->text.nFontID = -nFontID;
        }
        }

        if (pTextFormat->GetTextFormat()->nLeading != TextFormat::UNDEFINED_LEADING_VALUE)
        {
            pTextInst->SetLeading(pTextFormat->GetTextFormat()->nLeading);
        }

    }
    return gpUndefinedValue;
}

// Sets the characterinst
void        AptCIH::SetCharacterInst(AptCharacterInst * pData, bool bMoveDataFromCurrent)
{
    if (pData == NULL)      // lets create level inst for this.
    {
        pData = AptCharacterInst::CreateCharacterInst(NULL) ;
    }

    APT_ASSERT(pData != NULL);

    if(pData != mpCharacterInst)
    {
        // Set the New one before deleting the old one!
        AptCharacterInst * pOldCharInst = mpCharacterInst;
        mpCharacterInst = pData;

        if(pOldCharInst != NULL)
        {
            // If we are going to or from a level inst, store off render info.
            if(bMoveDataFromCurrent)
                mpCharacterInst->MoveRenderDataFrom(pOldCharInst);

            if (IsAnimationInst())
            {
                GetTarget()->GetAnimationTarget()->RemoveTimerFunctions(this);
            } // end of bug fix

            pOldCharInst->DestroyGCPointers();
            delete pOldCharInst;
        }
    }
}

// For TextFields, this will copy the TextFormat object and return it.
APT_CIH_NATIVE_MEMBER_FUNCTION(AptCIH, getNewTextFormat)
{
    if (nParams > 0)
    {
        return gpUndefinedValue;
    }

    AptTextFormat *pTextFormatObj;

    if(pThis->c_cih()->GetDynamicTextInst()->GetTextFormatConst() == NULL)
    {
        pThis->c_cih()->GetDynamicTextInst()->SetTextFormat( new TextFormat(gpUndefinedValue, -1.0f, 0xFFFFFFFFu, -1, -1, -1, 0, 0, gpUndefinedValue, -1, -1, -1, TextFormat::UNDEFINED_LEADING_VALUE) );
    }

    pTextFormatObj = new AptTextFormat(pThis->c_cih()->GetDynamicTextInst()->GetTextFormatConst());

    if(pTextFormatObj->GetTextFormat()->nColor == -1)
    {
        pTextFormatObj->GetTextFormat()->nColor = pThis->c_cih()->GetDynamicTextInst()->GetTextColor();
    }

    AptCharacterAnimation *pAnim = &pThis->c_cih()->GetCharacterInst()->GetCharacterConst()->pParentAnim->animation;

    if ((pThis->c_cih()->GetDynamicTextInst()->GetCharacterConst()->text.nFontID < pAnim->nCharacters) &&
        (pThis->c_cih()->GetDynamicTextInst()->GetCharacterConst()->text.nFontID >= 0 ) &&
        (pAnim->apCharacters[pThis->c_cih()->GetDynamicTextInst()->GetCharacterConst()->text.nFontID]->eType == AptCharacterType_Font))
    {
        pTextFormatObj->GetTextFormat()->pFontName = pAnim->apCharacters[pThis->c_cih()->GetDynamicTextInst()->GetCharacterConst()->text.nFontID]->font.szName;
    }
    else
    {
        pTextFormatObj->GetTextFormat()->pFontName = "";
    }

    pTextFormatObj->GetTextFormat()->eAlignment = pThis->c_cih()->GetDynamicTextInst()->GetAlignment();
    pTextFormatObj->GetTextFormat()->fSize      = pThis->c_cih()->GetDynamicTextInst()->GetFontSize();
    pTextFormatObj->GetTextFormat()->nLeading   = pThis->c_cih()->GetDynamicTextInst()->GetLeading();
    return pTextFormatObj;
}

// Gets the textformat object
APT_CIH_NATIVE_MEMBER_FUNCTION(AptCIH, getTextFormat)
{
    if (nParams > 2)
    {
        return gpUndefinedValue;
    }

    AptTextFormat *pTextFormatObj = new AptTextFormat(gpUndefinedValue, 0.0f, 0xFFFFFFFFu, false, false, false, 0, 0, AptBoolean::Create(true), 0, 0, 0, 0);

    if(pThis->c_cih()->GetDynamicTextInst()->GetTextFormatConst() == NULL)
    {
        pThis->c_cih()->GetDynamicTextInst()->SetTextFormat( new TextFormat(gpUndefinedValue, -1.0f, 0xFFFFFFFFu, -1, -1, -1, 0, 0, gpUndefinedValue, -1, -1, -1, -1) );
    }

    pTextFormatObj->GetTextFormat()->copyTextFormatObj(pThis->c_cih()->GetDynamicTextInst()->GetTextFormatConst());
    TextFormat *texFormat = pTextFormatObj->GetTextFormat();

    if ((texFormat->nFontStyle & AptFontStyle_isItalicSet) != AptFontStyle_isItalicSet)
    {
        texFormat->nFontStyle |= AptFontStyle_isItalicSet;
    }
    if ((texFormat->nFontStyle & AptFontStyle_isUnderlineSet) != AptFontStyle_isUnderlineSet)
    {
        texFormat->nFontStyle |= AptFontStyle_isUnderlineSet;
    }
    if ((texFormat->nFontStyle & AptFontStyle_isBoldSet) != AptFontStyle_isBoldSet)
    {
        texFormat->nFontStyle |= AptFontStyle_isBoldSet;
    }

    if(texFormat->nColor == -1)
    {
        texFormat->nColor = pThis->c_cih()->GetDynamicTextInst()->GetTextColor() & 0xffffff;
    }

    AptCharacterAnimation *pAnim = &pThis->c_cih()->GetCharacterInst()->GetCharacterConst()->pParentAnim->animation;

    if ((pThis->c_cih()->GetDynamicTextInst()->GetCharacterConst()->text.nFontID < pAnim->nCharacters) &&
        (pThis->c_cih()->GetDynamicTextInst()->GetCharacterConst()->text.nFontID >= 0) &&
        (pAnim->apCharacters[pThis->c_cih()->GetDynamicTextInst()->GetCharacterConst()->text.nFontID]->eType == AptCharacterType_Font))
    {
        texFormat->pFontName = pAnim->apCharacters[pThis->c_cih()->GetDynamicTextInst()->GetCharacterConst()->text.nFontID]->font.szName;
    }

    texFormat->eAlignment = pThis->c_cih()->GetDynamicTextInst()->GetAlignment();
    texFormat->fSize      = pThis->c_cih()->GetDynamicTextInst()->GetFontSize();
    texFormat->nLeading  = pThis->c_cih()->GetDynamicTextInst()->GetLeading();
    return pTextFormatObj;
}

// Converts the movieclip coordinates from local to global space and sets them in AptObject that is
// passed on stack.
//
// Added support for localToGlobal (i.e. to conversion from local to global co-ordinates)
APT_CIH_NATIVE_MEMBER_FUNCTION(AptCIH, localToGlobal)
{
    APT_ASSERT(nParams < 2);                // only 1 parameter

    if(nParams > 0)
    {
        AptValue *pParam = gAptActionInterpreter.stackAt(0);    // Get parameter from stack

        if (!pParam->ContainsNativeHashVirtual())
        {
            return gpUndefinedValue;
        }
        AptNativeHash *pHash = pParam->GetNativeHashVirtual();

        AptNativeString xCoordinate = "x", yCoordinate = "y";

        AptValue * pX = pHash->Lookup(&xCoordinate) ;
        AptValue * pY = pHash->Lookup(&yCoordinate) ;

        if(pX != NULL && pY != NULL)
        {
            // This is the matrix for the object passed in, in local space
            AptMatrix coords = gIdentityMatrix;
            coords.tx = pX->toFloat();
            coords.ty = pY->toFloat();

            // Take the current object and figure out what the matrix is to go to global space
            AptMatrix localToGlobalMat = gIdentityMatrix;
            pThis->c_cih()->MultParentMatrix(pThis->c_cih(), localToGlobalMat);
            gpRenderingContext->multMatrix(&localToGlobalMat, &coords, &coords);

            // Set the global coords in the return object
            pX = AptFloat::Create(coords.tx);
            pHash->Set(&xCoordinate, pX);
            pY = AptFloat::Create(coords.ty);
            pHash->Set(&yCoordinate, pY);
        }
    }
    return gpUndefinedValue;
}

APT_CIH_NATIVE_MEMBER_FUNCTION(AptCIH, gotoAndStop)
{
    return AptCIH::_gotoAndX(pThis, nParams, 0);
}

APT_CIH_NATIVE_MEMBER_FUNCTION(AptCIH, gotoAndPlay)
{
    return AptCIH::_gotoAndX(pThis, nParams, 1);
}

// Finds the movie to attach in the movies library.
//
// When a attachMovie is called, this function recursively looks in all the exported animation instances until it finds it.  The strange thing is,
// it only checks one level deep for imported items?

inline AptCharacter *findCharacterInLibrary(AptCIH *pThis, AptNativeString *sIDName, bool bSearchImports)
{
    int i;
    const AptCharacter * pCharacter = pThis->GetCharacterInst()->GetCharacterConst();
    if (NULL != pCharacter->pParentAnim)
    {
    AptCharacterAnimation *pAnim = &pCharacter->pParentAnim->animation;      // Get parent Animation
    for (i = 0; i < pAnim->nExports; i++)                                                               // Search export items
    {
        if (sIDName->EqualNoCase(pAnim->aExports[i].szName))
        {
            AptCharacter * pRetValue = pAnim->apCharacters[pAnim->aExports[i].nID];
            return pRetValue;                                         // item found, return
        }
    }

    if(bSearchImports)
    {
        for (i = 0; i < pAnim->nImports; i++)
        {
            if (sIDName->EqualNoCase(pAnim->aImports[i].szName))
            {
                return pAnim->apCharacters[pAnim->aImports[i].nID];
            }
        }
    }
    }

    AptCIH *pThispParent = pThis->c_cih ()->GetDisplayListParent();
    if(pThispParent)                                                            // If parent animation is valid, search it
    {
        // only search imports on first level, not parent level
        return findCharacterInLibrary(pThispParent, sIDName, true);            // Recursion time
    }
    return NULL;                                                                // Nothing found, return NULL
}

// The corresponding MovieClip.attachMovie method from Flash.

APT_CIH_NATIVE_MEMBER_FUNCTION(AptCIH, attachMovie)
{
    AptValue *pIDName = gAptActionInterpreter.stackAt(0);
    AptValue *pTargetName = gAptActionInterpreter.stackAt(1);
    AptValue *pDepth = gAptActionInterpreter.stackAt(2);
    AptValue *pInitObject = (nParams >= 4) ? gAptActionInterpreter.stackAt(3) : NULL ;

    AptNativeString sIDName;
    pIDName->toString(sIDName);

    AptCharacter *pNewCharacter = 0;
    AptCIH *pCurCIH = pThis->c_cih();
    if(pCurCIH->GetSpriteInstBase()->GetCreatedDynamic() == true)
    {
        pCurCIH = pCurCIH->GetDisplayListParent();
    }
    pNewCharacter = findCharacterInLibrary(pCurCIH, &sIDName, true);

    // The scripts of the games also ask for characters that do not exist.
    if(pNewCharacter)
    {
        AptNativeString sBuf;
        pTargetName->toString(sBuf);
        AptCIH *pParentCIH = pThis->c_cih();

        AptCIH * pInserted = pParentCIH->InsertChild(pThis->c_cih(), pNewCharacter, pDepth->toInteger() + AptDisplayList::BASE_MOVIE_DEPTH, &sBuf, pInitObject);
        GetTarget()->GetAnimationTarget()->TickNewInsts();

        if(pInserted)
        {
            return pInserted;
        }
    }

    return gpUndefinedValue;
}
// The corresponding MovieClip.loadMovie method from Flash.
APT_CIH_NATIVE_MEMBER_FUNCTION(AptCIH, loadMovie)
{
    // The scripts of the games also pass the method for the variables, which is not supported.
    if (nParams < 1)
    {
        return gpUndefinedValue;
    }
    AptValue *pNewMovie = gAptActionInterpreter.stackAt(0);

    AptNativeString sMovieName;
    pNewMovie->toString(sMovieName);
    AptNativeString sBuf = sMovieName;

    // try to convert to a full path if possible
    AptActionInterpreter::getName(pThis->c_cih(), sMovieName);

    GetTarget()->GetLinker()->Load(sBuf, sMovieName);

    return gpUndefinedValue;
}

// The corresponding MovieClip.unloadMovie method from Flash.
//
// The original code would remove the unloaded movieclip from the display list which was incorrect.  We now
// simply unload the movieclip and leave it in the display list.
APT_CIH_NATIVE_MEMBER_FUNCTION(AptCIH, unloadMovie)
{
    APT_ASSERT(nParams == 0);
    AptCIH *pCIH = pThis->c_cih();

    AptNativeString sBuf;
    AptActionInterpreter::getName(pCIH, sBuf);
    GetTarget()->GetLinker()->Load(AptNativeString(""), sBuf);

    return gpUndefinedValue;
}

// The corresponding MovieClip.duplicateMovieClip method from Flash.
APT_CIH_NATIVE_MEMBER_FUNCTION(AptCIH, duplicateMovieClip)
{
    AptValue *pTarget = gAptActionInterpreter.stackAt(0);
    AptValue *pDepth = gAptActionInterpreter.stackAt(1);
    AptValue *pInitObject = (nParams >= 3) ? gAptActionInterpreter.stackAt(2) : NULL ;
    int nDepthInt;

    nDepthInt = pDepth->toInteger();
    AptValue * pRef = gAptActionInterpreter._doCloneSprite(pThis->c_cih(), NULL, pThis->c_cih(), pTarget,
                        nDepthInt + AptDisplayList::BASE_MOVIE_DEPTH, pInitObject);
    return pRef;
}

// The corresponding MovieClip.removeMovieClip method from Flash.
APT_CIH_NATIVE_MEMBER_FUNCTION(AptCIH, removeMovieClip)
{
    AptValue *pObject = NULL;
    gAptActionInterpreter.valueToObject(pThis->c_cih(), NULL, pThis->c_cih(), &pObject);
    if (pObject && pObject->isCIH())
    {
        AptCIH *pCIH = pObject->c_cih();
        AptCharacterSpriteInstBase *pParentInst = pCIH->GetDisplayListParent()->GetSpriteInstBase();
        pParentInst->mDisplayList.removeClonedObject(pCIH);
    }
    return gpUndefinedValue;
}

// The corresponding MovieClip.removeTextField method from Flash.
APT_CIH_NATIVE_MEMBER_FUNCTION(AptCIH, removeTextField)
{
    AptValue *pObject = NULL;
    gAptActionInterpreter.valueToObject(pThis->c_cih(), NULL, pThis->c_cih(), &pObject);
    if (pObject && pObject->isCIH())
    {
        AptCIH *pCIH = pObject->c_cih();
        AptCharacterSpriteInstBase *pParentInst = pCIH->GetDisplayListParent()->GetSpriteInstBase();
        pParentInst->mDisplayList.removeClonedObject(pCIH);
    }
    return gpUndefinedValue;
}

// The corresponding MovieClip.createTextField method from Flash.
APT_CIH_NATIVE_MEMBER_FUNCTION(AptCIH, createTextField)
{
    if (nParams != 6)
        return gpUndefinedValue;
    AptValue *pInstName = gAptActionInterpreter.stackAt(0);
    AptValue *pDepth = gAptActionInterpreter.stackAt(1);
    AptValue *pX = gAptActionInterpreter.stackAt(2);
    AptValue *pY = gAptActionInterpreter.stackAt(3);
    AptValue *pWidth = gAptActionInterpreter.stackAt(4);
    AptValue *pHeight = gAptActionInterpreter.stackAt(5);

    int nDepth ;
    float   fX, fY, fWidth, fHeight ;

    nDepth = pDepth->toInteger();
    fX = pX->toFloat();
    fY = pY->toFloat();
    fWidth = pWidth->toFloat();
    fHeight = pHeight->toFloat();

    AptNativeString sInstName;
    pInstName->toString(sInstName);
    AptCIH *pSourceCIH = pThis->c_cih();

    AptCIH * pNewText = pSourceCIH->InsertChild(NULL, AptCharacterHelper::GetAptTextCharacter(), nDepth + AptDisplayList::BASE_MOVIE_DEPTH, &sInstName, NULL);

    // now set the bCreatedDynamic field in newly created AptCharacterTextInst to true
    // so that pCharacter created above gets deleted while AptCharacterTextInst gets deleted.
    if (pNewText->IsDynamicTextInst())
    {
        AptCharacterTextInst *pTextInst = pNewText->GetDynamicTextInst();
        pTextInst->SetCreatedDynamic( true );
        pTextInst->SetIsVisible(true);

        // Added next line to ensure the dynamic text field is handled correctly
        pTextInst->SetStateFlags( APT_TEXTFIELD_FUPDATE | APT_TEXTFIELD_DIRTY );

        pNewText->SetProceduralProperty(AptProceduralProperty_X, fX + 2.f);
        pNewText->SetProceduralProperty(AptProceduralProperty_Y, fY + 2.f);

        pTextInst->GetBoundsWritable().fRight = pTextInst->GetBoundsWritable().fLeft + fWidth;
        pTextInst->GetBoundsWritable().fBottom = pTextInst->GetBoundsWritable().fTop + fHeight;

        if(bDefaultMouseWheel)          // Set if mouse events and the default mouse wheel flag is true
        {
            GetTarget()->GetAnimationTarget()->GetMouseListenerSet()->add(pNewText);
            GetTarget()->GetAnimationTarget()->GetInputSet()->add(pNewText);
        }
    }

    return gpUndefinedValue;
}

// The corresponding MovieClip.getDepth method from Flash.
APT_CIH_NATIVE_MEMBER_FUNCTION(AptCIH, getDepth)
{
    if (pThis->isCIH())
    {
        return AptInteger::Create(pThis->c_cih()->GetDepth() - AptDisplayList::BASE_MOVIE_DEPTH) ;
    }

    return gpUndefinedValue;
}

// The corresponding MovieClip.swapDpeths method from Flash.
APT_CIH_NATIVE_MEMBER_FUNCTION(AptCIH, swapDepths)
{
    if (nParams != 1 && pThis->isCIH())
        return gpUndefinedValue;

    AptCIH * pThisInst = pThis->c_cih() ;
    AptValue *pTarget = gAptActionInterpreter.stackAt(0);

    AptCIH * pTargetCIH = NULL;
    if (pTarget->isCIH())
        pTargetCIH = pTarget->c_cih() ;
    else if (pTarget->isString())       // parameter is a target name and not a depth
    {
        // search on name in parents display list
        AptNativeString sInstName;
        pTarget->toString(sInstName);

        pThisInst->GetDisplayListParent()->GetSpriteInstBase()->mDisplayList.pState->findInst(
            0, &sInstName, &pTargetCIH) ;
    }
    else if (pTarget->isInteger() || pTarget->isFloat()) // parameter is a depth number and not target string.
    {
        int targetDepth = pTarget->toInteger() + AptDisplayList::BASE_MOVIE_DEPTH; // Must re-normalize to a zero based index.

        // If the inst is already at that depth, then there is nothing to do!
        if(targetDepth == pThisInst->GetDepth())
            return gpUndefinedValue;

        // search for depth number in parents display list
        pThisInst->GetDisplayListParent()->GetSpriteInstBase()->mDisplayList.pState->findInst(
            targetDepth, NULL, &pTargetCIH) ;
    }

    // Don't swap if the target isn't valid, and don't swap with yourself :)
    if ( pTargetCIH && (pTargetCIH->getIsDefined()) && pTargetCIH != pThisInst)
    {
        // if target movieclip is defined and found in parents display list then swap the depths.
        AptDisplayListState * pState = pThisInst->GetDisplayListParent()->GetDisplayListState();
        if(pState == NULL)
        {
            APT_ASSERT(false && "Attempting to operate on Display list of object with none!");
            return gpUndefinedValue;
        }
        pState->swapDepths(pTargetCIH, pThisInst);
    }
    else if(pTarget->isInteger() || pTarget->isFloat())
    {
        // movieClip with given depth is not existing so reinsert this to its position.
        pThisInst->GetDisplayListParent()->GetSpriteInstBase()->mDisplayList.pState->ChangeDepth(pTarget->toInteger() + AptDisplayList::BASE_MOVIE_DEPTH, pThisInst);
    }

    return gpUndefinedValue;
}

// The corresponding MovieClip.setMask method from Flash.
APT_CIH_NATIVE_MEMBER_FUNCTION(AptCIH, setMask)
{
    if (nParams != 1 && pThis->isCIH())
        return gpUndefinedValue;

    AptCIH * pThisInst = pThis->c_cih() ;
    AptValue *pTarget = gAptActionInterpreter.stackAt(0);

    AptCIH * pTargetCIH = NULL;
    if (pTarget->isCIH())
    {
        pTargetCIH = pTarget->c_cih() ;
    }
    // If the target is undefined here, that means we are trying to use setMask to remove a mask,
    // which is a valid operation.

        pThisInst->SetMask(pTargetCIH);

    return gpUndefinedValue;
}

// The corresponding MovieClip.getBounds method from Flash.
APT_CIH_NATIVE_MEMBER_FUNCTION(AptCIH, getBounds)
{
    if (nParams > 1)
        return gpUndefinedValue;

    AptCIH *pTargetSpace = pThis->c_cih();                          // default target space is local coords
    AptRect rectInGlobalCoords;
    AptRect rectInTargetCoords;

    if(nParams == 1)
    {
        AptValue *pNewSpace = gAptActionInterpreter.stackAt(0);     // get targetCoordinateSpace
        if(pNewSpace->isUndefined())
            return gpUndefinedValue;
        pTargetSpace = pNewSpace->c_cih();
    }
    AptObject *pObject = new AptObject(AptVFT_Object);              // create new bounds obj

    pThis->c_cih()->GetGlobalBoundingRect(&rectInGlobalCoords);

    AptMatrix targetTransform = gIdentityMatrix;
    pThis->c_cih()->MultParentMatrix(pTargetSpace, targetTransform);

    // invert that to get the transform from global to target
    AptMatrix targetTransformInverse;
    bool hasInverse = targetTransformInverse.AptMatrixInverse(&targetTransform);

    // convert the bounds to the target space
    // Somehow we totally failed to get an invertible matrix.  Maybe the
    // target space for getBounds is an invalid, uninitialized, or has been
    // shrunk down to 0 width or height?
    APT_ASSERT(hasInverse);
    if (hasInverse)
    {
        rectInTargetCoords.fLeft = FLT_MAX;
        rectInTargetCoords.fRight = -FLT_MAX;
        rectInTargetCoords.fBottom = -FLT_MAX;
        rectInTargetCoords.fTop = FLT_MAX;
        AptRenderingContext::expandBoundingRect(&rectInGlobalCoords, &targetTransformInverse, &rectInTargetCoords);
    }
    else
    {
        return gpUndefinedValue;
    }

    AptFloat *pXMin = AptFloat::Create(rectInTargetCoords.fRight);
    pObject->Set(StringPool::GetString(SC_xMax), pXMin);
    AptFloat *pXMax = AptFloat::Create(rectInTargetCoords.fLeft);
    pObject->Set(StringPool::GetString(SC_xMin), pXMax);
    AptFloat *pYMin = AptFloat::Create(rectInTargetCoords.fBottom);
    pObject->Set(StringPool::GetString(SC_yMax), pYMin);
    AptFloat *pYMax = AptFloat::Create(rectInTargetCoords.fTop);
    pObject->Set(StringPool::GetString(SC_yMin), pYMax);
    return pObject;
}

// The corresponding MovieClip.startDrag method from Flash.
APT_CIH_NATIVE_MEMBER_FUNCTION(AptCIH, startDrag)
{
    APT_INC(pThis);
    GetTarget()->GetAnimationTarget()->SetDragMC(pThis);                    // Set the pDragMC to this instance

    GetTarget()->GetAnimationTarget()->GetDragPos()->tx = 0.f;                  // Reset the mDragPos
    GetTarget()->GetAnimationTarget()->GetDragPos()->ty = 0.f;
    GetTarget()->GetAnimationTarget()->GetDragPos()->a = -9999.f;
    GetTarget()->GetAnimationTarget()->GetDragPos()->b = -9999.f;
    GetTarget()->GetAnimationTarget()->GetDragPos()->c = -9999.f;
    GetTarget()->GetAnimationTarget()->GetDragPos()->d = -9999.f;

    // If there are no parameters or the first one is false, set the offset vector
    if(nParams == 0 || gAptActionInterpreter.stackAt(0)->c_boolean()->toInteger() == 0)
    {
        const AptMatrix *matrix = pThis->c_cih()->GetPositionMatrixConst() ;

        GetTarget()->GetAnimationTarget()->GetDragPos()->tx = GetTarget()->GetAnimationTarget()->GetXMousePos() - matrix->tx;
        GetTarget()->GetAnimationTarget()->GetDragPos()->ty = GetTarget()->GetAnimationTarget()->GetYMousePos() - matrix->ty;
    }

    // Now set the boundary box limits
    if(nParams > 0)
    {
        GetTarget()->GetAnimationTarget()->GetDragPos()->a = gAptActionInterpreter.stackAt(1)->toFloat();
        GetTarget()->GetAnimationTarget()->GetDragPos()->b = 0;                 // Flash will default these to zero if they are not passed in
        GetTarget()->GetAnimationTarget()->GetDragPos()->c = 0;
        GetTarget()->GetAnimationTarget()->GetDragPos()->d = 0;
    }
    if(nParams > 1)
    {
        GetTarget()->GetAnimationTarget()->GetDragPos()->b = gAptActionInterpreter.stackAt(2)->toFloat();
    }
    if(nParams > 2)
    {
        GetTarget()->GetAnimationTarget()->GetDragPos()->c = gAptActionInterpreter.stackAt(3)->toFloat();
    }
    if(nParams > 3)
    {
        GetTarget()->GetAnimationTarget()->GetDragPos()->d = gAptActionInterpreter.stackAt(4)->toFloat();
    }
    return gpUndefinedValue;
}

// The corresponding MovieClip.hitTest method from Flash.
//
// If the shape test flag is true, then it is up to the auxiliary library to make the point in shape test.  We assume that if they use this flag they have
// provided the callback, otherwise we do a simple point in boundary box test.
APT_CIH_NATIVE_MEMBER_FUNCTION(AptCIH, hitTest)
{
    if (nParams == 1)
    {
        // This case is hitTest for MovieClip to MovieClip
        AptValue * pValue = gAptActionInterpreter.stackAt(0);
        if(pValue->isCIH(true))
        {
            AptCIH *pTarget = pValue->c_cih();
            AptRect thisRect;
            AptRect targetRect;
            pThis->c_cih()->GetBoundingRect(&thisRect);
            pTarget->GetBoundingRect(&targetRect);
            if( targetRect.fLeft   <= thisRect.fRight && targetRect.fRight >= thisRect.fLeft &&
                targetRect.fBottom >= thisRect.fTop   && targetRect.fTop   <= thisRect.fBottom)
            {
                return AptInteger::Create(1);
            }
        }
    }
    else if (nParams > 1)
    {
        // This case if for point in MovieClip hitTest
        float fX, fY;
        int bShapeHitTest = 0;
        fX = gAptActionInterpreter.stackAt(0)->toFloat();
        fY = gAptActionInterpreter.stackAt(1)->toFloat();

        if (nParams > 2)
        {
            bShapeHitTest = gAptActionInterpreter.stackAt(2)->toInteger();
        }

        if (bShapeHitTest)
        {
            APT_ASSERT(gAptFuncs.pfnPointHitTest);                                  // We will assume that if the user tries to hitTest on shape flag, they have defined their own hitTest function
            return AptInteger::Create(gAptFuncs.pfnPointHitTest(fX, fY, pThis));    // We will pass the call back function the whole AptCIH since it contains the geometry of itself and everything within it
        }
        else
        {
            AptRect rect;
            pThis->c_cih()->GetBoundingRect(&rect);
            if (fX >= rect.fLeft && fX <= rect.fRight && fY >= rect.fTop && fY <= rect.fBottom)
            {
                return AptInteger::Create(1);
            }
        }
    }
    return AptInteger::Create(0);
}

// The corresponding MovieClip.createEmptyMovieClip method from Flash.
APT_CIH_NATIVE_MEMBER_FUNCTION(AptCIH, createEmptyMovieClip)
{
    if (nParams != 2)
        return gpUndefinedValue;

    AptValue *pInstName = gAptActionInterpreter.stackAt(0);
    AptValue *pDepth = gAptActionInterpreter.stackAt(1);
    int nDepth;

    nDepth = pDepth->toInteger();

    AptNativeString sInstName;
    pInstName->toString(sInstName);

    AptCIH *pSourceCIH = pThis->c_cih();

    const AptCharacter * pMCCharacter = pThis->c_cih()->GetCharacterInst()->GetCharacterConst() ;
    APT_ASSERT(pMCCharacter && "Movieclip that is trying to call createEmptyMovieClip is not a valid movieclip") ;
    if (!pMCCharacter)
    {
        return gpUndefinedValue;
    }// end of fix

    AptCIH * pNewInst = pSourceCIH->InsertChild(NULL, AptCharacterHelper::GetAptMovieCharacter(), nDepth  + AptDisplayList::BASE_MOVIE_DEPTH, &sInstName, NULL);

    // now set the bCreatedDynamic field in newly created AptCharacterSpriteInst to true
    // so that pCharacter created above gets deleted while AptCharacterSpriteInst gets deleted.
    if (pNewInst && pNewInst->isCIH())
        pNewInst->GetSpriteInst()->SetCreatedDynamic( true );

    if(pNewInst)
    {
        return pNewInst;
    }
    return gpUndefinedValue;
}

// The corresponding MovieClip.loadVariables method from Flash.
APT_CIH_NATIVE_MEMBER_FUNCTION(AptCIH, loadVariables)
{
    if (nParams > 0)
    {
        AptValue *pFrame = gAptActionInterpreter.stackAt(0);
        AptNativeString sBuf;
        pFrame->toString(sBuf);
        gAptActionInterpreter.loadVariables(pThis, NULL, &sBuf);
    }
    return gpUndefinedValue;
}

// The corresponding MovieClip.stop method from Flash.
APT_CIH_NATIVE_MEMBER_FUNCTION(AptCIH, stop)
{
    if (pThis->c_cih()->IsSpriteInstBase())
    {
        pThis->c_cih()->SetIsPlaying(false);
    }
    return gpUndefinedValue;
}

// The corresponding MovieClip.play method from Flash.
APT_CIH_NATIVE_MEMBER_FUNCTION(AptCIH, play)
{
    if (pThis->c_cih()->IsSpriteInstBase())
    {
        pThis->c_cih()->SetIsPlaying(true);
    }
    return gpUndefinedValue;
}

// The corresponding MovieClip.nextFrame method from Flash.
APT_CIH_NATIVE_MEMBER_FUNCTION(AptCIH, nextFrame)
{
    pThis->c_cih()->jumpToFrame(pThis->c_cih()->GetSpriteInstBase()->mnFrame + 1);
    pThis->c_cih()->SetIsPlaying(false);
    return gpUndefinedValue;
}

// The corresponding MovieClip.prevFrame method from Flash.
APT_CIH_NATIVE_MEMBER_FUNCTION(AptCIH, prevFrame)
{
    pThis->c_cih()->jumpToFrame(pThis->c_cih()->GetSpriteInstBase()->mnFrame - 1);
    pThis->c_cih()->SetIsPlaying(false);
    return gpUndefinedValue;
}

// The corresponding MovieClip.getBytesTotal method from Flash.
APT_CIH_NATIVE_MEMBER_FUNCTION(AptCIH, getBytesTotal)
{
    AptNativeString sBuf;

    if(pThis->c_cih()->GetCharacterInst() == NULL)
    {
        return AptFloat::Create(0.f);
    }
    if (pThis->isCIH())
    {
        if (pThis->c_cih()->IsAnimationInst())
        {
            sBuf += pThis->c_cih()->GetAnimationInst()->mpFile->GetName() ;
        }
    }

    APT_ASSERT(gAptFuncs.pfnGetBytesTotal) ;
    // call the callback function only if movieclip is a animationinst as auxiliary library knows
    // only about sizes of swf/big files and not the individual movieclips inside it.
    float fFloat = 0.0f ;
    if (pThis->c_cih()->IsAnimationInst())
    {
        fFloat = (float) gAptFuncs.pfnGetBytesTotal(sBuf.ConstRawPtr(), AptGetBytesEnum_MovieClip);
    }
    return AptFloat::Create(fFloat);
}

// The corresponding MovieClip.getBytesLoaded method from Flash.
APT_CIH_NATIVE_MEMBER_FUNCTION(AptCIH, getBytesLoaded)
{
    AptNativeString sBuf;
    if (pThis->isCIH())
    {
        if (pThis->c_cih()->IsAnimationInst())
        {
            sBuf += pThis->c_cih()->GetAnimationInst()->mpFile->GetName() ;
        }
    }

    APT_ASSERT(gAptFuncs.pfnGetBytesLoaded) ;
    float fFloat = 0.0f ;
    // call the callback function only if movieclip is a animationinst as auxiliary library knows
    // only about sizes of swf/big files and not the individual movieclips inside it.
    if (pThis->c_cih()->IsAnimationInst())
    {
        fFloat = (float) gAptFuncs.pfnGetBytesLoaded(sBuf.ConstRawPtr(), AptGetBytesEnum_MovieClip);
    }
    return AptFloat::Create(fFloat);
}

// Cleans up the native functions for AptCIH
//
// Overrides Function in AptValue
void    AptCIH::CleanNativeFunctions()
{
    APT_CIH_NATIVE_MEMBER_FUNCTION_DESTROY(gotoAndPlay);
    APT_CIH_NATIVE_MEMBER_FUNCTION_DESTROY(gotoAndStop);
    APT_CIH_NATIVE_MEMBER_FUNCTION_DESTROY(prevFrame);
    APT_CIH_NATIVE_MEMBER_FUNCTION_DESTROY(nextFrame);
    APT_CIH_NATIVE_MEMBER_FUNCTION_DESTROY(stop);
    APT_CIH_NATIVE_MEMBER_FUNCTION_DESTROY(play);
    APT_CIH_NATIVE_MEMBER_FUNCTION_DESTROY(loadVariables);
    APT_CIH_NATIVE_MEMBER_FUNCTION_DESTROY(attachMovie);
    APT_CIH_NATIVE_MEMBER_FUNCTION_DESTROY(loadMovie);
    APT_CIH_NATIVE_MEMBER_FUNCTION_DESTROY(unloadMovie);
    APT_CIH_NATIVE_MEMBER_FUNCTION_DESTROY(duplicateMovieClip);
    APT_CIH_NATIVE_MEMBER_FUNCTION_DESTROY(removeMovieClip);
    APT_CIH_NATIVE_MEMBER_FUNCTION_DESTROY(createTextField);
    APT_CIH_NATIVE_MEMBER_FUNCTION_DESTROY(removeTextField);
    APT_CIH_NATIVE_MEMBER_FUNCTION_DESTROY(getDepth);
    APT_CIH_NATIVE_MEMBER_FUNCTION_DESTROY(getBounds);
    APT_CIH_NATIVE_MEMBER_FUNCTION_DESTROY(hitTest);
    APT_CIH_NATIVE_MEMBER_FUNCTION_DESTROY(startDrag);
    APT_CIH_NATIVE_MEMBER_FUNCTION_DESTROY(createEmptyMovieClip);
    APT_CIH_NATIVE_MEMBER_FUNCTION_DESTROY(getNewTextFormat);
    APT_CIH_NATIVE_MEMBER_FUNCTION_DESTROY(getTextFormat);
    APT_CIH_NATIVE_MEMBER_FUNCTION_DESTROY(setTextFormat);
    APT_CIH_NATIVE_MEMBER_FUNCTION_DESTROY(getBytesTotal);
    APT_CIH_NATIVE_MEMBER_FUNCTION_DESTROY(getBytesLoaded);
    APT_CIH_NATIVE_MEMBER_FUNCTION_DESTROY(swapDepths);
    APT_CIH_NATIVE_MEMBER_FUNCTION_DESTROY(setMask);
    APT_CIH_NATIVE_MEMBER_FUNCTION_DESTROY(localToGlobal);
}

// here to signify that this object is an actionscript class
//
// Overrides Function in AptValue
void AptCIH::SetHasClass(int bHasClass)
{
    mbHasClass = (bHasClass) ? 1 : 0;
}

// here to signify that this object is an actionscript class
//
// Overrides Function in AptValue
bool AptCIH::GetHasClass() const
{
    return mbHasClass;
}

// Returns the scaling in X represented by the given matrix
//
// The algorithm for this function follows the GetCosAngle assumptions:
// 1)Translate V1 <1, 0> by the sprites matrix to get V2 <x2, y2>
// V1 = <fX1 = 1.f, fY1 = 0.f>
// V2 = <fX2 = fX1 * matrix.a + fY1 * matrix.c, fY2 = fX1 * matrix.b + fY1 * matrix.d>
// 2)Find the length of V2
// |V2| = sqrt((V2.x * V2.x) + (V2.y * V2.y))
static float GetXScale(const AptMatrix * const matrix)
{
    return (float)sqrtf((matrix->a * matrix->a) + (matrix->b * matrix->b));
}

// Returns the scaling in Y represented by the given matrix
static float GetYScale(const AptMatrix * const matrix)
{
    return (float)sqrtf((matrix->c * matrix->c) + (matrix->d * matrix->d));
}

// Returns the Vector length for a simple vector translated by the AptCIH's matrix
//
// The algorithm for this function follows the GetCosAngle assumptions:
// 1)Translate V1 <1, 0> by the sprites matrix to get V2 <x2, y2>
// V1 = <fX1 = 1.f, fY1 = 0.f>
// V2 = <fX2 = fX1 * matrix.a + fY1 * matrix.c, fY2 = fX1 * matrix.b + fY1 * matrix.d>
// 2)Find the length of V2
// |V2| = sqrt((V2.x * V2.x) + (V2.y * V2.y))
float AptCIH::GetVectorLength(const AptMatrix * const matrix)
{
    if(matrix->b == 0.f && matrix->c == 0.f)
    {
        return matrix->a;
    }
    return (float)sqrtf((matrix->a * matrix->a) + (matrix->b * matrix->b));
}

// Returns the cos(angle) for a the current AptCIH's matrix
//
// The algorithm for this function is as follows:
// 1)Translate V1 <1, 0> by the sprites matrix to get V2 <x2, y2>
// V1 = <fX1 = 1.f, fY1 = 0.f>
// V2 = <fX2 = fX1 * matrix.a + fY1 * matrix.c, fY2 = fX1 * matrix.b + fY1 * matrix.d>
// 2)Find the cos(angle) between V1 and V2 using the dot product.
// |V1| = 1, |V2| = sqrt((V2.x * V2.x) + (V2.y * V2.y))
// V1.V2 / (|V1| * |V2|)    where . = v1.x * v2.x + v1.y * v2.y
// Since V1 <1, 0> is a simple vector, the math has been simplified to cancel out any unneeded math
// so V1.V2 / (|V1| * |V2|) = V2.x / |V2|
float AptCIH::GetCosAngle(const AptMatrix * const matrix)
{
    if(matrix->b == 0.f && matrix->c == 0.f)
    {
        return 1.f;
    }
    return (matrix->a / GetVectorLength(matrix));       // = cos Angle
}

// Removes the AptCIH from different lists and also calls ClearCIH
//
// -Added code to remove the AptCIH from the action pool and the button handler pool
void AptCIH::Remove(const bool bDestroyGC)
{
    GetTarget()->GetLinker()->CancelLoad(this);
    if (GetTarget()->GetAnimationTarget()->GetFocusButton() == this)
    {
        APT_DEC(GetTarget()->GetAnimationTarget()->GetFocusButton());
        GetTarget()->GetAnimationTarget()->SetFocusButton(NULL);
    }

    GetTarget()->GetAnimationTarget()->GetActionPool()->RemoveActionFor(this);           // remove any actions associated with the original context (since we're replaceing it)
    GetTarget()->GetAnimationTarget()->RemoveFromBIL(this);

    ClearCIH(bDestroyGC);

    if (getRefCount() > 1)
    {
        APT_ASSERT(mpNext == NULL && mpPrev == NULL && "This should already be done!");
        if(GetCIHState() == AptCIH::AptCIHState_Normal)
        {
            setIsDefined(0);
        }
    }
    APT_DEC(this);
}

// Not used any more
void AptCIH::ClearDepends()
{
    if(GetSpriteInstBase() != NULL && GetSpriteInstBase()->GetCharacterConst()->sprite.movie.nFrames > 0)
    {
        for (int i = 0; i < GetSpriteInstBase()->GetCharacterConst()->sprite.movie.aFrames[0].nControls; i++)
        {
            AptControl *pControl = GetSpriteInstBase()->GetCharacterConst()->sprite.movie.aFrames[0].apControls[i];
            if (pControl->eType == AptControlType_DoInitAction)
            {
                if(pControl->initAction.nSpriteID < 0)
                {
                    pControl->initAction.nSpriteID = -pControl->initAction.nSpriteID;
                }
            }
        }
    }

    if (GetTarget()->GetAnimationTarget()->GetFocusButton() == this)
    {
        APT_DEC(GetTarget()->GetAnimationTarget()->GetFocusButton());
        GetTarget()->GetAnimationTarget()->SetFocusButton(NULL);
    }

    if (gAptActionInterpreter.bShutDown)
    {
        ClearCIH(true);
    }
    else
    {
        ClearCIH(true);
    }

    GetTarget()->GetAnimationTarget()->GetActionPool()->RemoveActionFor(this);           // remove any actions associated with the original context (since we're replaceing it)
    GetTarget()->GetAnimationTarget()->RemoveFromBIL(this);
}

// It resets the InitActions that are defined on first frame.
void AptCIH::ResetInitActions()
{
    if(GetSpriteInstBase() != NULL && GetSpriteInstBase()->GetCharacterConst()->sprite.movie.nFrames > 0)
    {
        AptFrame frame0 = GetSpriteInstBase()->GetCharacterConst()->sprite.movie.aFrames[0] ;
        for (int i = 0; i < frame0.nControls; i++)
        {
            AptControl *pControl = frame0.apControls[i];
            if (pControl->eType == AptControlType_DoInitAction)
            {
                if(pControl->initAction.nSpriteID < 0)
                {
                    pControl->initAction.nSpriteID = -pControl->initAction.nSpriteID;
                }
            }
        }
    }
}

// Constructor
AptCIH::AptCIH( AptCharacter *pCharacter, AptCIH * _pParent)
    : AptValueGC(AptVFT_CharacterInstHandle, CO_CIH),
    mpCharacterInst(NULL)
{
    mpParent = _pParent;
    APT_INCSAFE(mpParent);
    mbASChange = 0;
    mbHasClass = 0;
    mbInRemList= 0;
    mbCIHState = AptCIHState_Normal;
    mnZombieCounter = 0;
    setGCRoot(1);
    mnCreatedOnFrame = -1;

    SetAllowDelayedDeletion(false);
    fRot = NULL;
    mpNext = NULL ;
    mpPrev = NULL ;
    mbInCtor = 0;

    // Don't call SetCharacterInst, it will try to place the character inst, but we are not ready.
    mpCharacterInst = AptCharacterInst::CreateCharacterInst(pCharacter);

    // Should not be NULL anymore.
    APT_ASSERT(mpCharacterInst != NULL);

    if(pCharacter == NULL || pCharacter->eType == AptCharacterType_Sprite || pCharacter->eType == AptCharacterType_Button ||
       pCharacter->eType == AptCharacterType_Morph  || pCharacter->eType == AptCharacterType_Animation ||
       pCharacter->eType == AptCharacterType_CustomControl)
    {
        SetDirtyState(true, true);      // These objects should be dirty since they contain display lists
    }
    else
    {
        SetDirtyState(false, false);    // These are leaf nodes and do not need to be ticked
    }
}

// PreDestroy the object, mainly to keep compatibility with old __dec behavior.
void    AptCIH::PreDestroy()
{
    // Go up the Chain.
    AptValueGC::PreDestroy();
}

// This function is called when the object needs to be released and just before the destruction.
// There is a separation between GC objects and non-GC objects because the Garbage Collector
// will take care of the GC objects. We don't want to destruct them also in the destructor of this class.
void    AptCIH::DestroyGCPointers()
{
    APT_ASSERT(mpPrev == NULL);
    APT_ASSERT(mpNext == NULL);
    AptCharacterInst * pTemp = mpCharacterInst;
    mpCharacterInst = NULL;

    APT_DECSAFE(mpParent);
    mpParent = 0;

    // Go up the Chain.
    AptValueGC::DestroyGCPointers();

    if (pTemp != NULL)
    {
        pTemp->DestroyGCPointers();
        delete pTemp;
    }
}

// must work with pValue->pData == 0
void    AptCIH::ClearCIH(const bool bDestroyGC)
{
    if(GetCIHState() == AptCIH::AptCIHState_Zombie)          // we don't need to re-clear a zombie sprite...
    {
        return;
    }

    if (isUndefined()) return;

    SetDirtyState(false, false);                            // Set the flag to false since we are getting rid of this sprite
    GetTarget()->GetAnimationTarget()->GetButtonSet()->remove(this);
    GetTarget()->GetAnimationTarget()->GetInputSet()->remove(this);

    // Release the previous held onPress and onRollOver sprites
    if(GetTarget()->GetAnimationTarget()->GetOnPressObject() == this)
    {
        GetTarget()->GetAnimationTarget()->SetOnPressObject(gpUndefinedValue);
    }
    if(GetTarget()->GetAnimationTarget()->GetOnRollOverObject() == this)
    {
        GetTarget()->GetAnimationTarget()->SetOnRollOverObject(gpUndefinedValue);
    }
    // bug fix for #259 removeMovieClip doesn't remove event listeners.
    // added code to remove key and mouse listener from listener set if this AptCIH is deleted
    GetTarget()->GetAnimationTarget()->GetListenerSet()->remove(this) ;
        GetTarget()->GetAnimationTarget()->GetMouseListenerSet()->remove(this) ;

    GetTarget()->GetAnimationTarget()->RemoveFromBIL(this);
    for (int32_t i = 0; i < GetTarget()->GetAnimationTarget()->GetNewInstSize(); i++)
    {
        if (GetTarget()->GetAnimationTarget()->GetNewInsts()[i] == this)
        {
            APT_DEC(GetTarget()->GetAnimationTarget()->GetNewInsts()[i]);
            GetTarget()->GetAnimationTarget()->GetNewInsts()[i] = NULL;
        }
    }

    if (IsAnimationInst())
    {
        GetTarget()->GetAnimationTarget()->RemoveTimerFunctions(this);
    }

    AptCharacterInst * pData = mpCharacterInst;

    if(HasMask())       // If this has a mask, clear the mask-maskee dependency
    {
        AptCIH * pMyMask = GetMask();
        APT_ASSERT(pMyMask != NULL);

        pMyMask->SetIsMask(false, NULL);

        AptNativeString hashKey = APTCIH_MASK_HASHNAME;
        AptNativeString hashKey2 = APTCIH_MASKEDITEM_HASHNAME;
        AptNativeHash *pHash = pMyMask->GetNativeHash();

        pHash->Unset(&hashKey2);

        pHash = GetNativeHash();
        pHash->Unset(&hashKey);
        SetHasMask(false, NULL);
    }
    if(IsMask())        // If this is a mask, clear the mask-maskee dependency
    {
        AptNativeString hashKey = APTCIH_MASK_HASHNAME;
        AptNativeString hashKey2 = APTCIH_MASKEDITEM_HASHNAME;
        AptNativeHash *pHash = GetNativeHash();

        AptValue *pMaskedItem = pHash->Lookup(&hashKey2);

        APT_ASSERT(pMaskedItem != NULL);
        APT_ASSERT(pMaskedItem->isCIH());
        APT_ASSERT(pMaskedItem->c_cih()->HasMask());

        pMaskedItem->c_cih()->SetHasMask(false, NULL);
        SetIsMask(false, NULL);

        pHash->Unset(&hashKey2);
        pHash = pMaskedItem->c_cih()->GetNativeHash();
        pHash->Unset(&hashKey);
    }

    if (pData != NULL)
    {
        if (gAptActionInterpreter.bShutDown == false)
        {
            if (IsSpriteInst() && HasEvent(AptEventActionFlag_Unload))
            {
                queueClipEvents(AptEventActionFlag_Unload, 0, false);           // handles unload clip action
                AptValue *pOnUnloadFnc = findChild(StringPool::GetString(SC_onUnload), NULL);           // check for defined unload call, yes this seems strange, but flash handles both onUnloads also....
                if (pOnUnloadFnc && pOnUnloadFnc->getIsDefined() && pOnUnloadFnc->isScriptFunction())
                {
                    AptScriptFunctionBase *pFunc = pOnUnloadFnc->c_scriptfunction();

                    gAptActionInterpreter.callFunction(this, (AptValue *)pFunc, 0);

                    gAptActionInterpreter.stackPop();
                }
            }
        }

        // this change was made by EAC to Apt 1.02.04-ion.  It may be a fix to something that's causing single-frame zombies in NASCAR / Cafe 3
        // Clear out the movie's properties, this gets rid of any direct self references that may tigger zombies.
        if(ContainsNativeHashVirtual())
        {
            GetNativeHashVirtual()->ClearData();
        }

        if(!gAptActionInterpreter.bShutDown && GetZombieCount() > 0 && IsAnimationInst() && this != _AptGetAnimationAtLevel(0))
        {
            if(gpZombieVector != NULL && !gpZombieVector->IsVectorFull())
            {
                GetAnimationInst()->mDisplayList.clear(true);                // Destory everything associated with this sprite to ensure as little memory possible is being used.
                GetNativeHashVirtual()->ClearData();
                if ((gpValuesToRelease->GetNumValues() != 0))
                {
                    gpValuesToRelease->ReleaseValues();
                }
                // Object is not a zombie if clearing its display list sends us back to Zombie = 0.
                // This is the case if objects on the display list are what are holding the references.
                if(GetZombieCount() > 0)
                {
                    SetASChanged(0);
                    SetHasClass(0);
                    SetReleaseAtEnd();
                    gpZombieVector->PushValue(this);
                    SetCIHState(AptCIH::AptCIHState_Zombie);
                    GetAnimationInst()->mpFile.Get()->setState(AptFile::Zombie);

                    AptPartialGarbageCollection();
                    return;
                }
            }
            else
            {
                // Without room in the zombie vector the movie is deleted although something refers to it.
                APT_ASSERTM(gpZombieVector == NULL, "The zombie vector is full, fix the movie or increase its size in AptInitParmsT");
                SetCIHState(AptCIH::AptCIHState_Deleted);

            }
        }
        setGCRoot(0);

        if(bDestroyGC)
        {
            AptCharacterInst *pTemp = mpCharacterInst;
            mpCharacterInst = AptCharacterInst::CreateCharacterInst(NULL);

            mpCharacterInst->MoveRenderDataFrom(pTemp);
            // Don't call accessor function for this, it would think we are moving it.
            pTemp->DestroyGCPointers();
            delete pTemp;
        }
        else
        {
            AptCharacterInst *pTemp = mpCharacterInst;
            mpCharacterInst = NULL;
            pTemp->DestroyGCPointers();
            delete pTemp;
        }
    }

    SetASChanged(0);
    SetHasClass(0);
}

// Cleans out the native hash
//
// This should only be called on AptCIH's which are having a new swf loaded into them
void AptCIH::ForceCleanNativeHash()
{
    AptNativeHash *pTmpHash = GetCharacterInst()->GetNativeHash();
    if(pTmpHash != NULL)
    {
        pTmpHash->DestroyGCPointers();
        delete pTmpHash;
        pTmpHash = NULL;
        GetCharacterInst()->SetNativeHash(NULL);
    }
}

// returns the display list state of this object (or NULL if it has none).
//
// This is safe to call on any CIH object
AptDisplayListState            *AptCIH::GetDisplayListState()
{
    if(IsSpriteInstBase())
    {
        return GetSpriteInstBase()->mDisplayList.pState;
    }
    if(IsButtonInst())
    {
        return GetButtonInst()->mDisplayList.pState;
    }
    return NULL;
}
// Replaces the a child CIH with another.
void AptCIH::ReplaceChild( AptCIH *pNew,  AptCIH *pOld)
{
    AptDisplayListState * pState = GetDisplayListState();
    if(pState == NULL)
    {
        APT_ASSERT(false && "Attempting to operate on Display list of object with none!");
        return;
    }

    AptCIH *pPrevious = pOld->GetDisplayListPrevious();
    pNew->SetInstanceName(pOld->GetInstanceName());
    pNew->GetCharacterInst()->MoveRenderDataFrom(pOld->GetCharacterInst());

    pState->AddToDelayReleaseList(pOld, false);

    pState->insert(pPrevious, pNew);

    if(pNew->mMyName.IsEmpty() == false)
    {
        AptNativeHash *pHash = mpCharacterInst->GetNativeHash();
        if(pHash != NULL)
        {
            AptValue *pTmper = pHash->Lookup(&pOld->mMyName);
            if(pTmper == NULL || !pTmper->isCIH(true))
            {
                pHash->Set(&pOld->mMyName, pNew);
            }
        }
    }
}

// Same as RepalceChild, but for Zombie instances
void AptCIH::ReplaceZombieChild( AptCIH *pNew,  AptCIH *pOld)
{
    AptDisplayListState * pState = GetDisplayListState();
    if(pState == NULL)
    {
        APT_ASSERT(false && "Attempting to operate on Display list of object with none!");
        return;
    }

    AptCIH *pPrevious = pOld->GetDisplayListPrevious();
    pNew->SetInstanceName(pOld->GetInstanceName());
    pNew->GetCharacterInst()->CopyRenderDataFrom(pOld->GetCharacterInst());

    pState->AddToDelayReleaseList(pOld, false);

    pState->insert(pPrevious, pNew);
}

// Inserts a newly created CIH object based on the passed character.
//
// it is added with the passed depth / instance name, and using the passed init object if provided.
AptCIH * AptCIH::InsertChild(  AptCIH *pSourceCIH, AptCharacter *pNew,  int     nDepth, AptNativeString * sInstanceName, AptValue * pInitObject)
{
    AptCIH * pInserted = GetSpriteInstBase()->mDisplayList.placeObject(
        NULL,
        nDepth,
        pNew,
        sInstanceName,
        this,
        1,
        -1,
        NULL,
        NULL,
        (pSourceCIH != NULL) ? pSourceCIH->GetSpriteInstBase()->mpClipActions : NULL,
        0.f,
        pInitObject);

    return pInserted;
}

// Removes the passed child from this display list.
void AptCIH::RemoveChild(  AptCIH *pToRemove )
{
    AptDisplayListState * pState = GetDisplayListState();
    if(pState == NULL)
    {
        APT_ASSERT(false && "Attempting to operate on Display list of object with none!");
        return;
    }
    pState->remove(pToRemove);
}
// Swaps the depths and list locations of the passed objects.
void AptCIH::SwapChildrenDepths( AptCIH *p0, AptCIH *p1 )
{
    AptDisplayListState * pState = GetDisplayListState();
    if(pState == NULL)
    {
        APT_ASSERT(false && "Attempting to operate on Display list of object with none!");
        return;
    }
    pState->swapDepths(p0, p1);
}

// This method should not be called directly by the user, only the Garbage Collector should call it.
void    AptCIH::RegisterReferences()
{

    AptNativeHash *pNativeHash = GetNativeHash();

    APT_REGISTER_REFERENCE_SAFE(mpParent,     "Parent", APT_REFREG_IS_APTCIH);

    if(pNativeHash)
    {
        pNativeHash->RegisterReferences(this);
    }

    if(mpCharacterInst)
    {
        if (mpCharacterInst->IsSpriteInstBase())
        {
            AptCharacterSpriteInstBase * pChar = GetSpriteInstBase();
            AptDisplayListState * pDisp = pChar->mDisplayList.getState();
            APT_ASSERT(pDisp);
            pDisp->RegisterReferences(this);
        }
        else if (mpCharacterInst->IsButtonInst())
        {
            AptCharacterButtonInst * pChar = GetButtonInst();
            AptDisplayListState * pDisp = pChar->mDisplayList.getState();
            APT_ASSERT(pDisp);
            pDisp->RegisterReferences(this);
        }
    }
    return;
}

// This method is virtual. You should call the static method instead of this one.
// In fact, you should try to compile with the static method, if it doesn't work, use this one.
AptNativeHash * AptCIH::GetNativeHashVirtual()
{
    return  (GetNativeHash());
}

// This method is virtual.
bool    AptCIH::ContainsNativeHashVirtual() const
{
    return  (((AptCIH *)this)->GetNativeHash() != NULL);
}

AptValue * AptCIH::objectMemberLookup(AptValue * const pContext, const AptNativeString * const pName) const
{
    if(pContext->c_cih()->IsNone())    // simply return undefined if this AptCIH is the gpUndefined AptCIH
    {
        return gpUndefinedValue;
    }
    if (pContext->c_cih()->IsDynamicTextInst())
    {
        // If AptCharacterInst is a TextInst, first check text properties
        TextMembers *pProp = TextMembersIndex::in_word_set(pName->c_str(), pName->Size());
        if (pProp)
        {
            AptCharacterTextInst *pTextInst = ((AptCIH*)pContext)->GetDynamicTextInst();
            switch(pProp->nIndex)
            {
            case AptTextPropertyautoSize:
                {
                    AptString *pTemp = AptString::Create();
                    switch(pTextInst->GetBoxAlignment())
                    {
                    case AptStringAlignment_Left:
                        {
                            pTemp->cpy(StringPool::GetString(SC_left));
                        }
                        break;
                        case AptStringAlignment_Right:

                        {
                            pTemp->cpy(StringPool::GetString(SC_right));
                        }
                        break;
                        case AptStringAlignment_Center:

                        {
                            pTemp->cpy(StringPool::GetString(SC_center));
                        }
                        break;
                        case AptStringAlignment_None:

                        {
                            pTemp->cpy(StringPool::GetString(SC_none));
                        }
                        break;
                        default:
                        {
                            pTemp->cpy(StringPool::GetString(SC_none));
                        }
                    }
                    return pTemp;
                }
                break;
                case AptTextPropertybackground:

                {
                    return AptBoolean::Create(pTextInst->GetDrawsBackground());
                }
                break;
                case AptTextPropertybackgroundColor:

                {
                    return AptInteger::Create(pTextInst->GetBackgroundColor() & 0x00ffffff);
                }
                break;
                case AptTextPropertyborder:

                {
                    return AptBoolean::Create(pTextInst->GetDrawsBorder() != 0);
                }
                break;
                case AptTextPropertyborderColor:

                {
                    return AptInteger::Create(pTextInst->GetBorderColor() & 0x00ffffff);
                }

                break;
                case AptTextPropertylength:

                {
                    AptCIH *    pCIH = pContext->c_cih();
                    pTextInst->UpdateText(pCIH);
                    return AptInteger::Create(pTextInst->GetTextValueConst().Size());
                }
                break;
                case AptTextPropertymaxChars:

                {
                    return gpUndefinedValue;
                }
                break;
                case AptTextPropertymaxscroll:

                {
                    // Lay the text out first, so that maxscroll is up to date.
                    if(pTextInst->GetStateFlags() & (APT_TEXTFIELD_DIRTY))
                    {
                        pContext->c_cih()->EnsureStringAllocated(pContext->c_cih()->GetDisplayListParent());
                    }
                    return AptInteger::Create(pTextInst->GetMaxScroll());
                }
                break;
                case AptTextPropertymultiline:

                {
                    return AptBoolean::Create(pTextInst->GetMultiline());
                }
                break;
                case AptTextPropertyscroll:

                {
                    // Lay the text out first, so that maxscroll is up to date.
                    if(pTextInst->GetStateFlags() & (APT_TEXTFIELD_DIRTY))
                    {
                        pContext->c_cih()->EnsureStringAllocated(pContext->c_cih()->GetDisplayListParent());
                    }
                    return AptInteger::Create(pTextInst->GetScroll());
                }
                break;
                case AptTextPropertytext:

                {
                    AptCIH *    pCIH = pContext->c_cih();
                    pTextInst->UpdateText(pCIH);
                    AptString * pString = AptString::Create();
                    pString->str = pTextInst->GetTextValueConst();
                    return  (pString);
                }
                break;
                case AptTextPropertytextColor:

                {
                    return AptInteger::Create(pTextInst->GetTextColor() & 0xffffff);
                }

                break;
                case AptTextPropertytextHeight:

                {
                    if(pTextInst->GetTextValueConst().IsEmpty())
                    {
                        return AptFloat::Create(0.f);
                    }
                    if(pTextInst->GetStateFlags() & (APT_TEXTFIELD_DIRTY))
                    {
                        pContext->c_cih()->EnsureStringAllocated(pContext->c_cih()->GetDisplayListParent());
                    }
                    return AptFloat::Create(pTextInst->GetTextHeight());        // removed +4
                }
                break;
                case AptTextPropertytextWidth:

                {
                    if(pTextInst->GetTextValueConst().IsEmpty())
                    {
                        return AptFloat::Create(0.f);
                    }
                    if(pTextInst->GetStateFlags() & (APT_TEXTFIELD_TEXTWIDTH))
                    {
                        pContext->c_cih()->EnsureStringAllocated(pContext->c_cih()->GetDisplayListParent());
                    }
                    return AptFloat::Create(pTextInst->GetTextWidth());         // removed +4
                }
                break;
                case AptTextPropertytype:

                {
                    // Apt does not support input TextFields so just return dynamic
                    AptString *pTemp = AptString::Create();
                    pTemp->cpy("dynamic");
                    return pTemp;
                }
                break;
                case AptTextPropertyvariable:

                {
                    if (pTextInst->GetVarValueConst().IsEmpty() == false)
                    {
                        AptString * pString = AptString::Create();
                        pString->str = pTextInst->GetVarValueConst();
                        return  (pString);
                    }
                    return  (gpUndefinedValue);
                }
                break;
                case AptTextPropertywordWrap:

                {
                    return AptBoolean::Create(pTextInst->GetWordWrap());
                }
                break;
                case AptTextProperty_height:

                {
                    if(pTextInst->GetStateFlags() & (APT_TEXTFIELD_DIRTY))
                    {
                        pContext->c_cih()->EnsureStringAllocated(pContext->c_cih()->GetDisplayListParent());
                    }
                    float fFloat = 0.0f;
                    bool bWordWrap = pTextInst->GetWordWrap();
                    if ( pTextInst->GetBoxAlignment() == AptStringAlignment_None || bWordWrap )
                    {
                        AptRect rect;
                        pContext->c_cih()->GetBoundingRect(&rect);
                        fFloat = rect.fBottom - rect.fTop;
                        fFloat = (fFloat < 0) ? 0 : fFloat;
                    }
                    else
                    {
                        // (RB) i.e. actual_text_height + (2*gutter_height)
                        fFloat = pTextInst->GetTextHeight() + 4.0f;
                    }
                    return AptFloat::Create(fFloat);
                }
                break;
                case AptTextProperty_width:

                {
                    if(pTextInst->GetStateFlags() & (APT_TEXTFIELD_DIRTY))
                    {
                        pContext->c_cih()->EnsureStringAllocated(pContext->c_cih()->GetDisplayListParent());
                    }

                    float fFloat = 0.0f;
                    bool bWordWrap = pTextInst->GetWordWrap();
                    if ( pTextInst->GetBoxAlignment() == AptStringAlignment_None || bWordWrap )
                    {
                        AptRect rect;
                        pContext->c_cih()->GetBoundingRect(&rect);
                        fFloat = rect.fRight - rect.fLeft;
                        fFloat = (fFloat < 0) ? 0 : fFloat;
                    }
                    else
                    {
                        // return text limits
                        // (RB) i.e. actual_text_width + (2*gutter_width)
                        fFloat = pTextInst->GetTextWidth() + 4.0f;
                    }
                    return AptFloat::Create(fFloat);
                }
                break;
                case AptTextPropertymouseWheelEnabled:
                {
                    return AptBoolean::Create(pTextInst->GetMouseWheelEnabled());
                }
            }
        }
    }

    SpriteMembers *pProp = pContext && pContext->isCIH() ? SpriteMembersIndex::in_word_set(pName->c_str(), pName->Size()) : NULL;
    if (pProp)
    {
        APT_ASSERT(pContext);
        AptCIH *pCIH = pContext->c_cih();
        AptCharacterInst *pCharInst = pCIH->mpCharacterInst;
        float fFloat;
        switch(pProp->nIndex)
        {
        case AptPropertyNumber_x:
            {
                if(pCIH->IsDynamicTextInst())
                {
                    AptCharacterTextInst *pTextInst = pCIH->GetDynamicTextInst();

                    if( pTextInst->GetBoxAlignment() != AptStringAlignment_None &&
                        pTextInst->GetBoxAlignment() != AptStringAlignment_Left &&
                        pTextInst->GetStateFlags() & (APT_TEXTFIELD_DIRTY))
                    {
                        pCIH->EnsureStringAllocated(pCIH->GetDisplayListParent());
                    }
                }
                fFloat =  pCIH->GetProceduralProperty(AptProceduralProperty_X);
                if(pCIH->IsDynamicTextInst())
                {
                    float fLeft = pCIH->GetDynamicTextInst()->GetBoundsConst().fLeft;
                    fFloat += fLeft;
                }
            }

            break;
            case AptPropertyNumber_y:

            {
                fFloat =  pCIH->GetProceduralProperty(AptProceduralProperty_Y);
                if(pCIH->IsDynamicTextInst())
                {
                    fFloat += pCIH->GetDynamicTextInst()->GetBoundsConst().fTop;
                }
            }

            break;

            case AptPropertyNumber_alpha:
            {
                fFloat =  pCIH->GetProceduralProperty(AptProceduralProperty_Alpha);
            }
            break;

            case AptPropertyNumber_visible:
            {
                return AptBoolean::Create(pCIH->GetVisible() ? 1 : 0);
                }

            case AptPropertyNumber_currentframe:
            {
                AptCharacterSpriteInstBase *pSprInst = pCIH->GetSpriteInstBase();
                fFloat = (float)(pSprInst->mnFrame + 1);
            }
            break;

            case AptPropertyNumberisNaN:

            {
                return gpCBisNaN ;
            }
            break;
            case AptPropertyNumberunescape:

            {
                return gpCBunescape ;
            }
            break;
            case AptPropertyNumberescape:

            {
                return gpCBescape ;
            }
            break;
            case AptPropertyNumber_boolean:

            {
                return gpCBboolean ;
            }
            break;
            case AptPropertyNumber_target:

            {
                AptNativeString sBuf;
                AptActionInterpreter::getName2(pCIH, sBuf);
                AptString *pRet = AptString::Create();
                pRet->str = sBuf;
                return pRet;
            }

            break;
            case AptPropertyNumber_width:

            {
                fFloat =  pCIH->GetProceduralProperty(AptProceduralProperty_Width);
            }

            break;
            case AptPropertyNumber_height:

            {
                fFloat =  pCIH->GetProceduralProperty(AptProceduralProperty_Height);
            }

            break;
            case AptPropertyNumber_xscale:

            {
                fFloat =  pCIH->GetProceduralProperty(AptProceduralProperty_XScale);
            }

            break;
            case AptPropertyNumber_yscale:

            {
                fFloat = pCIH->GetProceduralProperty(AptProceduralProperty_YScale);
            }

            break;
            case AptPropertyNumber_rotation:

            {
                fFloat = pCIH->GetProceduralProperty(AptProceduralProperty_Rotation);
            }

            break;
            case AptPropertyNumber_totalframes:
            {
                fFloat = (float)pCharInst->GetCharacterConst()->sprite.movie.nFrames;
            }

            break;
            case AptPropertyNumber_framesloaded:

            {
                fFloat = (float)pCharInst->GetCharacterConst()->sprite.movie.nFrames;
            }

            break;
            case AptPropertyNumber_xmouse:

            {
                AptMatrix cur = gIdentityMatrix;
                MultParentMatrix(pCIH, cur);
                float nx = (float)GetTarget()->GetAnimationTarget()->GetXMousePos() - cur.tx;      // Translate then rotate mouse position
                float ny = (float)GetTarget()->GetAnimationTarget()->GetYMousePos() - cur.ty;
                fFloat = nx * cur.a - ny * cur.b;
            }

            break;
            case AptPropertyNumber_ymouse:

            {
                AptMatrix cur = gIdentityMatrix;
                MultParentMatrix(pCIH, cur);
                float nx = (float)GetTarget()->GetAnimationTarget()->GetXMousePos() - cur.tx;      // Translate then rotate mouse position
                float ny = (float)GetTarget()->GetAnimationTarget()->GetYMousePos() - cur.ty;
                fFloat = nx * cur.c + ny * cur.d;
            }

            break;

            case AptPropertyNumber_parent:
            {
                return pCIH->GetDisplayListParent();
            }
            break;

            case AptSpriteMethod_hitTest:

            {
                APT_CIH_NATIVE_MEMBER_FUNCTION_DISPATCH(hitTest);
            }
            break;
            case AptSpriteMethod_startDrag:

            {
                APT_CIH_NATIVE_MEMBER_FUNCTION_DISPATCH(startDrag);
            }
            break;
            case AptSpriteMethod_loadVariables:

            {
                APT_CIH_NATIVE_MEMBER_FUNCTION_DISPATCH(loadVariables);
            }

            break;
            case AptSpriteMethod_gotoAndPlay:

            {
                APT_CIH_NATIVE_MEMBER_FUNCTION_DISPATCH(gotoAndPlay);
            }

            break;
            case AptSpriteMethod_gotoAndStop:

            {
                APT_CIH_NATIVE_MEMBER_FUNCTION_DISPATCH(gotoAndStop);
            }

            break;
            case AptSpriteMethod_attachMovie:

            {
                APT_CIH_NATIVE_MEMBER_FUNCTION_DISPATCH(attachMovie);
            }

            break;
            case AptSpriteMethod_play:

            {
                APT_CIH_NATIVE_MEMBER_FUNCTION_DISPATCH(play);
            }

            break;
            case AptSpriteMethod_stop:

            {
                APT_CIH_NATIVE_MEMBER_FUNCTION_DISPATCH(stop);
            }

            break;
            case AptSpriteMethod_prevFrame:

            {
                APT_CIH_NATIVE_MEMBER_FUNCTION_DISPATCH(prevFrame);
            }

            break;
            case AptSpriteMethod_nextFrame:

            {
                APT_CIH_NATIVE_MEMBER_FUNCTION_DISPATCH(nextFrame);
            }

            break;
            case AptSpriteMethod_getBytesTotal:

            {
                APT_CIH_NATIVE_MEMBER_FUNCTION_DISPATCH(getBytesTotal);
            }

            break;
            case AptSpriteMethod_getBytesLoaded:

            {
                APT_CIH_NATIVE_MEMBER_FUNCTION_DISPATCH(getBytesLoaded);
            }
            break;
            case AptSpriteMethod_duplicateMovieClip:

            {
                APT_CIH_NATIVE_MEMBER_FUNCTION_DISPATCH(duplicateMovieClip) ;
            }

            break;
            case AptSpriteMethod_removeMovieClip:

            {
                APT_CIH_NATIVE_MEMBER_FUNCTION_DISPATCH(removeMovieClip) ;
            }
            break;
            case AptSpriteMethod_loadMovie:

            {
                APT_CIH_NATIVE_MEMBER_FUNCTION_DISPATCH(loadMovie) ;
            }
            break;
            case AptSpriteMethod_unloadMovie:

            {
                APT_CIH_NATIVE_MEMBER_FUNCTION_DISPATCH(unloadMovie) ;
            }

            break;

            case AptSpriteMethod_createTextField:

            {
                APT_CIH_NATIVE_MEMBER_FUNCTION_DISPATCH(createTextField);
            }
            break;
            case AptSpriteMethod_removeTextField:

            {
                APT_CIH_NATIVE_MEMBER_FUNCTION_DISPATCH(removeTextField);
            }
            break;
            case AptSpriteMethod_getDepth:

            {
                APT_CIH_NATIVE_MEMBER_FUNCTION_DISPATCH(getDepth);
            }
            break;
            case AptSpriteMethod_getBounds:

            {
                APT_CIH_NATIVE_MEMBER_FUNCTION_DISPATCH(getBounds);
            }
            break;
            case AptSpriteMethod_createEmptyMovieClip:

            {
                APT_CIH_NATIVE_MEMBER_FUNCTION_DISPATCH(createEmptyMovieClip);
            }
            break;
            case AptSpriteMethod_swapDepths:

            {
                APT_CIH_NATIVE_MEMBER_FUNCTION_DISPATCH(swapDepths);
            }
            break;
            case AptSpriteMethod_setMask:

            {
                APT_CIH_NATIVE_MEMBER_FUNCTION_DISPATCH(setMask);
            }
            break;
            case AptSpriteMethod_localToGlobal:

            {
                APT_CIH_NATIVE_MEMBER_FUNCTION_DISPATCH(localToGlobal);
            }
            break;

            case AptPropertyNumber_name:

            {
                AptString * pString = AptString::Create();
                pString->str = pCIH->GetInstanceName();
                return  (pString);
            }

            break;
            case AptPropertyNumber_url:

            {
                AptString *pTemp = AptString::Create();
                AptNativeString sBuf;
                APT_ASSERT(pContext);
                AptActionInterpreter::getName(pContext->c_cih(), sBuf);         // Should use getName2???
                pTemp->cpy(sBuf);
                return pTemp;
            }
            break;
            case AptSpriteMethod_getTextFormat:

            {
                APT_CIH_NATIVE_MEMBER_FUNCTION_DISPATCH(getTextFormat);
            }
            break;
            case AptSpriteMethod_getNewTextFormat:

            {
                APT_CIH_NATIVE_MEMBER_FUNCTION_DISPATCH(getNewTextFormat);
            }
            break;
            case AptSpriteMethod_setTextFormat:

            {
                APT_CIH_NATIVE_MEMBER_FUNCTION_DISPATCH(setTextFormat);
            }
            break;
#if defined(_WINDOWS)
            case AptPropertyNumber_droptarget:
            {
                AptString * pString = AptString::Create();
                if(pCIH->IsSpriteInst())
                {
                    pString->str = pCIH->GetSpriteInst()->GetDropTarget();
                }
                return  (pString);
            }
#endif
            default:
            {
                return NULL;
            }
        }
        return AptFloat::Create(fFloat);
    }
    else
    {
        return 0;
    }
}

bool    AptCIH::objectMemberSet(AptValue * const pContext, const AptNativeString * const pName, AptValue * const pValue)
{
    if (pContext->c_cih()->IsDynamicTextInst())
    {
        TextMembers *pProp = TextMembersIndex::in_word_set(pName->c_str(), pName->Size());
        if (pProp)
        {
            AptCharacterTextInst *pTextInst = pContext->c_cih()->GetDynamicTextInst();
            switch(pProp->nIndex)
            {
            case AptTextPropertyautoSize:
                {
                    AptNativeString szBuf;
                    pValue->toString(szBuf);
                    szBuf.MakeLower(); // $internal720 - MCB - Matched Flash behavior by making string compares case insensitive.

                    if(pTextInst->GetBoxAlignment() == AptStringAlignment_None &&
                        (szBuf != *StringPool::GetString(SC_false) || szBuf != *StringPool::GetString(SC_none)) )
                    {
                        pTextInst->SetStateFlags( APT_TEXTFIELD_AUTOSIZE );
                    }
                    else
                    {
                        pTextInst->SetStateFlags( APT_TEXTFIELD_ASCHANGE );
                    }

                    if(szBuf == *StringPool::GetString(SC_left) || szBuf == *StringPool::GetString(SC_true))
                    {
                        pTextInst->SetBoxAlignment( AptStringAlignment_Left );
                    }
                    else if(szBuf == *StringPool::GetString(SC_center))
                    {
                        pTextInst->SetBoxAlignment(AptStringAlignment_Center );
                    }
                    else if(szBuf == *StringPool::GetString(SC_right))
                    {
                        pTextInst->SetBoxAlignment( AptStringAlignment_Right );
                    }
                    else if(szBuf == *StringPool::GetString(SC_false) || szBuf == *StringPool::GetString(SC_none))
                    {
                        pTextInst->SetBoxAlignment( AptStringAlignment_None );
                    }
                    pTextInst->ClearStateFlags(APT_TEXTFIELD_NONE);
                    pTextInst->SetStateFlags( APT_TEXTFIELD_DIRTY );
                    return  (true);
                }
                break;
                case AptTextPropertybackground:

                {
                    bool nVal = pValue->toBool();
                    pTextInst->SetDrawsBackground((bool) nVal );
                    pTextInst->ClearStateFlags(APT_TEXTFIELD_NONE);
                    pTextInst->SetStateFlags( APT_TEXTFIELD_BACKGROUND );
                    return  (true);
                }
                break;
                case AptTextPropertybackgroundColor:

                {
                    pTextInst->SetBackgroundColor( pValue->toInteger() );
                    pTextInst->ClearStateFlags(APT_TEXTFIELD_NONE);
                    pTextInst->SetStateFlags( APT_TEXTFIELD_BGCOLOR );
                    return  (true);
                }
                break;
                case AptTextPropertyborder:

                {
                    bool nVal = pValue->toBool();
                    pTextInst->SetDrawsBorder( (bool)nVal );
                    pTextInst->ClearStateFlags(APT_TEXTFIELD_NONE);
                    pTextInst->SetStateFlags( APT_TEXTFIELD_BORDER );
                    return  (true);
                }
                break;
                case AptTextPropertyborderColor:

                {
                    pTextInst->SetBorderColor( pValue->toInteger() );
                    pTextInst->ClearStateFlags(APT_TEXTFIELD_NONE);
                    pTextInst->SetStateFlags( APT_TEXTFIELD_BORDERCOLOR );
                    return  (true);
                }
                break;
                case AptTextPropertyhscroll:

                {
                    // Indicates the horizontal scroll value of a text field.
                    return  (true);
                }
                break;
                case AptTextPropertymaxChars:

                {
                    // The maximum number of characters that a text field can contain. Only used for input,
                    //  there is no restriction to num chars done in actionscript
                    return  (true);
                }
                break;
                case AptTextPropertymultiline:

                {
                    bool bVal = pValue->toBool();
                    pTextInst->SetMultiline(bVal);
                }
                break;
                case AptTextPropertyscroll:

                {
                    int nNewScroll = pValue->toInteger();
                    uint32_t nOldScroll = pTextInst->GetScroll();

                    // Must reallocate to get updated pTextInst->nMaxScroll value for comparison.
                    if(pTextInst->GetStateFlags() & (APT_TEXTFIELD_DIRTY))
                    {
                        pContext->c_cih()->EnsureStringAllocated(pContext->c_cih()->GetDisplayListParent());
                    }

                    pTextInst->SetScroll( nNewScroll );
                    if (pTextInst->GetScroll() > pTextInst->GetMaxScroll())
                    {
                        pTextInst->SetScroll( pTextInst->GetMaxScroll() );
                    }
                    if (pTextInst->GetScroll() < 1)
                    {
                        pTextInst->SetScroll( 1 );
                    }

                    // Compare after
                    // the bounds checking of the passed in value...
                    if(nOldScroll != pTextInst->GetScroll())
                    {
                        pTextInst->ClearStateFlags(APT_TEXTFIELD_NONE);
                        pTextInst->SetStateFlags( APT_TEXTFIELD_TEXTCHANGE | APT_TEXTFIELD_DIRTY | APT_TEXTFIELD_TEXTWIDTH);
                    }
                }
                break;
                case AptTextPropertytext:

                {
                    AptNativeString sBuf;
                    pValue->toString(sBuf);

                    if (pTextInst->GetTextValueConst() != sBuf)
                    {
                        pTextInst->SetTextValue( sBuf );

                        if (pTextInst->GetVarValueConst().IsEmpty() == false)
                        {
                            AptString * pString;
                            AptCIH* pCIH = pContext->c_cih();
                            while (pCIH && !pCIH->IsSpriteInstBase())
                            {
                                if (pCIH->GetDisplayListParent() == NULL)
                                {
                                    break;
                                }
                                pCIH = pCIH->GetDisplayListParent();
                            }

                            pString = AptString::Create();
                            pString->str = sBuf;
                            gAptActionInterpreter.setVariable(pCIH, NULL, &pTextInst->GetVarValueConst(), pString);
                        }
                        pTextInst->ClearStateFlags(APT_TEXTFIELD_NONE);
                        pTextInst->SetStateFlags( APT_TEXTFIELD_TEXTCHANGE | APT_TEXTFIELD_DIRTY | APT_TEXTFIELD_TEXTWIDTH);
                    }
                    return  (true);
                }
                break;
                case AptTextPropertytextColor:

                {
                    pTextInst->SetTextColor( pValue->toInteger() | 0xff000000 );
                    pTextInst->ClearStateFlags(APT_TEXTFIELD_NONE);
                    pTextInst->SetStateFlags(APT_TEXTFIELD_TEXTCOLOR);
                    if(pTextInst->GetTextFormatConst() != NULL)
                    {
                        pTextInst->GetTextFormatWritable()->nColor = pTextInst->GetTextColor() & 0xffffff;
                    }
                    return  (true);
                }
                break;
                case AptTextPropertytype:

                {
                    // no need to set.. can only be dynamic
                    return  (true);
                }
                break;
                case AptTextPropertyvariable:

                {
                    AptNativeString strBuf;
                    pValue->toString(strBuf);

                    if (pTextInst->GetVarValueConst() != strBuf)
                    {
                        pTextInst->SetVarValue( strBuf );
                        pTextInst->SetText(pContext->c_cih());
                        pTextInst->ClearStateFlags(APT_TEXTFIELD_NONE);
                        pTextInst->SetStateFlags(APT_TEXTFIELD_TEXTCHANGE | APT_TEXTFIELD_DIRTY | APT_TEXTFIELD_TEXTWIDTH);
                    }
                    return  (true);
                }
                break;
                case AptTextPropertywordWrap:

                {
                    bool bVal = pValue->toBool();
                    if(pTextInst->GetWordWrap() != bVal)
                    {
                    pTextInst->SetWordWrap(bVal);
                    pTextInst->ClearStateFlags(APT_TEXTFIELD_NONE);
                        pTextInst->SetStateFlags(APT_TEXTFIELD_WORDWRAP | APT_TEXTFIELD_DIRTY | APT_TEXTFIELD_TEXTWIDTH);
                    }
                    return  (true);
                }
                break;
                case AptTextProperty_height:

                {
                    if(!pValue->isUndefined())
                    {
                        float fFloat = pValue->toFloat();
                        if (fFloat < 0.0f)
                            return 1;
                        pTextInst->GetBoundsWritable().fBottom = pTextInst->GetBoundsWritable().fTop + fFloat;
                        pTextInst->ClearStateFlags(APT_TEXTFIELD_NONE);
                        pTextInst->SetStateFlags(APT_TEXTFIELD_HEIGHT | APT_TEXTFIELD_DIRTY);
                        return  (true);
                    }
                    return (false);
                }
                break;
                case AptTextProperty_width:

                {
                    // added to resize text box size, we need to return so texture scale is left alone

                    if(!pValue->isUndefined())
                    {
                        float fFloat = pValue->toFloat();
                        if (fFloat < 0.0f)
                            return 1;
                        pTextInst->GetBoundsWritable().fRight = pTextInst->GetBoundsWritable().fLeft + fFloat;
                        pTextInst->ClearStateFlags(APT_TEXTFIELD_NONE);
                        pTextInst->SetStateFlags(APT_TEXTFIELD_WIDTH | APT_TEXTFIELD_DIRTY);
                        return  (true);
                    }
                    return (false);
                }
                break;
                case AptTextPropertymouseWheelEnabled:
                {
                    bool nVal = pValue->toBool();
                    pTextInst->SetMouseWheelEnabled(nVal);
                    if(nVal == 1 && !GetTarget()->GetAnimationTarget()->GetMouseListenerSet()->has(pContext))
                    {
                        GetTarget()->GetAnimationTarget()->GetMouseListenerSet()->add(pContext);
                        GetTarget()->GetAnimationTarget()->GetInputSet()->add(pContext->c_cih());
                    }
                }
            }
        }
    }

    if (pContext->c_cih()->mpCharacterInst)
    {
        switch (pContext->c_cih()->mpCharacterInst->GetCharacterType())
        {
            case AptCharacterType_Sprite:
            case AptCharacterType_Animation:
            case AptCharacterType_Button:
            case AptCharacterType_Text:
            case AptCharacterType_Level:
            {
                SpriteMembers *pProp = SpriteMembersIndex::in_word_set(pName->c_str(), pName->Size());
                if (pProp)
                {
                    AptCIH *pCIH = pContext->c_cih();
                    float fFloat;
                    switch(pProp->nIndex)
                    {
                    case AptPropertyNumber_x:
                        {
                            if (!pValue->isUndefined())
                            {
                                fFloat = pValue->toFloat();
                                if(pCIH->IsDynamicTextInst())
                                {
                                    fFloat += 2.f;
                                }
                                pCIH->SetProceduralProperty(AptProceduralProperty_X, fFloat, true);
                                return  (true);
                            }
                            return  (false);
                        }
                        break;
                        case AptPropertyNumber_y:

                        {
                            if (!pValue->isUndefined())
                            {
                                fFloat = pValue->toFloat();
                                if(pCIH->IsDynamicTextInst())
                                {
                                    fFloat += 2.f;
                                }
                                pCIH->SetProceduralProperty(AptProceduralProperty_Y, fFloat, true);
                                return  (true);
                            }
                            return  (false);
                        }
                        break;
                        case AptPropertyNumber_rotation:

                        {
                            if (!pValue->isUndefined())
                            {
                                fFloat = pValue->toFloat();
                                pCIH->SetProceduralProperty(AptProceduralProperty_Rotation, fFloat, true);
                                return  (true);
                            }
                            return  (false);
                        }
                        break;
                        case AptPropertyNumber_alpha:

                        {
                            if (!pValue->isUndefined())
                            {
                                fFloat = pValue->toFloat();
                                pCIH->SetProceduralProperty(AptProceduralProperty_Alpha, fFloat, true);
                                return  (true);
                            }
                            return  (false);
                        }
                        break;
                        case AptPropertyNumber_xscale:

                        {
                            if (!pValue->isUndefined())
                            {
                                fFloat = pValue->toFloat();
                                pCIH->SetProceduralProperty(AptProceduralProperty_XScale, fFloat, true);
                                return  (true);
                            }
                            return  (false);
                        }
                        break;
                        case AptPropertyNumber_yscale:

                        {
                            if (!pValue->isUndefined())
                            {
                                fFloat = pValue->toFloat();
                                pCIH->SetProceduralProperty(AptProceduralProperty_YScale, fFloat, true);
                                return  (true);
                            }
                            return  (false);
                        }
                        break;
                        case AptPropertyNumber_visible:

                        {
                            if (!pValue->isUndefined())
                            {
                                pCIH->SetVisible(pValue->toBool());
                                return  (true);
                            }
                            return  (false);
                        }
                        break;
                        case AptPropertyNumber_width:

                        {
                            if (!pValue->isUndefined())
                            {
                                fFloat = pValue->toFloat();
                                pCIH->SetProceduralProperty(AptProceduralProperty_Width, fFloat, true);
                                return (true) ;
                            }
                            return  (false);
                        }
                        break;
                        case AptPropertyNumber_height:

                        {
                            if (!pValue->isUndefined())
                            {
                                fFloat = pValue->toFloat();
                                pCIH->SetProceduralProperty(AptProceduralProperty_Height, fFloat, true);
                                return (true);
                            }
                            return  (false);
                        }
                        break;

                        case AptPropertyNumber_name:

                        {
                            if (!pValue->isUndefined())
                            {
                                AptCIH* pParent = pCIH->GetDisplayListParent();

                                if ( pParent )
                                {
                                    // Unset current name
                                    APT_INC( pCIH );
                                    pParent->GetCharacterInst()->GetNativeHash()->Unset(&pCIH->mMyName);

                                    // Set the name of the CIH to the new name.
                                    pValue->toString(pCIH->mMyName);

                                    // Change the parent CIH's native hash so that it references the new name and it's mapped to the CIH.
                                    pParent->GetCharacterInst()->GetNativeHash()->Set(&pCIH->mMyName, pCIH);
                                    APT_DEC( pCIH );
                                }
                                else
                                {
                                    // Set the name of the CIH to the new name.  Root level case.
                                    pValue->toString(pCIH->mMyName);
                                }

                                return  (true);
                            }
                            return  (false);
                        }
                        break;

                    case AptSpriteMethod_onData:
                    case AptSpriteMethod_onEnterFrame:
                    case AptSpriteMethod_onLoad:
                    case AptSpriteMethod_onUnload:
                        {
                            if(pContext->c_cih()->IsDynamicTextInst()) return false;
                            int nTableIndex = pProp->nIndex - AptSpriteMethod_onData;
                            int nFlag = aSpriteGperfToActionFlag[nTableIndex];

                            if(pCIH->ContainsNativeHashVirtual())
                            {
                                pCIH->GetNativeHashVirtual()->Set(pName, pValue);
                            if(pValue == NULL || pValue->isUndefined())
                            {
                                pCIH->RemoveEventHandler(nFlag);
                            }
                            else
                            {
                                pCIH->SetEventHandler(nFlag);
                                if(pProp->nIndex == AptSpriteMethod_onEnterFrame)           // Edge case here, if we add a onEnterFrame fucntion, we have to set this sprite to dirty
                                {
                                    pCIH->SetDirtyState(true, true);
                                }
                            }
                            }
                            return true;
                        }
                    case AptSpriteMethod_onDragOut:
                    case AptSpriteMethod_onDragOver:
                    case AptSpriteMethod_onKeyDown:
                    case AptSpriteMethod_onKeyUp:
                    case AptSpriteMethod_onMouseDown:
                    case AptSpriteMethod_onMouseMove:
                    case AptSpriteMethod_onMouseUp:
                    case AptSpriteMethod_onPress:
                    case AptSpriteMethod_onRelease:
                    case AptSpriteMethod_onReleaseOutside:
                    case AptSpriteMethod_onRollOut:
                    case AptSpriteMethod_onRollOver:
                        {
                            if(pContext->c_cih()->IsDynamicTextInst()) return false;
                            int nTableIndex = pProp->nIndex - AptSpriteMethod_onData;
                            int nFlag = aSpriteGperfToActionFlag[nTableIndex];

                            AptNativeHash *pNativeHash = pCIH->GetNativeHashVirtual();
                            pNativeHash->Set(pName, pValue);
                            if(pValue == NULL || pValue->isUndefined())
                            {
                                pCIH->RemoveEventHandler(nFlag);
                                if(pContext->c_cih()->IsSpriteInst() && !(pCIH->HasEvent(AptEventActionFlag_InputEvents))) // NEED TO CHECK FOR inputSET events only!
                                {
                                    if(GetTarget()->GetAnimationTarget()->GetInputSet()->has(pCIH))
                                    {
                                        GetTarget()->GetAnimationTarget()->GetInputSet()->remove(pCIH);
                                    }
                                }
                            }
                            else
                            {
                                pCIH->SetEventHandler(nFlag);
                                if((pContext->c_cih()->IsSpriteInst() || pContext->c_cih()->IsAnimationInst()) && !GetTarget()->GetAnimationTarget()->GetInputSet()->has(pCIH))
                                {
                                    GetTarget()->GetAnimationTarget()->GetInputSet()->add(pCIH);
                                }
                            }
                            return true;
                        }
                    }

                    return  (false);
                }
                else
                {
                    return  (false);
                }
                break;
            }

            default:
            {
                // Not sure what to do with this type of character
                break;
            }
        }
    }
    return  (false);
}
// For AptCIH, when the reference counting reaches 0, we need to destruct directly the object.
// We can't do a defered destruction.

void    AptCIH::Release()
{
    int32_t nRefCount = getRefCount();

    APT_ASSERT(nRefCount > 0);

    if(GetCIHState() == AptCIH::AptCIHState_Zombie && nRefCount == 1)
    {
        return;
    }

    if(nRefCount == 1)
    {
        APT_ASSERT(mpNext == NULL && mpPrev == NULL);
    }

        AptValueGC::Release();
}

// Draws the object and everything inside it
void AptCIH::render(AptRenderingContext *pRenderingContext, AptMaskRenderOperation eMaskOperation, int nMaskDepth) const
{
    const AptRenderItem *pRenderItem = mpCharacterInst->GetRenderItem();
    const AptCIH *pChild = GetFirstChild();

    if (pChild == NULL || pRenderItem->GetCharacterType() == AptCharacterType_CustomControl)
    {
        pRenderItem->Render(pRenderingContext, eMaskOperation, nMaskDepth, this);
        return;
    }

    pRenderItem->PushRenderData(pRenderingContext);
    AptDisplayList::render(pChild, pRenderingContext, eMaskOperation, nMaskDepth);
    pRenderItem->PopRenderData(pRenderingContext);
}

void    AptCIH::EnsureStringAllocated(AptCIH * pCIH)
{
    AptCharacterTextInst *  pTextInst   = this->GetDynamicTextInst();
    const AptCharacter *    pChar       = pTextInst->GetCharacterConst();

    pTextInst->UpdateText(pCIH);

    if ((pTextInst->GetStateFlags() & APT_TEXTFIELD_NONE) == 0)
    {
        //  Need a new string allocation
        // if there was an old one, then get rid of it
        if (pTextInst->GetZID() && pTextInst->GetZID() != &sEmptyAssetString)
        {
            pTextInst->SetZID(NULL);
        }

        AptCharacterAnimation *pParentAnim = &pCIH->c_cih()->mpCharacterInst->GetCharacterConst()->pParentAnim->animation;
        APT_ASSERT(pParentAnim);

        // and alloc the new one

        if (pTextInst->GetTextValueConst().IsEmpty())
        {
            pTextInst->SetZID( &sEmptyAssetString );

            if(pTextInst->GetBoxAlignment() != AptStringAlignment_None)
            {
                if(pTextInst->GetWordWrap() == false)
                {
                    pTextInst->GetBoundsWritable().fRight = pTextInst->GetBoundsConst().fLeft + 4.f;
                }
                pTextInst->GetBoundsWritable().fBottom = pTextInst->GetBoundsConst().fTop + 4.f;
            }

            pTextInst->SetTextWidth( 0.f );
            pTextInst->SetTextHeight( 0.f );
            pTextInst->SetMaxScroll(1) ; // maxscroll (pTextInst->mnMaxScroll) not set for empty string.
        }
        else
        {
            AptAllocateStringParameters asp = AptAllocateStringParameters();
            asp.bMultiline      = pTextInst->GetMultiline();
            asp.bWordWrap       = pTextInst->GetWordWrap();
            asp.eAlignment      = pTextInst->GetAlignment();
            asp.eBoxAlignment   = pTextInst->GetBoxAlignment();
            asp.fFontHeight     = pTextInst->GetFontSize();
            asp.nLeading        = pTextInst->GetLeading();

            // If there was a SetTextFormat call done, override the color
            if(pTextInst->GetTextFormatConst() && pTextInst->GetTextFormatConst()->nColor != -1)
            {
                asp.nColour = pTextInst->GetTextFormatConst()->nColor | 0xff000000;
            }
            else
            {
                asp.nColour = pTextInst->GetTextColor();
            }

            asp.nLineOffset = pTextInst->GetScroll();

            // If there was a SetTextFormat call done, and the font name was changed, override the font
            if(pTextInst->GetTextFormatConst() && !pTextInst->GetTextFormatConst()->pFontName.IsEmpty())
            {
                asp.szFontName = pTextInst->GetTextFormatConst()->pFontName.c_str();
            }
            else if (pChar->text.nFontID >= 0)
            {
                asp.szFontName = pParentAnim->apCharacters[pTextInst->GetFontID()]->font.szName;
            }
            else
            {
                asp.szFontName = NULL ;
            }

            asp.szString = pTextInst->GetTextValueConst().c_str();

            // The following was updated to use the new rBounds struct which maintains the textField's boundary box
            asp.x0 = pTextInst->GetBoundsConst().fLeft;
            asp.x1 = pTextInst->GetBoundsConst().fRight;
            asp.y0 = pTextInst->GetBoundsConst().fTop;
            asp.y1 = pTextInst->GetBoundsConst().fBottom;

            asp.nBackColor      = pTextInst->GetBackgroundColor();
            asp.nBorderColor    = pTextInst->GetBorderColor();
            asp.bBackground     = pTextInst->GetDrawsBackground();
            asp.bBorder         = pTextInst->GetDrawsBorder();
            asp.eFlags          = pTextInst->GetStateFlags();
            asp.pCurrString     = pTextInst->GetZID();
            if (asp.pCurrString == (AptAssetString)&AptCIH::sEmptyAssetString)
            {
                asp.pCurrString = NULL;
            }

            if (pTextInst->GetTextFormatConst() == NULL)
            {
                asp.nFontStyle   = AptFontStyle_Normal;
                asp.nIndent      = -1;
                asp.nLeftMargin  = -1;
                asp.nRightMargin = -1;
            }
            else
            {
                if(pTextInst->GetTextFormatConst()->nFontStyle == AptFontStyle_None)
                {
                    asp.nFontStyle = AptFontStyle_Normal;
                }
                else
                {
                    asp.nFontStyle   = pTextInst->GetTextFormatConst()->nFontStyle;
                }
                asp.nIndent      = pTextInst->GetTextFormatConst()->nIndent;
                asp.nLeftMargin  = pTextInst->GetTextFormatConst()->nLeftMargin;
                asp.nRightMargin = pTextInst->GetTextFormatConst()->nRightMargin;
            }
            // GO and create the new font assetid!
            pTextInst->SetZID(gAptFuncs.pfnAllocateString(&asp));

            // We now need to get the new boundary info if autoSize was set
            if(pTextInst->GetBoxAlignment() != AptStringAlignment_None)
            {
                // Now if either autoSize Right or Center was used, we need to set the new _x postion of the textField
                float fW = pTextInst->GetBoundsConst().fRight - pTextInst->GetBoundsConst().fLeft;
                float fW2 = asp.x1 - asp.x0;
                if(pTextInst->GetBoxAlignment() == AptStringAlignment_Center)
                {
                    this->SetProceduralProperty(AptProceduralProperty_X, (this->GetPositionMatrixConst()->tx - (fW2 - fW) / 2.f), true);
                }
                else if(pTextInst->GetBoxAlignment() == AptStringAlignment_Right)
                {
                    this->SetProceduralProperty(AptProceduralProperty_X, (this->GetPositionMatrixConst()->tx + fW) - fW2, true);
                }
            }

            if( FLOAT_NOT_EQUALS(pTextInst->GetBoundsConst().fLeft, asp.x0))
                pTextInst->GetBoundsWritable().fLeft    = asp.x0;
            if( FLOAT_NOT_EQUALS(pTextInst->GetBoundsConst().fRight, asp.x1))
                pTextInst->GetBoundsWritable().fRight    = asp.x1;
            if( FLOAT_NOT_EQUALS(pTextInst->GetBoundsConst().fTop, asp.y0))
                pTextInst->GetBoundsWritable().fTop    = asp.y0;
            if( FLOAT_NOT_EQUALS(pTextInst->GetBoundsConst().fBottom, asp.y1))
                pTextInst->GetBoundsWritable().fBottom    = asp.y1;
            if( pTextInst->GetMaxScroll() != asp.nMaxScroll)
                pTextInst->SetMaxScroll( asp.nMaxScroll );

            // adjust scroll
            if( pTextInst->GetScroll() > pTextInst->GetMaxScroll() )
            {
                pTextInst->SetScroll( pTextInst->GetMaxScroll() );
            }

            if( FLOAT_NOT_EQUALS(pTextInst->GetTextWidth(), asp.fTextWidth))
                pTextInst->SetTextWidth( asp.fTextWidth );
            if( FLOAT_NOT_EQUALS(pTextInst->GetTextHeight(), asp.fTextHeight))
                pTextInst->SetTextHeight( asp.fTextHeight );
            if( FLOAT_NOT_EQUALS(pTextInst->GetLength(), asp.fStrLen))
                pTextInst->SetLength( asp.fStrLen );
        }

        pTextInst->SetStateFlags( APT_TEXTFIELD_NONE );
    }
}

// This function will iterate through the whole display list and remove the AptAssetString pointers from all AptCharacterTestInst
void AptCIH::DeallocAssetStringRecursive()
{
    if (IsSpriteInstBase())
    {
        AptCharacterSpriteInstBase *pSpriteInst = GetSpriteInstBase();
        pSpriteInst->mDisplayList.DeallocAssetStringRecursive();
    }
    else if (IsDynamicTextInst())
    {
        AptCharacterTextInst *pTextInst = GetDynamicTextInst();
        if (pTextInst->GetZID() && pTextInst->GetZID() != &sEmptyAssetString)
        {
            pTextInst->SetStateFlags( APT_TEXTFIELD_FUPDATE | APT_TEXTFIELD_DIRTY );
            pTextInst->ClearStateFlags(APT_TEXTFIELD_NONE);
        }
        pTextInst->SetZID( 0 );
    }
}

// returns the boundary box of the object in pRect
void AptCIH::GetBoundingRect(AptRenderingContext *pRenderingContext, const AptMatrix * pCurrentTransform, AptRect *pRect) const
{
    const AptMatrix *pMyTransformMatrix = GetPositionMatrixConst();
    const AptCharacterInst *pInst = mpCharacterInst;

    if (pInst == NULL || IsLevelInst())
        return;

    // This function can be called a number of times recuresively, so put the matrix on the heap to avoid stack overflow.
    AptMatrix *pMatrixMult = APT_MALLOC_ARRAY( AptMatrix, 1);

    pRenderingContext->multMatrix( pCurrentTransform, pMyTransformMatrix, pMatrixMult);

    if (pInst->IsSpriteInstBase())
    {
        const AptCharacterSpriteInstBase *pSpriteInst = GetSpriteInstBase();
        pSpriteInst->mDisplayList.GetBoundingRect(pRenderingContext, pMatrixMult, pRect);
    }
    else if (pInst->IsButtonInst())
    {
        const AptCharacterButtonInst *pButtonInst = GetButtonInst();
        pButtonInst->mDisplayList.GetBoundingRect(pRenderingContext, pMatrixMult, pRect);
    }
    else if (pInst->IsDynamicTextInst())
    {
        const AptCharacterTextInst *pTextInst = GetDynamicTextInst();

        pRenderingContext->expandBoundingRect( &pTextInst->GetBoundsConst(), pMatrixMult, pRect);
    }
    else if (pInst->IsMorphInst())
    {
        APT_DEBUGPRINT(APT_DEBUG_MSG_DEBUG_LVL," [APT] Attempting to get the bounding box or shape morphed object\n [APT] bounding box calculation on morphs is not supported...\n");
    }
    else
    {
        pInst->GetCharacterConst()->GetBoundingRect(pRenderingContext, pMatrixMult, pRect);
    }

    APT_FREE_ARRAY(pMatrixMult, AptMatrix, 1);
}

// set the boundary box coords in pRect
//
// Iterates through the movieclip and its children to find the boundary coords
void AptCIH::GetBoundingRect(AptRect *pRect) const
{
    APT_ASSERT(pRect);
    pRect->fLeft = FLT_MAX;
    pRect->fRight = -FLT_MAX;
    pRect->fBottom = -FLT_MAX;
    pRect->fTop = FLT_MAX;
    GetBoundingRect(gpRenderingContext, &gIdentityMatrix, pRect);

    if ( (pRect->fBottom == -FLT_MAX) && (pRect->fTop == FLT_MAX) &&
        (pRect->fLeft == FLT_MAX) && (pRect->fRight == -FLT_MAX) )
    {
        pRect->fBottom = pRect->fTop = 0;
        pRect->fLeft = pRect->fRight = 0;
}
}

// Returns the coords in global based on the global coords
void AptCIH::GetGlobalBoundingRect(AptRect *pRect) const
{
    APT_ASSERT(pRect);

    // This function will not be called recursively, and the recursive bounding rect call below uses the heap,
    // so just use the stack for this one. should be no harm.
    AptMatrix MatrixCur = gIdentityMatrix;
    MultParentMatrix(this->GetDisplayListParent(), MatrixCur);

    pRect->fLeft = FLT_MAX;
    pRect->fRight = -FLT_MAX;
    pRect->fBottom = -FLT_MAX;
    pRect->fTop = FLT_MAX;
    GetBoundingRect(gpRenderingContext, &MatrixCur, pRect);
}

// Returns the global X and Y for this AptCIH
void AptCIH::GetGlobalTranslation(float *pfX, float *pfY) const
{
    AptMatrix cur = gIdentityMatrix;
    MultParentMatrix(this, cur);

    if(pfX)
    {
        *pfX = cur.tx;
    }
    if(pfY)
    {
        *pfY = cur.ty;
    }
}

// returns the desired property from the afProperties array.
float AptCIH::GetProceduralProperty(AptProceduralProperty eProperty) const
{
    switch(eProperty)
    {
    case AptProceduralProperty_Visible:     // this case hits most frequently
        {
            APT_ASSERTM(false, "Please use GetVisible instead of GetProceduralProperty(AptProceduralProperty_Visible)");
            return ((float)mpCharacterInst->GetIsVisible()) ;
        }
    case AptProceduralProperty_Width:
        {
            AptRect rect;
            GetBoundingRect(&rect);
            float fFloat = rect.fRight - rect.fLeft;
            return fFloat = (fFloat < 0) ? 0 : fFloat;
        }
    case AptProceduralProperty_Height:
        {
            AptRect rect;
            GetBoundingRect(&rect);
            float fFloat = rect.fBottom - rect.fTop;
            return fFloat = (fFloat < 0) ? 0 : fFloat;
        }
    case AptProceduralProperty_Rotation:
        {
            const AptMatrix * matrix = GetPositionMatrixConst() ;

            APT_ASSERT_NOT_NAN_MATRIX( matrix );
            if(fRot != NULL)
            {
                return *fRot;
            }
            else
            {
                if(fabsf(matrix->b) < EPSILON && fabsf(matrix->c) < EPSILON)
                {
                    return 0.f;
                }
                float t2 = acosf(GetCosAngle(matrix)) * TODEGREES;
                return matrix->b < 0.f ? -t2 :  t2;
            }
        }
    case AptProceduralProperty_XScale:
        {
            const AptMatrix * matrix = GetPositionMatrixConst() ;

            APT_ASSERT_NOT_NAN_MATRIX( matrix );
            if(fabsf(matrix->b) < EPSILON && fabsf(matrix->c) < EPSILON)
            {
                return matrix->a * 100.f;
            }
            return (GetXScale(matrix) * 100.f);
        }
    case AptProceduralProperty_YScale:
        {
            const AptMatrix * matrix = GetPositionMatrixConst() ;

            APT_ASSERT_NOT_NAN_MATRIX( matrix );
            if(fabsf(matrix->b) < EPSILON && fabsf(matrix->c) < EPSILON)
            {
                return matrix->d * 100.f;
            }
            return (GetYScale(matrix) * 100.f);
        }
    case AptProceduralProperty_X:
        {
            const AptMatrix * matrix = GetPositionMatrixConst() ;

            return matrix->tx;
        }
    case AptProceduralProperty_Y:
        {
            const AptMatrix * matrix = GetPositionMatrixConst() ;

            return matrix->ty;
        }
    case AptProceduralProperty_Alpha:
        {
            const AptCXForm * cxform = GetColorMatrixConst() ;

            // Flash wants this value to be in 0-100 range, not 0-255, so convert it here
            return cxform->scale.GetValuef(AptColorHelper::Alpha) * 100 / AptColorHelperScale::SCALE_FACTOR;
        }
    case AptProceduralProperty_TR:
        {
            const AptCXForm * cxform = GetColorMatrixConst() ;

            return cxform->translate.GetValuef(AptColorHelper::Red);
        }
    case AptProceduralProperty_TG:
        {
            const AptCXForm * cxform = GetColorMatrixConst() ;

            return cxform->translate.GetValuef(AptColorHelper::Green);
        }
    case AptProceduralProperty_TB:
        {
            const AptCXForm * cxform = GetColorMatrixConst() ;

            return cxform->translate.GetValuef(AptColorHelper::Blue);
        }
    default:
        {
            break;
    }
    }
    return -1;
}

// returns the visible property
bool AptCIH::GetVisible() const
{
    return mpCharacterInst->GetIsVisible();
}

// Sets the procedural property for AptCIH
void AptCIH::SetProceduralProperty(AptProceduralProperty eProperty, float fValue, bool bASFlag)
{
    AptMatrix * matrix = NULL;
    AptCXForm * cxform = NULL;

    // SetDirtyState(true, true);      Don't think we need this here, so commenting it out for now... please remove before release!

    switch(eProperty)
    {
        case AptProceduralProperty_Width:
        {
            SetASChanged(bASFlag);
            AptRect rect;
            if(fValue < 0.f)
            {
                return;                           // flash does not change the size if a negative number is passed in.
            }
            else if(fValue == 0.f)
            {
                fValue = EPSILON;                   // Set to a small precision value if set to zero
            }

            GetBoundingRect(&rect);
            float fWidthVal = (rect.fRight - rect.fLeft);
            if( fWidthVal == 0.0f)
            {
                return;
            }

            matrix = GetPositionMatrixWritable();
            float newValue=0.f;

            if(fabsf(matrix->b) < EPSILON && fabsf(matrix->c) < EPSILON)
            {
                float fScaleScale = (fValue / (fWidthVal));
                if(fScaleScale < EPSILON)
                {
                    fScaleScale = EPSILON;
                }
                newValue = matrix->a * fScaleScale * 100.f;

                if (newValue < FLASH_SCALE_LIMIT)
                {
                    newValue = FLASH_SCALE_LIMIT;
                }

                SetProceduralProperty(AptProceduralProperty_XScale, newValue, true);
            }
            else // use the original method of calculating the new xscale.
            {
                    float fCurrentWidth = GetProceduralProperty(AptProceduralProperty_Width);
                    if ( fCurrentWidth == 0.0f )
                    {
                        return;
                    }

                    // percentage by which the X scale changes
                    float fScaleScale = fValue / fCurrentWidth;
                if(fScaleScale < EPSILON)
                {
                    fScaleScale = EPSILON;
                }

                    // transform the local X axis
                    matrix->a *= fScaleScale;
                    matrix->b *= fScaleScale;
            }
            break;
        }
        case AptProceduralProperty_Height:
        {
            SetASChanged(bASFlag);
            AptRect rect;
            if(fValue < 0.f)
            {
                return;                           // flash does not change the size if a negative number is passed in.
            }
            else if(fValue == 0.f)
            {
                fValue = EPSILON;                   // Set to a small precision value if set to zero
            }

            GetBoundingRect(&rect);
            float fHeightVal = (rect.fBottom - rect.fTop);
            if(fHeightVal == 0.0f)
            {
                return;
            }

            matrix = GetPositionMatrixWritable();
            float newValue = 0.f;

                if(fabsf(matrix->b) < EPSILON && fabsf(matrix->c) < EPSILON)
            {
                float fScaleScale = (fValue / (fHeightVal));
                if(fScaleScale < EPSILON)
                {
                    fScaleScale = EPSILON;
                }
                newValue = matrix->d * fScaleScale * 100.f;

                if (newValue < FLASH_SCALE_LIMIT)
                {
                    newValue = FLASH_SCALE_LIMIT;
                }

                SetProceduralProperty(AptProceduralProperty_YScale, newValue, true);
            }
            else // use the original method of calculating the new yscale.
            {
                    float fCurrentHeight = GetProceduralProperty(AptProceduralProperty_Height);
                    if ( fCurrentHeight == 0.0f )
                    {
                        return;
                    }

                    // percentage by which the Y scale changes
                    float fScaleScale = fValue / fCurrentHeight;
                if(fScaleScale < EPSILON)
                {
                    fScaleScale = EPSILON;
                }

                    // transform the local Y axis
                    matrix->c *= fScaleScale;
                    matrix->d *= fScaleScale;
            }
            break;
        }
        case AptProceduralProperty_Rotation:
        {
            SetASChanged(bASFlag);

            if(fValue > 180.0f || fValue < -180.0f)
            {
                fmod(fValue,360.f);
            }
            if(fValue > 180.f)
            {
                fValue -= 360.f;
            }
            if(fRot == NULL)
            {
                fRot = APT_MALLOC_ARRAY(float, 1);
            }
            *fRot = fValue;

            matrix = GetPositionMatrixWritable();

            fValue *= TORADIANS;
            float fXS = GetXScale(matrix);
            float fYS = GetYScale(matrix);

            float c = cosf(fValue);
            float s = sinf(fValue);

            matrix->a = fXS * c;
            matrix->b = fXS * s;
            matrix->c = fYS * -s;
            matrix->d = fYS * c;
            APT_ASSERT_NOT_NAN_MATRIX( matrix );
            break;
        }
        case AptProceduralProperty_XScale:
        {
            SetASChanged(bASFlag);
            fValue /= 100.f;
            if(fValue == 0.0f)
            {
                fValue = 0.0001f;
            }

            matrix = GetPositionMatrixWritable();
            if(fabsf(matrix->b) < EPSILON && fabsf(matrix->c) < EPSILON)
            {
                    matrix->a = fValue;
            }
            else
            {
                float tmp = GetXScale(matrix);
                float c = matrix->a / tmp;
                float s = matrix->b / tmp;
                matrix->a = (fValue) * c;
                matrix->b = (fValue) * s;
            }
            APT_ASSERT_NOT_NAN_MATRIX( matrix );
            break;
        }
        case AptProceduralProperty_YScale:
        {
            SetASChanged(bASFlag);
            fValue /= 100.f;
            if(fValue == 0.0f)
            {
                fValue = 0.0001f;
            }
            matrix = GetPositionMatrixWritable();
            if(fabsf(matrix->b) < EPSILON && fabsf(matrix->c) < EPSILON)
            {
                    matrix->d = fValue;
            }
            else
            {
                float tmp = GetYScale(matrix);
                float c = matrix->d / tmp;
                float s = matrix->c / tmp;
                matrix->d = (fValue) * c;
                matrix->c = (fValue) * s;
            }
            APT_ASSERT_NOT_NAN_MATRIX( matrix );
            break;
        }
        case AptProceduralProperty_X:
        {
            SetASChanged(bASFlag);
            matrix = GetPositionMatrixWritable();
            matrix->tx = fValue;
            break;
        }
        case AptProceduralProperty_Y:
        {
            SetASChanged(bASFlag);
            matrix = GetPositionMatrixWritable();
            matrix->ty = fValue;
            break;
        }
        case AptProceduralProperty_Alpha:
        {
            SetASChanged(bASFlag);
            cxform = GetColorMatrixWritable();
            if(fValue < 0.f)
            {
                cxform->scale.SetValuef(AptColorHelper::Alpha, 0.f );
            }
            else
            {
                cxform->scale.SetValuef(AptColorHelper::Alpha, (int)((fValue / 100.f) * AptColorHelperScale::SCALE_FACTOR));
            }
            break;
        }
        case AptProceduralProperty_TR:
        {
            SetASChanged(bASFlag);
            cxform = GetColorMatrixWritable();
            cxform->translate.SetValuef(AptColorHelper::Red, fValue);
            break;
        }
        case AptProceduralProperty_TG:
        {
            SetASChanged(bASFlag);
            cxform = GetColorMatrixWritable();
            cxform->translate.SetValuef(AptColorHelper::Green, fValue);
            break;
        }
        case AptProceduralProperty_TB:
        {
            SetASChanged(bASFlag);
            cxform = GetColorMatrixWritable();
            cxform->translate.SetValuef(AptColorHelper::Blue, fValue);
            break;
        }
        case AptProceduralProperty_Visible:
        {
            APT_ASSERTM(false, "Please use SetVisible instead of SetProceduralProperty(AptProceduralProperty_Visible, bool)");
            bool boolValue;
            boolValue = (fValue > 0.5f) ? true : false;

            mpCharacterInst->SetIsVisible(boolValue) ;
            break;
        }
        default:
        {
            break;
        }
    }
}

// sets the visible property
void AptCIH::SetVisible(bool bVisible)
{
    mpCharacterInst->SetIsVisible(bVisible);
}

// When a Sprite is created, AssociateInstToClass checks if there is an associated Class with the sprite.
//
// When a Sprite is created, AssociateInstToClass is called to check if there is an associated Class with the sprite.  An association is created
// via the Object.registerClass() call in Flash.  This is the only way an association will be found using this function.  All Object.registerClass
// associations are kept in the global gpObjRegistrationHash object.
void AptCIH::AssociateInstToClass()
{
    // this creates prototype in itself and also
    // sets the __proto__ of this movieclip instance to point to MovieClip.prototype
    // which was already created as a global object.

    AptCharacterInst *pCharInst = mpCharacterInst;

    if ( mpCharacterInst == NULL || (!IsSpriteInst() && !IsAnimationInst()))
    {
        // currently no need to register any class for any other type of characters.
        return ;
    }

    if (GetSpriteInstBase()->GetCreatedDynamic())
    {
        return ;
    }

    APT_ASSERT(pCharInst);
    AptCharacterAnimation *pAnim   = &pCharInst->GetCharacterConst()->pParentAnim->animation;
    const AptCharacter *pCharacter = pCharInst->GetCharacterConst() ;

    // this should be done in any case whether a class is associated to it or not
    AptValue *pConstructorPrototypeMC = new AptPrototype();
    pCharInst->GetNativeHash()->SetPrototype(pConstructorPrototypeMC);

    // by default set the __proto__ to MovieClip.prototype and then overwrite it if
    // class registration is found
    AptValue * pMovieClip = gpGlobalGlobalObject->Lookup(StringPool::GetString(SC_MovieClip)) ;
    AptValue *pPrototypeMovieClip = pMovieClip->GetNativeHashVirtual()->GetPrototype();
    pCharInst->GetNativeHash()->Set__Proto__(pPrototypeMovieClip);

     if (pCharacter == AptCharacterHelper::GetAptMovieCharacter())
    {
        // basically if we are creating a new empty movieclip then there will not be any
        // class associated with it and no need to check for character in parent anim.
        return;
    }

    int iFound = 0 ;

    if (pAnim->nExports > 0)
    {
    // look for character in exports/library
        for (int i = 0; i < pAnim->nExports; i++)
        {
            // DT 36061 - nID can be negative, but it rarely crashes because the heap is valid (usually) close to where the array is allocated
            if ((pAnim->aExports[i].nID >= 0) && (pCharacter == pAnim->apCharacters[pAnim->aExports[i].nID]))
            {
                // character found - now get string
                AptValue * pValue1 = NULL ;
                if (gpObjRegistrationHash)
                {
                    AptNativeString strName(pAnim->aExports[i].szName);
                    pValue1 = gpObjRegistrationHash->Lookup(&strName) ;
                }
                // check if you get any association
                if (pValue1 && pValue1->getIsDefined())
                {
                    // some class is associated with this movieclip, so set the appropriate
                    // prototype values of this instance.

                    AptValue *pClassPrototype = pValue1->GetNativeHashVirtual()->GetPrototype();
                    if (pClassPrototype && pClassPrototype->getIsDefined())
                    {
                        pCharInst->GetNativeHash()->Set__Proto__(pClassPrototype);
                    }
                    AptScriptFunctionBase *pFuncDef = pValue1->c_scriptfunction();

                    // added constructor function to runActions pool instead of calling the constructor function immediately.
                    // this is because otherwise constructor cannot get access to component in-built properties defined
                    // in properties panel.
                    // adding it at back makes sure that it gets executed after AptEventActionFlag_Initialize function (which is queued
                    // in  addSetoCaches() ) that sets in-built properties get executed first and then the constructor.

                    // We need to tick this sprite so its properties are set for the cotr

                    // because we are ticking here, the children get placed on to stage and then child class constructors get called
                    // before we call parent class constructor down below in code.
                    this->tick();
                    this->SetHasClass(1);       // super crap

                    APT_DEFINE_ACTION_SETUP(this, pFuncDef, pAnim->aExports[i].szName, AptActionType_AssoInstToClass);
                    void * pSavedValue   = gAptActionInterpreter.PrepareForExecution(&oActionSetup);

                    gAptActionInterpreter.withStack.push(this);

                    // Must store this on createdObjectStack so super constructor
                    //               will use the correct object instance.
                    gAptActionInterpreter.createdObjectsStack.push(this);

                    this->SetInCtor(1) ;
                    gAptActionInterpreter.callFunction(this, pFuncDef, 0);
                    this->SetInCtor(0) ;

                    gAptActionInterpreter.createdObjectsStack.pop();
                    gAptActionInterpreter.withStack.pop();

                    gAptActionInterpreter.stackPop();

                    gAptActionInterpreter.CleanupAfterExecution(pSavedValue, &oActionSetup);  // oActionSetup is defined by the macro
                    iFound = FindAndSetEvents();
                }
                break ;     // break as there will be only one class registered.
            }
        }
    }

    // now also check if the class (and any of its parent classes) to which this movie is registered
    // has any standard event handlers defined in it. if yes then add this CIH to GetTarget()->GetAnimationTarget().inputSet
    // which keeps track of which CIH instances have event handlers defined for it.
    // This is actually time consuming to look for any of the event handler, defined in any of parent classes of
    // this class but currently there is not other way.

    if (iFound)
    {
        // there is at least one event handler defined in class prototype associated with this CIH
        // so add this CIH to input set.
        if(!GetTarget()->GetAnimationTarget()->GetInputSet()->has(this))
        {
            GetTarget()->GetAnimationTarget()->GetInputSet()->add(this);
        }
    }
}

// Takes care of frame jumping for prevFrame/nextFrame/gotoFrame
//
// - This is for Button ints only
void AptCIH::gotoState(AptCharacterButtonRecordState nNewState)
{
    AptCharacterButtonInst *pButtonInst = GetButtonInst();

    if (nNewState != pButtonInst->mnState)
    {
        pButtonInst->mnState = nNewState;

        pButtonInst->mDisplayList.clear();

        for (int i = 0; i < pButtonInst->GetCharacterConst()->button.nButtonRecords; i++)
        {
            if (pButtonInst->GetCharacterConst()->button.aButtonRecords[i].eStates & pButtonInst->mnState)
            {
                AptCharacterButtonRecord *pBR = &pButtonInst->GetCharacterConst()->button.aButtonRecords[i];
                AptCXForm tmpCXForm(&pBR->cxform);
                pButtonInst->mDisplayList.placeObject(NULL, i, pBR->pCharacter, NULL, this, 0, -1, &tmpCXForm, &pBR->matrix);
            }
        }
    }
}

// takes care of frame jumping for prevFrame/nextFrame/gotoFrame
//
// In the case of doing a nextFrame, we can simply do a doFrameControls on the next frame.
// in the normal case of a jump ahead, we can optimize by using the current display list state and only adding to or
// removeing items that the AptPseudoDisplayList explicitly says to.
// In the case of a jump back, we need create a pseudo list from frame 0, then we need to remove any items from the
// original display list that are not in the new list, and either add items that is in the pseudo display list that
// are not in the original, or merge data in cases where there are items at the same depth.
//
// The AptPseudoDisplayList contains the final state of the display list for a given frame.  removeObject controls will be placed
// where placeObject control tags were, so if there is no item in the original display list at the removeObject control depth, no
// work needs to be done.
//
// -This function was updated to use a psuedo list when going to a target frame.  This saves total number of allocations and cycles.
void AptCIH::jumpToFrame(int nTargetFrame)
{
    if(IsNone())
        return;
    AptCharacterSpriteInstBase *pSprInstBase = GetSpriteInstBase();
    APT_ASSERT(pSprInstBase->GetCharacterConst()->sprite.movie.nFrames >= 0) ;
    if (nTargetFrame < 0 || nTargetFrame >= (int)pSprInstBase->GetCharacterConst()->sprite.movie.nFrames)
    {
        return;
    }

    if (nTargetFrame == pSprInstBase->mnFrame)
    {
        return;
    }
    else if (nTargetFrame == pSprInstBase->mnFrame + 1)
    {
        pSprInstBase->mnFrame = nTargetFrame;
        pSprInstBase->GetCharacterConst()->sprite.movie.doFrameControls(&pSprInstBase->mDisplayList, this, pSprInstBase->mnFrame);
    }
    else
    {
        AptNativeHash *pOldObject = pSprInstBase->GetNativeHash();
        AptPseudoDisplayList *pDisplayTest = new AptPseudoDisplayList(this);      // $TODO we might just want to keep this guy around to save a new and delete every time

        bool bJumpAhead = pSprInstBase->mnFrame < nTargetFrame ? true : false;        // if bSimple == true means a jump ahead, less work needs to be done

        if(pSprInstBase->mbJustLoaded == 1)
            pSprInstBase->mnFrame = 0;

        for (pSprInstBase->mnFrame = pSprInstBase->mnFrame < nTargetFrame ? pSprInstBase->mnFrame : 0;
            pSprInstBase->mnFrame <= nTargetFrame && pSprInstBase->mnFrame < (int)pSprInstBase->GetCharacterConst()->sprite.movie.nFrames;
            pSprInstBase->mnFrame++)
        {
            pSprInstBase->GetCharacterConst()->sprite.movie.DoTemporaryFrameControls(pDisplayTest, pSprInstBase->mnFrame);
        }

        pSprInstBase->mnFrame = nTargetFrame;
        pSprInstBase->mDisplayList.mergeState(pDisplayTest, pOldObject, bJumpAhead);
        delete pDisplayTest;
    }

    // now, one way or the other we have an up to date display list for the target frame; queue its actions
    pSprInstBase->mnGotoAnded = pSprInstBase->mnFrame;  // set to the current frame number
    pSprInstBase->GetCharacterConst()->sprite.movie.queueFrameActions(this, pSprInstBase->mnFrame);
}

// returns true if the passed bit is set in the event flags.
//
// This function actually has no knowledge of what the bits mean :). So it is actually up to
// the caller to decide what they are used for. the CIH just stores the bits :)
int32_t AptCIH::HasEvent(int32_t nEvent)    // Clip event shit
{
    return HasClipEvent(nEvent) || HasEventMember(nEvent);
}

// Checks if the event is a clip action.
//
// Clip actions are events that are defined on the instance of a movieclip
int32_t AptCIH::HasClipEvent(int32_t nEvent)
{
    return GetSpriteInstBase()->HasClipAction(nEvent);
}

// Checks if the event is a member of the movieclip
//
// Event members are events that are defined via a class definition or in actionscript
//
// !! temporary fix for OnLoad !! Added extra check for mp__proto__. Should probably look through entire proto chain!
int32_t AptCIH::HasEventMember(int32_t nEvent)    // Clip event shit
{
    AptNativeHash * pHash = GetNativeHashVirtual();

    // CWN Missing base class implementations as the notes above indicate it would
    while (pHash)
    {
        int32_t iRet = pHash->HasEventHandler(nEvent);
        if (iRet) return iRet;
        AptValue *pProto = pHash->Get__Proto__();
        if (pProto)
        {
            pHash = pProto->GetNativeHashVirtual();
        }
        else
        {
            break;
        }
    }
    // Not found in CIH or prototype chain
    return 0;
    // END
}

// This function will search for any events and set them in the native hash
int AptCIH::FindAndSetEvents()
{
    // First check if the event was defined in the instance of the sprite
    int iFound = 0;
    AptNativeHash *pNativeHash = GetNativeHashVirtual();

    for(int i = 0; i < CLIP_EVENT_ARRAY_SIZE; i++)
    {
        if(!pNativeHash->HasEventHandler(_aClipEvents[i].nFlag) && _aClipEvents[i].nFlag & AptEventActionFlag_AllEvents)
        {
            AptValue *pRet = findChild(StringPool::GetString(_aClipEvents[i].eName), NULL);
            if(pRet)
            {
                pNativeHash->SetEventHandler(_aClipEvents[i].nFlag);
                if(_aClipEvents[i].nFlag & (AptEventActionFlag_KeyEvents | AptEventActionFlag_MouseEvents))  // added the AptEventActionFlag_MouseEvents to handle mouse events properly
                {
                    iFound = 1;
                }
            }
        }
    }
    return iFound;
}

// This function queues events for the CIH.
//
// It looks in clipactions and also looks in the whole parent hierarchy of the movieclip for
// the event handler and the adds it to action queue.
bool AptCIH::queueClipEvents(int nEventFlags, AptInput input, int bFromListenerSet)
{
    if(IsDynamicTextInst())            // Ignore events for text feilds
    {
        return false;
    }
    AptCharacterSpriteInstBase *pSprInstBase = GetSpriteInstBase();

    if(!HasEvent(nEventFlags))
    {
        return false;
    }

    bool bQueuedClipEvent = false;

    // // in cases where there a class associated with the movie clip, it cannot be
    // decided just looking at mnObjectClipActions whether event handler is implemented or not
    // as mnObjectClipActions is only updated for this instance and not because any of the class
    // associated with it has that event handler.
    // this is more time consuming, but right now there is no other option

    if (pSprInstBase->mpClipActions)
    {
        for (int i=0; i < pSprInstBase->mpClipActions->nEventActions; i++)
        {
            if (pSprInstBase->mpClipActions->aEventActions[i].nTriggers & nEventFlags)
            {
                switch (nEventFlags)
                {
                case AptEventActionFlag_EnterFrame:
                {
                    GetTarget()->GetAnimationTarget()->AddActionFront(&pSprInstBase->mpClipActions->aEventActions[i].actions, this,
                        gNullInput);

                    bQueuedClipEvent = true;
                }
                break;
                case AptEventActionFlag_KeyPress:
                {
                    AptInputType eType;
                    GET_ACTION_TYPE(input,eType);
                    if (pSprInstBase->mpClipActions->aEventActions[i].nKeyCode == eType)
                    {
                        GetTarget()->GetAnimationTarget()->AddActionFront(&pSprInstBase->mpClipActions->aEventActions[i].actions, this,
                            input);

                        bQueuedClipEvent = true;
                    }
                }
                break;
                case AptEventActionFlag_Initialize:
                case AptEventActionFlag_Construct:
                case AptEventActionFlag_Unload:
                {
                    const AptNativeString *sEvent = StringPool::GetString( (nEventFlags==AptEventActionFlag_Initialize) ? SC_onLoad : SC_onUnload);

                    AptScriptFunctionByteCodeBlock *pFuncValue = new AptScriptFunctionByteCodeBlock(
                        pSprInstBase->mpClipActions->aEventActions[i].actions.aActionStream,
                        -1,
                        gAptActionInterpreter.constantPool,  /* Should be the current constant pool */
                        sEvent->GetBuffer(),
                        this
                        );

                    APT_DEFINE_ACTION_SETUP(this, pFuncValue, "AptClipEvents", (AptActionType)nEventFlags);
                    void * pSavedValue   = gAptActionInterpreter.PrepareForExecution(&oActionSetup);

                    gAptActionInterpreter.thisStack.push(this);

                        APT_INC(pFuncValue);
                    gAptActionInterpreter.callFunction( this, pFuncValue, 0);
                    APT_ASSERT(pFuncValue->getRefCount() == 1);
                        APT_DEC(pFuncValue);

                    gAptActionInterpreter.thisStack.pop();
                    gAptActionInterpreter.CleanupAfterExecution(pSavedValue, &oActionSetup);  // oActionSetup is defined by the macro

                    bQueuedClipEvent = true;
                    return bQueuedClipEvent;
                }
                break ;
                default:
                {
                    GetTarget()->GetAnimationTarget()->AddActionBack(&pSprInstBase->mpClipActions->aEventActions[i].actions, this,
                        input);

                    bQueuedClipEvent = true;
                }
                break;
                }
            }
        }
    }

    // default is set to false.
    if (bFromListenerSet == false)
        return bQueuedClipEvent ;
    // again here mnObjectClipActions is not up to date with event handlers in associated class.

    if(!HasEventMember(nEventFlags))
    {
        return bQueuedClipEvent;
    }

    int32_t nEventIndex = -1;
    for (int i = 0; i < CLIP_EVENT_ARRAY_SIZE; i++)
    {
        if (_aClipEvents[i].nFlag & nEventFlags)
        {
            nEventIndex = i;
            break;
        }
    }

    if(nEventIndex == -1)           // Jump out early mang!
    {
        return bQueuedClipEvent;
    }

    AptNativeHash * pThisNativeHash = GetNativeHashVirtual();
    AptValue *pValue = pThisNativeHash->Lookup(StringPool::GetString(_aClipEvents[nEventIndex].eName));
    if(pValue)
    {
        if(_aClipEvents[nEventIndex].nFlag == AptEventActionFlag_RollOut || _aClipEvents[nEventIndex].nFlag == AptEventActionFlag_RollOver)
        {
            // We need to send the RollOver/Out to the back so they get executed in the correct order.
            GetTarget()->GetAnimationTarget()->AddFunctionBack(this, pValue, 0,
                input);
        }
        else
        {
            GetTarget()->GetAnimationTarget()->AddFunctionFront(this, pValue, 0,
                input);
        }
        bQueuedClipEvent = true;
    }
    else
    {
        AptValue *pValue = findChild(StringPool::GetString(_aClipEvents[nEventIndex].eName), NULL);
        if(pValue && pValue->getIsDefined())
        {
            AptScriptFunctionBase * pFuncBase = pValue->c_scriptfunction() ;
            if(pFuncBase->mpCIH != this)
            {
                pValue = pFuncBase->Duplicate( this );

                AptCIH * pTempCIH = pFuncBase->mpCIH;

                pValue->c_scriptfunction()->mpParentAnim->DecZombieCount();          // We also need to dec the Zombie counter!
                APT_DEC(pValue->c_scriptfunction()->mpParentAnim);
                pValue->c_scriptfunction()->mpParentAnim = pTempCIH->GetRootAnimation();
                pValue->c_scriptfunction()->mpParentAnim->IncZombieCount();          // Now we need to inc the new parents zombie counter
                APT_INC(pValue->c_scriptfunction()->mpParentAnim);

                pValue->setGCRoot(1);     // Must Make sure that event handlers don't get Garbage collected!
            }

            if(_aClipEvents[nEventIndex].nFlag == AptEventActionFlag_RollOut || _aClipEvents[nEventIndex].nFlag == AptEventActionFlag_RollOver || _aClipEvents[nEventIndex].nFlag == AptEventActionFlag_OnLoad)
            {
                // We need to send the RollOver/Out to the back so they get executed in the correct order.
                GetTarget()->GetAnimationTarget()->AddFunctionBack(this, pValue, 0,
                    input);
            }
            else
            {
                GetTarget()->GetAnimationTarget()->AddFunctionFront(this, pValue, 0,
                    input);
            }

            bQueuedClipEvent = true;
        }
    }
    return bQueuedClipEvent;
}

// takes care of regular frame advancement when the frame rate counter has ticked to the next tick
// tick()s all child sprites (that are active in its displayList)
uint32_t AptCIH::tick()
{
    if(mbDirty == 0)        // If we are not dirty, jump out early
    {
        return 0;
    }

    bool bDoFrameControls = true; // To avoid an ugly goto that was in the code

    if (IsSpriteInstBase())
    {
        AptCharacterSpriteInstBase *pSpriteInst = GetSpriteInstBase();

        pSpriteInst->mnGotoAnded = 0;                       // We can simply reset the nGotoAnded flag here..

        if (pSpriteInst->mbIsPlaying)
        {
            // dynamically created emptymovieclip has bCreatedDynamic set to true.
            if(pSpriteInst->GetCreatedDynamic())
            {
                pSpriteInst->mnFrame = 0;
            }
            else
            {
                pSpriteInst->mnFrame++;
            }
            if (pSpriteInst->mnFrame == 1 && pSpriteInst->GetCharacterConst()->sprite.movie.nFrames == 1)
            {
                pSpriteInst->mnFrame = 0;
                bDoFrameControls = false;
            }
            else if (pSpriteInst->mnFrame == (int)pSpriteInst->GetCharacterConst()->sprite.movie.nFrames)
            {
                // this has to be jump to frame 0, not just clear the DL and replay the first frame
                // because buttons/sprites need to maintain their state from the last->first frame, which jump does
                jumpToFrame(0);
                bDoFrameControls = false;
            }
        }

        if(bDoFrameControls)
        {
            if (pSpriteInst->mbIsPlaying)
            {
                pSpriteInst->GetCharacterConst()->sprite.movie.doFrameControls(&pSpriteInst->mDisplayList, this, pSpriteInst->mnFrame);
            }

            if (pSpriteInst->mbIsPlaying)
            {
                pSpriteInst->mnGotoAnded = -1 * pSpriteInst->mnFrame;               // for queued frame actions we set to negative for queued obj
                pSpriteInst->GetCharacterConst()->sprite.movie.queueFrameActions(this, pSpriteInst->mnFrame);
                pSpriteInst->mnGotoAnded = pSpriteInst->mnFrame;                    // reset to original val
            }
        }

        // adding extra comparison is part of FR 380 - Async load complete function
        if (!pSpriteInst->mbJustLoaded || IsAnimationInst())
        {
            // if (AptOptIsEnabled(APT_OPT_NO_ONENTER))      // (LEO) with the new mnObjectClipActions flag, we no longer need this, it is automatically done!
            if(HasEvent(AptEventActionFlag_EnterFrame))
            {
                queueClipEvents(AptEventActionFlag_EnterFrame);
            }
        }
        if (pSpriteInst->mbJustLoaded)
        {
            if(HasEvent(AptEventActionFlag_OnLoad))
            {
                queueClipEvents(AptEventActionFlag_OnLoad) ;
            }
            pSpriteInst->mbJustLoaded = 0;
        }

        uint32_t bDirty = pSpriteInst->mDisplayList.tick();         // Get the branch dirty state
        if(!HasEvent(AptEventActionFlag_EnterFrame))                // Do only if we don't have a onEnterFrame
        {
            if(pSpriteInst->mbIsPlaying == false || pSpriteInst->GetCharacterConst()->sprite.movie.nFrames == 1)    // If I'm not playing or I only have one frame, update
            {
                mbDirty = bDirty;
            }
        }
        else                                                        // Else I must be dirty
        {
            mbDirty = 1;
        }
    }
    else if (IsButtonInst())
    {
        AptCharacterButtonInst *pButtonInst = GetButtonInst();
        uint32_t bDirty = pButtonInst->mDisplayList.tick();         // Buttons are hardly used, but we must do the same here with the dirty flag
        mbDirty = bDirty;
    }
    return mbDirty;
}

// This is a generalized AptCIH process function
//
// This gets called from AptDisplayList::GeneralisedProcess
//
// As this is static function we pass in AptCIH that needs to be processed
// and pVoid pointer is added which will be forwarded to callback function.
// This function calls the sCIHProcessCb function that has been set before
// start of the AptDisplayList::GeneralisedProcess at root level.
// It then calls AptDisplayList::GeneralisedProcess recursively on its display list.
uint32_t     AptCIH::GeneralisedProcess(AptCIH * pCIH, void * pVoid)
{
    // Opt Note: Preload AptChar first to avoid register dependencies when loading
    // from aptChar pointer later.
    AptCharacterInst* aptChar = pCIH->GetCharacterInst();

    if((AptCIH::bEarlyReturn) &&
        ( pCIH->getIsDefined() == false
        || pCIH->GetCIHState() == AptCIHState_Unloaded
        || !aptChar->GetIsVisible())
        )
    {
        return 0;
    }

    uint32_t bState = 0;
    if(AptCIH::sCIHProcessCb != NULL)
        bState |= AptCIH::sCIHProcessCb(pCIH, pVoid) ;
    if(AptCIH::sCIHProcessCb1 != NULL)
        bState |= AptCIH::sCIHProcessCb1(pCIH, pVoid) ;
    if(AptCIH::sCIHProcessCb2 != NULL)
        bState |= AptCIH::sCIHProcessCb2(pCIH, pVoid);

    if(AptCIH::sCIHButtonProcessCb != NULL)
        bState |= AptCIH::sCIHButtonProcessCb(pCIH, pVoid);

    if (pCIH->IsSpriteInstBase())
    {
        AptCIH::nTreeDepth++;
        AptCharacterSpriteInstBase *pSpriteInst = pCIH->GetSpriteInstBase();
        bState |= AptDisplayList::GeneralisedProcess(&pSpriteInst->mDisplayList, pVoid) ;
        AptCIH::nTreeDepth--;
    }
    else if (pCIH->IsButtonInst())
    {
        AptCIH::nTreeDepth++;
        AptCharacterButtonInst *pButtonInst = pCIH->GetButtonInst();
        bState |= AptDisplayList::GeneralisedProcess(&pButtonInst->mDisplayList, pVoid) ;
        AptCIH::nTreeDepth--;
    }
    return bState;
}

// Callback function for processing text instances
//
// This gets called through recursive pass of displaylist at end of AptUpdate
// to process all the text instances.
uint32_t AptCIH::ProcessTextInst(AptCIH * pCIH, void * pVoid)
{
    if(pCIH->IsDynamicTextInst())
    {
        if(pCIH->IsVisible())
        {
            AptCharacterTextInst *  pTextInst   = pCIH->GetDynamicTextInst();
            const AptAssetString zID = pTextInst->GetZID();
            if (zID == NULL || zID == &AptCIH::sEmptyAssetString || ((pTextInst->GetStateFlags() & APT_TEXTFIELD_NONE) == 0) )
            {
                pCIH->EnsureStringAllocated(pCIH->c_cih()->GetDisplayListParent()) ;    // , AptStringCBType_BatchUpdate) ;
            }
        }
        return 1;
    }
    return 0;
}

// Callback function for processing text instances
//
// This gets called through recursive pass of displaylist from function AptPrintAllDynamicText
// to print all the text instances.
uint32_t AptCIH::ProcessTextInstPrint(AptCIH * pCIH, void * pVoid)
{
    if(pCIH->IsDynamicTextInst())
    {
        APT_DEBUGPRINT(APT_DEBUG_MSG_DEFAULT_LVL, "Dynamic Text [0X%p visible = %d  name =\"%s\"  parent =\"%s\"  text =\"%s\"]\n",
            pCIH,
            pCIH->GetDynamicTextInst()->GetIsVisible(),
            pCIH->mMyName.c_str(),
            pCIH->GetDisplayListParent() ? pCIH->GetDisplayListParent()->mMyName.c_str() : "",
            pCIH->GetDynamicTextInst()->GetTextValueConst().c_str()
            );
    }
    return 1;
}

static char     s_aPrintChar[64];
static char     s_cPrintChar = '\t';
static char     s_aEndChar1[] = ">";
static char     s_aEndChar2[] = "/>";
static char     s_aEndTag[] = "</TreeDepth";
// Callback function for printing movieclip tree
//
// This gets called through recursive pass of displaylist from function AptPrintMovieclipTree
// to print movieclip tree
uint32_t  AptCIH::PrintMovieclipTree(AptCIH * pCIH, void * pVoid)
{
    memset((void *)s_aPrintChar, s_cPrintChar, AptCIH::nTreeDepth );
    s_aPrintChar[AptCIH::nTreeDepth] = 0;
    char * pszEndChars = s_aEndChar2;

    const size_t MAX_LINE_LEN = 512u;
    const size_t MAX_TAG_LEN = 16u;

    // Three digits is the maximum that is guaranteed to fit into the char buffer. Do not increase this
    // without also increasing MAX_TAG_LEN to make room for additional characters, or we are going to
    // stomp all over your memory.
    const int MAX_TREE_DEPTH = 999u;

    char aszEndTag[MAX_LINE_LEN] = "";
    char aszEndTag1[MAX_TAG_LEN + 16] = "";

    if(pCIH->GetFirstChild())
    {
        pszEndChars = s_aEndChar1;
    }

    if (pCIH->GetDisplayListNext() == NULL && pCIH->GetFirstChild() == NULL && AptCIH::nTreeDepth > 0)
    {
        AptCIH * pTemp = pCIH;
        int nTempTreeDepth = AptCIH::nTreeDepth;

        do
        {
            if(nTempTreeDepth > MAX_TREE_DEPTH)
            {
                APT_ASSERTM(false, "AptCIH::PrintMovieclipTree - depth is too great and not supported.");
                break;
            }
            sprintf(aszEndTag1, "%s%d>", s_aEndTag, nTempTreeDepth-1);

            if (strlen(aszEndTag) + strlen(aszEndTag1) >= MAX_LINE_LEN)
            {
                APT_ASSERTM(false, "AptCIH::PrintMovieclipTree - output line too long.");
                break;
            }
            strcat(aszEndTag, aszEndTag1);

            pTemp = pTemp->GetDisplayListParent();
            nTempTreeDepth--;
        } while(pTemp && pTemp->GetDisplayListNext() == NULL && nTempTreeDepth > 1);
    }
    APT_DEBUGPRINT(APT_DEBUG_MSG_DEFAULT_LVL, "%s<TreeDepth%d value=\"0X%p\" type=\"%d\" visible=\"%d\" depth=\"%d\" name=\"%s\"%s %s\n",
            s_aPrintChar,
            AptCIH::nTreeDepth,
            pCIH,
            pCIH->GetCharacterInst()->GetCharacterType(),
            pCIH->GetCharacterInst()->GetIsVisible(),
            pCIH->GetDepth(),
            pCIH->mMyName.c_str(),
            pszEndChars,
            aszEndTag);

    return 1;
}

// Callback function for processing custom controls
//
// This gets called through recursive pass of displaylist at end of AptUpdate
// to process all the custom controls.
uint32_t AptCIH::ProcessCustomControls(AptCIH * pCIH, void * pVoid)
{
    if (pCIH->IsSpriteInstBase())
    {
        AptCharacterSpriteInstBase *pSpriteInst = pCIH->GetSpriteInstBase();
        if (pSpriteInst->mnIsCustomControl == AptCharacterSpriteInstBase::CustomControlState_Unknown)
        {
            AptNativeHash *pHash = pSpriteInst->GetNativeHash();
            AptValue *pType = pHash ? pHash->Lookup(StringPool::GetString(SC__type)) : NULL;

            if (pType)
            {
                pSpriteInst->mnIsCustomControl = AptCharacterSpriteInstBase::CustomControlState_IsCustomControl;
            }
            else
            {
                pSpriteInst->mnIsCustomControl = AptCharacterSpriteInstBase::CustomControlState_IsNotCustomControl;
            }
        }

        if (pSpriteInst->mnIsCustomControl == AptCharacterSpriteInstBase::CustomControlState_IsCustomControl)
        {
            if (pSpriteInst->GetRenderItem()->GetCharacterType() != AptCharacterType_CustomControl)
            {
                APT_ASSERTM(pSpriteInst->GetRenderItem()->GetCharacterType() == AptCharacterType_Sprite, "unknown type!");
                pSpriteInst->SetRenderItem(new AptRenderItemCustomControl((AptRenderItemSprite *)pSpriteInst->GetRenderItemWritable()));
            }
            AptRenderItemCustomControl *pItem = (AptRenderItemCustomControl *)pSpriteInst->GetRenderItemWritable();

            AptCIH *pRectObject = pSpriteInst->mDisplayList.getState()->GetFirstItem();
            APT_ASSERTM((pRectObject && pRectObject->IsShapeInst()), "Movieclip getting converted into custom-control object should only have a single shape rectangle inside it");
            AptValue *pTarget = gAptActionInterpreter.getVariable(pCIH, NULL, StringPool::GetString(SC__target));
            AptValue *pType = pSpriteInst->GetNativeHash() ? pSpriteInst->GetNativeHash()->Lookup(StringPool::GetString(SC__type)) : NULL;

            pItem->SetCustomPropertiesStr(pCIH->urlEncodeCustomRender()) ;
            pItem->SetTargetStr(*pTarget->c_string()->GetInternalString()) ;
            APT_ASSERT(pType);
            if(pType)
            {
                pItem->SetTypeStr(*pType->c_string()->GetInternalString()) ;
            }
            return 1;
        }
    }
    return 0;
}

// This is a callback to set the matrix information for masks
uint32_t AptCIH::ProcessMaskMatricies(AptCIH *pCIH, void *pVoid)
{
    if (pCIH->IsMask())
    {
        // Masks need to have some alpha or come aux libs won't work. Since they aren't visibly rendered anyway,
        // it seems safe to bump up the alpha to a more reasonable level.
        if( pCIH->GetCharacterInst()->GetColorMatrixConst()->scale.GetValuef(AptColorHelper::Alpha) < (float)0x33 ) // This use to be compared to 0.20f
        {
            pCIH->GetCharacterInst()->GetColorMatrixWritable()->scale.SetValuef(AptColorHelper::Alpha, 0x33);
        }

        AptMatrix cur = gIdentityMatrix;
        AptCIH *pParent = pCIH->GetDisplayListParent();

        while (pParent != NULL)
        {
            const AptMatrix * pMatrix = pParent->GetPositionMatrixConst();
            gpRenderingContext->multMatrix(pMatrix, &cur, &cur);

            pParent = pParent->GetDisplayListParent();
        }

        pCIH->SetIsMask(true, &cur);
        return 1;
    }
    return 0;
}

// This is a call back function set set buttons in the ButtonBIL list
uint32_t AptCIH::ProcessButtonState(AptCIH *pCIH, void *pVoid)
{
    if (pCIH->IsButtonInst())
    {
        AptMatrix cur = gIdentityMatrix;
        AptCIH *pParent = pCIH->GetDisplayListParent();

        while (pParent != NULL)
        {
            const AptMatrix * pMatrix = pParent->GetPositionMatrixConst();
            gpRenderingContext->multMatrix(pMatrix, &cur, &cur);

            pParent = pParent->GetDisplayListParent();
        }

        GetTarget()->GetAnimationTarget()->AppendButtonToBIL(pCIH, &cur);
        return 1;
    }
    return 0;
}

// Checks if passed in AptCIH is at higher depth in displaylist tree.
//
// -Updated algorithm since previous version didn't jump out early enough.
bool AptCIH::CheckIfHigher(const AptCIH *pSptTmp) const
{
    int nCount = GetParentCount();

    if(this == pSptTmp || nCount == 0)
    {
        return false;                   // Either they are the same, or this is the root
    }

    for(int i = 0; i <= nCount; i++)
    {
        int i1 = this->GetDepthOfParentAt(i) ;
        int i2 = pSptTmp->GetDepthOfParentAt(i);
        if(i1 > i2)
        {
            return true;                // This sprite is higher then the one passed in!
        }
        else if(i2 > i1)
        {
            return false;
        }
    }
    return false;                       // The passed in sprite is higher
}

// Returns the number of parents up the parent chain
int AptCIH::GetParentCount() const
{
    int nCount = 0;
    AptCIH *pSprtTmp = this->GetDisplayListParent();

    while(pSprtTmp)
    {
        nCount++;
        pSprtTmp = pSprtTmp->GetDisplayListParent();
    }
    return nCount;
}

// Returns the nDepth value of the parent at the passed in parent chain depth
int AptCIH::GetDepthOfParentAt(int nLvl) const
{
    APT_ASSERT(nLvl >= 0);
    int nMyDepth = GetParentCount();

    const AptCIH *pSprtTmp = mpParent;

    if(nLvl > nMyDepth)
    {
        return -1;
    }

    pSprtTmp = this;
    while(nMyDepth != nLvl)
    {
        pSprtTmp = pSprtTmp->GetDisplayListParent();
        nMyDepth--;
    }
    return pSprtTmp->GetDepth();
}

// If any of the parents in the chain of this sprite are invisible, it is also invisible.
bool AptCIH::IsVisible() const
{
    APT_ASSERT(!this->isUndefined());

    const AptCIH *pSprite = this;
    while(pSprite)
    {
        if(!pSprite->GetVisible())
        {
            return false;
        }
        pSprite = pSprite->GetDisplayListParent();
    }
    return true;
}

// Checks if passed sprite is in parent chain of this sprite
bool AptCIH::IsParent(AptCIH *pParentTmp) const
{
    APT_ASSERT(!this->isUndefined());

    const AptCIH *pSprite = mpParent;
    while(pSprite)
    {
        if(pParentTmp == pSprite)
        {
            return true;
        }
        pSprite = pSprite->GetDisplayListParent();
    }
    return false;
}

// returns the level AptCIH this one is in
AptCIH *AptCIH::GetRootAnimation()
{
    AptCIH *pSprtTmp = this;

    if(IsNone())
        return _AptGetAnimationAtLevel(0);

    while(!pSprtTmp->IsAnimationInst() && !pSprtTmp->IsLevelInst())
    {
        pSprtTmp = pSprtTmp->GetDisplayListParent();
    }
    return pSprtTmp;
}

// Decrements the zombie counter for this AptCIh
void AptCIH::DecZombieCount()
{
    mnZombieCounter = mnZombieCounter - 1;
    if(mnZombieCounter == 0)                   // If the zombie counter is zero, go clean it out of the zombie vector.
    {
        AptUpdateZombieVector();
    }
}

// Checks if the AptCIH has a displayable or renderable data or not.
//
// Basically if it is a shape or text or static text or a button instance then
// it has a render/displayable data in it.
// Otherwise if it is a sprite then we need to look into its displaylist
// if displaylist of sprite contains any render data.
bool    AptCIH::HasRenderData() const
{
    if (IsSpriteInstBase())
    {
        return (GetSpriteInstBase()->mDisplayList.getState()->HasRenderData());
    }
    else if (IsShapeInst() || IsDynamicTextInst() || IsStaticTextInst() || IsButtonInst())
    {
        return (true) ;
    }
    return (false) ;
}

// Sets the given mask as the  inclusion mask of this object.
void AptCIH::SetMask(AptCIH * pMask)
{
    AptNativeHash *pHash = NULL;

    // If pMask is NULL, that means we are trying to remove a mask.  If we have a mask,
    // we need to remove it first.
    if(pMask == NULL || HasMask())
    {
        // Decrement the former mask's isMask count before letting it go.
        if(HasMask())
        {
            AptCIH * pMyMask = GetMask();
            if(pMyMask != NULL)
            {
                pMyMask->SetIsMask(false, NULL) ;
                AptNativeString hashKey = APTCIH_MASKEDITEM_HASHNAME;
                pHash = pMyMask->GetNativeHash();
                pHash->Unset(&hashKey);
            }
        }

        if(ContainsNativeHashVirtual())
        {
            AptNativeString hashKey = APTCIH_MASK_HASHNAME;
            pHash = GetNativeHash();
            pHash->Unset(&hashKey);
        }
    }

    if(pMask != NULL && pMask->isCIH())
    {
        if(pMask->IsMask())
        {
            // If pMask was already masking something, release that relationship before creating the new mask relationship
            pMask->SetIsMask(false, NULL);
            AptNativeString hashKey = APTCIH_MASKEDITEM_HASHNAME;
            pHash = pMask->GetNativeHash();
            AptValue *pMaskedItem = pHash->Lookup(&hashKey);

            APT_ASSERT(pMaskedItem != NULL);
            APT_ASSERT(pMaskedItem->isCIH());
            APT_ASSERT(pMaskedItem->c_cih()->HasMask());

            pMaskedItem->c_cih()->SetHasMask(false, NULL);

            AptNativeString hashKey2 = APTCIH_MASK_HASHNAME;
            AptNativeHash *pHash2 = pMaskedItem->c_cih()->GetNativeHash();
            pHash2->Unset(&hashKey2);
            pHash->Unset(&hashKey);
        }

        AptMatrix cur = gIdentityMatrix;
        MultParentMatrix(GetDisplayListParent() , cur);

        // Good to Go.
        pMask->SetIsMask(true, &cur);

        AptNativeString hashKey = APTCIH_MASKEDITEM_HASHNAME;
        pHash = pMask->GetNativeHash();
        pHash->Set(&hashKey, this);

        // I'll Let anything with a Hash have a dynamic Mask
        if( ContainsNativeHashVirtual() )
        {
            AptNativeString hashKey = APTCIH_MASK_HASHNAME;
            pHash = GetNativeHash();
            pHash->Set( &hashKey, pMask);
        }
        SetHasMask(true, pMask->GetSpriteInstBase()->GetRenderItemWritable());
    }
    else
    {
        SetHasMask(false, NULL);
    }
}

// Return the object's Mask (or NULL if it has none).
AptCIH * AptCIH::GetMask(void) const
{
    if(HasMask())
    {
        // I'll Let anything with a Hash have a dynamic Mask
        if( this->ContainsNativeHashVirtual())
        {
            AptNativeString hashKey = APTCIH_MASK_HASHNAME;
            AptNativeHash *pHash = this->GetNativeHash();
            return (AptCIH*)pHash->Lookup(&hashKey);
        }
    }
    return NULL;
}

// Sets the playing flag, and updates the dirty state if set to play
void AptCIH::SetIsPlaying(bool bFlag)
{
    GetSpriteInstBase()->mbIsPlaying = bFlag ? 1 : 0;
    if(bFlag == true)               // Only update if we are setting dirty
    {
        SetDirtyState(bFlag, true);
    }
}

// Makes the product with position matrix
void AptCIH::MultParentMatrix(const AptCIH *pCur, AptMatrix &cur) const
{
    while (pCur)
    {
        // We want to transform the current matrix by the ancestors' transforms as we go up the chain
        // To transform B by A, you do A * B.
        gpRenderingContext->multMatrix(pCur->GetPositionMatrixConst(), &cur, &cur);
        pCur = pCur->GetDisplayListParent();
    }
}

// Sets the dirty flag and recurses up the parent chain if bTraverse is true
void AptCIH::SetDirtyState(bool bFlag, bool bTraverse)
{
    if(bFlag == false || IsShapeInst() || IsDynamicTextInst() || IsStaticTextInst() || IsNone())    // Set the flag to false if bFlag is false or it is one to the following types
    {
        mbDirty = 0;
        return;
    }

    mbDirty = 1;

    if(bTraverse == false)
    {
        return;
    }

    AptCIH *pCIH = GetDisplayListParent();          // Set the dirty state up the parent chain if bTraverse is true

    while(pCIH != NULL && pCIH->mbDirty == 0)
    {
        pCIH->mbDirty = 1;
        pCIH = pCIH->GetDisplayListParent();
    }
}

// Define the static AptCharacter members in the AptCharacterHelper class
AptCharacter *AptCharacterHelper::s_pDynamicText  = NULL;
AptCharacter *AptCharacterHelper::s_pDynamicMovie = NULL;

// Creates a static AptCharacter for dynamic text instances
//
// There only needs to be single AptCharacter text object for dynamically created text fields, so the
// AptCharacterHelper class creates a single AptCharacter object for this purpose.
void AptCharacterHelper::CreateTextCharacterInst()
{
    APT_ASSERT(s_pDynamicText == NULL);
    s_pDynamicText = APT_MALLOC_ARRAY(AptCharacter, 1);
    memset(s_pDynamicText, 0, sizeof(AptCharacter));

    APT_ASSERT(s_pDynamicText);
    s_pDynamicText->eType = AptCharacterType_Text;

    s_pDynamicText->text.rBounds.fLeft  = -2.f;
    s_pDynamicText->text.rBounds.fTop   = -2.f;
    s_pDynamicText->text.rBounds.fRight = 2.f;
    s_pDynamicText->text.rBounds.fBottom = 2.f;

    s_pDynamicText->text.eAlignment   = AptStringAlignment_Left;
    s_pDynamicText->text.nColour      = 0x00000000;
    s_pDynamicText->text.fFontHeight  = 12.0f;
    s_pDynamicText->text.bReadOnly    = 0;
    s_pDynamicText->text.bMultiLine   = 0;
    s_pDynamicText->text.bWordWrap    = 0;

    // Set to null to signify that they are not setup. (i.e. dynamically created)
    s_pDynamicText->text.szInitialText = NULL;
    s_pDynamicText->text.szVariable = NULL;

    s_pDynamicText->text.nFontID = -1;
    AptCIH *pCIH = _AptGetAnimationAtLevel(0);
    AptCharacterAnimation *pAnim = &pCIH->GetCharacterInst()->GetCharacterConst()->pParentAnim->animation;
    s_pDynamicText->pParentAnim = pAnim->apCharacters[0];

    for(int i = 0; i < pAnim->nCharacters; i++)        // Set a default font
    {
        if(pAnim->apCharacters[i]->eType == AptCharacterType_Font)
        {
            s_pDynamicText->text.nFontID = i;            // default
            break;
        }
    }
}

// Creates a static AptCharacter for dynamic movie instances
//
// There only needs to be single AptCharacter movie object for dynamically created movieclips, so the
// AptCharacterHelper class creates a single AptCharacter object for this purpose.
void AptCharacterHelper::CreateMovieCharacterInst()
{
    s_pDynamicMovie = APT_MALLOC_ARRAY(AptCharacter, 1);
    APT_ASSERT(s_pDynamicMovie);
    memset(s_pDynamicMovie, 0, sizeof(AptCharacter));
    s_pDynamicMovie->eType = AptCharacterType_Sprite;

    AptCIH *pCIH = _AptGetAnimationAtLevel(0);
    if (pCIH->IsAnimationInst() == false)
    {
        // that means that somehow level 0 SWF file is not loaded at all or it in not loaded in the memory yet.
        // so lets try to find out first valid animation level
        AptCIH * pTempCIH = pCIH->GetDisplayListNext();
        pCIH = pTempCIH;
        while(pTempCIH)
        {
            if (pTempCIH->IsAnimationInst() == true)
            {
                pCIH = pTempCIH;
                break;
            }
            else
            {
                pTempCIH = pTempCIH->GetDisplayListNext();
            }
        }
    }
    APT_ASSERT(pCIH);       // this means that something really bad has happened, none of the SWF files were loaded and we are still
    // trying to find run something SWF actions which should never happen

    AptCharacterAnimation *pAnim = &pCIH->GetCharacterInst()->GetCharacterConst()->pParentAnim->animation;
    s_pDynamicMovie->pParentAnim = pAnim->apCharacters[0];
}

// Sets the static members to NULL
void AptCharacterHelper::Initialize()
{
    s_pDynamicText = NULL;
    s_pDynamicMovie = NULL;
}

// Deletes the static instances if they were created
void AptCharacterHelper::Shutdown()
{
    if(s_pDynamicText != NULL)
    {
        APT_FREE_ARRAY(s_pDynamicText, AptCharacter, 1);
    }
    if(s_pDynamicMovie != NULL)
    {
        APT_FREE_ARRAY(s_pDynamicMovie, AptCharacter, 1);
    }
    s_pDynamicText = NULL;
    s_pDynamicMovie = NULL;
}

// Returns the statically created AptCharacter object
AptCharacter *AptCharacterHelper::GetAptTextCharacter()
{
    if(s_pDynamicText == NULL)
    {
        CreateTextCharacterInst();
    }
    return s_pDynamicText;
}

// Returns the statically created AptCharacter object
AptCharacter *AptCharacterHelper::GetAptMovieCharacter()
{
    if(s_pDynamicMovie == NULL)
    {
        CreateMovieCharacterInst();
    }
    return s_pDynamicMovie;
}

