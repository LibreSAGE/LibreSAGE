// (c) 2004 Electronic Arts Inc.

#include "AptScriptFunction.h"
#include "AptFrameStack.h"
#include "AptCIH.h"
#include "_Apt.h"
#include "AptObject/AptGlobalExtensionObject.h"
#include "AptObject/AptGlobalObject.h"
#include "AptObject/AptNativeFunction.h"
#include "MainInline.h"

AptValue**  AptScriptFunctionBase::spRegBlockBase = NULL;
AptValue**  AptScriptFunctionBase::spRegBlockCurrentFrameBase  = NULL;
int         AptScriptFunctionBase::snRegBlockCurrentFrameCount = 0;
int         AptScriptFunctionBase::snRegisterBlockSize = 0;
AptFrameStack*  AptScriptFunctionBase::spFrameStack = NULL;
const int   AptScriptFunctionBase::MAX_REGISTERS_IN_FUNCTION = 256; // Defined by Flash format Spec.

// This initializes the static data needed to run.
//
// This must be called before any actionscript can be run.
void AptScriptFunctionBase::InitializeStaticData(const AptInitParmsT & pInitParams)
{
    snRegisterBlockSize = pInitParams.iRegArraySize;
    spRegBlockBase = APT_MALLOC_ARRAY(AptValue*, snRegisterBlockSize);

    spRegBlockCurrentFrameBase  = spRegBlockBase;

    for(int i = 0; i<snRegisterBlockSize; i++)
    {
        spRegBlockBase[i] = gpUndefinedValue;
    }

    snRegBlockCurrentFrameCount = 0;
}

// Deletes static data created in InitializeStaticData
//
// This also ASSERTS certain conditions (i.e. that all functions were cleaned up properly)
void AptScriptFunctionBase::ShutdownStaticData()
{
    APT_ASSERT(spRegBlockCurrentFrameBase == spRegBlockBase);
    APT_ASSERT(snRegBlockCurrentFrameCount == 0);

    APT_FREE_ARRAY(spRegBlockBase, AptValue*, snRegisterBlockSize) ;

    spRegBlockBase = NULL;
    spRegBlockCurrentFrameBase = NULL;
}

// This needs to be called by any entity before initiating an new actionscript sequence.
//
// This only needs to be called by the entry points (actions, events etc) this is not called
// internally when recursing into actionscript functions, only when begining a new action
// script sequence.
void *AptScriptFunctionBase::PushStaticData()
{
    APT_ASSERT(spRegBlockBase);
    APT_ASSERT(spRegBlockCurrentFrameBase);
    AptValue ** pSaveBase = spRegBlockCurrentFrameBase;
    spRegBlockCurrentFrameBase += snRegBlockCurrentFrameCount;
    snRegBlockCurrentFrameCount = 0;
    return (void*)pSaveBase;
}

// This needs to be called by any entity after finising an new actionscript sequence.
//
// This only needs to be called by the entry points (actions, events etc) this is not called
// internally when recursing into actionscript functions, only when finishing a new action
// script sequence.
void AptScriptFunctionBase::PopStaticData(void * pPushValue)
{
    APT_ASSERT(spRegBlockBase);
    // APT_ASSERT(spFrameStack == NULL); Note cannot assert this because Actions can recurse!
    AptValue ** pSaveBase = (AptValue**)pPushValue;

    APT_ASSERT(pSaveBase >= spRegBlockBase && pSaveBase <= spRegBlockCurrentFrameBase);

    // Clean up Registers
    for(int i = 0; i < snRegBlockCurrentFrameCount; i++)
    {
        AptValue * pValue = spRegBlockCurrentFrameBase[i];
        spRegBlockCurrentFrameBase[i] = gpUndefinedValue;
        APT_DEC(pValue);
    }

    snRegBlockCurrentFrameCount = spRegBlockCurrentFrameBase - pSaveBase;
    spRegBlockCurrentFrameBase  = pSaveBase;
}

// Constructor for AptScriptFunctionBase
//
// It does almost the same work as older AptScriptFunction used to do, only it does not
// contain pointer to AptAction_DefineFunction/2.
AptScriptFunctionBase::AptScriptFunctionBase(AptVirtualFunctionTable_Indices eType, AptScriptFunctionBase* pCreatorFunction, AptCIH *pCurCIH, bool bNeedsPrototype):
    AptObject(eType),
    mpCIH( pCurCIH ),
    mpParentAnim ( NULL),
    mpCreatorScope(NULL),
    mnFrameStackReserve(0)
{
    APT_ASSERT(spRegBlockBase);

    if( pCreatorFunction )
    {
        pCreatorFunction->CreatingNestedFunction();
        mpCreatorScope = spFrameStack;
        APT_INCSAFE(mpCreatorScope);
    }

    if (pCurCIH->isCIH())
    {
        // We have a calling movie clip: associate to it
        mpParentAnim = mpCIH->GetRootAnimation();
    }
    else
    {
        // We don't have a calling movie clip
        mpParentAnim = _AptGetAnimationAtLevel(0);
    }

    // Take care of Reference counting.
    APT_INCSAFE(mpCIH);
    // ParentAnim can be null if we are associating to global space instead of a movie clip: a zombie will be avoided
    if(mpParentAnim)
    {
        APT_INC(mpParentAnim);
        mpParentAnim->IncZombieCount();
    }

    // every script function is an instance of the built-in Function class. - Mike Meyer
    Set__Proto__(gpFunctionPrototype);

    // every function has a unique prototype. (In Flash, too.  This is not an Apt quirk)
    if(bNeedsPrototype)
    {
        // Only true Script Functions can have prototypes.
        AptPrototype *pConstructorPrototype = new AptPrototype();
        mNativeHash.SetPrototype(pConstructorPrototype);
        pConstructorPrototype->GetNativeHashVirtual()->Set__Proto__(gpObjectPrototype);
    }
}

// Similar to a copy constructor.
//
// This copies over the information that should be duplicated from the previous script function.
AptScriptFunctionBase::AptScriptFunctionBase(AptVirtualFunctionTable_Indices eType, AptScriptFunctionBase* pOrigFunc, AptCIH *pCurCIH ):
AptObject(eType),
    mpCIH( pCurCIH ),
    mpParentAnim ( NULL),
    mnFrameStackReserve(0)
{
    APT_ASSERT(spRegBlockBase);
    APT_ASSERT(pOrigFunc);

    mpCreatorScope = pOrigFunc->mpCreatorScope;
    APT_INCSAFE(mpCreatorScope);

    if (mpCIH->isCIH())
    {
        mpParentAnim = mpCIH->GetRootAnimation();
    }
    else
    {
        mpParentAnim = _AptGetAnimationAtLevel(0);
    }

    // Take care of Reference counting.
    APT_INCSAFE(mpCIH);
    if(mpParentAnim)
    {
        APT_INC(mpParentAnim);
        mpParentAnim->IncZombieCount();
    }

    // Take the prototype from the original Function.
    AptValue *pTemp = pOrigFunc->mNativeHash.GetPrototype();
    mNativeHash.SetPrototype(pTemp);
    // Also Take the __proto__
    pTemp = pOrigFunc->mNativeHash.Get__Proto__();
    mNativeHash.Set__Proto__(pTemp);
}

// Destructor
AptScriptFunctionBase::~AptScriptFunctionBase()
{
    mpCIH = NULL;
    mpParentAnim = NULL;
    mpCreatorScope = NULL;
}

// This is called to create the frame stack (duh).
// Right now it uses the mnFrameStackReserve if present as the reserve size to reduce
// hash expands, but the seize prediction can easily be made to be much smarted if
// we have the time to spend on it.
void AptScriptFunctionBase::CreateFrameStack()
{
    if(mnFrameStackReserve)
    {
        spFrameStack = new AptFrameStack(mpCreatorScope, mnFrameStackReserve);
    }
    else
    {
        spFrameStack = new AptFrameStack(mpCreatorScope);
    }
    APT_INC(spFrameStack);
}

// Event called when a function is defining another function.
// In this case we have to create our frame stack so that it can be the parent
// of the created function.
void AptScriptFunctionBase::CreatingNestedFunction()
{
    if(spFrameStack == NULL)
    {
        // We have to create the Frame Stack if a nested function is to be created
        CreateFrameStack();
    }
}

// Constructor for AptScriptFunction
//
// Initializes the pFunction and then calls AptScriptFunctionBase constructor to do remaining initialization.
AptScriptFunction1::AptScriptFunction1(AptScriptFunctionBase*           pCreatorFunction,
                                       const AptAction_DefineFunction * _pFunction,
                                       AptCIH *                         pCurCIH):
    AptScriptFunctionBase(AptVFT_ScriptFunction1, pCreatorFunction, pCurCIH, true),
    mpFunction(_pFunction)
{
}

// Pretty much a copy constructor.
AptScriptFunction1::AptScriptFunction1(AptScriptFunction1             * pOrigFunc,
                                       AptCIH *                         pCurCIH):
    AptScriptFunctionBase(AptVFT_ScriptFunction1, pOrigFunc, pCurCIH),
    mpFunction(pOrigFunc->mpFunction)
{
}

// Constructor for AptScriptFunction2
//
// Initializes the pFunction and then calls AptScriptFunctionBase constructor to do remaining initialization.
AptScriptFunction2::AptScriptFunction2(AptScriptFunctionBase*           pCreatorFunction,
                                       const AptAction_DefineFunction2 *_pFunction,
                                       AptCIH *                         pCurCIH) :
    AptScriptFunctionBase(AptVFT_ScriptFunction2, pCreatorFunction, pCurCIH, true),
    mpFunction(_pFunction)
{
}

AptScriptFunction2::AptScriptFunction2(AptScriptFunction2             * pOrigFunc,
                                       AptCIH *                         pCurCIH) :
    AptScriptFunctionBase(AptVFT_ScriptFunction2, pOrigFunc, pCurCIH),
    mpFunction(pOrigFunc->mpFunction)
{
}

// Destructor for AptScriptFunction1
AptScriptFunction1::~AptScriptFunction1()
{
    mpFunction = NULL;
}

// Destructor for AptScriptFunction2
AptScriptFunction2::~AptScriptFunction2()
{
    mpFunction = NULL;
}

// Just sets the mpFuncAnim to Null
void    AptScriptFunctionBase::PreDestroy()
{
}
// Registers all garbage collected references with global macro.
void AptScriptFunctionBase::RegisterReferences()
{
    AptObject::RegisterReferences();

    APT_REGISTER_REFERENCE_SAFE(mpCreatorScope,    "ParentScope", APT_REFREG_IS_APTVALUE);
    APT_REGISTER_REFERENCE_SAFE(mpCIH,             "CIH", APT_REFREG_IS_APTCIH);
    APT_REGISTER_REFERENCE_SAFE(mpParentAnim,      "ParentAnim", APT_REFREG_IS_APTCIH);
    return;
}

// Does work of removing references to GC objects in script function
void    AptScriptFunctionBase::DestroyGCPointers()
{
    APT_ASSERT(mpCIH);
    APT_ASSERT(mpParentAnim);

    APT_DECSAFE(mpCreatorScope);
    mpCreatorScope = NULL;
    APT_DECSAFE(mpCIH);
    mpCIH = NULL;
    if (mpParentAnim != NULL)
    {
        mpParentAnim->DecZombieCount();          // $BUG 14
        APT_DEC(mpParentAnim) ;
    }
    mpParentAnim = NULL ;
    AptObject::DestroyGCPointers();
}

// Generic place to put code to be executed before each function call.
void        AptScriptFunctionBase::SetupBeforeExecution(AptScriptFunctionState *pState, AptValue* pContext, AptValue*, AptValue* )
{
    /* Swap out the Current scope. */
    pState->mpFrameStack = spFrameStack;
    spFrameStack         = NULL;
}
// Generic place to put code to be executed after each function call.
void        AptScriptFunctionBase::CleanupAfterExecution(AptScriptFunctionState *pState )
{
    // Time to Clean out the Frame Stack.
    if(spFrameStack)
    {
        mnFrameStackReserve = spFrameStack->GetNativeHashVirtual()->GetHashSize();
        APT_DEC(spFrameStack);
    }
    /* Replace the Previous scope. */
    spFrameStack = pState->mpFrameStack;
}

// returns the value of the register at the given index.  (undefined if not there)
AptValue * AptScriptFunctionBase::GetRegisterValue(int nIndex)
{
    APT_ASSERT(nIndex < MAX_REGISTERS_IN_FUNCTION);
    APT_ASSERT(nIndex < ( snRegisterBlockSize - (spRegBlockCurrentFrameBase-spRegBlockBase))); // Don't overFlow the register Array
    APT_ASSERT(spRegBlockCurrentFrameBase[nIndex]); // Should never be NULL

    // Don't modify snRegBlockCurrentFrameCount unless we set a value.

    return spRegBlockCurrentFrameBase[nIndex];
}

// Sets the value of the register at the given index to the given value.
//
// This increments and decrements as needed.
void    AptScriptFunctionBase::SetRegisterValue(int nIndex, AptValue * pNewValue)
{
    APT_ASSERT(pNewValue);
    APT_ASSERT(nIndex < MAX_REGISTERS_IN_FUNCTION);
    APT_ASSERT(nIndex < ( snRegisterBlockSize - (spRegBlockCurrentFrameBase-spRegBlockBase))); // Don't overFlow the register Array

    if( (nIndex+1) > snRegBlockCurrentFrameCount)
        snRegBlockCurrentFrameCount = nIndex+1;

    AptValue * pOldValue = spRegBlockCurrentFrameBase[nIndex];
    spRegBlockCurrentFrameBase[nIndex] = pNewValue;
    APT_INC(pNewValue); // Always APT_INC the new value first (incase they are same value and at refcount=1)
    APT_DEC(pOldValue);
}

// This does the script function 2 specific tasks prior to execution.
//
// Script function 2 objects can pre-load a number of values into registers. Script
// function 2 objects also get their own set of registers at each call level.
void        AptScriptFunction2::SetupBeforeExecution(
    AptScriptFunctionState *pState,
    AptValue *pContext,
    AptValue *pOverrideThis,
    AptValue *pOverrideSuper
)
{
    AptScriptFunctionBase::SetupBeforeExecution(pState, pContext, pOverrideThis, pOverrideSuper);

    pState->mpRegBlockPreviousFrameBase = spRegBlockCurrentFrameBase;
    spRegBlockCurrentFrameBase += snRegBlockCurrentFrameCount;
    snRegBlockCurrentFrameCount = 0;

    AptValue * pTemp = NULL ;
    int nStartReg = 1 ;

    if (mpFunction->getDF2Flag(DF2_PreloadThisFlag))
    {
        if( pOverrideThis )
        {
            // The caller passed in a pointer for 'this' -- the object being created.
            // Therefore we must be inside a super constructor.
            // We want to make sure we assign an AptObject to 'this'.
            // It would be incorrect to assign an AptPrototype to 'this', which
            // is what the findChild() call does below.
            pTemp = pOverrideThis;
        }
        else
        {
            pTemp = mpCIH->findChild(StringPool::GetString(SC_this), NULL);
        }
        SetRegisterValue(nStartReg++, pTemp);
    }
    if (mpFunction->getDF2Flag(DF2_PreloadArgumentsFlag))
    {
        // we have not implemented the arguments object and also we ask users not to use
        // arguments are it adds extra object creation and extra checking
        // so if actionscript needs to preload the arguments object in a register then
        // we are just setting it to undefinedvalue. Actually we should assert here.
        APT_ASSERT( false && "Arguments Array is unsupported in Apt at this time.");
        SetRegisterValue(nStartReg++, gpUndefinedValue);
    }
    if (mpFunction->getDF2Flag(DF2_PreloadSuperFlag))
    {
        if ( pOverrideSuper )
        {
            pTemp = pOverrideSuper;
        }
        else
        {
            // Try to get super from the pContext, if not found there, then move on to the mpCIH.
            pTemp = pContext->findChild(StringPool::GetString(SC_super), NULL);
        }

        if( pTemp == NULL || !pTemp->getIsDefined() )
        {
            pTemp = mpCIH->findChild(StringPool::GetString(SC_super), NULL);
        }

        SetRegisterValue(nStartReg++, pTemp);
    }

    if (mpFunction->getDF2Flag(DF2_PreloadRootFlag))
    {
        AptNativeString pTmpStr = "_root";
        pTemp = mpCIH->findChild(&pTmpStr, NULL);

        SetRegisterValue(nStartReg++, pTemp);
    }

    if (mpFunction->getDF2Flag(DF2_PreloadParentFlag))
    {
        AptNativeString pTmpStr = "_parent";
        pTemp = mpCIH->findChild(&pTmpStr, NULL);
        if (pTemp == NULL)
        {
            pTemp = gpUndefinedValue ;
        }

        SetRegisterValue(nStartReg++, pTemp);
    }
    if (mpFunction->getDF2Flag(DF2_PreloadGlobalFlag))
    {
        SetRegisterValue(nStartReg++, gpGlobalGlobalObject);
    }
}
// Basically cleans up the registers we used and returns Register stack back to it's previous
// values.
void        AptScriptFunction2::CleanupAfterExecution(AptScriptFunctionState *pState)
{
    AptScriptFunctionBase::CleanupAfterExecution(pState);

    // Clean up Registers
    for(int i = 0; i < snRegBlockCurrentFrameCount; i++)
    {
        AptValue * pValue = spRegBlockCurrentFrameBase[i];
        spRegBlockCurrentFrameBase[i] = gpUndefinedValue;
        APT_DEC(pValue);
    }

    snRegBlockCurrentFrameCount = spRegBlockCurrentFrameBase - pState->mpRegBlockPreviousFrameBase;
    spRegBlockCurrentFrameBase  = pState->mpRegBlockPreviousFrameBase;
}
// Creates a script function object for a bytecode block.
//
// This prevents the duplication of setup / scoping code for these objects as the script
// function base provides all that is needed.
AptScriptFunctionByteCodeBlock::AptScriptFunctionByteCodeBlock( const uint8_t *pBytecodeBase,
                                                               int blockSize,
                               AptConstantPool constantPool,
                               const char * pName,
                               AptCIH *pCurCIH,
                               AptScriptFunctionBase * pCreatorFunction):
    AptScriptFunctionBase(AptVFT_ScriptFunctionByteCodeBlock, pCreatorFunction, pCurCIH, false),
    mpByteCodeBase(pBytecodeBase),
    mnByteCodeSize(blockSize),
    mpName(pName),
    mConstantPool(constantPool)
{
}
