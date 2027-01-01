// (c) 2004 Electronic Arts Inc.

// Basically CIH objects are a window into the character inst for actionscript. Thus
// the CIH object is becoming a bridge from actionscript to the data in the inst object.
// at the moment this is not wholly enforced, but for future additions we are trying to
// go in this direction.
//
// Here's an overview of the system and how the objects interact.
//
// +--------+
// |        |              Apt CIH: Handle used by actionscript. A window into the inst data.
// | AptCIH |                  In the future all actionscript releated code should go here.
// |        |
// +---++---+
// ||
// ||
// \/
// +------------------+
// |                  |    Apt Character Instance: An instance of a Character contains all of the
// | AptCharacterInst |        data that is needed to maintain and render the characters. To make
// |                  |        things consistent, this should not care about actionscript, only
// +---++-------------+        about the character instance data, and how it is stored and modified.
// ||
// ||
// \/
// +---------------+
// |               |       Apt Render Item: Character inst data required to render the object.
// | AptRenderItem |           The character instance hides which data is actually stored where.
// |               |           Basically anything the renderer needs is actually hidden in this object.
// +---++----------+           Render items are designed to be very light, and functions that need
// ||
// ||
// \/
// +---------------+
// |               |       Apt Character: This is typically a library item. A prototype in essence.
// | AptCharacter  |           The character can be instantiated multiple places on a screen, each
// |               |           with their own instance data that contains the information about how
// +---------------+           the character is used in each case.

#ifndef __APTCIH_H__
#define __APTCIH_H__

#include "AptCharacterInst.h"       // Defines the AptCharacter inst that we include as a member of this object.

#define APT_USE_CIH_NATIVEFUNC_HELPER   1
// Created new #defines only for AptCIH NativeFunctions.
// if #define is not defined then use the same old macros
#define APT_CIH_NATIVE_MEMBER_FUNCTION(_class_,_name_) NATIVE_MEMBER_FUNCTION(_class_,_name_)
#define APT_CIH_NATIVE_MEMBER_FUNCTION_DISPATCH(_name_) NATIVE_MEMBER_FUNCTION_DISPATCH(_name_)
#define APT_CIH_NATIVE_MEMBER_FUNCTION_DESTROY(_name_) NATIVE_MEMBER_FUNCTION_DESTROY(_name_)

// The CIH pointer to the mask is stored in the hash table since it is infrequently used / accessed.
#define APTCIH_MASK_HASHNAME    ("#!MASKMASTER!#")
#define APTCIH_MASKEDITEM_HASHNAME    ("#!MASKSLAVE!#")

class AptCIH : public AptValueGC
{
public:
    APT_VALUE_GC_NEW_DELETE_OPERATORS

    enum AptCIHState
    {
        AptCIHState_Normal  = 0,     // Normal state of an AptCIH
        AptCIHState_Zombie  = 1,     // The AptCIH is being held onto so the file isn't unloaded
        AptCIHState_Deleted = 2,     // The APtCIH would have been zombied, but the ZombieVector was full
        AptCIHState_Unloaded= 3
    };

    // Public constructor

    explicit AptCIH( AptCharacter *pCharacter, AptCIH *_pParent) ;

    // Actionable CIH functions. These perform operations (not just get or set).
    void            Remove(const bool bDestroyGC);
    void            ClearCIH(const bool bDestroyGC);
    void            ForceCleanNativeHash();
    void            jumpToFrame(int nTargetFrame);
    uint32_t        tick();
    bool            queueClipEvents(int nEventFlags, AptInput input = gNullInput, int bQueuedClipEvent = true); // bQueuedClipEvent = false
    void            AssociateInstToClass() ;    // this associates any class related to this particular character
    void            link(void *pUserData);
    void            render(AptRenderingContext *pRenderingContext, AptMaskRenderOperation eMaskOperation, int nMaskDepth) const;
    void            EnsureStringAllocated(AptCIH *pParent) ;
    void            DeallocAssetStringRecursive();

    static uint32_t     GeneralisedProcess(AptCIH * pCIH, void * pVoid) ;
    static uint32_t     (*sCIHProcessCb) (AptCIH * pCIH, void * pVoid) ;
    static uint32_t     (*sCIHProcessCb1) (AptCIH * pCIH, void * pVoid) ;
    static uint32_t     (*sCIHProcessCb2) (AptCIH * pCIH, void * pVoid) ;

    static uint32_t     ProcessTextInst(AptCIH * pCIH, void * pVoid) ;
    static uint32_t     ProcessCustomControls(AptCIH * pCIH, void * pVoid) ;
    static uint32_t     ProcessMaskMatricies(AptCIH *pCIH, void *pVoid);
    // added following members for printing debugging information
    static uint32_t     ProcessTextInstPrint(AptCIH * pCIH, void * pVoid);
    static uint32_t     PrintMovieclipTree(AptCIH * pCIH, void * pVoid);
    static bool         bEarlyReturn;       // this is used inside GeneralisedProcess to decide if we want to early return for optimization
    static int32_t      nTreeDepth;         // this is used inside GeneralisedProcess to find at what tree depth we are. this is especially
                                            // used in debugging/printing functions.

    static uint32_t     (*sCIHButtonProcessCb) (AptCIH * pCIH, void * pVoid);
    static uint32_t     ProcessButtonState(AptCIH *pCIH, void *pVoid);
    void                gotoState(AptCharacterButtonRecordState nNewState);
    void                ClearDepends();
    void                ResetInitActions();

    // AptValue Overrides.  No point in making them inline... they are virtual, duh.
    virtual void            SetHasClass(int bHasClass);
    virtual bool            GetHasClass() const ;
    virtual void            DestroyGCPointers();
    virtual void            RegisterReferences();
    virtual void            PreDestroy();
    virtual AptNativeHash * GetNativeHashVirtual();
    virtual bool            ContainsNativeHashVirtual() const;
    virtual AptValue *      objectMemberLookup(AptValue * const pContext, const AptNativeString * const pName) const;
    virtual bool            objectMemberSet(AptValue * const pContext, const AptNativeString * const pName, AptValue * const pValue);

    virtual void            Release();

    // Getter and setter functions for internal values. Mainly inline'd.

    // returns the instance name of the CIH object.
    APT_INLINE const AptNativeString & GetInstanceName() const
    {
        return mMyName;
    }

    // Sets a new instance name for the object
    APT_INLINE void SetInstanceName(const AptNativeString & newName)
    {
        mMyName = newName;
    }

    // Setting to true signals this object as having been touched by actionscript.
    // This is very important knowledge when merging frame actions during a goto and X.
    APT_INLINE void SetASChanged(int bASChanged)
    {
        mbASChange = (bASChanged) ? 1 : 0;
    }

    // Setting to true signals this object as having been touched by actionscript.
    // This is very important knowledge when merging frame actions during a goto and X.
    APT_INLINE bool  GetASChanged() const
    {
        return mbASChange != 0;
    }

    // Just a flag that is set to true when in a constructor.
    // This is needed for .super stuff
    APT_INLINE bool IsInCtor() const
    {
        return mbInCtor ;
    }

    // Just a flag that is set to true when in a constructor.
    // This is needed for .super stuff
    APT_INLINE void SetInCtor(uint32_t bInCtor)
    {
        mbInCtor = bInCtor;
    }

    // Sets the status of this object as a zombie
    APT_INLINE void SetCIHState(AptCIHState eState)
    {
        mbCIHState = (0x3 & (int)eState);
    }

    // Gets the status of this object as a zombie
    APT_INLINE AptCIHState GetCIHState() const
    {
        return static_cast<AptCIHState>(mbCIHState);
    }

    // Increments the zombie count.
    APT_INLINE void IncZombieCount()
    {
        APT_ASSERT(mnZombieCounter < 65536);
        mnZombieCounter = mnZombieCounter + 1;
    }

    void        DecZombieCount(); // Not suitable for inlining.

    // returns the zombie count, which is modified with inc's and dec's.
    APT_INLINE int  GetZombieCount()
    {
        return mnZombieCounter;
    }

    APT_INLINE void                 SetEventHandler(int nEvent);
    APT_INLINE void                 RemoveEventHandler(int nEvent);

    int32_t                         HasEvent(int32_t nEvent);
    int32_t                         HasClipEvent(int32_t nEvent);
    int32_t                         HasEventMember(int32_t nEvent);
    APT_INLINE int                  HasMouseEvent();                   // Checks if this sprite has any AptEventActionFlag_MouseEvents events
    int                             FindAndSetEvents();

    APT_INLINE bool                             IsSpriteInst()      const;
    APT_INLINE bool                             IsSpriteInstBase()  const;
    APT_INLINE bool                             IsButtonInst()      const;
    APT_INLINE bool                             IsShapeInst()       const;
    APT_INLINE bool                             IsDynamicTextInst() const;
    APT_INLINE bool                             IsStaticTextInst()  const;
    APT_INLINE bool                             IsMorphInst()       const;
    APT_INLINE bool                             IsAnimationInst()   const;
    APT_INLINE bool                             IsLevelInst()       const;      // Level is a placeholder object, returns true when Update item is NULL
    APT_INLINE bool                             IsCustomControlInst() const;

    APT_INLINE bool                             IsNone() const;

    APT_INLINE const AptCharacterInst          *GetCharacterInst()     const;
    APT_INLINE const AptCharacterSpriteInst    *GetSpriteInst()        const;
    APT_INLINE const AptCharacterSpriteInstBase*GetSpriteInstBase()    const;
    APT_INLINE const AptCharacterTextInst      *GetDynamicTextInst()   const;
    APT_INLINE const AptCharacterStaticTextInst*GetStaticTextInst()    const;
    APT_INLINE const AptCharacterMorphInst     *GetMorphInst()         const;
    APT_INLINE const AptCharacterButtonInst    *GetButtonInst()        const;
    APT_INLINE const AptCharacterAnimationInst *GetAnimationInst()     const;
    APT_INLINE const AptCharacterShapeInst     *GetShapeInst()         const;

    APT_INLINE AptCharacterInst                *GetCharacterInst() ;
    APT_INLINE AptCharacterSpriteInst          *GetSpriteInst() ;
    APT_INLINE AptCharacterSpriteInstBase      *GetSpriteInstBase() ;
    APT_INLINE AptCharacterTextInst            *GetDynamicTextInst() ;
    APT_INLINE AptCharacterStaticTextInst      *GetStaticTextInst() ;
    APT_INLINE AptCharacterMorphInst           *GetMorphInst() ;
    APT_INLINE AptCharacterButtonInst          *GetButtonInst() ;
    APT_INLINE AptCharacterAnimationInst       *GetAnimationInst() ;
    APT_INLINE AptCharacterShapeInst           *GetShapeInst() ;

    APT_INLINE AptMatrix                       *GetPositionMatrixWritable() ;
    APT_INLINE const AptMatrix                 *GetPositionMatrixConst() const;
    APT_INLINE AptCXForm                       *GetColorMatrixWritable() ;
    APT_INLINE const AptCXForm                 *GetColorMatrixConst() const;

    void                                       SetProceduralProperty(AptProceduralProperty eProperty, float fValue, bool bASFlag = false);
    float                                      GetProceduralProperty(AptProceduralProperty eProperty) const;
    bool                                       GetVisible() const;
    void                                       SetVisible(bool bVisible);

    void                                       GetBoundingRect(AptRenderingContext *pRenderingContext, const AptMatrix * pCurrentTransform, AptRect *pRect) const;
    void                                       GetBoundingRect(AptRect *pRect) const;
    void                                       GetGlobalBoundingRect(AptRect *pRect) const;
    void                                       GetGlobalTranslation(float *pfX, float *pfY) const;

    APT_INLINE AptNativeHash *                 GetNativeHash() const;
    void                                       SetMask(AptCIH * pMask);
    AptCIH *                                   GetMask() const;
    APT_INLINE bool                            IsMask() const ;
    APT_INLINE bool                            HasMask() const ;

    APT_INLINE void                            SetIsMask(bool bNew, AptMatrix *pMatrix);
    APT_INLINE void                            SetHasMask(bool bNew, AptRenderItem *pMask);

    APT_INLINE int32_t                         GetDepth() const;
    APT_INLINE void                            SetDepth(uint32_t nDepth) ;
    void                                       SetCharacterInst(AptCharacterInst * pData, bool bMoveDataFromCurrent);

    // returns the next item in the display list
    APT_INLINE AptCIH                          *GetDisplayListNext() const
    {
        return mpNext;
    }
    // returns the previous item in the display list
    APT_INLINE AptCIH                          *GetDisplayListPrevious() const
    {
        return mpPrev;
    }

    APT_INLINE void SetInRemList(bool bInRemList)
    {
        APT_ASSERT(mpPrev == NULL && mpNext == NULL);
        mbInRemList = bInRemList;
    }

    APT_INLINE bool GetInRemList() const
    {
        return mbInRemList;
    }

    // returns the parent of the this.
    APT_INLINE AptCIH                          *GetDisplayListParent() const
    {
        return mpParent;
    }

    void                            ReplaceChild( AptCIH *pNew,  AptCIH *pOld);
    void                            ReplaceZombieChild( AptCIH *pNew,  AptCIH *pOld);
    AptCIH*                         InsertChild(  AptCIH *pSourceCIH, AptCharacter *pNew,  int     nDepth, AptNativeString *sInstanceName, AptValue * pInitObject);
    void                            RemoveChild(  AptCIH *pToRemove );
    void                            SwapChildrenDepths( AptCIH *p0, AptCIH *p1);
    AptDisplayListState            *GetDisplayListState();

    APT_INLINE void                 SetDisplayListNext(     AptCIH* pNew);
    APT_INLINE void                 SetDisplayListPrevious( AptCIH* pNew);
    APT_INLINE void                 SetDisplayListParent(   AptCIH* pNew);

    // Gets what frame this was created on.
    // This is needed for merging states and frame actions in goto and XXX calls.
    APT_INLINE int                  GetCreatedOnFrame() const
    {
        return mnCreatedOnFrame;
    }

    // Sets what frame this was created on.
    // This is needed for merging states and frame actions in goto and XXX calls.
    APT_INLINE void                 SetCreatedOnFrame(int newValue)
    {
        mnCreatedOnFrame = newValue;
    }

    // Utility / conversion Functions. These are calculated values, not directly stored values.

    static float        GetCosAngle(const AptMatrix * const matrix);
    static float        GetVectorLength(const AptMatrix * const matrix);
    int                 GetParentCount()                                const;    // Returns the depth based on the parent chain
    int                 GetDepthOfParentAt(int nLvl)                    const;    // Returns the level of the parent at the given depth
    bool                CheckIfHigher(const AptCIH *pTmp)               const;    // Checks if the passed in sprite is at a higher level
    bool                IsVisible()                                     const;    // Looks up the parent chain to see if this guy is visible
    bool                IsParent(AptCIH *pParentTmp)                    const;    // Checks if passed AptCIH is in parent chain
    bool                HasRenderData()                                 const;    // Checks if the CIH has any render/displayable data.
    AptCIH *            GetRootAnimation();                                       // Returns the level AptCIH this is in. Not const becuase it could return this object
    APT_INLINE bool     GetIsPlaying() const;
    void                SetIsPlaying(bool bFlag);
    void                SetDirtyState(bool bFlag, bool bTraverse);                // Sets the dirty state
    APT_INLINE bool     GetDirtyState()                                 const;    // Returns the dirty state

    APT_INLINE const AptCIH *GetFirstChild() const;
    bool                IsFirstChild() const;
    bool                IsDisplayListHead() const;
    void                MultParentMatrix(const AptCIH *pCur, AptMatrix &cur) const;

    // Debugger functions.

    // Native Functions (Actionsript accessable functions)
    NATIVE_MEMBER_FUNCTION_DECL(gotoAndStop);
    NATIVE_MEMBER_FUNCTION_DECL(gotoAndPlay);
    NATIVE_MEMBER_FUNCTION_DECL(prevFrame);
    NATIVE_MEMBER_FUNCTION_DECL(nextFrame);
    NATIVE_MEMBER_FUNCTION_DECL(stop);
    NATIVE_MEMBER_FUNCTION_DECL(play);
    NATIVE_MEMBER_FUNCTION_DECL(loadVariables);
    NATIVE_MEMBER_FUNCTION_DECL(attachMovie);
    NATIVE_MEMBER_FUNCTION_DECL(loadMovie);
    NATIVE_MEMBER_FUNCTION_DECL(unloadMovie);
    NATIVE_MEMBER_FUNCTION_DECL(duplicateMovieClip);
    NATIVE_MEMBER_FUNCTION_DECL(removeMovieClip);
    NATIVE_MEMBER_FUNCTION_DECL(createTextField);
    NATIVE_MEMBER_FUNCTION_DECL(removeTextField);
    NATIVE_MEMBER_FUNCTION_DECL(getDepth);
    NATIVE_MEMBER_FUNCTION_DECL(getBounds);
    NATIVE_MEMBER_FUNCTION_DECL(hitTest);
    NATIVE_MEMBER_FUNCTION_DECL(createEmptyMovieClip);
    NATIVE_MEMBER_FUNCTION_DECL(getNewTextFormat);
    NATIVE_MEMBER_FUNCTION_DECL(getTextFormat);
    NATIVE_MEMBER_FUNCTION_DECL(setTextFormat);
    NATIVE_MEMBER_FUNCTION_DECL(getBytesTotal);
    NATIVE_MEMBER_FUNCTION_DECL(getBytesLoaded);
    NATIVE_MEMBER_FUNCTION_DECL(swapDepths);
    NATIVE_MEMBER_FUNCTION_DECL(setMask);
    NATIVE_MEMBER_FUNCTION_DECL(startDrag);
    NATIVE_MEMBER_FUNCTION_DECL(localToGlobal);

    static void CleanNativeFunctions();

    // TODO: Should move this into private at some time...
    static int              sEmptyAssetString;

protected:

    virtual ~AptCIH();

public:
    static AptValue *_gotoAndX(AptValue *pThis, int nParams, int bPlay);
private:

    AptCIH();               // Can't use this constructor

    AptNativeString         mMyName;

    // Note that There are too many bits here to fit into one 32 bt value. We should try to remedy that.

    uint32_t                mbASChange:1;
    uint32_t                mbCIHState:2;
    uint32_t                mbHasClass:1;
    uint32_t                mbInCtor:1 ;
    uint32_t                mbInRemList:1 ;
    uint32_t                mbDirty:1;          // Flag to determine if we need to tick down

    // changing it to int as we need to set mnCreatedOnFrame to -1
    int32_t                mnZombieCounter:16;
    int32_t                mnCreatedOnFrame:14;

    // Display list tree management objects.
    AptCIH *                mpPrev;
    AptCIH *                mpNext;
    AptCIH *                mpParent;

    // The character inst has the render and update items, and abstracts from the caller what info is stored where.
    AptCharacterInst       *mpCharacterInst;

    float * fRot; // This can probably be removed at a later date.

    // Friends... Right now DisplayListState is given access to AptCIH goodies. Probably not the best, but whatever.
    friend struct AptDisplayListState;
};

// use this for declaring the new instances array in AptAnimationPoolData
typedef AptCIH* AptCIHPtr;

// This class was created to act as a replacement AptCIH for any AptCIH's that are being deleted
// and that are leaving references behind.
class AptCIHNone : public AptCIH
{
public:
    AptCIHNone() : AptCIH(NULL,NULL)
    {
        // Overwrite the value type.
        mValueBitfield.meValueType = AptVFT_CIHNone;
        setIsDefined(1);
        setRefCount(MAX_REFCOUNT);
    }

    virtual AptNativeHash * GetNativeHashVirtual() { APT_ASSERTM(false, "Trying to get a NativeHash for a deleted CIH (no class)"); return NULL; }
    virtual bool            ContainsNativeHashVirtual() const { /*If they're just checking, we don't need to assert.*/ return false; }

    // This Optimizes global objects by doing nothing on Add/Release
    virtual void    AddRef()  { }   // Do nothing...
    virtual void    Release() { }   // Do nothing...

protected:

    virtual ~AptCIHNone()
    {
        // Do Nothing
    }
};

// This is a helper class that creates static AptCharacters for dynamically created Text and Movie instances.
class AptCharacterHelper
{
protected:
public:
    static void Initialize();
    static void Shutdown();
    static AptCharacter *GetAptTextCharacter();
    static AptCharacter *GetAptMovieCharacter();
private:
    //  The user can't call new and delete, need to call Create() and Destroy()
    APT_NEW_DELETE_OPERATORS

    AptCharacterHelper();
    ~AptCharacterHelper();

    static void CreateTextCharacterInst();
    static void CreateMovieCharacterInst();

    static AptCharacter *s_pDynamicText;
    static AptCharacter *s_pDynamicMovie;
};

#endif
