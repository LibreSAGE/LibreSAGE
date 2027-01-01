// (c) 2005 Electronic Arts Inc.

// This is a placeholder file to implement functions for the AptCharacterInst Class as needed.

#include "AptRenderItem.h" // Needs This
#include "AptTarget.h"

// Get Render item const and writable are provided first because other call these and expect them to be inlined.
const AptRenderItem           *AptCharacterInst::GetRenderItem(void)            const
{
    APT_ASSERT(mpRenderItem);
    return mpRenderItem;
}

// Give out our character inst type casted
const AptRenderItemSprite     *AptCharacterInst::GetRenderItemSprite(void)      const
{
    APT_ASSERT(IsSpriteInst() || IsAnimationInst());
    return (const AptRenderItemSprite *)  GetRenderItem();
}

const AptRenderItemDynamicText*AptCharacterInst::GetRenderItemDynamicText(void) const
{
    APT_ASSERT(IsDynamicTextInst());
    return (const AptRenderItemDynamicText *) GetRenderItem();
}

const AptRenderItemStaticText *AptCharacterInst::GetRenderItemStaticText(void)  const
{
    APT_ASSERT(IsStaticTextInst());
    return (const AptRenderItemStaticText *) GetRenderItem();
}

const AptRenderItemMorph      *AptCharacterInst::GetRenderItemMorph(void)       const
{
    APT_ASSERT(IsMorphInst());
    return (const AptRenderItemMorph *) GetRenderItem();
}

const AptRenderItemButton     *AptCharacterInst::GetRenderItemButton(void)      const
{
    APT_ASSERT(IsButtonInst());
    return (const AptRenderItemButton *)  GetRenderItem();
}

const AptRenderItemAnimation  *AptCharacterInst::GetRenderItemAnimation(void)   const
{
    APT_ASSERT(IsAnimationInst());
    return (const AptRenderItemAnimation *) GetRenderItem();
}

const AptRenderItemShape      *AptCharacterInst::GetRenderItemShape(void)       const
{
    APT_ASSERT(IsShapeInst());
    return (const AptRenderItemShape *) GetRenderItem();
}

const AptRenderItemCustomControl      *AptCharacterInst::GetRenderItemCustomControl(void)       const
{
    APT_ASSERT(IsCustomControlInst());
    return (const AptRenderItemCustomControl *) GetRenderItem();
}

AptRenderItemSprite     *AptCharacterInst::GetRenderItemSpriteWritable(void)
{
    APT_ASSERT(IsSpriteInst());
    return (AptRenderItemSprite *) GetRenderItemWritable();
}

AptRenderItemDynamicText*AptCharacterInst::GetRenderItemDynamicTextWritable(void)
{
    APT_ASSERT(IsDynamicTextInst());
    return (AptRenderItemDynamicText *) GetRenderItemWritable();
}

AptRenderItemStaticText *AptCharacterInst::GetRenderItemStaticTextWritable(void)
{
    APT_ASSERT(IsStaticTextInst());
    return (AptRenderItemStaticText *) GetRenderItemWritable();
}

AptRenderItemMorph      *AptCharacterInst::GetRenderItemMorphWritable(void)
{
    APT_ASSERT(IsMorphInst());
    return (AptRenderItemMorph *) GetRenderItemWritable();
}

AptRenderItemButton     *AptCharacterInst::GetRenderItemButtonWritable(void)
{
    APT_ASSERT(IsButtonInst());
    return (AptRenderItemButton *) GetRenderItemWritable();
}

AptRenderItemAnimation  *AptCharacterInst::GetRenderItemAnimationWritable(void)
{
    APT_ASSERT(IsAnimationInst());
    return (AptRenderItemAnimation *) GetRenderItemWritable();
}

AptRenderItemShape      *AptCharacterInst::GetRenderItemShapeWritable(void)
{
    APT_ASSERT(IsShapeInst());
    return (AptRenderItemShape *) GetRenderItemWritable();
}

AptRenderItemCustomControl      *AptCharacterInst::GetRenderItemCustomControlWritable(void)
{
    APT_ASSERT(IsCustomControlInst());
    return (AptRenderItemCustomControl *) GetRenderItemWritable();
}

// returns a const reference to the position matrix.
const AptMatrix     *AptCharacterInst::GetPositionMatrixConst(void) const
{
    return GetRenderItem()->GetPositionMatrixConst();
}

// returns a const reference to this object's color transform matrix
const AptCXForm     *AptCharacterInst::GetColorMatrixConst(void)   const
{
    return GetRenderItem()->GetColorMatrixConst();
}

// returns the clip depth of this item.
int32_t                 AptCharacterInst::GetClipDepth(void)          const
{
    return GetRenderItem()->GetClipDepth();
}

// returns a writable reference to the position matrix.
AptMatrix          *AptCharacterInst::GetPositionMatrixWritable(void)
{
    return GetRenderItemWritable()->GetPositionMatrixWritable();
}

// returns a writable pointer to this object's color transformation matrix
AptCXForm          *AptCharacterInst::GetColorMatrixWritable(void)
{
    return GetRenderItemWritable()->GetColorMatrixWritable();
}

// sets a new clip depth for the object.
void                AptCharacterInst::SetClipDepth(int32_t nDepth)
{
    GetRenderItemWritable()->SetClipDepth(nDepth );
}

// returns the depth of the current item.
int32_t AptCharacterInst::GetDepth(void) const
{
    return GetRenderItem()->GetDepth();
}

// returns the Character inside this item.
//
// returns a const pointer.
const AptCharacter* AptCharacterInst::GetCharacterConst(void)  const
{
    return GetRenderItem()->GetCharacterConst();
}

// returns the Character inside this item.
//
// returns a const pointer.
AptCharacter* AptCharacterInst::GetCharacterWritable(void)
{
    return GetRenderItemWritable()->GetCharacterWritable();
}

// returns true if this item is a mask.
bool AptCharacterInst::GetIsMask(void)         const
{
    return GetRenderItem()->GetIsMask();
}

// returns true if the item has a mask dynamically applied.
bool AptCharacterInst::GetHasMask(void)        const
{
    return GetRenderItem()->GetHasMask();
}

// returns true if the item is visible.
bool AptCharacterInst::GetIsVisible(void)      const
{
    return GetRenderItem()->GetIsVisible();
}

// returns the depth of the current item.
void                    AptCharacterInst::SetDepth(int32_t newDepth)
{
    GetRenderItemWritable()->SetDepth(newDepth);
}

// Set a new character for the item.
//
// Not sure if this functgion is needed.
void AptCharacterInst::SetCharacter(AptCharacter * pCharacter)
{
    GetRenderItemWritable()->SetCharacter(pCharacter);
}

// increments the isMask property, when isMask becomes zero the movie is no longer a mask.
void AptCharacterInst::SetIsMask(bool bIsMask, AptMatrix *pMatrix)
{
    GetRenderItemWritable()->SetIsMask(bIsMask, pMatrix);
}
// sets whether the current item has a dynamic mask applied.
void AptCharacterInst::SetHasMask(bool bNewState, AptRenderItem *pMask)
{
    GetRenderItemWritable()->SetHasMask(bNewState, pMask);
}
    // sets whether the item is visible at all.
void AptCharacterInst::SetIsVisible(bool bNewState)
{
    GetRenderItemWritable()->SetIsVisible(bNewState);
}

// Removes dependencies this object contains it does
void AptCharacterInst::DestroyGCPointers(void)
{
    if(mpRenderItem != NULL)
    {
        GetRenderItemWritable()->SetHasMask(false, NULL);
    }

    if (mpNativeHash != NULL)
    {
        mpNativeHash->DestroyGCPointers();
        delete mpNativeHash;
        mpNativeHash = NULL;
    }
}

// Sets how far a morph is between its start and its end shape
void AptCharacterMorphInst::SetRatio(float fRatio)
{
    GetRenderItemMorphWritable()->SetRatio(fRatio);
}

// Returns a const text value for this text instance
const AptNativeString     &AptCharacterTextInst::GetTextValueConst(void) const
{
    return GetRenderItemDynamicText()->GetTextValueConst();
}

// Returns a text value for this text instance
AptNativeString           &AptCharacterTextInst::GetTextValueWritable(void)
{
    return GetRenderItemDynamicTextWritable()->GetTextValueWritable();
}

// Sets the text value for this instance
void                       AptCharacterTextInst::SetTextValue(const AptNativeString & newValue)
{
    GetRenderItemDynamicTextWritable()->SetTextValue(newValue);
}

// Returns const string of the variable member for this instance
const AptNativeString     &AptCharacterTextInst::GetVarValueConst(void) const
{
    return GetRenderItemDynamicText()->GetVarValueConst();
}

// Returns string of the variable member for this instance
AptNativeString           &AptCharacterTextInst::GetVarValueWritable(void)
{
    return GetRenderItemDynamicTextWritable()->GetVarValueWritable();
}

// Sets the variable value for this instance
void                      AptCharacterTextInst::SetVarValue(const AptNativeString & newValue)
{
    GetRenderItemDynamicTextWritable()->SetVarValue(newValue);
}

AptAssetString        AptCharacterTextInst::GetZID(void) const
{
    return GetRenderItemDynamicText()->GetZID();
}

void                  AptCharacterTextInst::SetZID(const AptAssetString& newValue)
{
    GetRenderItemDynamicTextWritable()->SetZID(newValue);
}

// Returns the text color
uint32_t              AptCharacterTextInst::GetTextColor(void) const
{
    return GetRenderItemDynamicText()->GetTextColor();
}

// Sets the text color
void                  AptCharacterTextInst::SetTextColor(uint32_t newTextColor)
{
    GetRenderItemDynamicTextWritable()->SetTextColor(newTextColor);
}

// Returns the maxScroll
uint32_t              AptCharacterTextInst::GetMaxScroll(void) const
{
    return mnMaxScroll;
}

// Sets maxScroll
void                  AptCharacterTextInst::SetMaxScroll(uint32_t maxScroll)
{
    mnMaxScroll = (maxScroll);
}

// Returns the scroll value
uint32_t              AptCharacterTextInst::GetScroll(void) const
{
    return GetRenderItemDynamicText()->GetScroll();
}

// Sets the scroll value
void                  AptCharacterTextInst::SetScroll(uint32_t newScroll)
{
    GetRenderItemDynamicTextWritable()->SetScroll(newScroll);
}

// Returns the background color
uint32_t              AptCharacterTextInst::GetBackgroundColor(void) const
{
    return GetRenderItemDynamicText()->GetBackgroundColor();
}

// Sets the background color
void                  AptCharacterTextInst::SetBackgroundColor(uint32_t newBackgroundColor)
{
    GetRenderItemDynamicTextWritable()->SetBackgroundColor(newBackgroundColor);
}

// Returns the border color
uint32_t              AptCharacterTextInst::GetBorderColor(void) const
{
    return GetRenderItemDynamicText()->GetBorderColor();
}

// Sets the border color
void                  AptCharacterTextInst::SetBorderColor(uint32_t newBackgroundColor)
{
    GetRenderItemDynamicTextWritable()->SetBorderColor(newBackgroundColor);
}

// Returns the box alignment
AptStringAlignment    AptCharacterTextInst::GetBoxAlignment(void) const
{
    return GetRenderItemDynamicText()->GetBoxAlignment();
}

// Sets the box alignment
void                  AptCharacterTextInst::SetBoxAlignment(AptStringAlignment newBoxAlignment)
{
    GetRenderItemDynamicTextWritable()->SetBoxAlignment(newBoxAlignment);
}

// Returns the alignment
AptStringAlignment    AptCharacterTextInst::GetAlignment(void) const
{
    return GetRenderItemDynamicText()->GetAlignment();
}

// Sets the alignment
void                  AptCharacterTextInst::SetAlignment(AptStringAlignment newAlignment)
{
    GetRenderItemDynamicTextWritable()->SetAlignment(newAlignment);
}

// Returns the textWidth
float_t              AptCharacterTextInst::GetTextWidth(void) const
{
    return mfTextWidth;
}

// Sets the textWidth
void                  AptCharacterTextInst::SetTextWidth(float_t newTextWidth)
{
    mfTextWidth = (newTextWidth);
}

// Returns the textHeight
float_t              AptCharacterTextInst::GetTextHeight(void) const
{
    return mfTextHeight;
}

// Sets the textHeight
void                  AptCharacterTextInst::SetTextHeight(float_t newTextHeight)
{
    mfTextHeight = (newTextHeight);
}

// Returns the length
float_t              AptCharacterTextInst::GetLength(void) const
{
    return mfLength;
}

// Sets the length
void                  AptCharacterTextInst::SetLength(float_t newLength)
{
    mfLength = (newLength);
}

// Returns the const bound values
const AptRect        &AptCharacterTextInst::GetBoundsConst(void) const
{
    return GetRenderItemDynamicText()->GetBoundsConst();
}

// Returns the bound values
AptRect              &AptCharacterTextInst::GetBoundsWritable(void)
{
    return GetRenderItemDynamicTextWritable()->GetBoundsWritable();
}

// Sets the bound values
void                  AptCharacterTextInst::SetBounds(const AptRect &newBounds)
{
    GetRenderItemDynamicTextWritable()->SetBounds(newBounds);
}

// Returns the font size
float_t                 AptCharacterTextInst::GetFontSize(void) const
{
    return GetRenderItemDynamicText()->GetFontSize();
}

// Sets the font size
void                  AptCharacterTextInst::SetFontSize(float_t newFontSize)
{
    GetRenderItemDynamicTextWritable()->SetFontSize(newFontSize);
}

// Returns the font id
int32_t                   AptCharacterTextInst::GetFontID(void) const
{
    return GetRenderItemDynamicText()->GetFontID();
}

// Returns the const textFormat
const TextFormat *    AptCharacterTextInst::GetTextFormatConst(void) const
{
    return GetRenderItemDynamicText()->GetTextFormatConst();
}

// Returns the textFormat
TextFormat *          AptCharacterTextInst::GetTextFormatWritable(void)
{
    return GetRenderItemDynamicTextWritable()->GetTextFormatWritable();
}

// Sets the textFormat
void                  AptCharacterTextInst::SetTextFormat(TextFormat * pNewFormat)
{
    GetRenderItemDynamicTextWritable()->SetTextFormat(pNewFormat);
}

// Clears the flag from the textField state flags
void                  AptCharacterTextInst::ClearStateFlags(uint32_t uFlags)
{
    GetRenderItemDynamicTextWritable()->ClearStateFlags(uFlags);
}

// Sets the flag in the textField state flags
void                  AptCharacterTextInst::SetStateFlags(uint32_t uFlags)
{
    GetRenderItemDynamicTextWritable()->SetStateFlags(uFlags);
}

// Returns textField state flags
uint32_t              AptCharacterTextInst::GetStateFlags(void) const
{
    return GetRenderItemDynamicText()->GetStateFlags();
}

// Returns flag if this was created dynamically or not
bool                  AptCharacterTextInst::GetCreatedDynamic(void) const
{
    return GetRenderItemDynamicText()->GetCreatedDynamic();
}

// Sets if this was created dynamically or not
void                  AptCharacterTextInst::SetCreatedDynamic(bool newValue)
{
    GetRenderItemDynamicTextWritable()->SetCreatedDynamic(newValue);
}

// Returns is this draws border
bool                  AptCharacterTextInst::GetDrawsBorder(void) const
{
    return GetRenderItemDynamicText()->GetDrawsBorder();
}

// Sets if this should draw a border
void                  AptCharacterTextInst::SetDrawsBorder(bool bDrawsBorder)
{
    GetRenderItemDynamicTextWritable()->SetDrawsBorder(bDrawsBorder);
}

// Returns if this draws a background color
bool                  AptCharacterTextInst::GetDrawsBackground(void) const
{
    return GetRenderItemDynamicText()->GetDrawsBackground();
}

// Sets if this should draw a background
void                  AptCharacterTextInst::SetDrawsBackground(bool bDrawsBackground)
{
    GetRenderItemDynamicTextWritable()->SetDrawsBackground(bDrawsBackground);
}

// Returns if this has MouseWheelEnabled
bool                  AptCharacterTextInst::GetMouseWheelEnabled(void) const
{
    return GetRenderItemDynamicText()->GetMouseWheelEnabled();
}

// Sets if this has MouseWheelEnabled
void                  AptCharacterTextInst::SetMouseWheelEnabled(bool newValue)
{
    GetRenderItemDynamicTextWritable()->SetMouseWheelEnabled(newValue);
}

// Returns if this has WordWrap enabled
bool                  AptCharacterTextInst::GetWordWrap(void) const
{
    return GetRenderItemDynamicText()->GetWordWrap();
}

// Sets if this has WordWrap enabled
void                  AptCharacterTextInst::SetWordWrap(bool newValue)
{
    GetRenderItemDynamicTextWritable()->SetWordWrap(newValue);
}

// Returns if this has Multiline enabled
bool                  AptCharacterTextInst::GetMultiline(void) const
{
    return GetRenderItemDynamicText()->GetMultiline();
}

// Sets if this has Multiline enabled
void                  AptCharacterTextInst::SetMultiline(bool newValue)
{
    GetRenderItemDynamicTextWritable()->SetMultiline(newValue);
}

// Gets leading space value
int AptCharacterTextInst::GetLeading() const
{
    return GetRenderItemDynamicText()->GetLeading();
}

// Sets leading space value
void AptCharacterTextInst::SetLeading(const int leading)
{
    GetRenderItemDynamicTextWritable()->SetLeading(leading);
}

