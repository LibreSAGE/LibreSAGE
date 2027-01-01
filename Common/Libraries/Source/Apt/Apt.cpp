// (c) 2005 Electronic Arts Inc.

// This is the main Apt file that has implementation for all the Apt API
// functions that can be called from outside.

#include <stdio.h>
#include <stdlib.h>
#include "_Apt.h"    // -- Include after stdio and stdlib.
#include "AptAnimationTarget.h"
#include "Display/AptDisplayListState.h"
#include "Display/AptDisplayList.h"
#include "AptValue/AptValueVector.h"
#include "AptObject/AptStringObject.h"
#include "AptObject/AptDate.h"
#include "AptObject/AptExternalFunction.h"
#include "AptObject/AptMathObj.h"
#include "AptObject/AptKey.h"
#include "AptObject/AptLoadVars.h"
#include "AptObject/AptSound.h"
#include "AptObject/AptTextFormat.h"
#include "AptObject/AptMouse.h"
#include "AptObject/AptError.h"
#include "AptObject/AptStage.h"
#include "AptObject/AptScriptColour.h"
#include "AptObject/AptMovieClip.h"
#include "AptObject/AptXmlNode.h"
#include "AptObject/AptXml.h"
#include "AptObject/AptXmlAttributes.h"
#include "AptObject/AptGlobalObject.h"
#include "AptObject/AptGlobalExtensionObject.h"
#include "AptExtObject.h"
#include "AptFrameStack.h"
#include "MainInline.h"
#include "AptRenderItem.h"
#include "Display/AptRenderingContext.h"
#include "AptTarget.h"
#include "SDK/AptExtObjectRegistry.h"

    #define APT_SAVEINPUTS_RECORD_SIZE_SAVER       5

void CleanAllNativeFunctions();

static bool         gbInitialized = false;

AptUserFunctions    gAptFuncs;
AptInput            gNullInput = 0;
int                 gbSavedInputsEnabled = 0;
unsigned int        gnCurTick;
bool                gbGarbageCollectThisFrame = false;
AptValueVector *    gpValuesToRelease = NULL;
AptNativeString     gstrTempString;
bool                gbBackgroundColorSet; // bg color can only be set once.

// we can save the incoming parameters to AptInitialize in this as we might need them later for AptReset
AptInitParmsT       gAptInitParms;

DOGMA_PoolManager       * gpNonGCPoolManager;
AptValueGC_PoolManager  * gpGCPoolManager;

AptUserFunctions& AptGetUserFuncs( void )
{
    return gAptFuncs;
}

AptGlobalExtensionObject* AptGetGlobalExtensionObject( void )
{
    return gpGlobalExtensionObject;
}

AptValueVector *    gpZombieVector = NULL;

bool bDefaultMouseWheel = false;
SavedInputPlayback gSIPlayback;

AptSavedInputCheckpoints *gpSavedInputCheckpoints;

static void _passthruToMemFree(void *p, size_t size)
{
    gAptFuncs.pfnMemFree(p);
}

// Constructor that initializes all callback function pointers to zero.
AptUserFunctions::AptUserFunctions()
{
    pfnMemAlloc = 0 ;
    pfnMemFree = 0 ;
    pfnMemFreeSize = 0 ;
    pfnAssertFail = 0 ;
    pfnSetBackgroundColour = 0 ;
    pfnDebugPrint = 0 ;
    pfnDebugAddSavedInput = 0 ;
    pfnDebugSetScreenGrabPending = 0 ;
    pfnLoadAnimation = 0 ;
    pfnFreeAnimation = 0 ;
    pfnFreeConstantTable = 0 ;
    pfnCommand = 0 ;
    pfnLoadVariables = 0 ;
    pfnLoadVariablesNULL = 0 ;
    pfnSetExternVariable = 0 ;
    pfnGetExternVariable = 0 ;
    pfnSendVariables = 0 ;
    pfnAllocateString = 0 ;
    pfnDeallocateString = 0 ;
    pfnDrawString = 0 ;
    pfnLoadSound = 0 ;
    pfnFreeSound = 0 ;
    pfnStartSound = 0 ;
    pfnStartSoundStream = 0 ;
    pfnLoadTexture = 0 ;
    pfnFreeTexture = 0 ;
    pfnBindTexture = 0 ;
    pfnLoadRenderingUnit = 0 ;
    pfnFreeRenderingUnit = 0 ;
    pfnSetVertexMatrix = 0 ;
    pfnSetColourTransform = 0 ;
    pfnDrawRenderingUnit = 0 ;
    pfnCustomControlRender = 0 ;
    pfnPointHitTest = 0 ;
    pfnGetRealTimeClock = 0 ;
    pfnGetBytesTotal = 0 ;
    pfnGetBytesLoaded = 0 ;
    pfnGetStageHeight = 0;
    pfnGetStageWidth = 0;
    pfnCustomSavedInputHandler = 0 ;
}

void AptAssert(const char *statement, const char *file, int line)
{
    if (gAptFuncs.pfnAssertFail)
    {
        gAptFuncs.pfnAssertFail(statement, file, line);
    }
}

void AptDebuggerPrint(int32_t, const char *szFormat, ...)
{
    char szBuf[4096];

    va_list args;
    va_start(args, szFormat);
    vsnprintf(szBuf, sizeof(szBuf), szFormat, args);
    va_end(args);

    if (gAptFuncs.pfnDebugPrint)
    {
        gAptFuncs.pfnDebugPrint("%s", szBuf);
    }
}

void AptInitialize(const AptInitParmsT *pAptInitParms)
{
    APT_ASSERT(!gbInitialized);

    gAptInitParms = pAptInitParms ? *pAptInitParms : AptInitParmsT();

    APT_ASSERT((gAptInitParms.iRegArraySize > 4) && "Register Array Size must be at least 4. Flash regularly uses these");

    if (gstrTempString.IsValid() == false)
    {
        gstrTempString.Validate();
    }
    bDefaultMouseWheel = gAptInitParms.bDefaultMouseWheelFlag;
    APT_ASSERT(gAptFuncs.pfnMemAlloc);
    APT_ASSERT(gAptFuncs.pfnMemFree);
    if (gAptFuncs.pfnMemFreeSize == 0)
    {
        gAptFuncs.pfnMemFreeSize = _passthruToMemFree;
    }
    APT_ASSERT(gAptFuncs.pfnSetBackgroundColour);
    APT_ASSERT(gAptFuncs.pfnDebugPrint);
    APT_ASSERT(gAptFuncs.pfnDebugAddSavedInput);
    APT_ASSERT(gAptFuncs.pfnDebugSetScreenGrabPending);
    APT_ASSERT(gAptFuncs.pfnLoadAnimation);
    APT_ASSERT(gAptFuncs.pfnFreeConstantTable);
    APT_ASSERT(gAptFuncs.pfnFreeAnimation);
    APT_ASSERT(gAptFuncs.pfnCommand);
    APT_ASSERT(gAptFuncs.pfnLoadVariables);
    APT_ASSERT(gAptFuncs.pfnSetExternVariable);
    APT_ASSERT(gAptFuncs.pfnGetExternVariable);
    APT_ASSERT(gAptFuncs.pfnAllocateString);
    APT_ASSERT(gAptFuncs.pfnDeallocateString);
    APT_ASSERT(gAptFuncs.pfnDrawString);
    APT_ASSERT(gAptFuncs.pfnLoadSound);
    APT_ASSERT(gAptFuncs.pfnFreeSound);
    APT_ASSERT(gAptFuncs.pfnStartSound);
    APT_ASSERT(gAptFuncs.pfnStartSoundStream);
    APT_ASSERT(gAptFuncs.pfnLoadTexture);
    APT_ASSERT(gAptFuncs.pfnFreeTexture);
    APT_ASSERT(gAptFuncs.pfnBindTexture);
    APT_ASSERT(gAptFuncs.pfnLoadRenderingUnit);
    APT_ASSERT(gAptFuncs.pfnFreeRenderingUnit);
    APT_ASSERT(gAptFuncs.pfnSetVertexMatrix);
    APT_ASSERT(gAptFuncs.pfnSetColourTransform);
    APT_ASSERT(gAptFuncs.pfnDrawRenderingUnit);
    APT_ASSERT(gAptFuncs.pfnCustomControlRender);
    APT_ASSERT(gAptFuncs.pfnGetStageHeight);
    APT_ASSERT(gAptFuncs.pfnGetStageWidth);

    AptGC::Initialize();

    AptAnimationTarget::SetupStaticData(gAptInitParms);
    AptNativeString::MemInitialize(&gAptFuncs);
    StringPool::Initialize(gAptInitParms.iStringPoolSize);
    gpValuesToRelease = new AptValueVector(gAptInitParms.iDeferedVectorSize);

    gpZombieVector = gAptInitParms.iZombieVectorSize ? new AptValueVector(gAptInitParms.iZombieVectorSize) : NULL;

    // Global values like gpUndefinedValue have to exist before any other object is created.
    AptValueInitialize();
    gAptActionInterpreter.initialize(gAptInitParms);

    gpSavedInputCheckpoints = new AptSavedInputCheckpoints();

    gpTarget = new AptTarget(&gAptInitParms);

    gbInitialized = true;
}

// Clears all global objects and the display list and cancels pending file operations, so that Apt is
// in the state right after AptInitialize. The pools keep their size.
void AptReset()
{
    APT_ASSERT(GetTarget()->GetAnimationTarget());

    gAptActionInterpreter.bShutDown = true;
    AptScriptFunctionBase::ShutdownStaticData();
    GetTarget()->GetAnimationTarget()->PreDestroy();

    AptUpdateZombieVector(true);

    GetTarget()->Shutdown();
    delete gpSavedInputCheckpoints;

    AptValueShutdown(true);
    CleanAllNativeFunctions();

    AptGC::CleanAll();
    AptValueShutdownRemaining();

    // this has to be done later after garbage collection
    gpValuesToRelease->ReleaseValues();

    delete gpTarget;
    gpTarget = new AptTarget(&gAptInitParms);

    AptValueInitialize();
    AptScriptFunctionBase::InitializeStaticData(gAptInitParms);

    gpSavedInputCheckpoints = new AptSavedInputCheckpoints();

    GetTarget()->GetAnimationTarget()->Reset();
    gAptActionInterpreter.bShutDown = false;
}

// Cleans up everything that was created since AptInitialize.
void AptShutdown(int bQuiet)
{
    APT_ASSERT(gbInitialized);
    gAptActionInterpreter.bShutDown = true;
    gbInitialized = false;

    //  Before Garbage Collection, we clean all the native functions
    CleanAllNativeFunctions();

    gpTarget->GetAnimationTarget()->PreDestroy();
    gpTarget->GetAnimationTarget()->CleanRemList();

    AptValueShutdown(bQuiet);

    AptUpdateZombieVector(true);

    delete gpSavedInputCheckpoints;
    gpSavedInputCheckpoints = NULL;

    AptGC::CleanAll();

    // this has to be done later after garbage collection
    gpValuesToRelease->ReleaseValues();

    delete gpZombieVector;
    gpZombieVector = NULL;

    gAptActionInterpreter.shutdown();

    AptAnimationTarget::CleanupStaticData();

    delete gpTarget;
    gpTarget = NULL;

    AptValueShutdownRemaining();
    gstrTempString.Clear();

    StringPool::Teardown();

    //  We need to destruct gpValuesToRelease after StringPool::Teardown()
    //  Because the clamped strings will be destructed here and added in the gpValuesToRelease vector
    gpValuesToRelease->ReleaseValues();
    delete gpValuesToRelease;
    gpValuesToRelease = NULL;

    AptInteger::ClearPool();
    AptFloat::ClearPool();
    StringPool::ClearTemporaryPool();

    AptNativeString::MemUninitialize();
}

// Sets up the Allocator used by Apt and it's support logic.
//
// This MUST be donw prior to AptInitialize.
void AptAllocatorInitialize(size_t nGCMainPoolSize,    size_t nGCOverflowPoolSize,
                            size_t nNonGCMainPoolSize, size_t nNonGCOverflowPoolSize)
{
    APT_ASSERT(!gbInitialized && "Apt Allocator must be initialized before Apt Core!" );
    AptValueGC_PoolManager::StaticInitialize();
    gpNonGCPoolManager = new DOGMA_PoolManager(     nNonGCMainPoolSize, nNonGCOverflowPoolSize, 4, 256, 0,false,0, true);
    gpGCPoolManager    = new AptValueGC_PoolManager(static_cast<uint32_t>(nGCMainPoolSize), static_cast<uint32_t>(nGCOverflowPoolSize));
}

// Cleans up the allocator and releases all resources.
//
// This also reports what is still allocated.
void AptAllocatorShutdown()
{
    APT_ASSERT(!gbInitialized && "Apt Allocator must be shutdown after Apt Core!" );

    if (gpNonGCPoolManager->mnItemsAllocated != 0)
    {
        APT_DEBUGPRINT(APT_DEBUG_MSG_DEFAULT_LVL, "Apt: %u items are still allocated\n", gpNonGCPoolManager->mnItemsAllocated);
    }

    for (AptValue *pCurrent = gpGCPoolManager->GetFirstAptValue(); pCurrent != NULL; pCurrent = gpGCPoolManager->GetNextAptValue(pCurrent))
    {
        APT_DEBUGPRINT(APT_DEBUG_MSG_DEFAULT_LVL, "Apt: a value is still allocated, this:%p type:%d size:%u\n", (void *)pCurrent, (int)pCurrent->getVtblIndex(), AptGetSizeOfAptValue(pCurrent));
    }

    delete gpNonGCPoolManager;
    delete gpGCPoolManager;

    gpNonGCPoolManager = 0;
    gpGCPoolManager = 0;
}

void    CleanAllNativeFunctions()
{
    AptArray::CleanNativeFunctions();
    AptDate::CleanNativeFunctions();
    AptMathObj::CleanNativeFunctions();
    AptKey::CleanNativeFunctions();
    AptMouse::CleanNativeFunctions();
    AptLoadVars::CleanNativeFunctions();
    AptSound::CleanNativeFunctions();
    AptScriptColour::CleanNativeFunctions();
    AptXml::CleanNativeFunctions();
    AptXmlNode::CleanNativeFunctions();
    AptCIH::CleanNativeFunctions();
    AptString::CleanNativeFunctions();
    AptError::CleanNativeFunctions();
    AptStage::CleanNativeFunctions() ;
}

void AptCompleteAnimationAsyncLoad(AptFilePtr file, void *pData, void *pConstTable, void *pUserData)
{
    GetTarget()->GetLoader()->CompleteAnimationLoad(file, pData, pConstTable, pUserData);
}

AptCIH *_AptGetAnimationAtLevel(int32_t nLevel)
{
    if (GetTarget() == NULL || (!GetTarget()->GetAnimationTarget() || !GetTarget()->GetAnimationTarget()->GetDisplayList()->pState))
    {
        return NULL;
    }

    AptCIH *pCur = GetTarget()->GetAnimationTarget()->GetDisplayList()->pState->GetFirstItem();

    while (pCur)
    {
        if (pCur->GetDepth() == nLevel)
        {
            return pCur;
        }
        pCur = pCur->GetDisplayListNext();
    }

    AptCIH *pEmpty = new AptCIH(NULL, NULL);

    pEmpty->SetDepth(nLevel);
    pEmpty->setGCRoot(1);
    GetTarget()->GetAnimationTarget()->GetDisplayList()->pState->insert(nLevel, pEmpty);

    return pEmpty;
 }

void AptGetAnimationSize(int *pnWidth, int *pnHeight)
{
    APT_ASSERT(gbInitialized);
    if (!GetTarget()->GetAnimationTarget() ||
        !GetTarget()->GetAnimationTarget()->GetDisplayList()->pState)
    {
        return ;
    }

    AptCIH *pNext = GetTarget()->GetAnimationTarget()->GetDisplayList()->pState->GetFirstItem();

    if ( pNext != NULL && pNext->GetCharacterInst() && pNext->IsAnimationInst())
    {
        AptCharacterAnimationInst *pSprInst = pNext->GetAnimationInst();

        if (pnWidth)
            *pnWidth = pSprInst->GetCharacterConst()->animation.nWidth;

        if (pnHeight)
            *pnHeight = pSprInst->GetCharacterConst()->animation.nHeight;
    }
    else
    {
        if (pnWidth)
            *pnWidth = 0;
        if (pnHeight)
            *pnHeight = 0;
    }
}

void AptSetValidFocusButton()
{
    GetTarget()->GetAnimationTarget()->SetValidFocusButton();
}

void AptLoadAnimation(const char *szBaseName, const char *szTarget)
{
    APT_ASSERT(gbInitialized);

    AptNativeString sTarget(szTarget);
    APT_ASSERT(sTarget != AptNativeString("#import") && "Please use AptPreloadFile instead of a target of '#import' now.");

    // Each Animation can only have one background color. This value is reset
    // every time the game (or viewer) loads a new animation.
    gbBackgroundColorSet = false;

    // Animations always end in ".swf" so make sure the filename ends in .swf.
    AptNativeString fileName(szBaseName);
    if (!fileName.EndWithIgnoreCase(".swf"))
    {
        fileName += ".swf";
    }

    GetTarget()->GetLinker()->Load(fileName, sTarget);
}

AptFilePtr AptPreloadAnimation(const char *szBaseName)
{
    // Animations always end in ".swf" so make sure the filename ends in .swf.
    AptNativeString fileName(szBaseName);
    if (!fileName.EndWithIgnoreCase(".swf"))
    {
        fileName += ".swf";
    }

    AptFilePtr fp = GetTarget()->GetLoader()->Load(fileName);
    return fp;
}

void AptAddCustomSavedInput(void * pBuffer, unsigned int nSize)
{
    if (gbSavedInputsEnabled)
    {
        AptSavedInputRecordCustom inputRecord;
        inputRecord.nTick      = gnCurTick;
        inputRecord.nInputType = INPUT_CUSTOM;
        APT_ASSERT(nSize <= 0xFFFF && "Saved Custom Event handler cannot handle a buffer of this size!");
        inputRecord.nInputBufferSize = static_cast<uint16_t>(nSize);

        gAptFuncs.pfnDebugAddSavedInput(&inputRecord, sizeof(AptSavedInputRecordCustom) );
        gAptFuncs.pfnDebugAddSavedInput( (AptSavedInputRecord*) pBuffer, nSize);
    }
}

void AptCancelPreloadedAnimation(const char *szBaseName)
{
    GetTarget()->GetLoader()->CancelPreloadedAnimation(AptNativeString(szBaseName));
}

bool AptIsFileLoaded(AptFilePtr file)
{
    bool bResult = file.pData != NULL && file->GetState() == AptFile::Resolved;
    return bResult;
}

// Saves off the screen state record for the saved inputs file
static void _addScreenGrabToSavedInputs()
{
    if (gbSavedInputsEnabled)
    {
        char szBuf[16];
        sprintf(szBuf, "%06d", gnCurTick);
        gAptFuncs.pfnDebugSetScreenGrabPending(szBuf);

        AptSavedInputRecordInput inputRecord;
        inputRecord.nTick = gnCurTick;
        inputRecord.nInput = SET_SCREENGRAB_INPUT();
        gAptFuncs.pfnDebugAddSavedInput(&inputRecord, APT_SAVEINPUTS_RECORD_SIZE_SAVER);
    }
}

static int _tick(unsigned int nDeltaTime, AptAnimLevelE eAnimLevels)
{
    {
    int bAdvancedFrame = 0;

    AptAnimationTarget * pAnimTarget = GetTarget()->GetAnimationTarget();
    AptCIH * pRootItem = GetTarget()->GetAnimationTarget()->GetDisplayList()->pState->GetFirstItem();

    if (!pRootItem->IsAnimationInst())
        {
        return bAdvancedFrame;
        }

    AptCharacterAnimationInst *pAnimInst = pRootItem->GetAnimationInst();

    nDeltaTime += pAnimInst->mnLeftoverTime;
    unsigned int nMillisecondsPerFrame = pAnimInst->GetCharacterConst()->animation.nMillisecondsPerFrame;

    while (nDeltaTime >= nMillisecondsPerFrame)
    {
        APT_ASSERT(gAptActionInterpreter.stack.GetSize() == 0);

        pAnimTarget->TickIntervalTimers(nMillisecondsPerFrame);
        pAnimTarget->GetDisplayList()->tick(eAnimLevels, true);       // pass in the animLevels to do selective processing
        pAnimTarget->RunActions();
        pAnimTarget->ProcessInputs();

        GetTarget()->GetLinker()->Update();

        APT_ASSERT(gAptActionInterpreter.stack.GetSize() == 0);

        nDeltaTime      -= nMillisecondsPerFrame;
        gnCurTick       += nMillisecondsPerFrame;

        bAdvancedFrame = 1;

        if (!pAnimTarget->GetDisplayList()->pState->GetFirstItem()->IsAnimationInst())
        {
            return bAdvancedFrame;
        }

        if (gbSavedInputsEnabled) break;
    }

    // must check again, because it could have been unloaded
    if (GetTarget()->GetAnimationTarget()->GetDisplayList()->pState->GetFirstItem()->IsAnimationInst())
    {
        AptCharacterAnimationInst *pAnimInst = GetTarget()->GetAnimationTarget()->GetDisplayList()->pState->GetFirstItem()->GetAnimationInst();
        pAnimInst->mnLeftoverTime = nDeltaTime;
    }

    GetTarget()->GetAnimationTarget()->ClearBIL();
    // The AppendButtonToBIL() call in AptRenderItem.cpp was incorrectly placed and hence the precision to sense mouse over button was way off
    uint32_t (*pOldButtonValue) (AptCIH * pCIH, void * pVoid) = AptCIH::sCIHButtonProcessCb;
    AptCIH::sCIHButtonProcessCb = AptCIH::ProcessButtonState;

    uint32_t (*pOldValue1) (AptCIH * pCIH, void * pVoid) = AptCIH::sCIHProcessCb1;
    uint32_t (*pOldValue2) (AptCIH * pCIH, void * pVoid) = AptCIH::sCIHProcessCb2;
    AptCIH::sCIHProcessCb1 = AptCIH::ProcessCustomControls;
    AptCIH::sCIHProcessCb2 = AptCIH::ProcessMaskMatricies;
    AptDisplayList::GeneralisedProcess(GetTarget()->GetAnimationTarget()->GetDisplayList(), NULL, eAnimLevels, true) ;
    AptCIH::sCIHProcessCb1 = pOldValue1 ;
    AptCIH::sCIHProcessCb2 = pOldValue2 ;

    AptCIH::sCIHButtonProcessCb = pOldButtonValue;

    return bAdvancedFrame;
    }
}

static void _playbackSavedInputs(unsigned int nDeltaTime, AptAnimLevelE eAnimLevels = AptAnimLevel_ALL)
{
    unsigned int nTargetTime = gSIPlayback.nCurTick + nDeltaTime;
    unsigned int nTick;

    for (;gSIPlayback.pSavedInputs;)
    {
        APT_ASSERT(gSIPlayback.nCurTick <= nTargetTime);
        if (gSIPlayback.nCurTick == nTargetTime)
            break;

        // make sure all the necessary animations are loaded before continuing
        if (gpSavedInputCheckpoints->CanContinueSavedInputs())
        {
            while ((nTick = GET_UNALIGNED_U32(gSIPlayback.pCurSavedInput)) <= gSIPlayback.nCurTick)
            {
                APT_ASSERT(nTick == gSIPlayback.nCurTick);
                gSIPlayback.pCurSavedInput += sizeof(unsigned int);

                switch(GET_TYPE_INPUT(gSIPlayback.pCurSavedInput))
                {
                case INPUT_MOUSE:
                case INPUT_KEYBOARD:
                    {
                        unsigned int nInput = GET_UNALIGNED_U32( gSIPlayback.pCurSavedInput );
                        gSIPlayback.pCurSavedInput += 4;
                        unsigned int nKeyCode = 0;
                        GET_ACTION_TYPE(nInput, nKeyCode);
                        switch(nKeyCode)
                        {
                            case AptInputType_LeftAnalogStick:
                            case AptInputType_RightAnalogStick:
                                GetTarget()->GetAnimationTarget()->AddAnalogInput(*((AptAnalogStickInfo *)gSIPlayback.pCurSavedInput));
                                gSIPlayback.pCurSavedInput += sizeof(AptAnalogStickInfo);
                                break;
                            default:
                                GetTarget()->GetAnimationTarget()->AddInput(nInput);
                                break;
                        }
                        break;
                     }
                case INPUT_CHECKPOINT:
                    {
                        APT_ASSERT(INPUT_IS_CHECKPOINT(gSIPlayback.pCurSavedInput));
                        char *szName = (char *)++gSIPlayback.pCurSavedInput;
                        gSIPlayback.pCurSavedInput += strlen(szName) + 1;

                        gpSavedInputCheckpoints->Checkpoint(AptNativeString(szName));
                        break;
                    }
                case INPUT_OTHER:
                    {
                        switch(GET_OTHER_INPUT_TYPE(gSIPlayback.pCurSavedInput))
                        {
                        case INPUT_SCREENGRAB:
                            {
                                gSIPlayback.pCurSavedInput++;
                                if (!gbSavedInputsEnabled) // if we're saving inputs, we want to do this at the normal saved input time
                                {
                                    char szBuf[16];
                                    sprintf(szBuf, "%06d", gSIPlayback.nCurTick);
                                    gAptFuncs.pfnDebugSetScreenGrabPending(szBuf);
                                }
                                break;
                            }
                        case INPUT_CUSTOM:
                            {
                                gSIPlayback.pCurSavedInput += 2;
                                uint32_t nCustomMessageBytes = GET_UNALIGNED_U16( gSIPlayback.pCurSavedInput );
                                gSIPlayback.pCurSavedInput += 2;

                                APT_ASSERT(gAptFuncs.pfnCustomSavedInputHandler && "Custom Input handler found but not handler present!");

                                if(gAptFuncs.pfnCustomSavedInputHandler)
                                {
                                    gAptFuncs.pfnCustomSavedInputHandler(gSIPlayback.pCurSavedInput, nCustomMessageBytes);
                                }

                                gSIPlayback.pCurSavedInput += nCustomMessageBytes;
                                break;
                            }
                        default:
                            APT_ASSERT(false && "Unknown Saved Input Type Reached!!!");
                        }
                        break;
                    }
                default:
                    // do nothing
                    APT_ASSERT(false && "Unknown Saved Input Type Reached!!!");
                        break;
                }

                APT_ASSERT((gSIPlayback.pCurSavedInput - gSIPlayback.pSavedInputs) <= gSIPlayback.nInputFileSize);
            }
        }
        else
        {
            // $HACK!!! We need to get this outta here with a revamp of the saved inputs. The problem is that interval timers are not tracked as it stands
            // so timing issues can (and did) arise.
            // If we couldn't tick because files weren't loaded, at least make sure we have played the interval timer (in case that is what loaded the file we are waiting on)
            nTick = GET_UNALIGNED_U32(gSIPlayback.pCurSavedInput);

            int timeToSkip = nTick - gSIPlayback.nCurTick;
            timeToSkip--;

            if(timeToSkip > 0)
            {
                GetTarget()->GetAnimationTarget()->TickIntervalTimers(16);
            }
        }

        if ((gSIPlayback.pCurSavedInput - gSIPlayback.pSavedInputs) >= gSIPlayback.nInputFileSize)
        {
            APT_DEBUGPRINT(APT_DEBUG_MSG_DEFAULT_LVL, "Playback of inputs completed.\n");
            gSIPlayback.pSavedInputs = NULL; // we aren't responsible for this memory
            gSIPlayback.pCurSavedInput = NULL;

            if (gbSavedInputsEnabled)
            {
                APT_DEBUGPRINT(APT_DEBUG_MSG_DEFAULT_LVL, "  Turning off saved inputs too.\n");
                gbSavedInputsEnabled = 0;
            }
            break;
        }

        // make sure all the necessary animations are loaded before continuing

        int bCorrectAnimsLoaded = gpSavedInputCheckpoints->CanContinueSavedInputs();

        if (bCorrectAnimsLoaded
            && GetTarget()->GetAnimationTarget()->GetDisplayList()->pState->GetFirstItem()
            && GetTarget()->GetAnimationTarget()->GetDisplayList()->pState->GetFirstItem()->IsAnimationInst())
        {
            // Shouldn't be queuing frames in playback, but passing in an arbitrary number so that it has one.
            if (_tick(1, eAnimLevels))
            {
                _addScreenGrabToSavedInputs();
            }
            gSIPlayback.nCurTick++;
        }
        else
        {
            GetTarget()->GetLinker()->Update();
            break;
        }
    }
}

static void _AptInternalUpdate(unsigned int nDeltaTime, AptAnimLevelE eAnimLevels)
{
    APT_ASSERT(gbInitialized);

    // Grab a reference to all loaded files before we start doing the update
    // This is so that if a block of code, or a user callback unloads the animation
    // we're currently executing, we don't be freeing the data we're using
    // Don't make it a Vector, as it previously was, otherwise we're thrashing dynamic memory
    // while doing an Update.
    // The sole purpose of this is to increment the reference counts until the end of the function.
    AptFilePtr aLoadedFiles[APT_MAX_FILES_LOADED];
    GetTarget()->GetLoader()->GetFileVector(aLoadedFiles, APT_ARRAYSIZE(aLoadedFiles));

    if (gSIPlayback.pSavedInputs)
    {
        _playbackSavedInputs(nDeltaTime, eAnimLevels);
    }

    else
    {
        if (GetTarget()->GetAnimationTarget()->GetDisplayList()->pState->GetFirstItem() != NULL && GetTarget()->GetAnimationTarget()->GetDisplayList()->pState->GetFirstItem()->IsAnimationInst())
        {
            if (_tick(nDeltaTime, eAnimLevels))
            {
                _addScreenGrabToSavedInputs();
            }
        }
        else
        {
            GetTarget()->GetLinker()->Update();

            // If there isn't anything to do, inc the tick. This gets around timing issues in loading the first swf and
            // it loading other files. It is a Hack for now until we get time to investigate a better solution. It should
            // pose no real danger.
            gnCurTick++;

            // discard all inputs if we didn't have anywhere to send them.
            // this is slightly wrong, because we shouldn't discard inputs until the next "frame", but since nothings loaded we
            // can't tell when the next frame is. If the user is always calling AptUpdate/AptRender, and just leaving an empty
            // movie always loaded, and passing inputs to Apt, then they expect that input buffers shouldn't overflow
            // (reasonably), so we do this here.
            GetTarget()->GetAnimationTarget()->SetQueuedInputsSize(0);
        }
    }

    //  Try to release all the registered objects
    gpValuesToRelease->ReleaseValues();

    //  If needed garbage collect
    if (gbGarbageCollectThisFrame)
    {
        AptGC::CleanUnreachable();
        gbGarbageCollectThisFrame = false;
    }

    APT_ASSERT(gAptActionInterpreter.stack.GetSize() == 0);
}

static void _AptInternalRender(AptAnimLevelE eAnimLevels)
{
    APT_ASSERT(gbInitialized);

    if (!GetTarget()->GetAnimationTarget()) return;

    // Keeps the files loaded while they are drawn.
    AptFilePtr aLoadedFiles[APT_MAX_FILES_LOADED];
    if (GetTarget()->GetLoader())
        GetTarget()->GetLoader()->GetFileVector(aLoadedFiles, APT_ARRAYSIZE(aLoadedFiles));

    gpRenderingContext->reset();
    AptDisplayList::render(GetTarget()->GetAnimationTarget()->GetDisplayList()->pState->GetFirstItem(), gpRenderingContext, AptMaskRenderOperation_None, 0, eAnimLevels, true);
}

void AptUpdate(unsigned int nDeltaTime, AptAnimLevelE eAnimLevels)
{
    _AptInternalUpdate(nDeltaTime, eAnimLevels);
}

void AptRender(uint32_t, AptAnimLevelE eAnimLevels)
{
    _AptInternalRender(eAnimLevels);
}

void AptSetMousePosition(int nX, int nY)
{
    if (!gbInitialized)
    {
        APT_DEBUGPRINT(APT_DEBUG_MSG_DEFAULT_LVL, "WARNING: trying to set mouse position when Apt not initalized\n");
        return;
    }

    if (gSIPlayback.pSavedInputs)
        return;

    if (GetTarget()->GetAnimationTarget())
        GetTarget()->GetAnimationTarget()->AddInput(nX, nY);
}

void AptAddToInputQueue(AptInputType eInput, AptInputState eState, AptInputController eController)
{
    if (!gbInitialized)
    {
        APT_DEBUGPRINT(APT_DEBUG_MSG_DEFAULT_LVL, "WARNING: trying to add input when Apt not initalized\n");
        return;
    }

    if (gSIPlayback.pSavedInputs)
        return;

    if (GetTarget()->GetAnimationTarget())
    {
        GetTarget()->GetAnimationTarget()->AddInput(eInput, eState, eController);
    }
}

void AptAddToInputAnalogQueue(AptAnalogStickInfo pAnalogInput)
{
    if (!gbInitialized)
    {
        APT_DEBUGPRINT(APT_DEBUG_MSG_DEFAULT_LVL, "WARNING: trying to add input when Apt not initalized\n");
        return;
    }

    if (gSIPlayback.pSavedInputs)
        return;

    if (GetTarget()->GetAnimationTarget())
        GetTarget()->GetAnimationTarget()->AddAnalogInput(pAnalogInput);
}

void AptSetInternalVariable(const char *szName, const char *szValue)
{
    AptString *pStr = AptString::Create();
    APT_INC(pStr);
    pStr->cpy(szValue);
    AptNativeString strName(szName);
    gAptActionInterpreter.setVariable(_AptGetAnimationAtLevel(0), 0, &strName, pStr);
    APT_DEC(pStr);
}

void AptGetInternalVariable(const char *szName, char *szValue)
{
    AptNativeString strName(szName);
    AptValue *pVal = gAptActionInterpreter.getVariable(_AptGetAnimationAtLevel(0), 0, &strName);
    APT_INC(pVal);
    pVal->toString(szValue);
    APT_DEC(pVal);
}

void AptGetInternalVariable(const AptNativeString* szName, char *szValue)
{
    AptValue *pVal = gAptActionInterpreter.getVariable(_AptGetAnimationAtLevel(0), 0, szName);
    APT_INC(pVal);
    pVal->toString(szValue);
    APT_DEC(pVal);
}

static void AptCallMemberFunctionInternal(const char *szName, char *szReturnValue, AptValue *pThis, int nNumParams, AptValue **apArguments)
{
    if (!pThis)
    {
        pThis = _AptGetAnimationAtLevel(0);
    }
    APT_ASSERT(pThis);

    // Only do anything if the object whose member function we're calling is actually there.
    if(pThis->getIsDefined())
    {
        for (int i = nNumParams - 1; i >= 0; i--)
        {
            gAptActionInterpreter.stackPush(apArguments[i]);
        }

        AptNativeString strName(szName);
        AptValue *pFuncValue = gAptActionInterpreter.getVariable(pThis, 0, &strName, 1);

        void* pFuncState = AptScriptFunctionBase::PushStaticData();

        // Push the object, otherwise the member variables would be read
        // from pThis's prototype
        // instead of pThis itself
        gAptActionInterpreter.withStack.push(pThis);

        // See comment about FindSuperImplementor in  AptActionInterpreter::_FunctionAptActionCallMethod.
        // This really should be refactored. AptCallMemberFunctionInternal should behave more like _FunctionAptActionCallMethod.
        AptValue* pOverrideSuper = NULL;
        if ( !strName.Equal( *StringPool::GetString(SC_super) ) )
        {
            // search up the __proto__ chain until we find a prototype that implements strName.
             AptValue* pProto = AptActionInterpreter::FindSuperImplementor( pThis, &strName );
             if ( pProto )
             {
                // pProto implements the given method.  Set pOverrideSuper
                // to the superclass of pProto.
                pOverrideSuper = AptActionInterpreter::GetNextProto( pProto );
             }
        }
        gAptActionInterpreter.callFunction(pThis, pFuncValue, nNumParams, NULL, pOverrideSuper);

        // Push the object, otherwise the member variables would be read
        // from pThis's prototype
        // instead of pThis itself
        gAptActionInterpreter.withStack.pop();

        AptScriptFunctionBase::PopStaticData(pFuncState);

        if (szReturnValue)
        {
            AptValue *pVal = gAptActionInterpreter.stackAt(0);
            pVal->toString(szReturnValue);
        }
        gAptActionInterpreter.stackPop();
}
}

static void AptCallFunctionInternal(const char *szName, char *szReturnValue, const char *szThisObject, int nNumParams, AptValue **apArguments)
{
    AptValue *pThis = 0;

    if (szThisObject != 0)
    {
        AptNativeString strObject(szThisObject);
        pThis = gAptActionInterpreter.getVariable(_AptGetAnimationAtLevel(0), 0, &strObject, 1);
    }

    AptCallMemberFunctionInternal(szName, szReturnValue, pThis, nNumParams, apArguments);
}

void AptCallFunctionV(const char *szName, char *szReturnValue, const char *szThisObject, int nNumParams, va_list &varargs)
{
    AptValue *apStrings[32];
    APT_ASSERT(nNumParams >= 0 && nNumParams < APT_ARRAYSIZE(apStrings));

    for (int i = 0; i < nNumParams; i++)
    {
        apStrings[i] = AptString::Create(va_arg(varargs, char *));
    }

    AptCallFunctionInternal(szName, szReturnValue, szThisObject, nNumParams, apStrings);
}

void AptCallFunction(const char *szName, char *szReturnValue, const char *szThisObject, int nNumParams, ...)
{
    va_list varargs;
    va_start( varargs, nNumParams );
    AptCallFunctionV(szName, szReturnValue, szThisObject, nNumParams, varargs);
    va_end(varargs);
}

void AptCallFunctionVOpti(const char *szName, char *szReturnValue, const char *szThisObject, int nNumParams, va_list &varargs)
{
    AptValue *apValues[32];
    APT_ASSERT(nNumParams >= 0 && nNumParams < APT_ARRAYSIZE(apValues));

    for (int i = 0; i < nNumParams; i++)
    {
        apValues[i] = va_arg(varargs, AptValue *);
    }

    AptCallFunctionInternal(szName, szReturnValue, szThisObject, nNumParams, apValues);
}

void AptCallFunctionOpti(const char *szName, char *szReturnValue, const char *szThisObject, int nNumParams, ...)
{
    va_list varargs;
    va_start( varargs, nNumParams );
    AptCallFunctionVOpti(szName, szReturnValue, szThisObject, nNumParams, varargs);
    va_end(varargs);
}

void AptCallMemberFunctionV(const char *szName, char *szReturnValue, AptValue *pThis, int nNumParams, va_list &varargs)
{
    AptValue *apValues[32];
    APT_ASSERT(nNumParams >= 0 && nNumParams < APT_ARRAYSIZE(apValues));

    for (int i = 0; i < nNumParams; i++)
    {
        apValues[i] = va_arg(varargs, AptValue *);
    }

    AptCallMemberFunctionInternal(szName, szReturnValue, pThis, nNumParams, apValues);
}

void AptCallMemberFunction(const char *szName, char *szReturnValue, AptValue *pThis, int nNumParams, ...)
{
    va_list varargs;
    va_start( varargs, nNumParams );
    AptCallMemberFunctionV(szName, szReturnValue, pThis, nNumParams, varargs);
    va_end(varargs);
}

bool AptSetInputRoot(const char *szRoot)
{
    // if szRoot == NULL, means want to disable the input masking
    if(szRoot == 0)
    {
        GetTarget()->GetAnimationTarget()->SetInputMask(0);
        return true;
    }

    // try to find the CIH which szRoot is specifying
    // if can't find just object, just report operation fail
    AptValue *      pTarget;
    AptNativeString strRoot(szRoot);
    pTarget = gAptActionInterpreter.getVariable(_AptGetAnimationAtLevel(0), NULL, &strRoot);
    if (pTarget == 0 || !(pTarget->isCIH()))
    {
        return false;
    }

    AptCIH* pCIH = 0;
    pCIH =pTarget->c_cih();

    // set the mask
    GetTarget()->GetAnimationTarget()->SetInputMask(pCIH);

    return true;
}

int AptDebugGetCurrentFrame(int nLevel)
{
    AptCIH *pCIH = _AptGetAnimationAtLevel(static_cast<int32_t>(nLevel));
    if (pCIH && pCIH->IsAnimationInst())
    {
        return pCIH->GetAnimationInst()->mnFrame;
    }
    else
    {
        return -1;
    }
}

int AptDebugGetNumFrames(int nLevel)
{
    AptCIH *pCIH = _AptGetAnimationAtLevel(static_cast<int32_t>(nLevel));
    if (pCIH)
    {
        return pCIH->GetAnimationInst()->GetCharacterConst()->sprite.movie.nFrames;
    }
    else
    {
        return 0;
    }
}

int AptDebugIsPlaying(int nLevel)
{
    AptCIH *pCIH = _AptGetAnimationAtLevel(static_cast<int32_t>(nLevel));
    if (pCIH && pCIH->IsAnimationInst())
    {
        return pCIH->GetIsPlaying();
    }
    else
    {
        return -1;
    }
}

void AptDebugEnableSavedInputs(int bEnabled)
{
    gbSavedInputsEnabled = bEnabled;
    gnCurTick = 0;
}

void AptDebugPlaySavedInputs(AptSavedInputRecord *aSavedInputs, int nSavedInputsFileSize)
{
// commented because threadid is not yet set. It gets set from AptInitialize.
//
    gSIPlayback.pSavedInputs = (unsigned char *)aSavedInputs;
    gSIPlayback.pCurSavedInput = gSIPlayback.pSavedInputs;
    gSIPlayback.nInputFileSize = nSavedInputsFileSize;
    gSIPlayback.nCurTick = 0;
}

void AptDebugStopSavedInputs(void)
{
    APT_DEBUGPRINT(APT_DEBUG_MSG_DEFAULT_LVL, "Playing of saved inputs stopped before completion\n");
    gSIPlayback.pSavedInputs = NULL;
    gbSavedInputsEnabled = 0;
}

float Apt_atoff(const char *_s)
{
    return (float) (atof(_s));
}

void AptDeallocateAllStrings()
{
    if(GetTarget()->GetAnimationTarget())
    {
        GetTarget()->GetAnimationTarget()->GetDisplayList()->DeallocAssetStringRecursive();
    }
}

IAptXmlImpl * gpAptXmlImpl = NULL ;

void AptSetXMLImplementor(IAptXmlImpl * pIAptXmlImpl)
{
    if (pIAptXmlImpl)
    {
        gpAptXmlImpl = pIAptXmlImpl ;
    }
}

// use of this function can be at following places.
// -At the first line of AptAux..._LoadAnimation()
// -Each of our flash movies has an Init() function that is always the first function called when the movie is loaded.
// -At the end of this function there is a call to "extern._r".  This _r message tells us the movie is "ready".  When the
//  engine side recieves this ready message, this function is called.
// -We also added an "extern._f" message that flash could call when it wanted to flush the input queue.
// Basically we call this function when the load of a movie starts, and when we consider the load of a movie to be finished.

void AptFlushInputQueue(void)
{
    APT_ASSERT(gbInitialized);

    if (gSIPlayback.pSavedInputs)
        return;

    if (!GetTarget()->GetAnimationTarget())
        return;

    GetTarget()->GetAnimationTarget()->SetQueuedInputsSize(0);
}

bool AptIsMouseOverButton(void)
{
    return GetTarget()->GetAnimationTarget()->GetFocusButton() != 0;
}

// Registers an Apt C++ extension object
void AptRegisterExtension(AptExtObject *pExtObject)
{
    APT_ASSERT(pExtObject != NULL);

    pExtObject->Initialize();

    AptExtObjectRegistry::Register(pExtObject);
}

// UnRegisters an Apt C++ extension object
void AptUnRegisterExtension(AptExtObject *pExtObject)
{
    APT_ASSERT(pExtObject != NULL);

    AptExtObjectRegistry::UnRegister(pExtObject->GetName());
}

void AptStackPush(AptValue * const pValue)
{
    gAptActionInterpreter.stackPush(pValue);
}

void AptStackPop(const int32_t nItems)
{
    gAptActionInterpreter.stackPop(nItems);
}

// UnRegisters an Apt C++ extension object
void AptUnRegisterExtension(const char *pExtObjectName)
{
    APT_ASSERT(pExtObjectName != NULL);

    AptExtObjectRegistry::UnRegister(pExtObjectName);
}

// Sets a Garbage Collection to be called at the end of the AptUpdate. We only set a flag here.
//
// This is not a full Garbage Collection, only the cyclic and/or leaked object will be deleted.
void    AptPartialGarbageCollection()
{
    gbGarbageCollectThisFrame = true;
}

static int32_t nSwfVersion = 0;
void    AptSetSwfVersion(int32_t p_version)
{
    nSwfVersion = p_version;
}
int32_t     AptGetSwfVersion()
{
    return nSwfVersion;
}

// This function checks the zombie vector for any zombie sprites ready to die
void AptUpdateZombieVector(bool bClean)
{
    if(gpZombieVector == NULL)
    {
        return;
    }

    AptCIH *pCIH;
    int nNumVals = gpZombieVector->GetNumValues() - 1;
    for(int i = nNumVals; i >= 0; i--)
    {
        // Check if previous iteration freed
        // elements from zombie vector.
        if (gpZombieVector->GetNumValues()<=i)
        {
            break;
        }
        pCIH = gpZombieVector->GetAt(i)->c_cih(true);
        if(pCIH->GetCIHState() == AptCIH::AptCIHState_Zombie && (bClean || pCIH->GetZombieCount() == 0))
        {
            gpZombieVector->RemoveAt(i);
            if (pCIH->GetCharacterInst() == NULL)
            {
                // that means that the CIH is cleared out already.
                continue;
            }
            AptCharacterAnimationInst *pAnimation = pCIH->GetAnimationInst();
            pCIH->SetCIHState(AptCIH::AptCIHState_Normal);
            pAnimation->mpFile.Get()->setState(AptFile::Resolved);
            pCIH->setGCRoot(0);

            pCIH->DestroyGCPointers();

            AptPartialGarbageCollection();              // TO allow a clean removal of this zombie sprite, we need the garbage collecter to do it.
        }
    }
}

// This function removes a given CIH from the zombie vector
bool AptRemoveCIHFromZombieVector(AptCIH* pTarget)
{
    if(gpZombieVector != NULL)
    {
        for ( int i = gpZombieVector->GetNumValues() - 1; i >= 0; i-- )
        {
            if (pTarget == gpZombieVector->GetAt(i)->c_cih(true))
            {
                gpZombieVector->RemoveAt(i);
                return true;
            }
        }
    }
    return false;
}

// Returns the instance name of the button or movieclip under the current mouse position
//
void AptGetMouseOverSpriteName(char *szName)
{
    if(GetTarget()->GetAnimationTarget()->GetFocusButton() != NULL)                // If this is not NULL then we have a button inst under the mouse cursor
    {
        GetTarget()->GetAnimationTarget()->GetFocusButton()->toString(szName);
    }
    else
    if(GetTarget()->GetAnimationTarget()->GetTopMostSprite() && GetTarget()->GetAnimationTarget()->GetTopMostSprite()->isCIH() && !GetTarget()->GetAnimationTarget()->GetTopMostSprite()->c_cih()->GetInstanceName().IsEmpty())    // Else there might be a moveclip inst
    {
        GetTarget()->GetAnimationTarget()->GetTopMostSprite()->toString(szName);
    }
    else                                            // Else we have nothing that handles mouse input
    {
        strcpy(szName, "");
    }
}

// This calls RegisterReferences on all global objects that are not based off of AptValue.
void AptRegisterGlobalReferences()
{
    if (GetTarget())
    {
        GetTarget()->GetAnimationTarget()->RegisterReferences();
    }

    // gpObjRegistrationHash only exists if _gObjRegistrationFunc is called.
    if(gpObjRegistrationHash)
    {
        gpObjRegistrationHash->RegisterReferences(NULL);
    }
}

const uint8_t AptValueSizesByVType[] =
{
    0,
    sizeof(AptNativeString                 ),  // AptVFT_StringValue
    0,                                         // AptVFT_Property
    sizeof(AptNone                         ),  // AptVFT_None
    sizeof(AptRegister                     ),  // AptVFT_Register
    sizeof(AptBoolean                      ),  // AptVFT_Boolean
    sizeof(AptFloat                        ),  // AptVFT_Float
    sizeof(AptInteger                      ),  // AptVFT_Integer
    sizeof(AptLookup                       ),  // AptVFT_Lookup
    sizeof(AptNativeFunction               ),  // AptVFT_NativeFunction
    sizeof(AptFrameStack                   ),  // AptVFT_FrameStack
    sizeof(AptExtern                       ),  // AptVFT_Extern
    sizeof(AptCIH                          ),  // AptVFT_CharacterInstHandle
    sizeof(AptSound                        ),  // AptVFT_Sound
    sizeof(AptArray                        ),  // AptVFT_Array
    sizeof(AptMathObj                      ),  // AptVFT_Math
    sizeof(AptKey                          ),  // AptVFT_Key
    sizeof(AptGlobal                       ),  // AptVFT_Global
    sizeof(AptScriptColour                 ),  // AptVFT_ScriptColour
    sizeof(AptObject                       ),  // AptVFT_Object
    sizeof(AptPrototype                    ),  // AptVFT_Prototype
    sizeof(AptDate                         ),  // AptVFT_Date
    sizeof(AptMovieClip                    ),  // AptVFT_MovieClip
    sizeof(AptMouse                        ),  // AptVFT_Mouse
    sizeof(AptXmlNode                      ),  // AptVFT_XmlNode
    sizeof(AptXml                          ),  // AptVFT_Xml
    sizeof(AptXmlAttributes                ),  // AptVFT_XmlAttributes
    sizeof(AptLoadVars                     ),  // AptVFT_LoadVars
    sizeof(AptTextFormat                   ),  // AptVFT_TextFormat
    sizeof(AptExtObject                    ),  // AptVFT_Extension
    sizeof(AptGlobalExtensionObject        ),  // AptVFT_GlobalExtension
    sizeof(AptStage                        ),  // AptVFT_Stage
    sizeof(AptError                        ),  // AptVFT_Error
    sizeof(AptStringObject                 ),  // AptVFT_StringObject
    sizeof(AptScriptFunction1              ),  // AptVFT_ScriptFunction1
    sizeof(AptScriptFunction2              ),  // AptVFT_ScriptFunction2
    sizeof(AptScriptFunctionByteCodeBlock  ),  // AptVFT_ScriptFunctionByteCodeBlock
    sizeof(AptCIHNone                      ),  // AptVFT_CIHNone
    0,                                         // AptVFT_AptExternalFunction, size found elsewhere
    0
};

// Returns the size of a given Apt Value derivative.
//
// We expect AptExtObjects to be extended externally and as such provide a
// mechanism for obtaining the size of the extended object.
uint32_t AptGetSizeOfAptValue(const AptValue * pValue)
{
    AptVirtualFunctionTable_Indices eType = pValue->getVtblIndex();
    APT_ASSERT(eType < AptVFT_NumVFTs);
    APT_ASSERT(eType >= AptVFT_xxx );
    uint32_t size = 0;

    switch (eType)
    {
        case AptVFT_Extension:
            size = (static_cast<const AptExtObject*>(pValue))->GetSize();
            break;

        case AptVFT_ExternalFunction:
            size = (static_cast<const AptExternalFunction*>(pValue))->GetClassSize();
            break;

        default:
        size = AptValueSizesByVType[eType];
            break;
    }

    return size;
}

void *AptNonGCAllocSaveSize(size_t size)
{
    size_t *x = (size_t *)APT_MALLOC_BLOCK(size + sizeof(size_t));
    x[0] = size;
    return &x[1];
}

void AptNonGCFreeSavedSize(void *p)
{
    size_t *x = (size_t *)p - 1;
    APT_FREE_BLOCK(x, x[0] + sizeof(size_t));
}
