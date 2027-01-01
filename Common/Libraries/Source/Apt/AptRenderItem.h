// (c) 2005 Electronic Arts Inc.

// A render item holds what is needed to draw a character instance: position, colour, depth, mask
// and, for text fields and custom controls, their own data. The instances own the items, and
// AptDisplayList::render draws them.

#ifndef _AptRenderItem_h
#define _AptRenderItem_h

#include "_Apt.h"
#include "Apt.h" // For DataTypes.
#include "AptCharacter/AptCharacter.h"

struct AptCharacter;
struct AptRenderingContext;

class AptRenderItem
{
public:
    // Creates the item that fits to the type of the character. Without a character it is the item of a level.
    static AptRenderItem *  CreateItem(AptCharacter * pCharacter);

    AptCharacterType GetCharacterType() const
    {
        return (AptCharacterType) meCharacterType;
    }

    APT_INLINE int32_t GetClipDepth()  const
    {
        return mnClipDepth;
    }

    APT_INLINE void SetClipDepth(int32_t newClipDepth)
    {
        APT_ASSERT(newClipDepth <= 0x7fff);
        mnClipDepth = static_cast<int16_t>(newClipDepth);
    }

    // returns the Character inside this item.
    APT_INLINE const AptCharacter* GetCharacterConst()  const
    {
        return mpCharacter;
    }

    APT_INLINE AptCharacter*  GetCharacterWritable()
    {
        return mpCharacter;
    }

    // Set a new character for the item.
    void SetCharacter(AptCharacter * pCharacter)
    {
        mpCharacter = pCharacter;
    }

    // returns the position / translation matrix info of the item.
    APT_INLINE const AptMatrix * GetPositionMatrixConst() const;
    AptMatrix * GetPositionMatrixWritable();

    // returns the matrix of everything above the item if it is a mask.
    APT_INLINE const AptMatrix * GetMaskPositionMatrixConst() const
    {
        return mpMaskPositionMatrix;
    }

    // returns the color matrix of the item.
    APT_INLINE const AptCXForm * GetColorMatrixConst()    const;
    AptCXForm * GetColorMatrixWritable();

    // returns the depth of the current item.
    APT_INLINE int32_t GetDepth()          const
    {
        return mnDepth;
    }

    APT_INLINE void SetDepth(int32_t newDepth)
    {
        APT_ASSERT(newDepth <= 0x7fff);
        mnDepth = static_cast<int16_t>(newDepth);
    }

    // returns true if this item is a mask.
    APT_INLINE bool GetIsMask()         const
    {
        return mbIsMask;
    }

    // Makes the item a mask, or ends that.
    void SetIsMask(bool bIsMask, AptMatrix *pMatrix);

    // returns true if the item has a mask dynamically applied.
    APT_INLINE bool GetHasMask()        const
    {
        return mpMask != NULL;
    }

    // sets whether the current item has a dynamic mask applied.
    void SetHasMask(bool newState, AptRenderItem *pMask);

    // returns true if the item is visible.
    APT_INLINE bool GetIsVisible()      const
    {
        return mbIsVisible;
    }

    void SetIsVisible(bool newState)
    {
        mbIsVisible = newState;
    }

    // True if the pCharacter was allocated dynamically.
    bool GetCreatedDynamic() const
    {
        return mbCreatedDynamic;
    }

    void SetCreatedDynamic(bool newValue)
    {
        mbCreatedDynamic = newValue;
    }

    // The instance and the items that use this item as a mask hold references.
    void AddReference()
    {
        mnReferenceCount++;
    }

    void ReleaseReference()
    {
        APT_ASSERT(mnReferenceCount > 0);
        if (--mnReferenceCount == 0)
        {
            delete this;
        }
    }

    // Applies the position and the colour of the item to everything that is drawn until PopRenderData.
    void            PushRenderData(AptRenderingContext *pRenderingContext) const;

    // Applies what is above a mask in the movie, as masks are drawn from another place of the tree.
    void            PushRenderDataAbsolute(AptRenderingContext *pRenderingContext) const;
    void            PopRenderData(AptRenderingContext *pRenderingContext) const;

    virtual void    Render(AptRenderingContext *pRenderingContext, AptMaskRenderOperation eMaskOperation, int32_t nMaskDepth, const AptCIH *pCIH) const;

    void            CopyRenderDataFrom(const AptRenderItem * pModel);

protected:
    AptRenderItem(AptCharacter * pCharacter, AptCharacterType eType);

    virtual ~AptRenderItem();

    AptCharacter       *mpCharacter;

private:
    void SetMaskMatrix(const AptMatrix *pMatrix);

    AptMatrix *         mpPositionMatrix;       // NULL as long as it is the identity matrix
    AptCXForm *         mpColorMatrix;          // NULL as long as it changes nothing
    AptMatrix *         mpMaskPositionMatrix;

    int16_t             mnDepth;
    int16_t             mnClipDepth;

    bool                mbIsVisible;
    bool                mbIsMask;               // Can only mask one random object.
    bool                mbCreatedDynamic;
    uint8_t             meCharacterType;

    AptRenderItem *     mpMask;
    int32_t             mnReferenceCount;

    // don't copy
    AptRenderItem(const AptRenderItem&);
    AptRenderItem& operator=(const AptRenderItem& r);
};

class AptRenderItemLevel: public AptRenderItem
{
public:
    APT_NEW_DELETE_OPERATORS

    AptRenderItemLevel() : AptRenderItem(NULL, AptCharacterType_Level) {}
};

class AptRenderItemSprite: public AptRenderItem
{
public:
    APT_NEW_DELETE_OPERATORS

    explicit AptRenderItemSprite(AptCharacter * pCharacter, AptCharacterType eType = AptCharacterType_Sprite) : AptRenderItem(pCharacter, eType) {}
};

class AptRenderItemAnimation: public AptRenderItemSprite
{
public:
    APT_NEW_DELETE_OPERATORS

    explicit AptRenderItemAnimation(AptCharacter * pCharacter) : AptRenderItemSprite(pCharacter, AptCharacterType_Animation) {}
};

class AptRenderItemButton: public AptRenderItemSprite
{
public:
    APT_NEW_DELETE_OPERATORS

    explicit AptRenderItemButton(AptCharacter * pCharacter) : AptRenderItemSprite(pCharacter, AptCharacterType_Button) {}
};

// A movie clip with a member _type. The game draws it instead of the rectangle inside the clip.
class AptRenderItemCustomControl: public AptRenderItemSprite
{
public:
    APT_NEW_DELETE_OPERATORS

    explicit AptRenderItemCustomControl(AptRenderItemSprite * pSprite);

    virtual void Render(AptRenderingContext *pRenderingContext, AptMaskRenderOperation eMaskOperation, int32_t nMaskDepth, const AptCIH *pCIH) const;

    void SetCustomPropertiesStr(const AptNativeString & szProperties)
    {
        m_szProperties = szProperties;
    }

    void SetTypeStr(const AptNativeString & szType)
    {
        m_szType = szType;
    }

    void SetTargetStr(const AptNativeString & szTarget)
    {
        m_szTarget = szTarget;
    }

private:
    AptNativeString m_szType;
    AptNativeString m_szTarget;
    AptNativeString m_szProperties;
};

struct TextFormat; // Forward declaration.

class AptRenderItemDynamicText: public AptRenderItem{
public:
    APT_NEW_DELETE_OPERATORS
    explicit AptRenderItemDynamicText(AptCharacter * pCharacter);
    virtual ~AptRenderItemDynamicText();

    virtual void Render(AptRenderingContext *pRenderingContext, AptMaskRenderOperation eMaskOperation, int32_t nMaskDepth, const AptCIH *pCIH) const;

    const AptNativeString     &GetTextValueConst() const
    {
        return mTextValue;
    }

    AptNativeString           &GetTextValueWritable()
    {
        return mTextValue;
    }

    void                       SetTextValue(const AptNativeString & newValue)
    {
        mTextValue = newValue;
    }

    const AptNativeString     &GetVarValueConst() const
    {
        return mVarValue;
    }

    AptNativeString           &GetVarValueWritable()
    {
        return mVarValue;
    }
    void                      SetVarValue(const AptNativeString & newValue)
    {
        mVarValue = newValue;
    }

    // The string the game allocated for this text field, AptCIH::sEmptyAssetString for an empty one.
    AptAssetString        GetZID() const
    {
        return mzString;
    }

    void                  SetZID(AptAssetString newValue) ;
    uint32_t              GetTextColor() const
    {
        return mnColour;
    }

    void                  SetTextColor(uint32_t newTextColor)
    {
        mnColour = (newTextColor);
    }

    uint32_t              GetScroll() const
    {
        return mnScroll;
    }

    void                  SetScroll(uint32_t newScroll)
    {
        mnScroll = (newScroll);
    }

    uint32_t              GetBackgroundColor() const
    {
        return mnBackColor | 0xFF000000;
    }

    void                  SetBackgroundColor(uint32_t newBackgroundColor)
    {
        mnBackColor = (newBackgroundColor);
    }

    uint32_t              GetBorderColor() const
    {
        return mnBorderColor | 0xFF000000;
    }

    void                  SetBorderColor(uint32_t newBackgroundColor)
    {
        mnBorderColor = (newBackgroundColor);
    }

    AptStringAlignment    GetBoxAlignment() const
    {
        return meBoxAlignment;
    }

    void                  SetBoxAlignment(AptStringAlignment newBoxAlignment)
    {
        meBoxAlignment = (newBoxAlignment);
    }

    AptStringAlignment    GetAlignment() const
    {
        return meAlignment;
    }

    void                  SetAlignment(AptStringAlignment newAlignment)
    {
        meAlignment = (newAlignment);
    }

    const AptRect        &GetBoundsConst() const
    {
        return mrBounds;
    }

    AptRect              &GetBoundsWritable()
    {
        return mrBounds;
    }

    void                  SetBounds(const AptRect &newBounds)
    {
        mrBounds = (newBounds);
    }

    float                 GetFontSize() const
    {
        return mfFontSize;
    }

    void                  SetFontSize(float newFontSize)
    {
        mfFontSize = (newFontSize);
    }

    int                   GetFontID() const
    {
        return mnFontID;
    }

    const TextFormat *    GetTextFormatConst() const
    {
        return mpMyTextFormat;
    }

    TextFormat *          GetTextFormatWritable()
    {
        return mpMyTextFormat;
    }

    void                  SetTextFormat(TextFormat * pNewFormat);

    void                  ClearStateFlags(uint32_t uFlags)
    {
        meFlags &= ~(uFlags);
    }

    void                  SetStateFlags(uint32_t uFlags)
    {
        meFlags |= (uFlags);
    }

    uint32_t              GetStateFlags() const
    {
        return meFlags;
    }

    bool                  GetDrawsBorder() const
    {
        return mbBorder;
    }

    void                  SetDrawsBorder(bool bDrawsBorder)
    {
        mbBorder = (bDrawsBorder);
    }

    bool                  GetDrawsBackground() const
    {
        return mbBackground;
    }

    void                  SetDrawsBackground(bool bDrawsBackground)
    {
        mbBackground = (bDrawsBackground);
    }

    bool                  GetMouseWheelEnabled() const
    {
        return mbMouseWheelEnabled;
    }

    void                  SetMouseWheelEnabled(bool newValue)
    {
        mbMouseWheelEnabled = (newValue);
    }

    bool                  GetWordWrap() const
    {
        return mbWordWrap;
    }

    void                  SetWordWrap(bool bEnable)
    {
        mbWordWrap = bEnable;
    }

    bool                  GetMultiline() const
    {
        return mbMultiline;
    }

    void                  SetMultiline(bool bEnable)
    {
        mbMultiline = bEnable;
    }

    APT_INLINE int GetLeading() const
    {
        return mnLeading;
    }

    APT_INLINE void  SetLeading(int leading)
    {
        mnLeading = leading;
    }

protected:
    AptNativeString     mTextValue;
    AptNativeString     mVarValue;
    AptAssetString      mzString;
    uint32_t            mnColour;
    int32_t             mnScroll;

    uint32_t            mnBackColor:24;
    uint32_t            mbBackground:1;

    AptStringAlignment  meAlignment:4;       // We need to start keeping a local copy since we can update this now

    uint32_t            mnBorderColor:24;
    uint32_t            mbBorder:1;
    uint32_t            mbMouseWheelEnabled:1;   // added support for TextMouseWheel
    AptStringAlignment  meBoxAlignment:4;
    uint32_t            mbWordWrap:1;
    uint32_t            mbMultiline:1;

    AptRect             mrBounds;
    float               mfFontSize;          // We need to start keeping a local copy since we can update this now
    int32_t             mnFontID;            // We need to start keeping a local copy since we can update this now
    TextFormat *        mpMyTextFormat;
    uint32_t            meFlags;
    int                 mnLeading;

private:
    // don't copy
    AptRenderItemDynamicText(const AptRenderItemDynamicText&);
    AptRenderItemDynamicText& operator=(const AptRenderItemDynamicText&);
};

class AptRenderItemStaticText: public AptRenderItem
{
public:
    APT_NEW_DELETE_OPERATORS

    explicit AptRenderItemStaticText(AptCharacter * pCharacter) : AptRenderItem(pCharacter, AptCharacterType_StaticText) {}

    virtual void Render(AptRenderingContext *pRenderingContext, AptMaskRenderOperation eMaskOperation, int32_t nMaskDepth, const AptCIH *pCIH) const;
};

class AptRenderItemMorph: public AptRenderItem
{
public:
    APT_NEW_DELETE_OPERATORS

    explicit AptRenderItemMorph(AptCharacter * pCharacter) : AptRenderItem(pCharacter, AptCharacterType_Morph), fRatio(1.f) {}

    virtual void Render(AptRenderingContext *pRenderingContext, AptMaskRenderOperation eMaskOperation, int32_t nMaskDepth, const AptCIH *pCIH) const;

    void SetRatio(float fNewRatio)
    {
        fRatio = fNewRatio;
    }

private:
    float fRatio;
};

class AptRenderItemShape: public AptRenderItem
{
public:
    APT_NEW_DELETE_OPERATORS

    explicit AptRenderItemShape(AptCharacter * pCharacter) : AptRenderItem(pCharacter, AptCharacterType_Shape) {}

    virtual void Render(AptRenderingContext *pRenderingContext, AptMaskRenderOperation eMaskOperation, int32_t nMaskDepth, const AptCIH *pCIH) const;
};

#endif
