// (c) 2005 Electronic Arts Inc.

#ifndef _Apt_AptAnimationTarget_h
#define _Apt_AptAnimationTarget_h

#include "string/StringPool.h"
#include "AptDefine.h"
#include "AptStd/AptMatrix.h"
#include "AptValue/AptValue.h"

#include "_AptValue.h"
#include "_AptSet.h"
#include "_AptValuePtrStack.h"
#include "_AptActions.h"
#include "Display/AptDisplayList.h"

class AptCIH;
struct AptCharacterButton;
struct AptActionBlock;

typedef std::vector<AptCIH*>  AptAnimationCihList;

typedef AptValueSet<AptCIH *>   AptAnimationButtonSet;
typedef AptValueSet<AptCIH *>   AptAnimationInputSet;
typedef AptValueSet<AptValue *> AptAnimationListenerSet;        // keeps track of listener objects.

struct ButtonHitTestRecord
{
    APT_NEW_DELETE_OPERATORS

    AptCIH *pCIH;
    AptMatrix matrix;
};

// This struct is used by the AptAnimationTarget to maintain flash intervals
struct AptIntervalTimer
{
    APT_NEW_DELETE_OPERATORS

    int32_t     bValid;
    AptValue    *pCBFunction;
    float       fInterval;
    float       fCurTime;
    AptValue    *pContext;
    AptValuePtrStack<AptValue> pParams;

    int32_t     nIntervalId;
    static const int32_t MAX_INTERVAL_FUNC_PARAMS = 6;

    AptIntervalTimer()
        : bValid(false),
        pCBFunction(NULL),
        fInterval(0.0f),
        fCurTime(0.0f),
        pContext(NULL),
        pParams(MAX_INTERVAL_FUNC_PARAMS),
        nIntervalId(0)
    {
    }

    void CleanParams();

    ~AptIntervalTimer() { CleanParams(); }

    // Generates a unique interval Id
    static int32_t GenerateId();
};

class AptActionQueueC
{
public:
    APT_NEW_DELETE_OPERATORS

    // Type Definitions Begin
    enum    APT_ACTION_TYPE
    {
        AAT_NONE,
        AAT_ACTION,
        AAT_FUNCTION
    };

    struct AptAction
    {
        int32_t         nFrame;             // Used to keep track of the frame this AptActionBlock should execute from
        AptActionBlock  *pBlock;
        AptCIH          *pCIH;
    };
    struct AptFunction
    {
        AptCIH      *pContext;
        AptValue    *pFuncDef;
        int32_t     nParams;
    };
    struct AptActionPool
    {
        APT_NEW_DELETE_OPERATORS

        APT_ACTION_TYPE eActionType;
        AptInput        input;
        union
        {
            AptAction   action;
            AptFunction function;
        };
    };
    // Type Definitions End

    AptActionQueueC(uint32_t nSize)
    {
        APT_ASSERT(nSize != 0);
        miActionPoolSize = nSize;
        maActionPool = new AptActionPool[miActionPoolSize];
        mpCurDeque = mpStartDeque = mpEndDeque = &maActionPool[0];
        ClearActions();
    }
    ~AptActionQueueC()
    {
        delete [] maActionPool;
    }

    void AddActionBack(AptActionBlock *pActionBlock, AptCIH *pCIH, AptInput input = gNullInput);
    void AddActionFront(AptActionBlock *pActionBlock, AptCIH *pCIH, AptInput input = gNullInput);
    void AddFunctionBack(AptCIH* pContext, AptValue* pFuncDef, int nParams, AptInput input);
    void AddFunctionFront(AptCIH* pContext, AptValue* pFuncDef, int nParams, AptInput input);
    void RemoveActionFor(AptCIH *pCIH);

    void ClearActions();
    void RegisterReferences();

    APT_INLINE AptActionPool *GetFirstItem()
    {
        return mpStartDeque;
    }

    APT_INLINE AptActionPool *GetNextItem(AptActionPool * pItem)
    {
        return IncrementDequeLocation(pItem);
    }

    APT_INLINE bool IsLastItem(AptActionPool * pItem)
    {
        return (pItem == mpEndDeque);
    }

    APT_INLINE bool IsLastItemOrBeyond(AptActionPool * pItem)
    {
        if (mpStartDeque <= mpEndDeque)
        {
            return (pItem >= mpEndDeque);
        }
        else
        {
            return ((pItem >= mpEndDeque) && (pItem < mpStartDeque));
        }
    }

    APT_INLINE AptActionPool *GetLastItem()
    {
        return mpEndDeque;
    }

    APT_INLINE AptActionPool *GetCurItem()
    {
        return mpCurDeque;
    }

    APT_INLINE void SetCurItem(AptActionPool * pItem)
    {
        mpCurDeque = pItem;
    }

    int32_t        GetDequeSize() const;
private:
    APT_INLINE AptActionPool* IncrementDequeLocation(AptActionPool* curr)
    {
        AptActionPool* ret = curr + 1;

        if( ret == &maActionPool[ miActionPoolSize ] )
        {
            ret = &maActionPool[ 0 ];
        }
        return ret;
    }

    APT_INLINE AptActionPool* DecrementDequeLocation(AptActionPool* curr)
    {
        AptActionPool* ret = curr - 1;

        if( ret < &maActionPool[0] )
        {
            ret = &maActionPool[ miActionPoolSize - 1 ];
        }
        return ret;
    }

    AptActionPool  *GetDequeLocation(const int32_t iIndex) const;

    AptActionPool   *maActionPool;
    AptActionPool   *mpStartDeque;
    AptActionPool   *mpEndDeque;
    AptActionPool   *mpCurDeque;
    int32_t         miActionPoolSize;
};

class AptAnimationTarget
{
public:
    APT_NEW_DELETE_OPERATORS

    AptAnimationTarget(const AptInitParmsT *aptInitParms);
    ~AptAnimationTarget();

    void RemoveTimerFunctions(AptCIH *pAnimCIH);

    void AddInput(AptInputType eInput, AptInputState eState, AptInputController eController);
    void AddAnalogInput(AptAnalogStickInfo nInput);         // analog stick support
    bool AddInput(uint32_t nInput);

    void TickIntervalTimers(int32_t nMilliseconds);
    void RunActions(void);
    void TickNewInsts(void);

    void ProcessAnalogInputs(void);                         // analog stick support
    void ProcessInputs(void);

    void SetInputMask(AptCIH *pMask);
    bool IsInputMasked(AptCIH *pCIH);

    APT_INLINE int32_t GetMaxNewMovieClips(void) { return siMaxNewMovieClips; }
    APT_INLINE int32_t GetMaxIntervalTimers(void) { return miMaxIntervalTimers; }

    void PreDestroy(void);     // This is not virtual because AptNativeHash is not designed to be overridden.
    void Reset();
    void RegisterReferences(); // This is not virtual because AptNativeHash is not designed to be overridden.
    void RemoveCIHReferences();// this is for the ReplaceReferencesCb so that all global type references get registered
    void CleanRemList();
    void AddToRemList(AptCIH *pItem);

    APT_INLINE AptActionQueueC *GetActionPool()
    {
        return mpAptActionPool;
    }

    APT_INLINE void AddActionBack(AptActionBlock *pActionBlock, AptCIH *pCIH, AptInput input = gNullInput)
    {
        GetActionPool()->AddActionBack(pActionBlock, pCIH,
            input);
    }
    APT_INLINE void AddActionFront(AptActionBlock *pActionBlock, AptCIH *pCIH, AptInput input = gNullInput)
    {
        GetActionPool()->AddActionFront(pActionBlock, pCIH,
            input);
    }
    APT_INLINE void AddFunctionBack(AptCIH* pContext, AptValue* pFuncDef, int nParams, AptInput input)
    {
        GetActionPool()->AddFunctionBack(pContext, pFuncDef, nParams,
            input);
    }
    APT_INLINE void AddFunctionFront(AptCIH* pContext, AptValue* pFuncDef, int nParams, AptInput input)
    {
        GetActionPool()->AddFunctionFront(pContext, pFuncDef, nParams,
            input);
    }
    APT_INLINE void DragMovieClip();

    // Public button related functions
    void ClearBIL();
    void AppendButtonToBIL(AptCIH *pBI, AptMatrix *pMatrix);
    void RemoveFromBIL(AptCIH *pBI);
    bool ValidateBIL();
    void SetValidFocusButton();

    // Public mouse related functions
    void AddInput(int32_t x, int32_t y);

    // Getters and Setters
    APT_INLINE AptAnimationCihList& GetNewInsts()
    {
        return sapNewInsts;
    }
    APT_INLINE int32_t GetNewInstSize()
    {
        return (int32_t)sapNewInsts.size();
    }
    APT_INLINE void AddNewInst(AptCIH *pCIH)
    {
        APT_INC(pCIH);
        sapNewInsts.push_back(pCIH);
    }
    static APT_INLINE AptAnimationCihList &GetDelayedReleaseList()
    {
        return sapDelayedReleaseList;
    }
    static APT_INLINE int32_t GetDelayedReleaseListSize()
    {
        return (int32_t)sapDelayedReleaseList.size();
    }
    APT_INLINE AptAnimationListenerSet *GetListenerSet()
    {
        return &mListenerSet;
    }
    APT_INLINE AptAnimationInputSet *GetInputSet()
    {
        return &mInputSet;
    }
    APT_INLINE AptDisplayList *GetDisplayList()
    {
        return &mDisplayList;
    }
    APT_INLINE AptIntervalTimer *GetIntervalTimers()
    {
        return maIntervalTimers;
    }
    APT_INLINE void SetQueuedInputsSize(int32_t nSize)
    {
        mnQueuedInputs = nSize;
    }
    APT_INLINE int32_t GetQueuedInputsSize()
    {
        return mnQueuedInputs;
    }
    APT_INLINE void SetDragMC(AptValue *pValue)
    {
        mpDragMC = pValue;
    }
    APT_INLINE AptValue *GetDragMC()
    {
        return mpDragMC;
    }
    APT_INLINE AptMatrix *GetDragPos()
    {
        return &mDragPos;
    }

    APT_INLINE AptValue *GetOnPressObject()
    {
        return mpOnPress;
    }
    APT_INLINE void SetOnPressObject(AptValue *pValue)
    {
        mpOnPress = pValue;
    }
    APT_INLINE AptValue *GetOnRollOverObject()
    {
        return mpOnRollOver;
    }
    APT_INLINE void SetOnRollOverObject(AptValue *pValue)
    {
        mpOnRollOver = pValue;
    }
    APT_INLINE AptValue *GetTopMostSprite()
    {
        return mpTopMostSprite;
    }
    APT_INLINE AptAnalogStickInfo *GetAStickLeft(int32_t Controller)
    {
        return &sgAStickLeft[Controller];
    }
    APT_INLINE AptAnalogStickInfo *GetAStickRight(int32_t Controller)
    {
        return &sgAStickRight[Controller];
    }
    APT_INLINE int32_t GetXMousePos()
    {
        return snXMousePos;
    }
    APT_INLINE int32_t GetYMousePos()
    {
        return snYMousePos;
    }

    APT_INLINE void SetFocusButton(AptCIH *pCIH)
    {
        mpFocusButton = pCIH;
    }
    APT_INLINE AptCIH *GetFocusButton()
    {
        return mpFocusButton;
    }
    APT_INLINE AptAnimationButtonSet *GetButtonSet()
    {
        return &mButtonSet;
    }

    APT_INLINE AptAnimationListenerSet *GetMouseListenerSet()
    {
        return &mMouseListenerSet;
    }

    static void SetupStaticData(const AptInitParmsT &aptInitParms);
    static void CleanupStaticData();

private:
    // don't copy
    AptAnimationTarget(const AptAnimationTarget&);
    AptAnimationTarget& operator=(const AptAnimationTarget&);

    void AddListenerToQueue(AptValue * pValue, int32_t nEventFlags, AptInput input);
    void ProcessListenerEvents(AptInputType eType, AptInputState eState, AptInput input, AptInputController eController);
    void ProcessInputSet(AptInputType eType, AptInputState eState, AptInput input, AptInputController eController, bool bCheckTop);
    void ProcessAptInput(AptInput input, bool bCheckTop);

    // Private button related functions
    int32_t ActionConditionFlagToActionEventFlags(int32_t condition);
    void ProcessButtonState();
    bool HandleFocusButton(AptInputType eType, AptInputState eState, AptCIH **ppNewButton);
    void HandleAutoNav(AptCIH *pNewButton, AptInputType eType, AptInputState eState);
    void DoButtonActions(AptCIH *pInst, int nTransition);
    bool IsPointInButtonHitTestRegion(const AptCharacterButton *button, AptMatrix *pMatrix, int32_t nX, int32_t nY);
    AptCIH *GetButton(int nX, int nY);

    // Private mouse related functions
    void ProcessMouseListenerEvents(AptInputType eType, AptInputState eState, AptInput input);
    void ProcessMouseState(bool bPress, bool bPressRelease, AptInput input);

    AptCIH      *mpInputMask;
    int32_t     miMaxIntervalTimers;
    int32_t     miMaxQueuedInputs;

    AptActionQueueC         *mpAptActionPool;
    AptAnimationListenerSet mListenerSet;
    AptAnimationInputSet    mInputSet;
    AptDisplayList          mDisplayList;
    AptIntervalTimer        *maIntervalTimers;

    int32_t     mnQueuedInputs;     // queued inputs
    AptInput    *maQueuedInputs;    // these are now allocated at runtime in constructor

    AptValue    *mpOnPress;         // Used to keep track of the currently pressed movieclip
    AptValue    *mpOnRollOver;      // Used to keep track of the currently rolled on movieclip
    AptValue    *mpTopMostSprite;   // This is used to keep track of the highest sprite.        // #F563    3

    // These two AptAnalogStickInfo vars replace the old queue system.  We only care about the most recent analog positions.
    static AptAnalogStickInfo sgAStickLeft[AptInputController_NumControllers];
    static AptAnalogStickInfo sgAStickRight[AptInputController_NumControllers];

    static int32_t     snXMousePos;
    static int32_t     snYMousePos;

    AptValue    *mpDragMC;
    AptMatrix   mDragPos;

    // Button related members
    AptCIH              *mpFocusButton;
    bool                mbButtonDown;
    AptAnimationButtonSet mButtonSet;

    // Mouse related members
    AptAnimationListenerSet mMouseListenerSet;

    static int32_t             snBILCount;              // count of the used elements in buttonInstanceList
    static ButtonHitTestRecord *saButtonInstanceList;  // content of the array will be clean and refilled every frame, these are now allocated at runtime in constructor
    static int32_t             siButtonInstanceListSize;

    static int32_t     siMaxNewMovieClips;
    static AptAnimationCihList sapNewInsts;              // Store newly constructed CIH's to process at the end of the current frame.
    static AptAnimationCihList sapDelayedReleaseList;    // Store CIH's scheduled for destruction at the end of the current frame.
};

#endif
