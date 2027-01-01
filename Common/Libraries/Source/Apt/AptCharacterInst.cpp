// (c) 2005 Electronic Arts Inc.

// This is a placeholder file to implement functions for the AptCharacterInst Class as needed.

#include "AptCIH.h"
#include "AptCharacterInst.h"
#include "AptRenderItem.h"
#include "AptObject/AptGlobalObject.h"

#include "MainInline.h"

// Creates and returns a AptCharacterInst based on the pCharacter->eType
AptCharacterInst * AptCharacterInst::CreateCharacterInst(AptCharacter *pCharacter)
{
    AptCharacterInst *pInst = NULL;

    if (pCharacter == NULL)             // we will create a level inst for this.
    {
        pInst = new AptCharacterLevelInst(NULL);
        return pInst;
    }
    switch(pCharacter->eType)
    {
        case AptCharacterType_Sprite:           pInst = new AptCharacterSpriteInst(pCharacter);         break;
        case AptCharacterType_Text:             pInst = new AptCharacterTextInst(pCharacter);           break;
        case AptCharacterType_StaticText:       pInst = new AptCharacterStaticTextInst(pCharacter);     break;
        case AptCharacterType_Shape:            pInst = new AptCharacterShapeInst(pCharacter);          break;
        case AptCharacterType_Morph:            pInst = new AptCharacterMorphInst(pCharacter);          break;

        case AptCharacterType_Button:
            pInst = new AptCharacterButtonInst(pCharacter);
            break;

        default:
        {
            APT_FAIL("Uncertain how to make an instance for this type");
            break;
        }
    }
    return pInst;
}

// Constructor.
AptCharacterInst::AptCharacterInst(AptCharacter *pCharacter):
    mpRenderItem(0), mpNativeHash(NULL)
{
    mpRenderItem        = AptRenderItem::CreateItem(pCharacter);
    mnCharInstType      = pCharacter ? pCharacter->eType : AptCharacterType_Level;

    if(mpRenderItem != NULL)
        mpRenderItem->AddReference();
}

// Destructor
AptCharacterInst::~AptCharacterInst(void)
{
    // DC-- This assert points out that we did not call destroy GC pointers before deleting the object.
    // This will happen however, when the object is garbage collected (swept). It points out minor
    // imperfections in GC handling but nothing to worry about (Perhaps to be addressed in a
    // future major version update.. if we ever run out of real problems to address :).

    APT_ASSERT(mpNativeHash == NULL);
    if (mpNativeHash != NULL)
    {
        delete  mpNativeHash;
        mpNativeHash = NULL;
    }

    if(mpRenderItem != NULL)
        mpRenderItem->ReleaseReference();
    mpRenderItem = NULL;
}

AptRenderItem *AptCharacterInst::GetRenderItemWritable(void)
{
    return mpRenderItem;
}

// Swaps out the render item with the passed item.
void AptCharacterInst::SetRenderItem(AptRenderItem * pItem)
{
    APT_ASSERT(mpRenderItem);
    if(pItem != mpRenderItem)
    {
        pItem->AddReference();
        mpRenderItem->ReleaseReference();
        mpRenderItem = pItem;
    }
}

// Moves the render data from pModel to this isntance
void AptCharacterInst::MoveRenderDataFrom(const AptCharacterInst * pModel)
{
     CopyRenderDataFrom(pModel);

     SetDepth(pModel->GetDepth());

     if(pModel->mpNativeHash != NULL)
     {
         if(mpNativeHash != NULL)
         {
             mpNativeHash->DestroyGCPointers();
             delete mpNativeHash;
         }

         mpNativeHash = pModel->mpNativeHash;

        AptCharacterInst * pTemp = (AptCharacterInst *) pModel;
        pTemp->mpNativeHash = NULL;
     }
}

// Copies render data from pModel to this instance
void AptCharacterInst::CopyRenderDataFrom(const AptCharacterInst * pModel)
{
      GetRenderItemWritable()->CopyRenderDataFrom(pModel->GetRenderItem());
}

// Constructs a button inst.
// constructor for AptCharacterButtonInst
AptCharacterButtonInst::AptCharacterButtonInst(AptCharacter *pCharacter) :
AptCharacterInst(pCharacter),
    mDisplayList()
{
    SetNativeHash(new AptNativeHash(4));
    mnState = AptCharacterButtonRecordState_None;
}

// Constructor for AptCharacterSpriteInstBase
AptCharacterSpriteInstBase::AptCharacterSpriteInstBase(AptCharacter *pCharacter) :
    AptCharacterInst(pCharacter), mDisplayList()
{
    mnFrame         = -1;
    mpClipActions   = 0;
    mnGotoAnded     = 0;
    mbJustLoaded    = 1;
    mbIsPlaying     = 1;
    mnIsCustomControl = (uint32_t)CustomControlState_Unknown;
    mnObjectClipActions = AptEventActionFlag_Invalid;

    SetNativeHash(new AptNativeHash(APT_OBJECTHASHSIZE));

    // by default set the __proto__ to MovieClip.prototype and then overwrite it if
    // class registration is found in AssociateInstToClass
    // This will take care of setting __proto__ for every movieclip derived from
    // AptCharacterSpriteInstBase which could be AptCharacterSpriteInst or
    // could be AptChracterAnimationInst (the very basic movieclip created in AptLinker::Update())
    AptValue * pMovieClip = gpGlobalGlobalObject->Lookup(StringPool::GetString(SC_MovieClip));
    AptValue * pPrototypeMovieClip = pMovieClip->GetNativeHashVirtual()->GetPrototype();
    GetNativeHash()->Set__Proto__(pPrototypeMovieClip);
}

// Destructor
AptCharacterSpriteInstBase::~AptCharacterSpriteInstBase(void)
{
    mpClipActions = NULL;
}

// returns true if the object was created dynamically
bool AptCharacterSpriteInstBase::GetCreatedDynamic(void) const
{
    return GetRenderItemSprite()->GetCreatedDynamic();
}
// Sets whether of not the object was created dynamically.
void AptCharacterSpriteInstBase::SetCreatedDynamic(bool bNewValue)
{
    GetRenderItemSpriteWritable()->SetCreatedDynamic(bNewValue);
}

// Destroys all dependencies this object contains
void    AptCharacterSpriteInstBase::PreDestroy(void)
{
    mDisplayList.PreDestroy();
}

// Sets the text value to the varible member for this text instance.
void    AptCharacterTextInst::SetText(AptCIH * const pParent)
{
    const AptNativeString &varValue = GetVarValueConst();
    if (varValue.IsEmpty())
    {
        return;
    }

    if (varValue.c_str()[0] == '$')
    {
        SetTextValue(varValue);
        return;
    }

    AptCIH *        pLocalParent = pParent;

    while (pLocalParent && !pLocalParent->IsSpriteInstBase())
    {
        if (pLocalParent->GetDisplayListParent() == NULL)
        {
            break;
        }
        pLocalParent = pLocalParent->GetDisplayListParent();
    }

    AptValue *  pValue = gAptActionInterpreter.getVariable(pLocalParent, NULL, &varValue);
    if (pValue->isUndefined())
    {
        //  The value is undefined, we assume it's because the variable doesn't exist
        //  But we have the same result if the variable contains undefined
        //  There is no way yet to detect between the two cases, this can be a difference between Flash and Apt

        //  We need to create the variable with the initialized text
        AptString * pString = AptString::Create();
        if(GetCharacterConst()->text.szInitialText != NULL)
        {
            pString->str = GetCharacterConst()->text.szInitialText;
        }
        else
        {
            pString->str = "";
        }

        SetTextValue( pString->str );
        if (gAptActionInterpreter.setVariable(pLocalParent, NULL, &varValue, pString) == false)
        {
        }
    }
    else
    {
        //  The value is defined, set the accordingly
        pValue->toString( GetTextValueWritable() );
    }
}

// Updates the text value to the varible member for this text instance.
void    AptCharacterTextInst::UpdateText(AptCIH * const pParent)
{
    const AptNativeString &varValue = GetVarValueConst();

    if (varValue.IsEmpty())
    {
        return;
    }

    if (varValue.c_str()[0] == '$')
    {
        return;
    }

    AptNativeString strNewText;
    AptCIH *        pLocalParent = pParent;

    while (pLocalParent && !pLocalParent->IsSpriteInstBase())
    {
        if (pLocalParent->GetDisplayListParent() == NULL)
        {
            break;
        }
        pLocalParent = pLocalParent->GetDisplayListParent();
    }

    AptValue *  pValue = gAptActionInterpreter.getVariable(pLocalParent, NULL, &varValue);
    APT_ASSERT(pValue != NULL);

    if (pValue->isUndefined())          // If the value was undefined, we use an empty string
    {
        if(GetCharacterConst()->text.szInitialText)
        {
            strNewText = GetCharacterConst()->text.szInitialText;
        }
        else
        {
            strNewText = "";
        }
    }
    else
    {
        pValue->toString(strNewText);
    }

    if (GetTextValueConst() != strNewText)
    {
        //  The text is different, update it
        SetTextValue( strNewText );

        // Note these can be done in the SetTextValue Functions
        ClearStateFlags(APT_TEXTFIELD_NONE);
        SetStateFlags(APT_TEXTFIELD_FUPDATE);
    }
}

// Constructor
AptCharacterTextInst::AptCharacterTextInst(AptCharacter *pCharacter) :
    AptCharacterInst(pCharacter)
{
    mnMaxScroll = 0;
    mfTextWidth = 0;
    mfTextHeight = 0;
    mfLength = 0;
}

// Constructor
AptCharacterTextInst::~AptCharacterTextInst(void)
{
}

