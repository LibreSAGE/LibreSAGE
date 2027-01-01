// (c) 2005 Electronic Arts Inc.

// Implementations of functions for AptAnimationTarget

#include "AptAnimationTarget.h"
#include "Display/AptRenderingContext.h"
#include "AptAnimationTargetButtonFunction.h"
#include "MainInline.h"

#define APT_SAVEINPUTS_RECORD_SIZE       8

struct ListenerEventType
{
    int32_t     nFlag;
    StringCode  eName;
};

static ListenerEventType _aListenerEvents[] =
{
    { AptEventActionFlag_KeyUp,     SC_onKeyUp      },
    { AptEventActionFlag_KeyDown,   SC_onKeyDown    },
    { AptEventActionFlag_MouseDown, SC_onMouseDown  },
    { AptEventActionFlag_MouseUp,   SC_onMouseUp    },
    { AptEventActionFlag_MouseMove, SC_onMouseMove  },
    { AptEventActionFlag_Wheel,     SC_onMouseWheel }
};

AptAnalogStickInfo AptAnimationTarget::sgAStickLeft[AptInputController_NumControllers];
AptAnalogStickInfo AptAnimationTarget::sgAStickRight[AptInputController_NumControllers];

int32_t     AptAnimationTarget::snXMousePos = 0;
int32_t     AptAnimationTarget::snYMousePos = 0;

int32_t     AptAnimationTarget::snBILCount = 0;              // count of the used elements in buttonInstanceList
ButtonHitTestRecord *AptAnimationTarget::saButtonInstanceList = NULL;  // content of the array will be clean and refilled every frame, these are now allocated at runtime in constructor
int32_t     AptAnimationTarget::siButtonInstanceListSize = 0;

int32_t     AptAnimationTarget::siMaxNewMovieClips = 0;             // Although the vectors will grow to any size, the max count will still assert to keep our memory in track.
AptAnimationCihList AptAnimationTarget::sapNewInsts;                // Vector to track newly constructed CIH objects.
AptAnimationCihList AptAnimationTarget::sapDelayedReleaseList;      // Vector to track CIH objects to be deleted on the next frame update.

namespace {
    // Finds if a screen point is inside a transformed rectangle

    static bool IsPointInRect(AptRect &rect, const AptMatrix &mat, int32_t x, int32_t y)
    {
         float l = rect.fLeft;
         float r = rect.fRight;
         float t = rect.fTop;
         float b = rect.fBottom;
         float x0 = mat.a * l + mat.b * t + mat.tx;
         float y0 = mat.c * l + mat.d * t + mat.ty;
         float x1 = mat.a * r + mat.b * b + mat.tx;
         float y1 = mat.c * r + mat.d * b + mat.ty;
         return (x > x0 && x < x1 && y > y0 && y < y1);
    }

    // Finds if a screen point is inside an AptCIH
    //
    // By now, we are only testing the bounding rectangle of the AptCIH
    // So if the mask is irregular the test is not accurate

    static bool IsPointInCIH(AptCIH *cih, int32_t x, int32_t y)
    {
        AptRect rect;
        cih->GetGlobalBoundingRect(&rect);
        return (x > rect.fLeft && x < rect.fRight && y > rect.fTop && y < rect.fBottom);
    }

    // Does a point hit test for the passed in sprite
    static bool PointHits( AptCIH* cih, int32_t x, int32_t y )
    {
        bool hits = IsPointInCIH(cih, x, y);
        if (hits)
        {
            AptCIH *mask = cih->GetMask();
            if ( mask )
            {
                // hit-test against mask
                hits = IsPointInCIH(mask, x, y);
            }

            // hit-test any other masks in mask layer
            for(AptCIH *prev = cih->GetDisplayListPrevious(); hits && prev; prev = prev->GetDisplayListPrevious())
            {
                if(prev->GetCharacterInst()->GetRenderItem()->GetClipDepth() >= 0)  // It's a clipper
                {
                    hits =  IsPointInCIH(prev, x, y);
                }
            }
        }
        return hits;
    }

}

// Adds the event handler to action queue.
//
// This gets called from the event handling functions of Apt especially for listener objects.
//
// It basically goes thru the parent hierarchy chain looking for event handler and then
// queues it to action queue.
void AptAnimationTarget::AddListenerToQueue(AptValue * pValue, int32_t nEventFlags, AptInput input)
{
    // Jump out early if the sprite doesn't handle the event.
    APT_ASSERT(pValue->ContainsNativeHashVirtual());
    if(pValue->isCIH() && !pValue->c_cih()->HasEvent(nEventFlags))
    {
        return;
    }
    // Added extra check for mp__proto__
    AptNativeHash * pHash = pValue->GetNativeHashVirtual() ;
    if(!pValue->isCIH() && !pHash->HasEventHandler(nEventFlags) &&
        ( pHash->Get__Proto__() && !pHash->Get__Proto__()->GetNativeHashVirtual()->HasEventHandler(nEventFlags)))
    {
        return;
    }

    for (int32_t i = 0; i < APT_ARRAYSIZE(_aListenerEvents); i++)
    {
        if (_aListenerEvents[i].nFlag & nEventFlags)
        {
            AptValue *pValue1 = pValue->findChild(StringPool::GetString(_aListenerEvents[i].eName), NULL) ;
            if (pValue1 && pValue1->getIsDefined() && pValue1->isScriptFunction())
            {
                // This also is much more correct from a scoping perspective because the function
                // prototype and such is copied as well (it wasn't before).
                AptScriptFunctionBase * pFuncBase = pValue1->c_scriptfunction() ;
                if (pFuncBase->mpCIH != pValue)
                {
                    AptCIH * pTempCIH = pFuncBase->mpCIH;
                    pFuncBase = pFuncBase->Duplicate((AptCIH*) pValue);
                    pFuncBase->mpParentAnim->DecZombieCount();          // We also need to dec the Zombie counter!
                    APT_DEC(pFuncBase->mpParentAnim);
                    pFuncBase->mpParentAnim = (AptCIH *) pTempCIH;      // DOING THIS IS REALLY REALLY BAD, WE SHOULD NEVER CHAGNE THE mpParentAnim POINTER SINCE IT IS USED TO MAINTAIN THE ZOMBIE REFERENCES!!!!
                    pFuncBase->mpParentAnim->IncZombieCount();          // Now we need to inc the new parents zombie counter
                    APT_INC(pFuncBase->mpParentAnim);

                    pFuncBase->setGCRoot(1);
                }

                AddFunctionBack((AptCIH *)pValue,
                    pFuncBase,
                    pFuncBase->GetNumArguments(),
                    input);
            }
        }
    }
}

// Executes input for all items in the mListenerSet and mMouseListenerSet
//
// Runs through all items in the listener set and handles the passed in input on them
void AptAnimationTarget::ProcessListenerEvents(AptInputType eType, AptInputState eState, AptInput input, AptInputController eController)
{
    APT_ASSERT(eState == AptInputState_Pressed || eState == AptInputState_Released || eState == AptInputState_WheelUp || eState == AptInputState_WheelDown || eState == AptInputState_MouseMove);
    AptValue *pValue = NULL;
    int32_t nCount = 0;

    if(eController == AptInputController_Mouse && ((eType == AptInputType_MouseButton0 && (eState == AptInputState_Pressed || eState == AptInputState_Released)) || eState == AptInputState_WheelDown || eState == AptInputState_WheelUp))
    {
        nCount = 0;
        for (int32_t i = 0; i < mMouseListenerSet.capacity(); i++)
        {
            if(nCount == mMouseListenerSet.mnElements)
            {
                break;
            }
            if (mMouseListenerSet.maElements[i] == NULL)
            {
                continue;
            }
            pValue = mMouseListenerSet.maElements[i];

            switch (eState)
            {
            case AptInputState_Pressed:
                APT_ASSERT(eType == AptInputType_MouseButton0);
                    AddListenerToQueue(pValue, AptEventActionFlag_MouseDown, input);
                break;
            case AptInputState_Released:
                APT_ASSERT(eType == AptInputType_MouseButton0);
                    AddListenerToQueue(pValue, AptEventActionFlag_MouseUp, input) ;
                break;
            case AptInputState_WheelUp:
            case AptInputState_WheelDown:
                if(pValue->isCIH() && pValue->c_cih()->IsDynamicTextInst())
                {
                    if(mpTopMostSprite == pValue)
                    {
                        int32_t nTmp = eType;
                        if(eState == AptInputState_WheelDown)
                        {
                            nTmp *= -1;
                        }
                        AptValue *nPos = AptInteger::Create(nTmp);
                        AptNativeString sScroll = "scroll";
                        pValue->c_cih()->objectMemberSet(pValue, &sScroll, nPos);
                    }
                }
                else
                {
                    AddListenerToQueue(pValue, AptEventActionFlag_Wheel, input);
                }
                break;
            default:
                APT_ASSERT(NOT_REACHED);
                break;
            }
            nCount++;
        }
    }
    else
    {
        if(eState == AptInputState_Pressed || eState == AptInputState_Released)
        {
            // ok now queue up the clipevent actions that need keydown/up events
            for (int32_t i = 0; i < mListenerSet.capacity(); i++)
            {
                if(nCount == mListenerSet.mnElements)
                {
                    break;
                }
                if (mListenerSet.maElements[i] == NULL)
                {
                    continue;
                }
                pValue = mListenerSet.maElements[i];

                switch (eState)
                {
                case AptInputState_Pressed:
                    AddListenerToQueue(pValue, AptEventActionFlag_KeyDown, input) ;
                    break;
                case AptInputState_Released:
                    AddListenerToQueue(pValue, AptEventActionFlag_KeyUp, input) ;
                    break;
                default:
                    break;
                }
                nCount++;
            }
        }
    }
}

// Handles input from user
//
// This function runs through all the currently listening sprites in the inputSet and handles the passed in
// input for each sprite
void AptAnimationTarget::ProcessInputSet(AptInputType eType, AptInputState eState, AptInput input, AptInputController eController, bool bCheckTop)
{
    AptCIH *pSprInst = NULL;
    bool bQueuedKeyPress = false;
    AptValue *pCurrentTopSprite = gpUndefinedValue;
    bool bPressRelease = false;
    bool bPress = false;
    int32_t nCount = 0;

    for (int32_t i = 0; i < mInputSet.capacity(); i++)
    {
        if(nCount == mInputSet.mnElements)
        {
            break;
        }
        if (mInputSet.maElements[i] == NULL)
        {
            continue;
        }
        pSprInst = mInputSet.maElements[i];

        if(IsInputMasked(pSprInst))
        {
            continue;
        }
        APT_ASSERT(mInputSet.maElements[i]->isCIH());

        if(bCheckTop)
        {
            // Here we get the top most sprite over the current mouse position, we only do this once, bCehckTop should be false everytime except the first time.
            if(pSprInst->IsVisible() && pSprInst->HasMouseEvent() && PointHits(pSprInst, snXMousePos, snYMousePos))
            {
                if(pCurrentTopSprite->isUndefined() || (!pSprInst->IsParent(pCurrentTopSprite->c_cih()) && pSprInst->CheckIfHigher(pCurrentTopSprite->c_cih())))
                {
                    pCurrentTopSprite = pSprInst;
                }
            }
        }

        if(eController == AptInputController_Mouse)
        {
            // Now we handle the input event
            switch (eState)
            {
            case AptInputState_Pressed:
                APT_ASSERT(eType == AptInputType_MouseButton0);
                pSprInst->queueClipEvents(AptEventActionFlag_MouseDown, input);
                bPress = true;
                break;
            case AptInputState_Released:
                APT_ASSERT(eType == AptInputType_MouseButton0);
                pSprInst->queueClipEvents(AptEventActionFlag_MouseUp, input);
                bPressRelease = true;
                break;
            case AptInputState_WheelUp:
            case AptInputState_WheelDown:
                break;
            case AptInputState_MouseMove:
                if(!pSprInst->IsDynamicTextInst())                                             // Skip this if the pSprInst is a textfield
                {
                    pSprInst->queueClipEvents(AptEventActionFlag_MouseMove, input);
                }
                break;
            default:
                APT_ASSERT(NOT_REACHED);
                break;
            }
        }
        else
        {
            // Now we handle the input event
            switch (eState)
            {
            case AptInputState_Pressed:
                if(INPUT_IS_ANALOG(&input))
                {
                    APT_ASSERT((eType==AptInputType_LeftAnalogStick) || (eType==AptInputType_RightAnalogStick));
                    pSprInst->queueClipEvents(AptEventActionFlag_KeyDown, input, false);
                }
                else if(INPUT_IS_KEY(&input))
                {
                    pSprInst->queueClipEvents(AptEventActionFlag_KeyDown, input, false);
                    if (!bQueuedKeyPress)
                    {
                        bQueuedKeyPress = pSprInst->queueClipEvents(AptEventActionFlag_KeyPress, input);
                    }
                }
                break;
            case AptInputState_Released:
                if(INPUT_IS_KEY(&input))
                {
                    {
                        pSprInst->queueClipEvents(AptEventActionFlag_KeyUp, input, false);
                    }
                }
                break;
            default:
                APT_ASSERT(NOT_REACHED);
                break;
            }
        }
        nCount++;
    }

    // button keypresses
    if (eState == AptInputState_Pressed && mButtonSet.mnElements != 0 && bQueuedKeyPress == false)        // NO idea what this does, come back and comment later
    {
        nCount = 0;
        for (int32_t i = 0; i < mButtonSet.capacity(); i++)
        {
            if(nCount == mButtonSet.mnElements)
            {
                break;
            }
            if (mButtonSet.maElements[i] == NULL)
            {
                continue;
            }
            AptCIH *pInst = mButtonSet.maElements[i];

            if(IsInputMasked(pInst))
            {
                continue;
            }

            APT_ASSERT(pInst->IsButtonInst());

            const AptCharacter *pChar = pInst->GetCharacterInst()->GetCharacterConst();
            for (int32_t j = 0; j < pChar->button.nActionConditions; j++)
            {
                if (pChar->button.aActionConditions[j].nConditions & AptActionConditionFlag_KeyPress)
                {
                    int32_t nKey = (pChar->button.aActionConditions[j].nConditions & AptActionConditionFlag_KeyPress) >> 9;
                    if (eType == nKey)
                    {
                        AddActionBack(&pChar->button.aActionConditions[j].actions, pInst->GetDisplayListParent(), gNullInput);
                        return;
                    }
                }
            }
            nCount++;
        }
    }

    if(bCheckTop)
    {
        mpTopMostSprite = pCurrentTopSprite;         // Keep track of the highest sprite
    }
    ProcessMouseState(bPress, bPressRelease, input);
    if(eController == AptInputController_Mouse)
    {
        ProcessButtonState();
    }
}

// Gets called for every input in the input queue and processes them
//
// This function will take each input passed in and shoot them to the listener sets that would react to any inputs
void AptAnimationTarget::ProcessAptInput(AptInput input, bool bCheck)
{
    APT_ASSERT(!INPUT_IS_KEY(&input) || !INPUT_IS_MOUSE(&input) || !INPUT_IS_ANALOG(&input));

    AptInputType eType;
    AptInputState eState;
    AptInputController eController;
    AptCIH *pNewButton = NULL;

    if(INPUT_IS_MOUSE(&input))
    {
        eType = AptInputType_MouseMovement;
        eState = AptInputState_MouseMove;
        eController = AptInputController_Mouse;
        GET_MOUSE_INPUT(input, snXMousePos, snYMousePos);
    }
    else
    {
        GET_INPUT(input, eType, eState, eController);
    }

    ProcessInputSet(eType, eState, input, eController, bCheck);
    ProcessListenerEvents(eType, eState, input, eController);
    if (!HandleFocusButton(eType, eState, &pNewButton))
    {
        HandleAutoNav(pNewButton, eType, eState);
    }
}

// Validates the saButtonInstanceList in debug mode only
bool AptAnimationTarget::ValidateBIL()
{
    return true;
}

// Main function to process inputs in Apt
void AptAnimationTarget::ProcessInputs()
{
    int32_t i;

    // This is the StartDrag/StopDrag feature.  If the mpDragMC is set, then move it based on the mouse postion.
    if(mpDragMC->isUndefined() == false)
    {
        DragMovieClip();
    }
    for (i = 0; i < mnQueuedInputs; i++)
    {
        ProcessAptInput(maQueuedInputs[i], i == 0 ? true : false);
    }

    mnQueuedInputs = 0;
}

// Begin Private Button Functions
// Converts the condition to the proper button flag
int32_t AptAnimationTarget::ActionConditionFlagToActionEventFlags(int32_t condition)
{
    int flags = 0;
    if(condition & AptActionConditionFlag_OverDownToOverUp)
    {
        flags |= AptEventActionFlag_Release;
    }
    if(condition & AptActionConditionFlag_OverUpToOverDown)
    {
        flags |= AptEventActionFlag_Press;
    }
    if(condition & AptActionConditionFlag_OutDownToIdle)
    {
        flags |= AptEventActionFlag_ReleaseOutside;
    }
    if(condition & AptActionConditionFlag_IdleToOverUp)
    {
        flags |= AptEventActionFlag_RollOver;
    }
    if(condition & AptActionConditionFlag_OverUpToIdle)
    {
        flags |= AptEventActionFlag_RollOut;
    }
    if(condition & AptActionConditionFlag_OutDownToOverDown)
    {
        flags |= AptEventActionFlag_DragOver;
    }
    if(condition & AptActionConditionFlag_OverDownToOutDown)
    {
        flags |= AptEventActionFlag_DragOut;
    }
    return flags;
}

// Updates the current button state
//
// This function updates the current state of buttons in the flash movie
//
// -This was moved to a separate function
void AptAnimationTarget::ProcessButtonState()
{
    AptCIH *pNewButton = GetButton(snXMousePos, snYMousePos);
    if(IsInputMasked(pNewButton))
    {
        pNewButton = 0;
    }

    APT_INCSAFE(pNewButton);

    // Move the focus to the new button
    if (mbButtonDown)
    {
        if (mpFocusButton && !mpFocusButton->isUndefined())
        {
            if (pNewButton != mpFocusButton)
            {
                if (mpFocusButton->GetButtonInst()->mnState == AptCharacterButtonRecordState_Down)
                {
                    mpFocusButton->gotoState(AptCharacterButtonRecordState_Over);
                    DoButtonActions(mpFocusButton, AptActionConditionFlag_OverDownToOutDown);
                }
            }
            else
            {
                if (mpFocusButton->GetButtonInst()->mnState == AptCharacterButtonRecordState_Over)
                {
                    mpFocusButton->gotoState(AptCharacterButtonRecordState_Down);
                    DoButtonActions(mpFocusButton, AptActionConditionFlag_OutDownToOverDown);
                }
            }
        }
        else
        {
            if (pNewButton && !pNewButton->isUndefined())
            {
                DoButtonActions(pNewButton, AptActionConditionFlag_OutDownToOverDown);
            }
        }
    }
    else if (pNewButton != mpFocusButton)
    {
        if (mpFocusButton && !mpFocusButton->isUndefined())
        {
            if ( mpFocusButton->GetButtonInst()->mnState != AptCharacterButtonRecordState_Up )
            {
                // Don't set the state unless it's different.
                // Prevents extra onRollOver / onRollOut events from being fired.
                mpFocusButton->gotoState(AptCharacterButtonRecordState_Up);
                DoButtonActions(mpFocusButton, AptActionConditionFlag_OverUpToIdle);
            }
        }

        APT_DECSAFE(mpFocusButton);
        mpFocusButton = pNewButton;
        APT_INCSAFE(mpFocusButton);

        if (pNewButton && !pNewButton->isUndefined())
        {
            mpFocusButton->gotoState(AptCharacterButtonRecordState_Over);
            DoButtonActions(pNewButton, AptActionConditionFlag_IdleToOverUp);
        }
    }

    APT_DECSAFE(pNewButton)
}

// This function handles the button logic for the currently focused button
bool AptAnimationTarget::HandleFocusButton(AptInputType eType, AptInputState eState, AptCIH **ppNewButton)
{
    APT_ASSERT(ppNewButton);
    *ppNewButton = NULL;

    // now try and handle aptmovie overrides
    if (mpFocusButton == NULL)
    {
        return false;
    }
    if (eState != AptInputState_Pressed)
    {
        return false;
    }

    const AptNativeString * pStrText;

    switch (eType)
    {
    case    AptInputType_Up:
        pStrText = StringPool::GetString(SC__up);
        break;
    case    AptInputType_Down:
        pStrText = StringPool::GetString(SC__down);
        break;
    case    AptInputType_Left:
        pStrText = StringPool::GetString(SC__left);
        break;
    case    AptInputType_Right:
        pStrText = StringPool::GetString(SC__right);
        break;
    default:
        //  Key not handled
        return false;
    }

    AptCIH *pParent = mpFocusButton->GetDisplayListParent();
    AptValue *pValue = pParent->GetCharacterInst()->GetNativeHash()->Lookup(pStrText);
    if (pValue == NULL)
    {
        return false;
    }
    if (pValue->isString())
    {
        AptNativeString sVar;
        AptValue *pObject;

        gAptActionInterpreter.getContext(pParent, NULL, pValue->c_string()->GetInternalString(), &pObject, sVar);
        if (pObject)
        {
            AptCIH *pInst = pObject->c_cih();
            if (sVar.Size() == 0 && (pInst->IsButtonInst() || pInst->IsSpriteInstBase()))
            {
                *ppNewButton = pInst;
            }
            else if (sVar.Size() > 0 && pInst->IsSpriteInstBase())
            {
                AptValue *pValue2 = pInst->GetCharacterInst()->GetNativeHash()->Lookup(&sVar);

                // use function as atom
                pValue = pValue2 ? pValue2 : pValue;
            }
        }
    }
    if (pValue->isScriptFunction())
    {
        APT_DEFINE_ACTION_SETUP(pParent, pValue, pStrText->GetBuffer(), AptActionType_ButtonActions);
        void * pSavedValue   = gAptActionInterpreter.PrepareForExecution(&oActionSetup);

        gAptActionInterpreter.callFunction(pParent, pValue, 0);
        gAptActionInterpreter.CleanupAfterExecution(pSavedValue, &oActionSetup);  // oActionSetup is defined by the macro

        AptValue *pReturnedValue = gAptActionInterpreter.stackAt(0);
        // if the return value is a pcharacter, try and use it as new focus
        if (pReturnedValue->isCIH())
        {
            APT_INC(pReturnedValue);
            gAptActionInterpreter.stackPop();
            pValue = pReturnedValue;
        }
        else
        {
            gAptActionInterpreter.stackPop();
            return true;
        }
    }
    else
    {
        APT_INC(pValue);
    }

    if (pValue->c_cih()->IsButtonInst() || pValue->c_cih()->IsSpriteInstBase())
    {
        if(!IsInputMasked(pValue->c_cih()))
            *ppNewButton = pValue->c_cih();
    }
    APT_DEC(pValue);
    return false;
}

void AptAnimationTarget::HandleAutoNav(AptCIH *pNewButton, AptInputType eType, AptInputState eState)
{
    // This is a set, so we need to iterate through the whole thing
    switch (eType)
    {
    case AptInputType_Up:
    case AptInputType_Down:
    case AptInputType_Left:
    case AptInputType_Right:
        // Only move if the padbutton isn't down
        // (note that normally, this isn't an issue in videogames because an option is selected on press, not release like a mouse)
        if (!mbButtonDown && eState == AptInputState_Pressed)
        {
            // make sure we have a valid focus button
            SetValidFocusButton();

            if (mpFocusButton == NULL)
                break;

            // if we have already found a new button just use that one
            if (pNewButton == NULL)
            {
                pNewButton = GetBestButton(eType, mpFocusButton->GetDisplayListParent(), mpFocusButton);        // GetBestButton defined in AptAnimationTargetButtonFunction.h
            }
            // if the new button we found is actually a sprite, find an appropriate button within the sprite
            else if (pNewButton->IsSpriteInstBase())
            {
                pNewButton = GetBestButton(eType, pNewButton, NULL);                                            // GetBestButton defined in AptAnimationTargetButtonFunction.h
            }

            // Move the focus to the new button
            if (pNewButton)
            {
                mpFocusButton->gotoState(AptCharacterButtonRecordState_Up);
                pNewButton->gotoState(AptCharacterButtonRecordState_Over);
                // Run event action code
                DoButtonActions(mpFocusButton, AptActionConditionFlag_OverUpToIdle);
                DoButtonActions(pNewButton, AptActionConditionFlag_IdleToOverUp);

                APT_DECSAFE(mpFocusButton);
                mpFocusButton = pNewButton;
                APT_INCSAFE(mpFocusButton);
            }
        }
        break;
        // Press/release - change state, do actions and stuff
    case AptInputType_MouseButton0:
        if (mpFocusButton == NULL)
        {
            if (eState == AptInputState_Released)
            {
                mbButtonDown = false;
                if (mpFocusButton)
                {
                    mpFocusButton->gotoState(AptCharacterButtonRecordState_Over);
                    DoButtonActions(mpFocusButton, AptActionConditionFlag_IdleToOverUp);
                }
            }
            else
            {
                mbButtonDown = true;
            }
            break;
        }
        if (!mbButtonDown && eState == AptInputState_Pressed)
        {
            mbButtonDown = true;
            mpFocusButton->gotoState(AptCharacterButtonRecordState_Down);
            DoButtonActions(mpFocusButton, AptActionConditionFlag_OverUpToOverDown);
        }
        if (mbButtonDown && eState == AptInputState_Released)
        {
            mbButtonDown = false;
            if (mpFocusButton->GetButtonInst()->mnState == AptCharacterButtonRecordState_Over)
            {
                mpFocusButton->gotoState(AptCharacterButtonRecordState_Up);
                DoButtonActions(mpFocusButton, AptActionConditionFlag_OutDownToIdle);

                if(mpDragMC == mpFocusButton->GetDisplayListParent())
                {
                    mpFocusButton->gotoState(AptCharacterButtonRecordState_Over);
                    DoButtonActions(mpFocusButton, AptActionConditionFlag_OverDownToOverUp);
                }
            }
            else
            {
                mpFocusButton->gotoState(AptCharacterButtonRecordState_Over);
                DoButtonActions(mpFocusButton, AptActionConditionFlag_OverDownToOverUp);
            }
        }
        break;
    default:
        break;
    }
}

// Handles the actions for a button transition
void AptAnimationTarget::DoButtonActions(AptCIH *pInst, int nTransition)
{
    APT_ASSERT(pInst);
    APT_ASSERT(pInst->IsButtonInst());

    const AptCharacter *pChar = pInst->GetCharacterInst()->GetCharacterConst();

    int32_t i;
    for (i = 0; i < pChar->button.nActionConditions; i++)
    {
        if (pChar->button.aActionConditions[i].nConditions & nTransition)
        {
            APT_ASSERT(pInst->GetDisplayListParent());
            AddActionBack(&pChar->button.aActionConditions[i].actions, pInst->GetDisplayListParent(), gNullInput
                );
        }
    }
    int32_t nEventFlag = ActionConditionFlagToActionEventFlags(nTransition);
    if(pInst->GetNativeHashVirtual()->HasEventHandler(nEventFlag))
    {
        for (i = 0; i < APT_ARRAYSIZE(_aInputFlags); i++)
        {
            if (nEventFlag & _aInputFlags[i].nFlag)
            {
                AptValue *pValue = pInst->GetNativeHash()->Lookup(StringPool::GetString(_aInputFlags[i].eName));
                if (pValue)
                {
                    AddFunctionBack(pInst, pValue, 0,
                        SET_KEYBOARD_INPUT(AptInputType_MouseButton0, _aInputFlags[i].nInputState, AptInputController_Mouse));
                }
            }
        }
    }

    if (pChar->button.pButtonSound)
    {
        switch (nTransition)
        {
        case AptActionConditionFlag_OverUpToIdle:
            if (pChar->button.pButtonSound->pOverUpToIdle)
            {
                gAptFuncs.pfnStartSound(pChar->button.pButtonSound->pOverUpToIdle->sound.zID, NULL);
            }
            break;
        case AptActionConditionFlag_IdleToOverUp:
            if (pChar->button.pButtonSound->pIdleToOverUp)
            {
                gAptFuncs.pfnStartSound(pChar->button.pButtonSound->pIdleToOverUp->sound.zID, NULL);
            }
            break;
        case AptActionConditionFlag_OverUpToOverDown:
            if (pChar->button.pButtonSound->pOverUpToOverDown)
            {
                gAptFuncs.pfnStartSound(pChar->button.pButtonSound->pOverUpToOverDown->sound.zID, NULL);
            }
            break;
        case AptActionConditionFlag_OverDownToOverUp:
            if (pChar->button.pButtonSound->pOverDownToOverUp)
            {
                gAptFuncs.pfnStartSound(pChar->button.pButtonSound->pOverDownToOverUp->sound.zID, NULL);
            }
            break;
        }
    }
    // The actions do not run here, because they can delete movie clips that are still used.
}

// Does a point hit test for buttons
bool AptAnimationTarget::IsPointInButtonHitTestRegion(const AptCharacterButton * button,AptMatrix *pMatrix,int32_t nX, int32_t nY)
{
    int32_t nTriangle;
    float fX = (float)nX;
    float fY = (float)nY;

    // reject by bounding rect first
    float fRect[4];
    float fRectTransformed[4];
    fRect[0] = button->mHitTestBoundingRect.fLeft;
    fRect[1] = button->mHitTestBoundingRect.fTop;
    fRect[2] = button->mHitTestBoundingRect.fRight;
    fRect[3] = button->mHitTestBoundingRect.fBottom;

    // TODO(LJS)
    // ideally we should build an inverse matrix of pMatrix and transform the x/y into local space
    // instead of transform boundbox and all the vertex into world space
    // Or take Paul's suggestion, avoid triangle totally

    // transform the bounding rect into worldspace
    MatrixVecMult(&fRect[0], pMatrix, &fRectTransformed[0]);
    MatrixVecMult(&fRect[2], pMatrix, &fRectTransformed[2]);

    if (fRectTransformed[0] > fRectTransformed[2])
    {
        float t = fRectTransformed[2];
        fRectTransformed[2] = fRectTransformed[0];
        fRectTransformed[0] = t;
    }
    if (fRectTransformed[1] > fRectTransformed[3])
    {
        float t = fRectTransformed[3];
        fRectTransformed[3] = fRectTransformed[1];
        fRectTransformed[1] = t;
    }

    // do a fast reject
    if(fX < fRectTransformed[0]||
        fX > fRectTransformed[2] ||
        fY < fRectTransformed[1] ||
        fY > fRectTransformed[3]
        )
        {
        }

        // for each triangle
        for (nTriangle=0; nTriangle<button->mHitTestTriangles; nTriangle++)
        {
            float *p = button->mHitTestVertexTable;
            short* idx = button->mHitTestIndexTable + nTriangle * 3;

            // transform teh 3 vertex into world space
            float v[6];
            MatrixVecMult(&p[*idx * 2], pMatrix, &v[0]);
            MatrixVecMult(&p[*(idx+1) * 2], pMatrix, &v[2]);
            MatrixVecMult(&p[*(idx+2) * 2], pMatrix, &v[4]);

            // test against x/y
            if (PointInTri(v, fX, fY))
            {
                return true;
            }
        }
        return false;
}

// Returns the button under the passed IN x y values
AptCIH *AptAnimationTarget::GetButton(int nX, int nY)
{
    // should test in the reverse order to the drawing order
    for (int32_t i = snBILCount-1; i>=0 ; i--)
    {
        AptCIH *cih = saButtonInstanceList[i].pCIH;
        APT_ASSERT(cih != NULL);
        AptMatrix *instanceMatrix = &saButtonInstanceList[i].matrix;

        if(cih->isUndefined())
        {
            continue;
            // this situation will happen when the animation is still being initializing
            // and a mouse event come in
        }
        APT_ASSERT(cih->IsButtonInst());

        const AptCharacterButton *pButtonChar = &cih->GetCharacterInst()->GetCharacterConst()->button;
        APT_ASSERT(cih->GetCharacterInst()->GetCharacterConst()->eType == AptCharacterType_Button);

        bool hitsButton = false;

        for (int32_t nRecord=0; nRecord < pButtonChar->nButtonRecords && !hitsButton; nRecord++)
        {
            AptCharacterButtonRecord &record = pButtonChar->aButtonRecords[nRecord];
            if (!(record.eStates & AptCharacterButtonRecordState_HitTest))
            {
                continue;
            }
            AptMatrix mat = record.matrix;
            AptRenderingContext::multMatrix(instanceMatrix, &mat, &mat);

            AptCharacter *pChar = record.pCharacter;
            switch(pChar->eType)
            {
                case AptCharacterType_Shape:
                    hitsButton = IsPointInButtonHitTestRegion(pButtonChar, &mat, nX, nY);
                    break;
                case AptCharacterType_Text:
                    hitsButton = IsPointInRect(pChar->text.rBounds, mat, nX, nY);
                    break;
                default:
                    APT_DEBUGPRINT(APT_DEBUG_MSG_DEBUG_LVL, "not hit testing: unhandled type\n");
                    break;
            }
        }
        // We know that the mouse cursor hits the button. Now we need to know if it hits also the mask if any
        if(hitsButton)
        {
            // Get top-level assigned mask, if any
            AptCIH *parent  = cih;
            AptCIH *mask = NULL;
            while(parent && mask == NULL)
            {
                mask = parent->GetMask();
                parent = (AptCIH *)parent->GetDisplayListParent();
            }

            if(mask)
            {
                // hit-test against mask
                hitsButton =  IsPointInCIH(mask,  nX, nY);
            }

            // hit-test any other masks in mask layer
            for(AptCIH *prev = cih->GetDisplayListPrevious(); hitsButton && prev; prev = prev->GetDisplayListPrevious())
            {
                if(prev->GetCharacterInst()->GetRenderItem()->GetClipDepth() >= 0)  // It's a clipper
                {
                    hitsButton =  IsPointInCIH(prev, nX, nY);
                }
            }
            if(hitsButton)
            {
                return cih;
            }
        }
    } // for i
    return NULL;
}
// End Private Button Functions

// Begin Private Mouse Functions
// Updates the currently mouse interacted sprite
//
// This function will update the currently mouse interacted sprite by sending it the correct event based
// on the current mouse position and button press.
void AptAnimationTarget::ProcessMouseState(bool bPress, bool bPressRelease, AptInput input)
{
    if(bPressRelease)
    {
        // We have a onRelease event, so we need to see if the it's a release outside, or simply just a release event.
        // This sprite was previously pressed, set the release event to either release, or releaseOutside
        if(!mpOnPress->isUndefined())
        {
            if(!mpDragMC->isUndefined())
            {
                if(mpDragMC == mpOnPress)
                    mpOnPress->c_cih()->queueClipEvents(AptEventActionFlag_Release, input);
                else
                    mpOnPress->c_cih()->queueClipEvents(AptEventActionFlag_ReleaseOutside, input);
            }
            else if(PointHits(mpOnPress->c_cih(), snXMousePos, snYMousePos) && mpTopMostSprite == mpOnPress)
            {
                mpOnPress->c_cih()->queueClipEvents(AptEventActionFlag_Release, input);
            }
            else
            {
                mpOnPress->c_cih()->queueClipEvents(AptEventActionFlag_ReleaseOutside, input);
            }
            mpOnPress = gpUndefinedValue;
        }
    }
    else if (bPress)
    {
        // We have a onPress event, send the event to the top most sprite
        if(mpTopMostSprite->isUndefined() == false)
        {
            // We now have to send a onPress event for this sprite
            mpTopMostSprite->c_cih()->queueClipEvents(AptEventActionFlag_Press, input);
            mpOnPress = mpTopMostSprite;
        }
    }
    else if(!mpOnPress->isUndefined())
    {
        // If the current mpOnPress sprite is defined, check it for a drag over or out event
        bool bHitTest = PointHits(mpOnPress->c_cih(), snXMousePos, snYMousePos);
        if(!mpOnRollOver->isUndefined() && !bHitTest)
        {
            mpOnPress->c_cih()->queueClipEvents(AptEventActionFlag_DragOut, input);
            mpOnRollOver = gpUndefinedValue;
        }
        else if(mpOnRollOver->isUndefined() && bHitTest)
        {
            mpOnPress->c_cih()->queueClipEvents(AptEventActionFlag_DragOver, input);
            mpOnRollOver = mpOnPress;
        }
    }
    else
    {
        if(!mpTopMostSprite->isUndefined() && mpTopMostSprite != mpOnRollOver)
        {
            if(!mpOnRollOver->isUndefined() &&  mpOnRollOver != mpOnPress)
            {
                // The last rolledOn sprite has a sprite on top; send it the rollOut event before sending the new rolledOn sprite its event
                mpOnRollOver->c_cih()->queueClipEvents(AptEventActionFlag_RollOut, input);
            }
            mpOnRollOver = mpTopMostSprite;
            mpOnRollOver->c_cih()->queueClipEvents(AptEventActionFlag_RollOver, input);
        }
        else if(!mpOnRollOver->isUndefined() && mpTopMostSprite != mpOnRollOver &&  mpOnPress->isUndefined() &&
                !PointHits(mpOnRollOver->c_cih(), snXMousePos, snYMousePos))
        {
            mpOnRollOver->c_cih()->queueClipEvents(AptEventActionFlag_RollOut, input);
            mpOnRollOver = gpUndefinedValue;
        }
    }
}
// End Private Mouse Functions

// Constructor
//
// this is new constructor written that initializes all the pools at runtime
// instead of setting them at compile time.
// This gives the user, ability to change the pool sizes at runtime, before initializing Apt.
AptAnimationTarget::AptAnimationTarget(const AptInitParmsT *aptInitParms)
    :
        miMaxIntervalTimers(aptInitParms->iMaxIntervalFunctions),
        miMaxQueuedInputs(aptInitParms->iMaxQueuedInputs),
        mListenerSet(aptInitParms->iListenerSetSize),
        mInputSet(aptInitParms->iInputSetSize),
        mDisplayList()
        ,mButtonSet(aptInitParms->iButtonSetSize)
        ,mMouseListenerSet(aptInitParms->iListenerSetSize)
{
    APT_ASSERT(gAptFuncs.pfnMemAlloc);

    mDragPos.a = mDragPos.b =  mDragPos.c =  mDragPos.d =  mDragPos.tx =  mDragPos.ty = 0;

    mpAptActionPool = new AptActionQueueC(aptInitParms->iActionPoolSize);

    maIntervalTimers = new AptIntervalTimer[miMaxIntervalTimers];
    APT_ASSERT(maIntervalTimers != 0);

    APT_ASSERT(miMaxQueuedInputs != 0);
    maQueuedInputs = APT_MALLOC_ARRAY(AptInput, miMaxQueuedInputs);
    APT_ASSERT(maQueuedInputs != NULL);

    mnQueuedInputs = 0;

    mpInputMask = NULL;
    mpDragMC = gpUndefinedValue;
    mpOnPress = gpUndefinedValue;
    mpOnRollOver = gpUndefinedValue;
    mpTopMostSprite = gpUndefinedValue;

    mpFocusButton = NULL;
    mbButtonDown = false;
    snBILCount = 0;
}

void AptAnimationTarget::SetupStaticData(const AptInitParmsT &aptInitParms)
{
    siButtonInstanceListSize = aptInitParms.iMaxButtonInstances;
    if(siButtonInstanceListSize == 0)
        saButtonInstanceList = NULL;
    else
        saButtonInstanceList = new ButtonHitTestRecord[siButtonInstanceListSize];

    siMaxNewMovieClips = aptInitParms.iMaxNewMovieClipsPerFrame;
    APT_ASSERT(siMaxNewMovieClips != 0);

    sapNewInsts.reserve(siMaxNewMovieClips);
    sapDelayedReleaseList.reserve(siMaxNewMovieClips);
}

void AptAnimationTarget::CleanupStaticData()
{
    sapNewInsts.clear();
    sapDelayedReleaseList.clear();

    delete [] saButtonInstanceList;
    saButtonInstanceList = NULL;
}
// Adds an item into the apDelayedReleaseList list
//
// This function adds an item into the apDelayedReleaseList list, which is the list that
// keeps track of the delayed deleted AptCIH's.
void AptAnimationTarget::AddToRemList(AptCIH *pItem)
{
    if(pItem->GetInRemList())   // if it is already in the rem list, return.
        return;

    APT_INC(pItem);
    pItem->SetInRemList(true);
    sapDelayedReleaseList.push_back(pItem);
}

// This function cleans out the apDelayedReleaseList

// Added reference function RemoveReferences that gets called from AptAnimationTarget::CleanRemList
extern void RemoveReferences(AptValue ** pAllocatedValues, int32_t nItemsInArray);

void AptAnimationTarget::CleanRemList()
{
    int32_t nActualItemsToBeReplaced = 0;
    for(int32_t i = 0; i < GetDelayedReleaseListSize(); i++)
    {
        AptCIH * pObj = sapDelayedReleaseList[i];
        sapDelayedReleaseList[i] = NULL;

        if(pObj != NULL)
        {
            APT_ASSERT(pObj->GetInRemList());
            // we will use the GCMark to mark that an item needs to be deleted
            APT_ASSERT(pObj->getGCMark() == false);

            if(!pObj->isCIH(true))
                continue;
            if(pObj->c_cih(true)->GetCIHState() == AptCIH::AptCIHState_Zombie ||  pObj->isNone())
            {
                continue;
            }
            if(pObj->getRefCount() > 1)
            {
                pObj->PreDestroy();
                pObj->DestroyGCPointers();

                if(!pObj->isCIH(true))
                {
                    continue;
                }
                if(pObj->getRefCount() == 1)
                {
                    APT_DEC(pObj);          // All done, it can go away now.
                }
                else
                {
                    sapDelayedReleaseList[nActualItemsToBeReplaced++] = pObj;
                    pObj->setGCMark(true);      // mark object so that we can delete all of these with one pass through the AptValues
                }
            }
            else if (pObj->getRefCount() == 1)
            {
                APT_DEC(pObj);
            }
            else
            {
                APT_ASSERT(0 && "Reference counting issue encountered");
            }
        }
    }

    sapDelayedReleaseList.resize(nActualItemsToBeReplaced);

    AptValue ** pAllocatedValues = NULL;
    if (nActualItemsToBeReplaced > 0)
    {
        pAllocatedValues = gpGCPoolManager->GetAllAllocatedAptValues();
        int32_t nItemsInArray = (int32_t) gpGCPoolManager->mnItemsAllocated ;

        // delete references
        RemoveReferences(pAllocatedValues, nItemsInArray);

        // clean up
        for (int32_t j=0; j < nActualItemsToBeReplaced; j++)
        {
            AptCIH * pObj = sapDelayedReleaseList[j];
            sapDelayedReleaseList[j] = NULL;

            if (pObj)
            {
                pObj->setGCMark(false);         // unmark the object

                // Note, we're not calling pObj->ForceDelete() when the refcount != 1, because the
                // object might be referenced by something in gpValuesToRelease. In that case (which
                // should be very rare in practice) it would eventually be cleaned up during Apt shutdown.
                APT_DEC(pObj);
            }
        }

        gpGCPoolManager->ReleaseAllocatedAptValuesArray(pAllocatedValues, nItemsInArray);
    }

    // Releasing the objects can have added new ones behind them.
    sapDelayedReleaseList.erase(sapDelayedReleaseList.begin(), sapDelayedReleaseList.begin() + nActualItemsToBeReplaced);
}

// Destructor
//
// new destructor now only has to delete the pools and PreDestroy will do the work of
// clearing contents of all the pools.
AptAnimationTarget::~AptAnimationTarget()
{
    // free the new inst memory
    APT_FREE_ARRAY(maQueuedInputs, AptInput, miMaxQueuedInputs) ;
    delete [] maIntervalTimers;
    delete mpAptActionPool;

    mpInputMask = NULL;
    maQueuedInputs = NULL;
    mpOnPress = NULL;
    mpOnRollOver = NULL;
    mpTopMostSprite = NULL;
    mpDragMC = NULL;
}

// PreDestroy function thats first cleans all the pools
void AptAnimationTarget::PreDestroy(void)
{
    int32_t nCount = mButtonSet.mnElements;

    // XXX TODO this loop can be removed because it should be done in the dtor?
    for (int32_t i = 0; i < mButtonSet.capacity(); i++)
    {
        if (mButtonSet.maElements[i])
        {
            mButtonSet.remove(mButtonSet.maElements[i]);
            nCount--;
            if (nCount == 0) break;
        }
    }

    // clear the interval timers
    for (int32_t i = 0; i < GetMaxIntervalTimers(); i++)
    {
        if (maIntervalTimers[i].bValid == false)
        {
            continue;
        }
        APT_DEC(maIntervalTimers[i].pCBFunction);
        APT_DECSAFE(maIntervalTimers[i].pContext);
        int32_t j;
        for(j = 0 ; j < maIntervalTimers[i].pParams.size() ; ++j)
        {
            maIntervalTimers[i].CleanParams();
        }
        maIntervalTimers[i].bValid = false;
    }

    // clear  listener events.
    // instead of calling remove on those elements just doing same functionality here.
    for (int32_t i = 0; i < mListenerSet.capacity(); i++)
    {
        if (mListenerSet.maElements[i] == NULL)
            continue;
        APT_DECSAFE(mListenerSet.maElements[i]);
        mListenerSet.maElements[i] = 0;
    }

    // do not Skip this code if the mouse flag is false
    // as we are adding mouselisteners to this set irresepective of bUseMouse.
    for (int32_t i = 0; i < mMouseListenerSet.capacity(); i++)
    {
        if (mMouseListenerSet.maElements[i] == NULL)
            continue;
        APT_DECSAFE(mMouseListenerSet.maElements[i]);
        mMouseListenerSet.maElements[i] = 0;
    }

    ClearBIL();
    mDisplayList.PreDestroy() ;
}

// This function will reset all the members variables of AnimationPoolData
//
// This was added to be called from AptReset. AptReset first calls AnimationPoolData::PreDestroy
// and then it calls this function to reset remaining values.
void AptAnimationTarget::Reset()
{
    mnQueuedInputs = 0;
    mpFocusButton = NULL;
    mbButtonDown = false;
    snBILCount = 0;
    snXMousePos = 0;
    snYMousePos = 0;

    mpInputMask = NULL;
    mpDragMC = gpUndefinedValue;
    mpOnPress = gpUndefinedValue;
    mpOnRollOver = gpUndefinedValue;
    mpTopMostSprite = gpUndefinedValue;
}

// Decrements counters on all timer functions runs the Actionscript for the ones that are
// ready to go.
void AptAnimationTarget::TickIntervalTimers(int32_t nMilliseconds)
{
    for (int32_t i = 0; i < GetMaxIntervalTimers(); ++i)
    {
        if (maIntervalTimers[i].bValid == false)
        {
            continue;
        }

        maIntervalTimers[i].fCurTime -= nMilliseconds;

        if (maIntervalTimers[i].fCurTime < 0)
        {
            AptValue * pFuncValue = maIntervalTimers[i].pCBFunction;
            AptCIH   * pScriptCIH = (pFuncValue && pFuncValue->isScriptFunction()) ? pFuncValue->c_scriptfunction()->mpCIH : NULL;

            if (pFuncValue && (pFuncValue->isNativeFunction() || pFuncValue->isExternalFunction() || (pScriptCIH && !pScriptCIH->isUndefined() && !pScriptCIH->IsLevelInst())))
            {
                AptValue * pContext  = maIntervalTimers[i].pContext != gpUndefinedValue ? maIntervalTimers[i].pContext : pScriptCIH;
                int32_t nParams          = maIntervalTimers[i].pParams.size();

                APT_INCSAFE(pContext);

                APT_DEFINE_ACTION_SETUP(pContext, pFuncValue, "AptTimerFunc", AptActionType_Timer);

                void * pSavedValue   = gAptActionInterpreter.PrepareForExecution(&oActionSetup);

                // HERE WE NEED TO PUSH ALL maIntervalTimers[i].pParams onto stack and replace the -1 with the num of params
                for(int32_t j = 0; j < nParams; j++)
                {
                    gAptActionInterpreter.stackPush(maIntervalTimers[i].pParams.at(j));
                }

                maIntervalTimers[i].fCurTime += maIntervalTimers[i].fInterval;

                gAptActionInterpreter.callFunction(pContext, pFuncValue, nParams);

                gAptActionInterpreter.CleanupAfterExecution(pSavedValue, &oActionSetup);

                // Should only have one Item left on the stack.
                APT_ASSERT(gAptActionInterpreter.stack.GetSize() == 1);

                // Either way we Get clear out the stack elements.
                gAptActionInterpreter.stack.Pop( gAptActionInterpreter.stack.GetSize() );

                APT_DECSAFE(pContext);
            }
            else
            {
                APT_DEC(maIntervalTimers[i].pCBFunction);
                APT_DECSAFE(maIntervalTimers[i].pContext);
                maIntervalTimers[i].CleanParams();
                maIntervalTimers[i].bValid = false;
            }
        }
    }
}

// Ticks the display list of all the new movieclips that where added to this list
void AptAnimationTarget::TickNewInsts(void)
{
    for (int32_t i = 0; i < GetNewInstSize(); i++)
    {
        if(sapNewInsts[i] == NULL)
        {
            continue;
        }
        if (sapNewInsts[i]->IsButtonInst())
        {
            AptCharacterButtonInst *pButtonInst = sapNewInsts[i]->GetButtonInst();
            if (pButtonInst->mnState == AptCharacterButtonRecordState_None)
            {
                sapNewInsts[i]->gotoState(AptCharacterButtonRecordState_Up);
            }
        }
        else
        if (sapNewInsts[i]->IsSpriteInst())
        {
            AptCharacterSpriteInst *pSprInst = sapNewInsts[i]->GetSpriteInst();
            if (pSprInst->mnFrame == -1)
            {
                sapNewInsts[i]->tick();
            }
        }
        APT_DECSAFE(sapNewInsts[i]);
        sapNewInsts[i] = NULL;
    }
    sapNewInsts.clear();
}

// Runs the actionscipt actions added to action queue by various functions.
//
// This gets called by core loop inside _tick() function
void AptAnimationTarget::RunActions()
{
    CleanRemList();

    AptActionQueueC *pCurrentPool = GetActionPool();
    AptActionQueueC::AptActionPool *pCur = pCurrentPool->GetFirstItem();

    // Runs all the actions in the display list action pool.
    {
    while (!pCurrentPool->IsLastItem(pCur))
    {
        pCurrentPool->SetCurItem(pCur);
        if(pCur->eActionType == AptActionQueueC::AAT_ACTION)
        {
            // the classic action
            gAptActionInterpreter.input = pCur->input;

            // Here we check if the nFrame is negative.  If so, we need to check if this action is running in the correct frame num for this sprite inst.
            if (pCur->action.pCIH && !pCur->action.pCIH->isUndefined() &&
                !pCur->action.pCIH->IsLevelInst() &&
                pCur->action.pCIH->GetCIHState() != AptCIH::AptCIHState_Unloaded &&
                !(pCur->action.nFrame < 0 && (pCur->action.pCIH->GetCharacterInst() != NULL && (pCur->action.nFrame * -1) != pCur->action.pCIH->GetSpriteInstBase()->mnFrame)))
            {
                APT_DEFINE_ACTION_SETUP(pCur->action.pCIH, NULL, "AptRun-Actions", pCur->eAptActionType);

                void * pSavedValue   = gAptActionInterpreter.PrepareForExecution(&oActionSetup);

                AptCharacterInst * pCharacterInst = (pCur->action.pCIH && !pCur->action.pCIH->isNone()) ? pCur->action.pCIH->GetRootAnimation()->GetAnimationInst() : NULL ;

                gAptActionInterpreter.runStream(pCur->action.pBlock->aActionStream, pCur->action.pCIH, -1, pCharacterInst);

                gAptActionInterpreter.CleanupAfterExecution(pSavedValue, &oActionSetup);

                TickNewInsts();
            }
        }
        else if(pCur->eActionType == AptActionQueueC::AAT_FUNCTION)
        {
            // queued function
            gAptActionInterpreter.input = pCur->input;
            gAptActionInterpreter.thisStack.push(pCur->function.pContext);

            APT_DEFINE_ACTION_SETUP(pCur->function.pContext, pCur->function.pFuncDef, "AptRun-Functions", pCur->eAptActionType);

            void * pSavedValue   = gAptActionInterpreter.PrepareForExecution(&oActionSetup);

            if(pCur->input && INPUT_IS_KEY(&pCur->input))
            {
                AptInputController eController;
                GET_ACTION_CONTROLLER(pCur->input, eController);
                if(eController == AptInputController_Mouse)
                {
                    // Only do this if we have input and the input is from the mouse wheel
                    int32_t eType;
                    AptInputState eState;
                    GET_INPUT(pCur->input, eType, eState, eController);
                    if(pCur->function.nParams > 0 && (eState & (AptInputState_WheelDown | AptInputState_WheelUp)))
                    {
                        if(pCur->function.nParams > 1)
                        {
                            gAptActionInterpreter.stackPush(mpTopMostSprite);                // If we have more than one param, push the top most sprite on top
                        }

                        if(eState == AptInputState_WheelDown)                                       // No push the mouse wheel data, up or down
                        {
                            gAptActionInterpreter.stackPush(AptInteger::Create(-eType));
                        }
                        else
                        {
                            gAptActionInterpreter.stackPush(AptInteger::Create(eType));
                        }
                    }
                }
            }

            {
                gAptActionInterpreter.withStack.push(pCur->function.pContext);

                gAptActionInterpreter.callFunction(
                    pCur->function.pContext,
                    pCur->function.pFuncDef,
                    pCur->function.nParams);

                gAptActionInterpreter.withStack.pop();

            }

            gAptActionInterpreter.CleanupAfterExecution(pSavedValue, &oActionSetup);

            gAptActionInterpreter.thisStack.pop();
            gAptActionInterpreter.stack.Pop();
            TickNewInsts();
        }
        else
        {
            APT_ASSERT(0);// unknown action/function type
        }
        if(gAptActionInterpreter.stack.GetSize() > 0)
        {
            // In the case of a pre-mature return we need to pop off the item here
            gAptActionInterpreter.stackPop();
            APT_ASSERT(gAptActionInterpreter.stack.GetSize() == 0);
        }

        if (pCurrentPool->IsLastItemOrBeyond(pCur))
        {
            // Check pCur is within the action array boundaries, if not break.
            break;
        }

        pCur = pCurrentPool->GetNextItem(pCur);
    }
    }
    APT_ASSERT(ValidateBIL());
    {
        TickNewInsts();
        pCurrentPool->ClearActions();
        CleanRemList();
    }
}

// Adds the analog stick, trigger or shoulder info to the input queue
void AptAnimationTarget::AddAnalogInput(AptAnalogStickInfo analogInput)
{
    bool bAdd = false;

    switch(analogInput.nSide)
    {
        case AptInputType_LeftAnalogStick:
            bAdd = true;
            sgAStickLeft[analogInput.nController] = analogInput;
            break;
        case AptInputType_RightAnalogStick:
            bAdd = true;
            sgAStickRight[analogInput.nController] = analogInput;
            break;
        default:
            break;
    }

    if(bAdd)
    {
        uint32_t nInput = SET_ANALOG_INPUT(analogInput.nSide, AptInputState_Pressed, analogInput.nController);
        bool bAdded = AddInput(nInput);

        if (gbSavedInputsEnabled && bAdded)
        {
            // we have already added nInput to SavedInputs and now we only want to add the AnalogData to savedinputs.
            gAptFuncs.pfnDebugAddSavedInput((AptSavedInputRecord *)&analogInput, sizeof(AptAnalogStickInfo));
        }
    }
}

// Adds the input to inputQueue
//
// -Added code to print32_t out the input passed into the addInput function
bool AptAnimationTarget::AddInput(uint32_t nInput)
{
    if(mnQueuedInputs >= miMaxQueuedInputs)
    {
        APT_FAIL("Too many inputs in a frame, increase AptInitParmsT::iMaxQueuedInputs");
        return false;
    }

    if ( mnQueuedInputs > 0 )
    {
        if ( maQueuedInputs[ mnQueuedInputs - 1 ] == nInput )
        {
            return false;
        }
    }

    maQueuedInputs[mnQueuedInputs] = nInput;
    mnQueuedInputs++;

    if (gbSavedInputsEnabled)
    {
        AptSavedInputRecordInput inputRecord;
        inputRecord.nTick = gnCurTick;
        inputRecord.nInput = nInput;

        gAptFuncs.pfnDebugAddSavedInput(&inputRecord, APT_SAVEINPUTS_RECORD_SIZE);
    }
    return true;
}

// Adds the input to the input queue
void AptAnimationTarget::AddInput(AptInputType eType, AptInputState eState, AptInputController eController)
{
    uint32_t nInput = 0;
    if(eController == AptInputController_Mouse)
    {
        nInput = SET_KEYBOARD_INPUT(eType, eState, eController);
    }
    else
    {
        nInput = SET_KEYBOARD_INPUT(eType, eState, eController);
    }
    AddInput(nInput);
}

void AptAnimationTarget::AddInput(int32_t x, int32_t y)
{
    // Skip this code if the mouse flag is false
    uint32_t nInput = SET_MOUSE_INPUT(x, y);
    AddInput(nInput);
}

// Removes all of the timer functions associated with a movie clip instance.  Only script
// timers can be associated with a movie clip.  Native (C++) functions only exist in objects and
// don't have knowledge of their parents.  They only get removed explicitly or when the pool
// is shut down
void AptAnimationTarget::RemoveTimerFunctions(AptCIH *pAnimCIH)
{
    // go through the list and remove timers belonging to the movie clip instance
    for (int32_t i = 0; i < GetMaxIntervalTimers(); i++)
    {
        if (maIntervalTimers[i].bValid)
        {
            // if we're a valid script function belonging to the movie clip instance, remove us
            if((pAnimCIH->GetCharacterInst() != NULL) &&
                ((maIntervalTimers[i].pCBFunction->isScriptFunction() &&
                (maIntervalTimers[i].pCBFunction->c_scriptfunction()->mpCIH->GetCharacterInst() == NULL ||
                (maIntervalTimers[i].pCBFunction->c_scriptfunction()->mpCIH->GetCharacterInst() == pAnimCIH->GetCharacterInst())
                ))))        // removed mpFuncAnim
            {
                APT_DEC(maIntervalTimers[i].pCBFunction);
                APT_DECSAFE(maIntervalTimers[i].pContext);
                maIntervalTimers[i].CleanParams();       // set interval fix for supporting params.
                maIntervalTimers[i].bValid = false;
            }
        }
    }
}

// Clears out the BIL list
void AptAnimationTarget::ClearBIL()
{
    for (int32_t i = 0; i < snBILCount; i++)
    {
        APT_DEC(saButtonInstanceList[i].pCIH);
    }
    snBILCount = 0;
}

// Adds a button to the BIL list
void AptAnimationTarget::AppendButtonToBIL(AptCIH *pBI, AptMatrix *pMatrix)
{
    if ( snBILCount >= siButtonInstanceListSize )
    {
        APT_FAIL("Too many buttons, increase AptInitParmsT::iMaxButtonInstances");
        return;
    }

    saButtonInstanceList[snBILCount].pCIH = pBI;
    APT_INC(pBI);
    saButtonInstanceList[snBILCount].matrix = *pMatrix;
    snBILCount++;
}

// Removes button from BIL list
void AptAnimationTarget::RemoveFromBIL(AptCIH *pBI)
{
    for (int32_t i = 0; i <= snBILCount - 1; i++)        // bug fixed in 0.7.11
    {
        if (pBI == saButtonInstanceList[i].pCIH)
        {
            APT_ASSERT(pBI->IsButtonInst());
            APT_DEC(pBI);
            memmove(&saButtonInstanceList[i], &saButtonInstanceList[i + 1], sizeof(saButtonInstanceList[i]) * (snBILCount - i));
            snBILCount--;
        }
    }
}

// Sets the input mask pointer
//
// This is some legacy feature that no one knows about... and no one uses??
void AptAnimationTarget::SetInputMask(AptCIH *pMask)
{
    // TODO BUGBUG; this needs to be INCd and DECd appropriately
    mpInputMask = pMask;
}

// Checks if the AptCIH passed is input masked
//
// This is some legacy feature that no one knows about... and no one uses??
bool AptAnimationTarget::IsInputMasked(AptCIH *pObj)
{
    if (mpInputMask == NULL)
    {
        return false;
    }

    AptCIH *pTemp = pObj;

    while (pTemp != NULL)
    {
        if (pTemp == mpInputMask)
        {
            return false;
        }
        else
        {
            pTemp = pTemp->GetDisplayListParent();
        }
    }
    return true;
}

// This calls APT_REGISTER_REFERENCE_SAFE on all of the references.
void AptAnimationTarget::RegisterReferences()
{
    APT_REGISTER_REFERENCE_ANONYMOUS_SAFE(mpFocusButton, "AptAnimationTarget::mpFocusButton", APT_REFREG_IS_APTCIH);
    APT_REGISTER_REFERENCE_ANONYMOUS_SAFE(mpInputMask,  "AptAnimationTarget::mpInputMask", APT_REFREG_IS_APTCIH);

    for (int32_t i = 0; i < GetNewInstSize(); i++)
    {
        if(sapNewInsts[i])
        {
            APT_REGISTER_REFERENCE_ANONYMOUS(sapNewInsts[i], "AptAnimationTarget::mapNewInsts", APT_REFREG_IS_APTCIH);
        }
    }

    int32_t nLoopCount = 0;
    for (int32_t i = 0; i < snBILCount; i++)
    {
        APT_REGISTER_REFERENCE_ANONYMOUS(saButtonInstanceList[i].pCIH, "AptAnimationTarget::saButtonInstanceList[i].pCIH", APT_REFREG_IS_APTCIH);
    }

    nLoopCount = mButtonSet.capacity();
    for (int32_t i = 0; i < nLoopCount; i++)
    {
        APT_REGISTER_REFERENCE_ANONYMOUS_SAFE(mButtonSet.maElements[i], "AptAnimationTarget::mButtonSet.aElements", APT_REFREG_IS_APTVALUE);
    }

    nLoopCount = mListenerSet.capacity();
    for (int32_t i = 0; i < nLoopCount; i++)
    {
        APT_REGISTER_REFERENCE_ANONYMOUS_SAFE(mListenerSet.maElements[i], "AptAnimationTarget::mListenerSet.aElements", APT_REFREG_IS_APTVALUE);
    }

    nLoopCount = mMouseListenerSet.capacity();
    for (int32_t i = 0; i < nLoopCount; i++)
    {
        APT_REGISTER_REFERENCE_ANONYMOUS_SAFE(mMouseListenerSet.maElements[i], "AptAnimationTarget::mMouseListenerSet.aElements", APT_REFREG_IS_APTVALUE);
    }

    nLoopCount = mInputSet.capacity();
    for (int32_t i = 0; i < nLoopCount; i++)
    {
        APT_REGISTER_REFERENCE_ANONYMOUS_SAFE(mInputSet.maElements[i], "AptAnimationTarget::inputSet.aElements", APT_REFREG_IS_APTVALUE);
    }

    //  mDisplayList
    if(mDisplayList.pState)
    {
        mDisplayList.pState->RegisterReferences(NULL);
    }

    //  aActionPool
    mpAptActionPool->RegisterReferences();

    //  maIntervalTimers
    for(int32_t i = 0 ; i < GetMaxIntervalTimers() ; ++i)
    {
        if (maIntervalTimers[i].bValid == false)
        {
            continue;
        }

        APT_REGISTER_REFERENCE_ANONYMOUS(maIntervalTimers[i].pCBFunction, "AptAnimationTarget::maIntervalTimers[i].pCBFunction", APT_REFREG_IS_APTVALUE);
        APT_REGISTER_REFERENCE_ANONYMOUS(maIntervalTimers[i].pContext, "AptAnimationTarget::maIntervalTimers[i].pContext", APT_REFREG_IS_APTVALUE);

        nLoopCount = maIntervalTimers[i].pParams.size();
        for (int32_t j = 0; j < nLoopCount; j++)
        {
            AptValue * pValue = maIntervalTimers[i].pParams.at(j);
            APT_REGISTER_REFERENCE_ANONYMOUS(pValue, "AptAnimationTarget::maIntervalTimers[i].pParams", APT_REFREG_IS_APTVALUE);
        }
    }
    for(int32_t i = 0; i < GetDelayedReleaseListSize(); i++)
    {
        AptValue * pValue = sapDelayedReleaseList[i];
        if(pValue != NULL)
        {
            APT_REGISTER_REFERENCE_ANONYMOUS(pValue, "apDelayedReleaseList[i]", APT_REFREG_IS_APTVALUE);
        }
    }

    return ;
}

// Removes all the CIH references (that are in apDelayedReleaseList) which are referenced
// in various data structures inside AnimationTarget. Like various input, listener queues,
// or timer functions.
void AptAnimationTarget::RemoveCIHReferences()
{
    APT_REGISTER_REFERENCE_ANONYMOUS_SAFE(mpFocusButton,"AptAnimationTarget::mpFocusButton", APT_REFREG_IS_APTCIH);
    APT_REGISTER_REFERENCE_ANONYMOUS_SAFE(mpInputMask,  "AptAnimationTarget::mpInputMask", APT_REFREG_IS_APTCIH);

    for (int32_t i = 0; i < GetNewInstSize(); i++)
    {
        if(sapNewInsts[i] != NULL)
            APT_REGISTER_REFERENCE_ANONYMOUS_SAFE(sapNewInsts[i], "mapNewInsts Element", APT_REFREG_IS_APTVALUE);
    }

    int32_t nLoopCount = 0;
    for (int32_t i = 0; i < snBILCount; i++)
    {
        APT_REGISTER_REFERENCE_ANONYMOUS_SAFE(saButtonInstanceList[i].pCIH, "saButtonInstanceList Element", APT_REFREG_IS_APTCIH);
    }

    nLoopCount = mButtonSet.capacity();
    for (int32_t i = 0; i < nLoopCount; i++)
    {
        if(mButtonSet.maElements[i])
            APT_REGISTER_REFERENCE_ANONYMOUS_SAFE(mButtonSet.maElements[i], "mButtonSet Element", APT_REFREG_IS_APTVALUE);
    }

    nLoopCount = mListenerSet.capacity();
    for (int32_t i = 0; i < nLoopCount; i++)
    {
        if(mListenerSet.maElements[i])
            APT_REGISTER_REFERENCE_ANONYMOUS_SAFE(mListenerSet.maElements[i], "mListenerSet Element", APT_REFREG_IS_APTVALUE);
    }

    nLoopCount = mMouseListenerSet.capacity();
    for (int32_t i = 0; i < nLoopCount; i++)
    {
        if(mMouseListenerSet.maElements[i])
            APT_REGISTER_REFERENCE_ANONYMOUS_SAFE(mMouseListenerSet.maElements[i], "mMouseListenerSet Element", APT_REFREG_IS_APTVALUE);
    }

    nLoopCount = mInputSet.capacity();
    for (int32_t i = 0; i < nLoopCount; i++)
    {
        if(mInputSet.maElements[i])
            APT_REGISTER_REFERENCE_ANONYMOUS_SAFE(mInputSet.maElements[i], "inputSet Element", APT_REFREG_IS_APTVALUE);
    }

    //  maIntervalTimers
    for(int32_t i = 0 ; i < GetMaxIntervalTimers() ; ++i)
    {
        if (maIntervalTimers[i].bValid == false)
        {
            continue;
        }

        maIntervalTimers[i].pCBFunction->RegisterReferences();
        maIntervalTimers[i].pContext->RegisterReferences();

        nLoopCount = maIntervalTimers[i].pParams.size();
        for (int32_t j = 0; j < nLoopCount; j++)
        {
            AptValue * pValue = maIntervalTimers[i].pParams.at(j);
            APT_REGISTER_REFERENCE_ANONYMOUS_SAFE(pValue, "IntervalTimerParam", APT_REFREG_IS_APTVALUE);
            if(pValue != maIntervalTimers[i].pParams.at(j))
            {
                APT_ASSERT(pValue == gpUndefinedValue);
                maIntervalTimers[i].pParams.SetAt(j, gpUndefinedValue);
            }
        }
    }
    return ;
}

// This does some crazy stuff to figure out what the valid focus button is
void AptAnimationTarget::SetValidFocusButton()
{
    int32_t nX=0, nY=0;

    if (mpFocusButton == NULL || GetCharacterGridPosition(mpFocusButton->GetInstanceName(), &nX, &nY) == false)
    {
        // roll out current bad focus
        if (mpFocusButton)
        {
            mpFocusButton->gotoState(AptCharacterButtonRecordState_Up);
            DoButtonActions(mpFocusButton, AptActionConditionFlag_OverUpToIdle);
        }

        APT_DECSAFE(mpFocusButton);
        mpFocusButton = 0;

        // find a good focus button
        int32_t nCount = 0;
        for (int32_t i = 0; i < mButtonSet.capacity(); i++)
        {
            if (nCount == mButtonSet.mnElements)
                break;
            if (mButtonSet.maElements[i] == NULL)
                continue;

            if (mButtonSet.maElements[i]->GetInstanceName().IsEmpty() == false)
            {
                if (GetCharacterGridPosition(mButtonSet.maElements[i]->GetInstanceName(), &nX, &nY))
                {
                    mpFocusButton = mButtonSet.maElements[i];
                    APT_INC(mpFocusButton);
                    break;
                }
            }
            nCount++;
        }

        // roll into new focus
        if (mpFocusButton)
        {
            mpFocusButton->gotoState(AptCharacterButtonRecordState_Over);
            DoButtonActions(mpFocusButton, AptActionConditionFlag_IdleToOverUp);
        }
    }
}

void AptAnimationTarget::DragMovieClip()
{
    float fTmpX = snXMousePos - mDragPos.tx;                     // Update postion based on initial mouse click position
    float fTmpY = snYMousePos - mDragPos.ty;                     // Update postion based on initial mouse click position

    // Update MC position only if the new postion is within the boundary box given by the user.
    if(mDragPos.a != -9999.f && fTmpX < mDragPos.a)
    {
        fTmpX = mDragPos.a;
    }
    if(mDragPos.c != -9999.f && fTmpX > mDragPos.c)
    {
        fTmpX = mDragPos.c;
    }
    if(mDragPos.b != -9999.f && fTmpY < mDragPos.b)
    {
        fTmpY = mDragPos.b;
    }
    if(mDragPos.d != -9999.f && fTmpY > mDragPos.d)
    {
        fTmpY = mDragPos.d;
    }
    mpDragMC->c_cih()->SetProceduralProperty(AptProceduralProperty_X, fTmpX, true);
    mpDragMC->c_cih()->SetProceduralProperty(AptProceduralProperty_Y, fTmpY, true);
}

//
//
// AptIntervalTimer
//
//
// Clears the param list
void AptIntervalTimer::CleanParams()
{
    int i;
    int nP = pParams.size();
    for(i = 0; i < nP; i++)
    {
        pParams.pop();
    }
}

int32_t AptIntervalTimer::GenerateId()
{
    static int32_t snId = 0;
    snId++;
    return snId;
}

//
//
// AptActionQueueC
//
//
// Clears all actions from the action pool
void AptActionQueueC::ClearActions()
{
    AptActionPool *pCur = GetFirstItem();
    while(!IsLastItem(pCur))
    {
        if(pCur->eActionType == AAT_ACTION)
        {
            APT_DEC(pCur->action.pCIH);
        }
        else if (pCur->eActionType == AAT_FUNCTION)
        {
            APT_DEC(pCur->function.pContext);
            APT_DEC(pCur->function.pFuncDef);
        }
        else
        {
            APT_ASSERT(0);
        }
        pCur->eActionType = AAT_NONE;
        pCur = GetNextItem(pCur);
    }
    mpStartDeque = mpEndDeque = &maActionPool[0];
}

// Adds an item to the action pool
//
// The deque can get exhausted - this can happen in release builds as well (of course).
// We must therefore deal with it ALWAYS.
void AptActionQueueC::AddActionBack(AptActionBlock *pActionBlock, AptCIH *pCIH, AptInput input)
{
    APT_ASSERT(pCIH->getIsDefined());

    AptActionPool *pTempItem = IncrementDequeLocation(mpEndDeque);
    if(pTempItem != mpStartDeque)
    {
        mpEndDeque->eActionType = AAT_ACTION;
        mpEndDeque->action.nFrame = pCIH->GetSpriteInstBase()->mnGotoAnded;         // Set the frame this action was execute on to the queued obj
        mpEndDeque->action.pBlock = pActionBlock;
        mpEndDeque->action.pCIH = pCIH;
        APT_INC(pCIH);
        mpEndDeque->input = input;
        mpEndDeque = pTempItem;
    }
    else
    {
        APT_FAIL("Too many actions, increase AptInitParmsT::iActionPoolSize");
    }
}

// Adds an item to the action pool
//
// // The deque can get exhausted - this can happen in release builds as well (of course).
// // We must therefore deal with it ALWAYS.
void AptActionQueueC::AddActionFront(AptActionBlock *pActionBlock, AptCIH *pCIH, AptInput input)
{
    APT_ASSERT(pCIH->getIsDefined());

    AptActionPool *pTempItem = DecrementDequeLocation(mpStartDeque);
    if(pTempItem != mpEndDeque)
    {
        mpStartDeque = pTempItem;
        mpStartDeque->action.nFrame = pCIH->GetSpriteInstBase()->mnGotoAnded;           // Set the frame this action was execute on to the queued obj
        mpStartDeque->eActionType = AAT_ACTION;
        mpStartDeque->action.pBlock = pActionBlock;
        mpStartDeque->action.pCIH = pCIH;
        APT_INC(pCIH);
        mpStartDeque->input = input;
    }
    else
    {
        APT_FAIL("Too many actions, increase AptInitParmsT::iActionPoolSize");
    }
}

// Adds an item to the action pool
//
// // The deque can get exhausted - this can happen in release builds as well (of course).
// // We must therefore deal with it ALWAYS.
void AptActionQueueC::AddFunctionBack(AptCIH* pContext, AptValue* pFuncDef, int nParams, AptInput input)
{
    APT_ASSERT(pContext->getIsDefined());

    AptActionPool *pTempItem = IncrementDequeLocation(mpEndDeque);
    if(pTempItem != mpStartDeque)
        {
        mpEndDeque->eActionType = AAT_FUNCTION;
        mpEndDeque->input = input;
        mpEndDeque->function.pContext = pContext;
        APT_INC(mpEndDeque->function.pContext);
        mpEndDeque->function.pFuncDef = pFuncDef;
        APT_INC(mpEndDeque->function.pFuncDef);
        mpEndDeque->function.nParams = nParams;
        mpEndDeque = pTempItem;
        }
    else
    {
        APT_FAIL("Too many actions, increase AptInitParmsT::iActionPoolSize");
    }
}

// Adds an item to the action pool
//
// // The deque can get exhausted - this can happen in release builds as well (of course).
// // We must therefore deal with it ALWAYS.
void AptActionQueueC::AddFunctionFront(AptCIH* pContext, AptValue* pFuncDef, int nParams, AptInput input)
{
    APT_ASSERT(pContext->getIsDefined());

    AptActionPool *pTempItem = DecrementDequeLocation(mpStartDeque);
    if(pTempItem != mpEndDeque)
    {
        mpStartDeque = pTempItem;
        mpStartDeque->eActionType = AAT_FUNCTION;
        mpStartDeque->input = input;
        mpStartDeque->function.pContext = pContext;
        APT_INC(mpStartDeque->function.pContext);
        mpStartDeque->function.pFuncDef = pFuncDef;
        APT_INC(mpStartDeque->function.pFuncDef);
        mpStartDeque->function.nParams = nParams;
    }
    else
    {
        APT_FAIL("Too many actions, increase AptInitParmsT::iActionPoolSize");
    }
}

// Goes through the action queue and removes any pending actions for the pCIH passed in.
void AptActionQueueC::RemoveActionFor(AptCIH *pCIH)
{
    AptActionPool *pCur = GetFirstItem();
    while (!IsLastItem(pCur))
    {
        if(pCur->eActionType == AAT_ACTION)
        {
            if (pCur->action.pCIH == pCIH)
            {
                if (pCur == GetCurItem())
                {
                    pCur = GetNextItem(pCur);
                    continue;
                }
                if (pCur < mpEndDeque)
                {
                    APT_DEC(pCIH);
                    memmove(pCur, pCur + 1, (mpEndDeque - pCur - 1)*sizeof(AptActionPool));
                    mpEndDeque = DecrementDequeLocation( mpEndDeque );
                    break;
                }
                else if (pCur > mpStartDeque)
                {
                    APT_DEC(pCIH);
                    memmove(mpStartDeque + 1, mpStartDeque, (pCur - mpStartDeque)*sizeof(AptActionPool));
                    mpStartDeque = IncrementDequeLocation( mpStartDeque );
                    break;
                }
                else if (pCur == mpStartDeque)
    {
                    mpStartDeque = IncrementDequeLocation( mpStartDeque );
                    break;
                }
                else
        {
                    APT_ASSERT(NOT_REACHED);
                }
            }
        }
        pCur = GetNextItem(pCur);
        }
}

// Gets the deque size.
int32_t    AptActionQueueC::GetDequeSize() const
{
    int32_t iDelta = mpEndDeque - mpStartDeque;
    if (iDelta >= 0)
        {
        return  (iDelta);
        }

    //  Add the roll-over size
    iDelta = miActionPoolSize + iDelta;
    APT_ASSERT(iDelta > 0);             // iDelta should be now positive
    return  (iDelta);
}

// Gets the ActionPool pointer from a given index.
// The index is relative to the start of the deque.
AptActionQueueC::AptActionPool *  AptActionQueueC::GetDequeLocation(const int32_t iIndex) const
{
    int32_t iOffset = mpStartDeque - maActionPool;
    APT_ASSERT((iOffset >= 0) && (iOffset < miActionPoolSize));
    iOffset += iIndex;
    iOffset %= miActionPoolSize;
    if (iOffset >= 0)
    {
        return  (&maActionPool[iOffset]);
    }
    iOffset += miActionPoolSize;
    return  (&maActionPool[iOffset]);
}

// Registers references for GC objects inside action queue.
void AptActionQueueC::RegisterReferences()
{
    int nLoopCount = GetDequeSize();
    for (int i = 0; i < nLoopCount; i++)
    {
        AptActionPool * pActionPool;
        pActionPool = GetDequeLocation(i);
        if (pActionPool->eActionType == AAT_ACTION)
        {
            APT_REGISTER_REFERENCE_ANONYMOUS(pActionPool->action.pCIH, "AptAnimationPoolData::action.pCIH", APT_REFREG_IS_APTCIH);
        }
        else if (pActionPool->eActionType == AAT_FUNCTION)
        {
            APT_REGISTER_REFERENCE_ANONYMOUS(pActionPool->function.pContext, "AptAnimationPoolData::function.pContext", APT_REFREG_IS_APTCIH);
            APT_REGISTER_REFERENCE_ANONYMOUS(pActionPool->function.pFuncDef, "AptAnimationPoolData::function.pFuncDef", APT_REFREG_IS_APTVALUE);
        }
        else
        {
            APT_ASSERT(NOT_REACHED && "Encountered invalid pActionPool->eActionType");
        }
    }
}
