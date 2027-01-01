// (c) 2005 Electronic Arts Inc.

#ifndef _AptCharacterInst_h
#define _AptCharacterInst_h

#include "AptRenderItem.h"
#include "Display/AptDisplayList.h"
#include "_AptValue.h"
#include "AptCharacter/AptCharacter.h"

class AptRenderItem;
class AptRenderItemSprite;
class AptRenderItemDynamicText;
class AptRenderItemStaticText;
class AptRenderItemMorph;
class AptRenderItemButton;
class AptRenderItemAnimation;
class AptRenderItemShape;
class AptRenderItemCustomControl;

class AptCharacterInst{
public:

    static AptCharacterInst * CreateCharacterInst(AptCharacter *pCharacter);
    void                      CopyRenderDataFrom(const AptCharacterInst * pModel);
    void                      MoveRenderDataFrom(const AptCharacterInst * pModel);

    AptCharacterType GetCharacterType(void) const
    {
        return (AptCharacterType) mnCharInstType;
    }

    // Simple and repetitive functions that return true if the object is of the specified type.

    bool IsSpriteInst(void) const
    {
        return GetCharacterType() == AptCharacterType_Sprite || GetCharacterType() == AptCharacterType_CustomControl;
    }
    bool IsSpriteInstBase(void) const
    {
        return GetCharacterType() == AptCharacterType_Sprite || GetCharacterType() == AptCharacterType_Animation;
    }
    bool IsAnimationInst(void) const
    {
        return GetCharacterType() == AptCharacterType_Animation;
    }
    bool IsButtonInst(void) const
    {
        return GetCharacterType() == AptCharacterType_Button;
    }
    bool IsDynamicTextInst(void) const
    {
        return GetCharacterType() == AptCharacterType_Text;
    }
    bool IsStaticTextInst(void) const
    {
        return GetCharacterType() == AptCharacterType_StaticText;
    }
    bool IsMorphInst(void) const
    {
        return GetCharacterType() == AptCharacterType_Morph;
    }
    bool IsShapeInst(void) const
    {
        return GetCharacterType() == AptCharacterType_Shape;
    }
    bool IsLevelInst(void) const
    {
        return GetCharacterType() == AptCharacterType_Level;
    }
    bool IsCustomControlInst(void) const
    {
        return GetCharacterType() == AptCharacterType_CustomControl;
    }

    // Update Item Functions
    AptNativeHash * GetNativeHash(void) const
    {
        return mpNativeHash;
    }
    bool            ContainsNativeHash(void) const;
    APT_INLINE void DestroyGCPointers(void);
    void            RegisterReferences(void) const;

    // Render Item Functions

    APT_INLINE const AptMatrix    *GetPositionMatrixConst(void)const;
    APT_INLINE const AptCXForm    *GetColorMatrixConst(void)   const;
    APT_INLINE int32_t             GetClipDepth(void)          const;

    APT_INLINE AptMatrix          *GetPositionMatrixWritable(void);
    APT_INLINE AptCXForm          *GetColorMatrixWritable(void);
    APT_INLINE void                SetClipDepth(int32_t nDepth);

    // Informational / Status Functions
    APT_INLINE AptCharacterInst            *GetCharacterInst(void)
    {
        return this;
    }
    APT_INLINE AptCharacterSpriteInst      *GetSpriteInst(void)
    {
        APT_ASSERT(IsSpriteInst());
        return (AptCharacterSpriteInst *)    this;
    }
    APT_INLINE AptCharacterSpriteInstBase  *GetSpriteInstBase(void)
    {
        APT_ASSERT(IsSpriteInstBase());
        return (AptCharacterSpriteInstBase *)this;
    }
    APT_INLINE AptCharacterTextInst        *GetDynamicTextInst(void)
    {
        APT_ASSERT(IsDynamicTextInst());
        return (AptCharacterTextInst *)      this;
    }
    APT_INLINE AptCharacterStaticTextInst  *GetStaticTextInst(void)
    {
        APT_ASSERT(IsStaticTextInst());
        return (AptCharacterStaticTextInst *)this;
    }
    APT_INLINE AptCharacterMorphInst       *GetMorphInst(void)
    {
        APT_ASSERT(IsMorphInst());
        return (AptCharacterMorphInst *)     this;
    }
    APT_INLINE AptCharacterButtonInst      *GetButtonInst(void)
    {
        APT_ASSERT(IsButtonInst());
        return (AptCharacterButtonInst *)    this;
    }
    APT_INLINE AptCharacterAnimationInst   *GetAnimationInst(void)
    {
        APT_ASSERT(IsAnimationInst());
        return (AptCharacterAnimationInst *) this;
    }
    APT_INLINE AptCharacterShapeInst       *GetShapeInst(void)
    {
        APT_ASSERT(IsShapeInst());
        return (AptCharacterShapeInst *)     this;
    }
    APT_INLINE AptCharacterLevelInst       *GetLevelInst(void)
    {
        APT_ASSERT(IsLevelInst());
        return (AptCharacterLevelInst *)     this;
    }

    //
    // Getters. *const*, accessible by all.

    APT_INLINE AptCharacter*        GetCharacterWritable(void);
    APT_INLINE const AptCharacter*  GetCharacterConst(void) const;

    APT_INLINE int32_t              GetDepth(void)          const;
    APT_INLINE bool                 GetIsMask(void)         const;
    APT_INLINE bool                 GetHasMask(void)        const;
    APT_INLINE bool                 GetIsVisible(void)      const;

    APT_INLINE void                 SetDepth(int32_t newDepth);
    APT_INLINE void                 SetCharacter(AptCharacter * pCharacter);
    APT_INLINE void                 SetIsMask(bool bIsMask, AptMatrix *pMatrix);
    APT_INLINE void                 SetHasMask(bool bNewState, AptRenderItem *pMask);
    APT_INLINE void                 SetIsVisible(bool bNewState);

    // Default implementation provides access to this object's members. derived classes should override these
    // to provide access to their members if they have any. Those should still call these when done.
    const char *    GetCustomRenderData(void) const;
    void               SetCustomRenderData(const char * pNewValue);

    AptRenderItem  *mpRenderItem;

    explicit AptCharacterInst(AptCharacter *pCharacter);
    virtual ~AptCharacterInst(void);

    APT_INLINE const AptRenderItem  *GetRenderItem(void)            const;
    AptRenderItem        *GetRenderItemWritable(void);
    void                 SetRenderItem(AptRenderItem * pItem);

    // Sets native has to pNativeHash
    void SetNativeHash(AptNativeHash * pNativeHash)
    {
        mpNativeHash = pNativeHash;
    }
protected:

    // Render Items are hidden to keep us encapsulated.

    APT_INLINE const AptRenderItemSprite     *GetRenderItemSprite(void)      const;
    APT_INLINE const AptRenderItemDynamicText*GetRenderItemDynamicText(void) const;
    APT_INLINE const AptRenderItemStaticText *GetRenderItemStaticText(void)  const;
    APT_INLINE const AptRenderItemMorph      *GetRenderItemMorph(void)       const;
    APT_INLINE const AptRenderItemButton     *GetRenderItemButton(void)      const;
    APT_INLINE const AptRenderItemAnimation  *GetRenderItemAnimation(void)   const;
    APT_INLINE const AptRenderItemShape      *GetRenderItemShape(void)       const;
    APT_INLINE const AptRenderItemCustomControl *GetRenderItemCustomControl(void) const;

    APT_INLINE AptRenderItemSprite           *GetRenderItemSpriteWritable(void);
    APT_INLINE AptRenderItemDynamicText      *GetRenderItemDynamicTextWritable(void);
    APT_INLINE AptRenderItemStaticText       *GetRenderItemStaticTextWritable(void);
    APT_INLINE AptRenderItemMorph            *GetRenderItemMorphWritable(void);
    APT_INLINE AptRenderItemButton           *GetRenderItemButtonWritable(void);
    APT_INLINE AptRenderItemAnimation        *GetRenderItemAnimationWritable(void);
    APT_INLINE AptRenderItemShape            *GetRenderItemShapeWritable(void);
    APT_INLINE AptRenderItemCustomControl    *GetRenderItemCustomControlWritable(void);

    AptCharacterType mnCharInstType:6;

    AptNativeHash   *mpNativeHash;
};

class AptCharacterButtonInst : public AptCharacterInst
{
public:

    explicit AptCharacterButtonInst(AptCharacter *pCharacter);

    virtual void    PreDestroy(void);

    void UpdateObjectMethods(const AptNativeString * pVar, AptCIH *pCIH, int32_t bRemove = 0);

    AptCharacterButtonRecordState   mnState;
    AptDisplayList                  mDisplayList;

    APT_NEW_DELETE_OPERATORS
};

class AptCharacterShapeInst : public AptCharacterInst
{
public:

    explicit AptCharacterShapeInst(AptCharacter *pCharacter) :
        AptCharacterInst(pCharacter)
    {
    }

    APT_NEW_DELETE_OPERATORS
};

class AptCharacterStaticTextInst : public AptCharacterInst
{
public:
    explicit AptCharacterStaticTextInst(AptCharacter *pCharacter) :
        AptCharacterInst(pCharacter)
    {
    }

    APT_NEW_DELETE_OPERATORS
};

class AptCharacterMorphInst : public AptCharacterInst
{
public:
    explicit AptCharacterMorphInst(AptCharacter *pCharacter) :
        AptCharacterInst(pCharacter)
    {
    }

    APT_INLINE void SetRatio(float fRatio);

    APT_NEW_DELETE_OPERATORS
};

class AptCharacterSpriteInstBase : public AptCharacterInst
{
public:
    explicit AptCharacterSpriteInstBase(AptCharacter *pCharacter);

    int32_t         mnFrame;
    int32_t         mnObjectClipActions : 24;
    uint32_t        mbJustLoaded : 1;
    uint32_t        mbIsPlaying : 1;
    uint32_t        mnIsCustomControl : 2;       // CustomControlState

    AptEventActionSet * mpClipActions;
    AptDisplayList      mDisplayList;
    int32_t             mnGotoAnded;                 // flag used to check frame number validity on this CharInst

    virtual ~AptCharacterSpriteInstBase(void);

    virtual void    PreDestroy(void);

    // Set the event in the ClipActions
    APT_INLINE void SetClipAction(int32_t nEvent)
    {
        mnObjectClipActions |= nEvent;
    }
    // Removes the event from the ClipActions
    APT_INLINE void RemoveClipAction(int32_t nEvent)
    {
        mnObjectClipActions &= ~nEvent;
    }
    // Checks if the event is part of the ClipActions
    APT_INLINE int32_t HasClipAction(int32_t nEvent)
    {
        return (mnObjectClipActions & nEvent);
    }

    bool GetCreatedDynamic(void) const;
    void SetCreatedDynamic(bool bNewValue);

    enum CustomControlState
    {
        CustomControlState_Unknown = 0,
        CustomControlState_IsCustomControl = 1,
        CustomControlState_IsNotCustomControl = 2
    };
private:
    AptCharacterSpriteInstBase(const AptCharacterSpriteInstBase&);
    AptCharacterSpriteInstBase& operator=(const AptCharacterSpriteInstBase&);
};

class AptCharacterSpriteInst : public AptCharacterSpriteInstBase
{
public:
    explicit AptCharacterSpriteInst(AptCharacter *pCharacter) :
        AptCharacterSpriteInstBase(pCharacter)
    {
    }

   // returns the name of the object where the movie clip was dropped.
    APT_INLINE const AptNativeString & GetDropTarget() const
    {
        return mszDropTarget;
    }

    // Sets a new drop target for the object
    APT_INLINE void SetDropTarget(const AptNativeString & newTarget)
    {
        mszDropTarget = newTarget;
    }

    APT_NEW_DELETE_OPERATORS

private:
    // Drag and drop is only applicable to movie clips and not to any AptCIH so we define this here to save memory
    AptNativeString         mszDropTarget;      // to hold the dropped target symbol name when drag 'n dropping
};

class AptCharacterAnimationInst : public AptCharacterSpriteInstBase
{
public:
    explicit AptCharacterAnimationInst(AptCharacter *pCharacter, AptFilePtr file);

    virtual ~AptCharacterAnimationInst(void);

    uint32_t    mnLeftoverTime;
    AptFilePtr  mpFile;

public:
    int32_t         GetSwfVersion(void);
    virtual void    PreDestroy(void);

private:

    APT_NEW_DELETE_OPERATORS
};

struct TextFormat; // Forward declaration.

// this structure is moved after AptCharacter as
// it needs to refer to the destructor of one of its members i.e. pCharacter
class AptCharacterTextInst : public AptCharacterInst
{
public:

    explicit AptCharacterTextInst(AptCharacter *pCharacter);

    APT_INLINE const AptNativeString &GetTextValueConst(void) const;
    APT_INLINE AptNativeString       &GetTextValueWritable(void);
    APT_INLINE void                  SetTextValue(const AptNativeString & newValue);

    APT_INLINE const AptNativeString &GetVarValueConst(void) const;
    APT_INLINE AptNativeString       &GetVarValueWritable(void);
    APT_INLINE void                  SetVarValue(const AptNativeString & newValue);

    APT_INLINE AptAssetString        GetZID(void) const;
    APT_INLINE void                  SetZID(const AptAssetString& newValue);

    APT_INLINE uint32_t              GetTextColor(void) const;
    APT_INLINE void                  SetTextColor(uint32_t newTextColor);

    APT_INLINE uint32_t              GetMaxScroll(void) const;
    APT_INLINE void                  SetMaxScroll(uint32_t maxScroll);

    APT_INLINE uint32_t              GetScroll(void) const;
    APT_INLINE void                  SetScroll(uint32_t newScroll);

    APT_INLINE uint32_t              GetBackgroundColor(void) const;
    APT_INLINE void                  SetBackgroundColor(uint32_t newBackgroundColor);

    APT_INLINE uint32_t              GetBorderColor(void) const;
    APT_INLINE void                  SetBorderColor(uint32_t newBackgroundColor);

    APT_INLINE AptStringAlignment    GetBoxAlignment(void) const;
    APT_INLINE void                  SetBoxAlignment(AptStringAlignment newBoxAlignment);

    APT_INLINE AptStringAlignment    GetAlignment(void) const;
    APT_INLINE void                  SetAlignment(AptStringAlignment newAlignment);

    APT_INLINE float_t               GetTextWidth(void) const;
    APT_INLINE void                  SetTextWidth(float_t newTextWidth);
    APT_INLINE float_t               GetTextHeight(void) const;
    APT_INLINE void                  SetTextHeight(float_t newTextHeight);

    APT_INLINE float_t               GetLength(void) const;
    APT_INLINE void                  SetLength(float_t newLength);

    APT_INLINE const AptRect        &GetBoundsConst(void) const;
    APT_INLINE AptRect              &GetBoundsWritable(void);
    APT_INLINE void                  SetBounds(const AptRect &newBounds);

    APT_INLINE float_t               GetFontSize(void) const;
    APT_INLINE void                  SetFontSize(float_t newFontSize);

    APT_INLINE int32_t               GetFontID(void) const;

    APT_INLINE const TextFormat *    GetTextFormatConst(void) const;
    APT_INLINE TextFormat *          GetTextFormatWritable(void);
    APT_INLINE void                  SetTextFormat(TextFormat * pNewFormat);

    APT_INLINE void                  ClearStateFlags(uint32_t uFlags);
    APT_INLINE void                  SetStateFlags(uint32_t uFlags);
    APT_INLINE uint32_t              GetStateFlags(void) const;

    APT_INLINE bool                  GetCreatedDynamic(void) const;
    APT_INLINE void                  SetCreatedDynamic(bool newValue);

    APT_INLINE bool                  GetDrawsBorder(void) const;
    APT_INLINE void                  SetDrawsBorder(bool bDrawsBorder);

    APT_INLINE bool                  GetDrawsBackground(void) const;
    APT_INLINE void                  SetDrawsBackground(bool bDrawsBackground);

    APT_INLINE bool                  GetMouseWheelEnabled(void) const;
    APT_INLINE void                  SetMouseWheelEnabled(bool newValue);

    APT_INLINE bool                  GetWordWrap() const;
    APT_INLINE void                  SetWordWrap(bool bEnable);

    APT_INLINE bool                  GetMultiline() const;
    APT_INLINE void                  SetMultiline(bool bEnable);

    APT_INLINE int                   GetLeading() const;
    APT_INLINE void                  SetLeading(const int leading);

    virtual ~AptCharacterTextInst(void);

    void    SetText(AptCIH * const pParent);
    void    UpdateText(AptCIH * const pParent);

    APT_NEW_DELETE_OPERATORS

private:

    // Dynamically generated properties, -- moved to character inst.

    int32_t             mnMaxScroll;         // Cached Property.
    float_t             mfTextWidth;         // Cached Property.
    float_t             mfTextHeight;        // Cached Property.
    float_t             mfLength;            // Cached Property.  (Why is this a float_t).
};

class AptCharacterLevelInst : public AptCharacterInst
{
public:
    explicit AptCharacterLevelInst(AptCharacter *pCharacter) :
        AptCharacterInst(pCharacter)
    {
    }

    APT_NEW_DELETE_OPERATORS
};

#endif
