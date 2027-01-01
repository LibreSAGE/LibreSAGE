// (c) 2005 Electronic Arts Inc.

// AptActionInterpreter implementation.
//
// This is VM that implements all the actionscript bytecodes.

#include "_Apt.h"
#include "AptTarget.h"
#include "AptAnimationTarget.h"
#include "AptFrameStack.h"
#include "Display/AptRenderingContext.h"
#include "Display/AptDisplayListState.h"
#include "AptGlobal.h"
#include "AptValue/AptValueVector.h"
#include "AptObject/AptStringObject.h"
#include "AptObject/AptDate.h"
#include "AptObject/AptMathObj.h"
#include "AptObject/AptKey.h"
#include "AptObject/AptLoadVars.h"
#include "AptObject/AptSound.h"
#include "AptObject/AptTextFormat.h"
#include "AptObject/AptError.h"
#include "AptObject/AptExternalFunction.h"
#include "AptObject/AptStage.h"
#include "AptObject/AptScriptColour.h"
#include "AptObject/AptMovieClip.h"
#include "AptObject/AptNativeFunction.h"
#include "AptObject/AptXml.h"
#include "AptObject/AptGlobalObject.h"
#include "AptExtObject.h"

#include "MainInline.h"

#define _TONEXTALIGNED(_) { _ = (unsigned char *) ((((uintptr_t) _) + (sizeof(void *)-1)) & ~(sizeof(void *)-1)); }

const char *FSCOMMAND = "FSCommand:";

    // Finds out if the AptValue is a NAN
    //
    // -This function was extracted out of cbCallMethod_isNaN so others can use it too..
    // -Added support to check for Hex strings.
static bool _isNaN(AptValue *pValue)
{
    if(pValue->isInteger() || pValue->isFloat())
    {
        return false;   // Is a number
    }
    if(pValue->isUndefined() || pValue->isNone())          // undefined is a number according to Flash
    {
        return (AptGetSwfVersion() >= 7);   // Curious. It seems that from version 7 undefined is not a number
    }

    if(!pValue->isString())
    {
        return true;   // Not a number
    }

    // String case. Let's find if its content is a number
    AptNativeString szBuf;
    pValue->toString(szBuf);

    int n = szBuf.Size();
    if(n == 0)
    {
        return true;   // Empty string: not a number
    }

    uint8_t c = static_cast<uint8_t>(szBuf[0]);

    if(n > 2 && c=='0' && (szBuf[1] == 'x' || szBuf[1] == 'X'))
    {
        // Hexadecimal case
        char *pBuf = NULL;
        strtol(szBuf.c_str(), &pBuf, 16);
        return (*pBuf != 0);
    }

    bool bFloat = (c == '.');  // Only one dot is allowed
    bool bHasDigits =  isdigit( (int)c) != 0;

    if(c != '.' && c != '-' && c != '+' && !bHasDigits)
    {
        return true;   // Not a number: the first character is not valid
    }

    bool bExponential = false;

    for(int i = 1; i < n; ++i)
    {
        c = static_cast<uint8_t>(szBuf[i]);
        if(c == '.')
        {
            if(bFloat || bExponential)
            {
                return true;  // No a number: more than one dot or a dot after the e.
            }
            bFloat = true;  // Only one dot is allowed
        }
        else if(c == 'e' || c =='E')
        {
            i++;
            if(bExponential || !bHasDigits)
            {
                return true; // Not a number: more than one e or no digits before the e
            }
            if(i < n)
            {
                c = static_cast<uint8_t>(szBuf[i]);
                if(c != '-' && c != '+' && !isdigit( (int)c))
                {
                    return true;   // Not a number: the first character after the e is not valid
                }
            }
            bExponential = true; // Only one e is allowed
        }
        else
        {
            if(!isdigit((int)c))
            {
                return true;
            }
            bHasDigits = true;
        }
    }
    return bHasDigits? false : true;   // If there is at least one digit, the string contains a valid number
}

AptActionInterpreter gAptActionInterpreter;

static StringCode   gaszPropertyNames[22] =
{
    SC__x,
    SC__y,
    SC__xscale,
    SC__yscale,
    SC__currentframe,
    SC__totalframes,
    SC__alpha,
    SC__visible,
    SC__width,
    SC__height,
    SC__rotation,
    SC__target,
    SC__framesloaded,
    SC__name,
    SC__droptarget,
    SC__url,
    SC__highquality,
    SC__focusrect,
    SC__soundbuftime,
    SC__quality,
    SC__xmouse,
    SC__ymouse,
};

// Initializes various variables used in AptActionInterpreter
//
// Added this function so that user can decide what stack sizes it wants before it initialzes Apt.
// It makes use of AptInitParmsT that was passed in to AptInitialize function.
void AptActionInterpreter::initialize(const AptInitParmsT &aptInitParms)
{

    stack.Init(aptInitParms.iStackSize);

    withStack.init(aptInitParms.iCallStackDepth);
    setTargetStack.init(aptInitParms.iCallStackDepth);
    thisStack.init(aptInitParms.iCallStackDepth);
    createdObjectsStack.init(aptInitParms.iCallStackDepth);

    bShutDown = false;
    mnStackFrameBase = 0;
    mnActiveIntervals = 0;

    AptScriptFunctionBase::InitializeStaticData(aptInitParms);
}

// Destroys the variables that were created in initialize()
void AptActionInterpreter::shutdown(void)
{
    stack.Shutdown();
    withStack.shutdown();
    setTargetStack.shutdown();
    thisStack.shutdown();
    createdObjectsStack.shutdown();
    AptScriptFunctionBase::ShutdownStaticData();

    APT_ASSERT(mnStackFrameBase == 0);

}

// This check what type of value to be pushed and then accordingly takes the action.
void    AptActionInterpreter::stackPushIndirect(AptValue * const pValue)
{
    APT_ASSERT(pValue);
    AptValue * pPushValue;

    if (pValue->isLookup())
    {
        pPushValue = constantPool.apItems[pValue->c_lookup()->nLookup];
    }
    else if (pValue->isRegister())
    {
        int iRegNum = pValue->c_register()->nVal;
        APT_ASSERT(iRegNum >= 0);
        pPushValue = AptScriptFunctionBase::GetRegisterValue(iRegNum);
        }
        else
        {
        pPushValue = pValue;
        }

    stack.Push(pPushValue);
}

// Parses the actionstream sequence that was passed as parameter and depending on the resolve/unresolve
// operation it either resolves various data pointers in different opcodes and also creates the required AptValues
// that are destroyed in while unresolving.
void AptActionInterpreter::_parseStream(unsigned char *aActionStream, unsigned char *pBase, AptConstFile *aConstantFile, intptr_t *pnCurrentConstantIndex)
{
    bool bUnresolve = (aConstantFile == 0);
    unsigned char *pInstruction = aActionStream;

    if (!bUnresolve)
    {
        gpValuesToRelease->ReleaseValues();
    }

    for(;;)
    {
        Actions eAction = static_cast<Actions>(*pInstruction++);

        if (eAction == AptActionEnd)
            break;

        switch (eAction)
        {
            case AptActionDictCallFuncPop:
            case AptActionDictCallFuncSetVar:
            case AptActionDictCallMethodPop:
            case AptActionDictCallMethodSetVar:
            case AptActionPushByte:
            case AptActionStringDictByteGetVar:
            case AptActionStringDictByteGetMember:
            case AptActionPushStringDictByte:
            case AptActionPushRegister:
            {
                pInstruction++ ;
                break ;
            }

            case AptActionPushWord:
            case AptActionPushStringDictWord:
            {
                pInstruction += 2 ;
                break ;
            }

            case AptActionPushDWord:
            case AptActionPushFloat:
            case AptActionTraceStart:
            {
              pInstruction += 4 ;
              break ;
            }

            case AptActionPushString:
            case AptActionPushStringGetVar:
            case AptActionPushStringGetMember:
            case AptActionPushStringSetVar:
            case AptActionPushStringSetMember:
            {
                // these opcodes take one byte as parameter so skip that and go to next one.
                _TONEXTALIGNED(pInstruction);
                AptAction_PushString *pData = (AptAction_PushString *)pInstruction;
                pInstruction += sizeof(AptAction_PushString);

                APT_RU(pData->szStringToBePushed);
                break ;
            }

            case AptActionPush:
            case AptActionDefineDictionary:
            {
                _TONEXTALIGNED(pInstruction);
                AptAction_Push *pData = (AptAction_Push *)pInstruction;
                pInstruction += sizeof(AptAction_Push);

                if (bUnresolve)
                {
                    for (int i = 0; i < pData->items.nItems; i++)
                    {
                        AptValue *  pValue = pData->items.apItems[i];

                        if (pValue->isString())
                        {
                            StringPool::RemoveFromPool(pValue->c_string());
                        }
                        else
                        {
                            APT_DEC(pValue);
                        }
                        pData->items.apItems[i] = (AptValue *)(*pnCurrentConstantIndex);
                        (*pnCurrentConstantIndex)++;
                    }
                }
                else  // bUnresolve is false
                {
                    APT_RESOLVE (pData->items.apItems);

                    for (int i = 0; i < pData->items.nItems; i++)
                    {
                        intptr_t nConstTableIndex = (intptr_t)pData->items.apItems[i];
                        APT_ASSERT(nConstTableIndex == *pnCurrentConstantIndex);
                        (*pnCurrentConstantIndex)++;
                        // this constant table deal is kinda crappy. we're depending on the compiler running through
                        // all the constants in the same call order as the resolve is done in, so that when we encounter
                        // a constant we know that it's just the next one in the list. this is done so that we
                        // don't have to have extra storage for the position in the constant file while still being
                        // able to do an unresolve (restoring binary file to exactly the same as it was before the
                        // resolve).

                        AptVirtualFunctionTable_Indices eType = aConstantFile->aConstants[nConstTableIndex].eType;
                        AptValue *pAtom = NULL;
                        if (eType == AptVFT_StringValue) // AptVFT_StringObject is not emitted by pipeline
                        {
                            unsigned char *pBase = (unsigned char *)aConstantFile;
                            APT_RESOLVE(aConstantFile->aConstants[nConstTableIndex].szString);

                            pAtom = StringPool::GetFromPool(aConstantFile->aConstants[nConstTableIndex].szString);

                            APT_UNRESOLVE(aConstantFile->aConstants[nConstTableIndex].szString); // we won't have the constant file during an unresolve, so fix here
                        }
                        else if (eType == AptVFT_Float)
                        {
                            float f = aConstantFile->aConstants[nConstTableIndex].fFloat;
                            if(f == 0.f)
                            {
                                pAtom = AptInteger::Create(0);
                            }
                            else
                            {
                                pAtom = AptFloat::Create(aConstantFile->aConstants[nConstTableIndex].fFloat);
                            }
                        }
                        else if (eType == AptVFT_Integer)
                        {
                            pAtom = AptInteger::Create(aConstantFile->aConstants[nConstTableIndex].nInteger);
                        }
                        else if (eType == AptVFT_Lookup)
                        {
                            pAtom = AptLookup::Create(aConstantFile->aConstants[nConstTableIndex].nLookup);
                        }
                        else if (eType == AptVFT_Boolean)
                        {
                            pAtom = AptBoolean::Create(aConstantFile->aConstants[nConstTableIndex].bBoolean != 0);
                        }
                        else if (eType == AptVFT_Register)
                        {
                            pAtom = AptRegister::Create(aConstantFile->aConstants[nConstTableIndex].nRegister);
                        }
                        else if (eType == AptVFT_None)
                        {
                            pAtom = gpUndefinedValue;
                        }
                        APT_ASSERT(pAtom);
                        pData->items.apItems[i] = pAtom;
                        if (pAtom->isString() == false)
                        {
                            APT_INC(pAtom);
                        }

                        if ((i % 16) == 0)
                        {
                            //  Clean all the const values generated
                            //  This should do nothing (except clean the vector)
                            //  We do this often to avoid to fill significantly the vector when a big dictionary is defined
                            gpValuesToRelease->ReleaseValues();
                        }
                }
                }

                if (bUnresolve)
                {
                    APT_UNRESOLVE(pData->items.apItems);
                }
                break;
                        }

            case AptActionBranchIfTrue:
            case AptActionBranchAlways:
            case AptActionBranchIfFalse :
            {
                _TONEXTALIGNED(pInstruction);
                pInstruction += sizeof(AptAction_BranchAddress);
                break;
            }

            case AptActionGetUrl:
            {
                _TONEXTALIGNED(pInstruction);
                AptAction_GetUrl *pData = (AptAction_GetUrl *)pInstruction;
                pInstruction += sizeof(AptAction_GetUrl);

                APT_RU(pData->szUrl);
                APT_RU(pData->szWin);
                break;
            }

            case AptActionGotoFrame:
            {
                _TONEXTALIGNED(pInstruction);
                pInstruction += sizeof(AptAction_GotoFrame);
                break;
            }

            case AptActionGotoFrame2:
            {
                _TONEXTALIGNED(pInstruction);
                pInstruction += sizeof(AptAction_GotoFrame2);
                break;
            }

            case AptActionSetTarget:
            {
                _TONEXTALIGNED(pInstruction);
                AptAction_SetTarget *pData = (AptAction_SetTarget *)pInstruction;
                pInstruction += sizeof(AptAction_SetTarget);

                APT_RU(pData->szTarget);
                break;
            }

            case AptActionGotoLabel:
            {
                _TONEXTALIGNED(pInstruction);
                AptAction_GotoLabel *pData = (AptAction_GotoLabel *)pInstruction;
                pInstruction += sizeof(AptAction_GotoLabel);

                APT_RU(pData->szLabel);
                break;
            }

            case AptActionDefineFunction:
            {
                _TONEXTALIGNED(pInstruction);
                AptAction_DefineFunction *pData = (AptAction_DefineFunction *)pInstruction;
                pInstruction += sizeof(AptAction_DefineFunction);

                APT_RU(pData->szName);
                if (!bUnresolve) APT_RESOLVE(pData->aszParams);
                for (int i = 0; i < pData->nParams; i++)
                {
                    APT_RU(pData->aszParams[i]);
                }
                if (bUnresolve)
                {
                    APT_UNRESOLVE(pData->aszParams);
                    pData->constantPool.nItems = 0x98765432;
                    pData->constantPool.apItems = (AptValue **)0x12345678;
                }
                break;
            }

            case AptActionStoreRegister:
            {
                _TONEXTALIGNED(pInstruction);
                pInstruction += sizeof(AptAction_StoreRegister);
                break;
            }

            case AptActionWith:
            {
                _TONEXTALIGNED(pInstruction);
                AptAction_With *pData = (AptAction_With *)pInstruction;
                pInstruction += sizeof(AptAction_With);

                if (bUnresolve)
                {
                    // do nothing as not unresolving it does not affect much
                    pData->pEnd = (unsigned char *) (pData->pEnd - (intptr_t)pInstruction ) ;
                }
                else
                {
                    pData->pEnd = (unsigned char *) (pInstruction + (intptr_t)pData->pEnd ) ;
                }
                break;
            }

            case AptActionDefineFunction2:
            {
                _TONEXTALIGNED(pInstruction);
                AptAction_DefineFunction2 *pData = (AptAction_DefineFunction2 *)pInstruction;
                pInstruction += sizeof(AptAction_DefineFunction2);

                APT_RU(pData->szName);
                if (!bUnresolve)
                {
                    APT_RESOLVE(pData->aszParams);
                }
                for (int i = 0; i < pData->nParams; i++)
                {
                    APT_RU(pData->aszParams[i].szParamName);
                }
                if (bUnresolve)
                {
                    APT_UNRESOLVE(pData->aszParams);
                    pData->constantPool.nItems = 0x98765432;
                    pData->constantPool.apItems = (AptValue **)0x12345678;
                }
                break;
            }

            case AptActionTry:
            {
                _TONEXTALIGNED(pInstruction);
                AptAction_TryCatchFinallyBlock *pData = (AptAction_TryCatchFinallyBlock *)pInstruction;

                // Note that we increment pInstruction to the base of the try block (which is directly
                // followed by the catch block, which is directly followed by the finally block, this
                // allows all of the blocks to be parsed without further recursing this function.
                pInstruction += sizeof(AptAction_TryCatchFinallyBlock);

                if(!pData->putCaughtObjectInRegister())
                {
                    APT_RU(pData->szCaughtVarName);
                }
                break;
            }

            case AptActionCallFuncAndPop:
            case AptActionCallFunction:
            case AptActionInvalid:
            case AptActionEnd:
            case AptActionNextFrame:
            case AptActionPrevFrame:
            case AptActionPlay:
            case AptActionStop:
            case AptActionToggleQuality:
            case AptActionStopSounds:
            case AptActionAdd:
            case AptActionSubtract:
            case AptActionMultiply:
            case AptActionDivide:
            case AptActionEquals:
            case AptActionLessThan:
            case AptActionAnd:
            case AptActionOr:
            case AptActionNot:
            case AptActionStringEquals:
            case AptActionStringLength:
            case AptActionSubString:
            case AptActionPop:
            case AptActionToInteger:
            case AptActionGetVariable:
            case AptActionSetVariable:
            case AptActionSetTarget2:
            case AptActionStringAdd:
            case AptActionGetProperty:
            case AptActionSetProperty:
            case AptActionCloneSprite:
            case AptActionRemoveSprite:
            case AptActionTrace:
            case AptActionStartDragMovie:
            case AptActionStopDragMovie:
            case AptActionStringLessThan:
            case AptActionRandom:
            case AptActionMBLength:
            case AptActionAsciiToChar:
            case AptActionCharToAscii:
            case AptActionGetTimer:
            case AptActionMBSubString:
            case AptActionMBAsciiToChar:
            case AptActionMBCharToAscii:
            case AptActionDelete:
            case AptActionDelete2:
            case AptActionDefineLocal:
            case AptActionReturn:
            case AptActionModulo:
            case AptActionNewObject:
            case AptActionDefineLocal2:
            case AptActionInitArray:
            case AptActionInitObject:
            case AptActionTypeOf:
            case AptActionTargetPath:
            case AptActionEnumerate:
            case AptActionAdd2:
            case AptActionLessThan2:
            case AptActionEquals2:
            case AptActionToNumber:
            case AptActionToString:
            case AptActionPushDuplicate:
            case AptActionStackSwap:
            case AptActionGetMember:
            case AptActionSetMember:
            case AptActionIncrement:
            case AptActionDecrement:
            case AptActionCallMethod:
            case AptActionNewMethod:
            case AptActionEnumerate2:
            case AptActionPushThis:
            case AptActionPushGlobal:
            case AptActionPush0:
            case AptActionPush1:
            case AptActionCallFuncSetVar:
            case AptActionCallMethodPop:
            case AptActionCallMethodSetVar:
            case AptActionBitAnd:
            case AptActionBitOr:
            case AptActionBitXor:
            case AptActionBitLShift:
            case AptActionBitRShift:
            case AptActionBitURShift:
            case AptActionStrictEquals:
            case AptActionGreater:
            case AptActionPushThisVariable:
            case AptActionPushGlobalVariable:
            case AptActionPushZeroSetVar:
            case AptActionPushTrue:
            case AptActionPushFalse:
            case AptActionPushNULL:
            case AptActionPushUndefined:
            case AptActionWaitForFrame:
            case AptActionGetUrl2:
            case AptActionCallFrame:
            case LastAptAction:
            case AptActionCastOp:
            case AptActionImplementsOp:
            case AptActionThrow:
            case AptActionInstanceOf:
            case AptActionExtends:
            case AptActionBreakpoint:
            break;

            // Not including a default case to help with build checking - if someone
            // adds a new bytecode, they will likely want to add a case here, and we
            // hope that a compiler will warn them of that.
        }

        if (!bUnresolve)
        {
            gpValuesToRelease->ReleaseValues();
        }
    }
}

void AptActionInterpreter::unresolveStream(unsigned char *aActionStream, unsigned char *pBase, intptr_t *pnCurrentConstantIndex)
{
    _parseStream(aActionStream, pBase, 0, pnCurrentConstantIndex);
}

void AptActionInterpreter::resolveStream(unsigned char *aActionStream, unsigned char *pBase, AptConstFile *aConstantFile, intptr_t *pnCurrentConstantIndex)
{
    APT_ASSERT(aActionStream);
    APT_ASSERT(pBase);
    APT_ASSERT(aConstantFile);
    APT_ASSERT(pnCurrentConstantIndex);
    if(pnCurrentConstantIndex != NULL)
    {
    _parseStream(aActionStream, pBase, aConstantFile, pnCurrentConstantIndex);
}
}

// szUrl might be NULL in case when this call is preceded by call to pfnSendVariables.
// This happens in case of LoadVars.sendAndLoad. Apt will first call pfnSendVariables
// and then it will call this function (loadVariables) with NULL parameter.
// In this case auxiliary library is expected to send response back to the call to pfnLoadVariables
// even if szURL in NULL.
void AptActionInterpreter::loadVariables(AptValue *pContext, AptValue *pWith, const AptNativeString * pURL)
{
    // get variables from user

    AptValue * pValue = NULL;
    if (pURL == NULL)       // NEWLY ADDED FOR  LoadVars.sendAndLoad
    {
        APT_ASSERT(gAptFuncs.pfnLoadVariablesNULL) ;
        pValue = gAptFuncs.pfnLoadVariablesNULL();
    }
    else
    {
        pValue = gAptFuncs.pfnLoadVariables(pURL->c_str());
    }

    AptNativeString loadVarsString;
    pValue->Append_ToString(loadVarsString);

    const char *    szCur = loadVarsString.c_str();

    AptNativeString sKey;
    AptNativeString sValue;

    // decode variable in to string pairs and set the desired target
    for(;;)
    {
        szCur = urlDecode(szCur, sKey, sValue);
        if (!szCur) break;

        if (sKey.IsEmpty())
        {
            APT_ASSERT(pURL != NULL);
            APT_DEBUGPRINT(APT_DEBUG_MSG_DEBUG_LVL, "loadVariable for '%s' returned empty variable name\n", pURL->c_str());
            continue; // don't try setting nothing
        }

        // set variables here
        AptString *pVariable = AptString::Create();
        pVariable->str = sValue;
        setVariable(pContext, pWith, &sKey, pVariable, true);
    }
}

AptValue *AptActionInterpreter::getObject(AptValue *pCurrentContext, AptValue *pWith, const AptNativeString * pPathName)
{
    // empty target means return current object
    if (pPathName->Size() == 0)
    {
        return pCurrentContext;
    }

    AptNativeString sVar;
    AptValue *      pContext;
    getContext(pCurrentContext, pWith, pPathName, &pContext, sVar);
    if (pContext)
    {
        AptValue *pValue = pContext->findChild(&sVar, pWith);   // - Calls FindChild now, it would miss some cases.
        if (pValue && pValue->ContainsNativeHashVirtual())
        {
            return pValue;
        }
    }
    return NULL;
}

// Does a quick search for a new context, if this fails, it calls the other getContext function
// that does a better search.  Typically the context only changes if pVarName looks something
// like: "obj1.obj2.obj3".  Otherwise, pCurrentContext is returned in ppContext.
bool AptActionInterpreter::getContext(AptValue *pCurrentContext, AptValue *pWith, const AptNativeString * pVarName, AptValue **ppContext, AptNativeString &sName)
{
    //  First we test if the string is simple
    //  IE without . / :
    //  ASCII values:
    //      0x24    $
    //      0x2e    .
    //      0x2f    /
    //      0x30    0
    //      0x39    9
    //      0x3a    :
    //      0x41    A
    //      0x5a    Z
    //      0x5f    _
    //      0x61    a
    //      0x7a    z

   if(pWith == NULL)  // If pWith is not NULL, the is simple check is not needed
    {
         const char *    pBuffer = pVarName->c_str();
        char            cCar;
        bool            bSimple = true;
        for(;;)
        {
            cCar = *pBuffer++;
            if (cCar == 0)
            {
                break;
            }
            if (cCar < '0')
            {
                bSimple = false;
                break;
            }
            if (cCar == ':')
            {
                bSimple = false;
                break;
            }

            //  All the other cases '0' - '9' 'A' - 'Z' 'a' - 'z'
        }

        if (bSimple)
        {
            sName = *pVarName;
            *ppContext = pCurrentContext;
            return false;
        }
    }

    //  We can't use the simple optimal code, use the complex parsing
    char    szBuf[APT_SCARY_MAX_NATIVE_STRING_LENGTH];
    bool bRet = getContext(pCurrentContext, pWith, pVarName, ppContext, szBuf);
    sName = szBuf;
    return bRet ;
}
// Searches the pVarName string for a new context.  Typically the context only changes if pVarName
// looks something like: "obj1.obj2.obj3".  Otherwise, pCurrentContext is returned in ppContext.
bool    AptActionInterpreter::getContext(AptValue *pCurrentContext, AptValue *pWith, const AptNativeString * pVarName, AptValue **ppContext, char *szName)
{
    const char *    pCurChar;
    AptValue *      pContext = pCurrentContext;
    AptValue *      pNewContext;
    bool            bId = false;
    const char *    szVarName = pVarName->c_str();

    szName[0] = '\0';
    if (szVarName[0] == '/')
    {
        // get root
        pContext = GetTarget()->GetAnimationTarget()->GetDisplayList()->pState->GetFirstItem();

        pCurChar = &szVarName[1];
        *ppContext = pContext;
        bId = true;
    }
    else
    {
        *ppContext = pCurrentContext;
        pCurChar = &szVarName[0];
    }

    char szNextDir[APT_SCARY_MAX_NATIVE_STRING_LENGTH];
    char *pNextDir = szNextDir;
    for (;;)
    {
        switch (*pCurChar)
        {
            case '.':
                if (pCurChar[1] == '.')
                {
                    *pNextDir++ = *pCurChar++;
                    *pNextDir++ = *pCurChar++;
                        continue;
                    }
                else if(pCurChar[1] == '\0')
                    {
                        *ppContext = NULL;
                        return  (bId);
                    }

                    *pNextDir = 0;
                {
                    AptNativeString strNextDir(szNextDir);
                    pContext = pContext->findChild(&strNextDir, pWith);
                }
                    pWith = NULL;
                    if (pContext == NULL)
                    {
                        *ppContext = NULL;
                        return  (bId);
                    }
                pCurChar++;
                    pNextDir = szNextDir;
                break;
            case ':':
                *pNextDir = 0;
                {
                    AptNativeString strNextDir(szNextDir);
                    pNewContext = pContext->findChild(&strNextDir, pWith);
                }
                    pWith = NULL;
                    if (pNewContext)
                    {
                        *ppContext = pNewContext;
                        strcpy(szName, pCurChar + 1);
                        return  (bId);
                    }
                pCurChar++;
                    pNextDir = szNextDir;
                break;
            case '\0':
                *pNextDir = 0;
                *ppContext = pWith ? pWith : pContext;
                strcpy(szName, szNextDir);
                return  (bId);
            default:
                *pNextDir++ = *pCurChar++;
                break;
        }
     }
}

// This function will set a value in the passed in pCurrentContext.
//
// This function is used to handle the setting of variables for all Apt objects.
bool AptActionInterpreter::setVariable(AptValue *pCurrentContext, AptValue *pWith, const AptNativeString * pVarName, AptValue *pValue, int bGlobal, int bLookInFunctionScope, int bIsMember)
{
    AptValue *      pContext;
    AptNativeString sVar;

    if(bIsMember == false)
    {
        getContext(pCurrentContext, pWith, pVarName, &pContext, sVar);
    }
    else
    {
        pContext = pCurrentContext;
        sVar = *pVarName;
    }

    if (pContext == NULL) return false;
    if (pContext->isCIH() && pContext->c_cih()->IsShapeInst()) return false;

    if (pContext->isUndefined() == false)
    {
        if (pContext->objectMemberSet(pContext, &sVar, pValue))
        {
            return  (true);
        }
    }

    if (bGlobal)
    {
        // search for local of specified name, if name doesn't exist locally then set globally
        if ( bLookInFunctionScope && mpCurrentFunction)
        {
            if (mpCurrentFunction->SetWhereExistsInScopeChain(&sVar, pValue))
            {
                return  (true);
            }
        }

        AptNativeHash *pNativeHash = pContext->GetNativeHashVirtual();
        if (pContext == pWith && pValue == NULL)
        {
            AptValue * pLookupValue = pNativeHash->Lookup(&sVar) ;
            if (!pLookupValue)
            {
                pNativeHash = pCurrentContext->GetNativeHashVirtual() ;
            }
        }// end of fix

        if (pNativeHash != NULL)
        {
            pNativeHash->Set(&sVar, pValue);
            pNativeHash->UpdateObjectMethods(pContext, &sVar, (pValue == NULL || pValue->isUndefined())? 1 : 0);
            if ((pContext == gpGlobalObjectPrototype) && pValue != NULL && pValue->isScriptFunction())
            {
                pValue->GetNativeHashVirtual()->GetPrototype()->GetNativeHashVirtual()->Set__Proto__(NULL);
            }
        }
        else
        {
            if (!pContext->isCIH() && (mpCurrentFunction) && !bIsMember)
            {
                AptNativeHash * pThisNativeHash = mpCurrentFunction->mpParentAnim->GetNativeHashVirtual();
                if(pThisNativeHash != NULL)
                {
                    pThisNativeHash->Set(&sVar, pValue);
                }
            }
            else if(pContext->isCIH() && pContext->c_cih()->IsButtonInst())
            {
                APT_ASSERT(false && "SHOULD NOT GET HERE ANYMORE");
                AptNativeHash *pParentNativeHash = pContext->c_cih()->GetDisplayListParent()->GetNativeHash();
                if(pParentNativeHash != NULL)
                {
                    pParentNativeHash->Set(&sVar, pValue);
                }
            }
        }
    }
    else
    {
        if ( mpCurrentFunction )
        {
            mpCurrentFunction->SetInLocalScope(&sVar, pValue);
        }
        else
        {
            AptNativeHash *pNativeHash = pContext->GetNativeHashVirtual();
            if (pNativeHash != NULL)
            {
                pNativeHash->Set(&sVar, pValue);
                pNativeHash->UpdateObjectMethods(pContext, &sVar, (pValue == NULL || pValue->isUndefined())? 1 : 0);
            }
        }
    }
    return  (true);
}

AptValue *AptActionInterpreter::cbCallMethod_setInterval(AptValue *pContext, int nParams)
{
    APT_UNREF(pContext);
    APT_UNREF(nParams);
    APT_ASSERT(nParams >= 2);
    AptValue *pCBValue = gAptActionInterpreter.stackAt(0);
    AptValue *pIntervalValue = gAptActionInterpreter.stackAt(1);
    int i;
    int nParamStart = 2;                                                                            // This value for when parameters are passed into the setInterval function

    if (pCBValue->isUndefined())
    {
        APT_DEBUGPRINT(APT_DEBUG_MSG_NORMAL_LVL, "[INTERVAL] Undefined callback specified for setInterval, returning undefined.\n");
        return gpUndefinedValue;
    }

    // allocate timer

    int32_t nIntervalId = AptIntervalTimer::GenerateId();

    for (i=0; i<GetTarget()->GetAnimationTarget()->GetMaxIntervalTimers(); i++)
    {
        if (!GetTarget()->GetAnimationTarget()->GetIntervalTimers()[i].bValid)
        {
            GetTarget()->GetAnimationTarget()->GetIntervalTimers()[i].bValid = true;
            GetTarget()->GetAnimationTarget()->GetIntervalTimers()[i].pContext = gpUndefinedValue;

            if( !pCBValue->isFunction() )                   // This case is for when a function from a object is passed in the setInterval function
            {
                // At this point the pCBValue should be a recognizable object
                APT_ASSERT( pCBValue->isObject() || pCBValue->c_cih()->IsSpriteInst() || pCBValue->c_cih()->IsAnimationInst());
                AptValue *pTemp = pCBValue;                                                         // keep copy of the function context

                pIntervalValue = gAptActionInterpreter.stackAt(2);
                AptString * pStringLevel1 = (AptString *)gAptActionInterpreter.stackAt(1);

                    pCBValue = pCBValue->findChild(pStringLevel1->GetInternalString(), NULL);       // get function pointer

                APT_ASSERT(pCBValue);

                nParamStart = 3;                                                                    // reset the param start position on stack since one extra position is the actual function name

                // save the context to pContext
                GetTarget()->GetAnimationTarget()->GetIntervalTimers()[i].pContext = pTemp;
                }

            GetTarget()->GetAnimationTarget()->GetIntervalTimers()[i].pCBFunction = pCBValue;                                      // need to check if pCBValue is an object.. if it is... then stackAt(2) is the function from the obj to use..
            APT_INC(GetTarget()->GetAnimationTarget()->GetIntervalTimers()[i].pCBFunction);
            APT_INC(GetTarget()->GetAnimationTarget()->GetIntervalTimers()[i].pContext);
            GetTarget()->GetAnimationTarget()->GetIntervalTimers()[i].fInterval = pIntervalValue->toFloat();
            GetTarget()->GetAnimationTarget()->GetIntervalTimers()[i].fCurTime = GetTarget()->GetAnimationTarget()->GetIntervalTimers()[i].fInterval;
            GetTarget()->GetAnimationTarget()->GetIntervalTimers()[i].nIntervalId = nIntervalId;

            if(nParams > nParamStart)                                                               // check if there are parameters
            {
                int j;
                for(j = 0; j < nParams - nParamStart; j++)                                          // push parameters on stack..
                {
                    GetTarget()->GetAnimationTarget()->GetIntervalTimers()[i].pParams.push(gAptActionInterpreter.stackAt(j + nParamStart));
                }
            }
            ++(gAptActionInterpreter.mnActiveIntervals);
            APT_DEBUGPRINT(APT_DEBUG_MSG_NORMAL_LVL, "[INTERVAL] <INFO> Set(%d): There are now %d interval timers active out of %d.\n", nIntervalId, gAptActionInterpreter.mnActiveIntervals, GetTarget()->GetAnimationTarget()->GetMaxIntervalTimers() );
            break;
        }
    }
    if(i == GetTarget()->GetAnimationTarget()->GetMaxIntervalTimers())
    {
        APT_FAIL("Too many interval timers, increase AptInitParmsT::iMaxIntervalFunctions");
        return gpUndefinedValue;
    }

    return AptInteger::Create( nIntervalId );
}
AptValue *AptActionInterpreter::cbCallMethod_clearInterval(AptValue *pContext, int nParams)
{
    APT_UNREF(pContext);
    APT_UNREF(nParams);
    AptValue *pIndex = gAptActionInterpreter.stackAt(0);

    if(!pIndex->isUndefined())
    {
        int32_t nIntervalId = pIndex->toInteger();

        for (int i=0; i<GetTarget()->GetAnimationTarget()->GetMaxIntervalTimers(); i++)
        {
            if (GetTarget()->GetAnimationTarget()->GetIntervalTimers()[i].bValid)
            {
                if (GetTarget()->GetAnimationTarget()->GetIntervalTimers()[i].bValid &&
                    GetTarget()->GetAnimationTarget()->GetIntervalTimers()[i].nIntervalId == nIntervalId)
                {
                    --(gAptActionInterpreter.mnActiveIntervals);
                    APT_DEC(GetTarget()->GetAnimationTarget()->GetIntervalTimers()[i].pCBFunction);
                    APT_DECSAFE(GetTarget()->GetAnimationTarget()->GetIntervalTimers()[i].pContext);
                    GetTarget()->GetAnimationTarget()->GetIntervalTimers()[i].bValid = false;
                    GetTarget()->GetAnimationTarget()->GetIntervalTimers()[i].CleanParams();
                    GetTarget()->GetAnimationTarget()->GetIntervalTimers()[i].nIntervalId = 0;
                    APT_DEBUGPRINT(APT_DEBUG_MSG_NORMAL_LVL, "[INTERVAL] <INFO> Clear(%d): There are now %d interval timers active out of %d.\n", nIntervalId, gAptActionInterpreter.mnActiveIntervals, GetTarget()->GetAnimationTarget()->GetMaxIntervalTimers() );
                }
            }
        }
    }
    return gpUndefinedValue;
}
AptValue *AptActionInterpreter::cbCallMethod_hitTest(AptCIH *pCIH, int nParams)
{
    APT_UNREF(pCIH);
    APT_UNREF(nParams);
    AptValue *pRet = gpUndefinedValue;

    if (nParams == 1)
    {
         // movie <-> movie hitTest
    }
    else if (nParams > 1)
    {
        // postion <-> movie hitTest
        float fX, fY;
        fX = gAptActionInterpreter.stackAt(0)->toFloat();
        fY = gAptActionInterpreter.stackAt(1)->toFloat();

        // do hit test
        {
            AptRect rect;
            pCIH->GetBoundingRect(&rect);

            if (fX >= rect.fLeft && fX <= rect.fRight &&
                fY >= rect.fTop && fY <= rect.fBottom)
            {
                pRet = AptInteger::Create(1);
            }
        }
    }
    return pRet;
}

AptValue *AptActionInterpreter::cbCallMethod_isNaN(AptValue *pContext, int nParams)
{
    APT_UNREF(pContext);

    if(nParams == 0)
        return AptBoolean::Create(true);

    AptValue *pValue = gAptActionInterpreter.stackAt(0);
    return AptBoolean::Create(_isNaN(pValue));
}

void _unEscape(AptNativeString &sEsc) ;
void _escape(AptNativeString & sEsc) ;

// added unescape function as a global actionscript function.
AptValue *AptActionInterpreter::cbCallMethod_unescape(AptValue *pContext, int nParams)
{
    APT_UNREF(pContext);

    AptString * pRetValue = AptString::Create();
    AptValue *pValue = gAptActionInterpreter.stackAt(0);
    if(pValue->isString())
    {
        AptNativeString szBuf;
        pValue->toString(szBuf);
        _unEscape(szBuf);       // this will unescape the string and result will be in szBuf itself

        pRetValue->str = szBuf ;
    }
    return pRetValue ;
}

// added unescape function as a global actionscript function.
// added escape function as a global actionscript function.
AptValue *AptActionInterpreter::cbCallMethod_escape(AptValue *pContext, int nParams)
{
     // TO be done not yet complete
    APT_UNREF(pContext);

    AptString * pRetValue = AptString::Create();
    if (nParams == 0)
    {
        return pRetValue ;
    }
    AptValue *pValue = gAptActionInterpreter.stackAt(0);
    if(pValue->isString())
    {
        AptNativeString szBuf;
        pValue->toString(szBuf);
        _escape(szBuf);       // this will escape the string and result will be in szBuf itself

        pRetValue->str += szBuf ;
    }
    return pRetValue ;
}

// added Booolean function as a global actionscript function.
AptValue *AptActionInterpreter::cbCallMethod_boolean(AptValue *pContext, int nParams)
{
    APT_UNREF(pContext);

    if (nParams == 0)
    {
        return gpUndefinedValue ;
    }

    AptValue *pValue = gAptActionInterpreter.stackAt(0);
    if(pValue->isCIH() || pValue->isObject())
    {
        // If expression is a movie clip or an object, the return value is true.
        return (AptBoolean::Create(true)) ;
    }
    else if(pValue == gpUndefinedValue)
    {
        // If expression is undefined, the return value is false.
        return (AptBoolean::Create(false)) ;
    }
    else if (!pValue->isFloat() && !pValue->isInteger())
    {
        // Flash docs say:
        // "If expression is a number, the return value is true if the
        // number is not 0; otherwise the return value is false."
        if(!_isNaN(pValue))                             // Checks for isNaN first
        {
            if (pValue->toFloat())
            {
                return (AptBoolean::Create(true)) ;
            }
        }
        else if (pValue->isBoolean())
        {
            // If expression is a Boolean value, the return value is expression.
            return (AptBoolean::Create(pValue->c_boolean()->GetBool())) ;
        }
        else if ( pValue->isString() )
        {
            // Flash docs say:
            // "If expression is a string, the result is true if the string has a length greater
            // than 0; the value is false for an empty string."
            if(AptGetSwfVersion() >= 7)
            {
                bool bEmpty = pValue->c_string()->GetInternalString()->IsEmpty();
                return AptBoolean::Create(!bEmpty);
            }
        }
        return (AptBoolean::Create(false)) ;
    }
    else if (pValue->isFloat() || pValue->isInteger())
    {
        // If expression is a number, the return value is true if the number is not zero,
        // otherwise the return value is false.
        if (pValue->toFloat())
        {
            return (AptBoolean::Create(true)) ;
        }
        else
        {
            return (AptBoolean::Create(false)) ;
        }
    }
    return (AptBoolean::Create(false)) ;
}

// Cannot use atoi because the behavior is different in Flash

    //
    // Cannot use atof because the behavior is different in Flash

// implements the undocumented native function "ASSetPropFlags" from Flash.
//
// --(below is a conglomeration of stuff from the web)--
//
// ASSetPropFlags is used internally to hide/unhide properties and methods of object prototypes and
// to protect them from being deleted or overwritten. But it can also be used to do the same thing for
// any object. Hidden properties will not show up in the output window and will not be iterated over
// in a for..in loop, but they can still be accessed if targeted directly.
//
// The main benefit of ASSetPropFlags is to allow you to add properties and methods to a Class
// prototype without risking the property showing up in for..in loops over instances of the class,
// which could cause any number of problems in your script. In Flash 5, this meant you could create
// global variables by creating them in Object.prototype.
//
// Availability
// Flash 5 player. Extended and modified in Flash 6 player. Not officially documented, so its
// availability is not guaranteed in future players.
//
// Synopsis
// ASSetPropFlags(targetObject, propertyList, n, setFalse);
//
// Takes 4 parameters:
// targetObject -- reference to the object whose properties will be affected by the action.
// propertyList -- property names in the form of either a comma-delimited string or an array
// of strings. In the Flash 5, this must be an array. If this property is null
// then it has the same effect as listing all properties.
// n            -- integer which which determines whether the method will hide the properties
// listed in propertyList, protect them from being overwritten or protect them
// from being deleted. The lower three bits of n are used for bitwise flags
// (see table). Thus, all values for n are equivalent to n%8, (with the
// exception of n==0 in Flash 5). In Flash MX, attributes set by this argument
// may only be set to true. The setFalse parameter may be used to set attributes
// to false. In the Flash 5 player, when n is zero, ASSetPropFlags does not affect
// hiding or protection flags but adds a "length" property to targetObject. This
// property will adjust itself automatically to equal the highest numerically
// named property + 1.
// setFalse     -- Optional Parameter introduced in flash MX. In Flash 5, this argument can be
// taken to be always 7. It works just like n except that it sets the attributes to false.
//
// n / setFalse params bitfield Table:
// Attribute Bit# Mask Description
// ReadOnly   2   0x04 The property is a read-only property. Attempts by ActionScript code to write to
// the property will be ignored. (Note, however, that in some cases the value of a
// property with the ReadOnly attribute may change over time because of actions
// taken by the host environment; therefore ReadOnly does not mean constant
// and unchanging!)
// DontDelete 1   0x02 Attempts to delete the property will be ignored.
// Hidden     0   0x01 Internal properties have no name and are not directly accessible via the property
// accessor operators. How these properties are accessed is implementation specific.
// How and when some of these properties are used is specified by the language
// specification.
//
// Examples
// 1
// myColour = new Color();
// ASSetPropFlags(Color.prototype,null,0,1);
// // ASSetPropFlags(Color.prototype,null,8);  // (Flash 5)
// for(a in myColour)trace(a); // outputs setRGB, getRGB, ....etc
//
// 2
// myObject = {a:0, b:0, c:0, d:0, e:0}
//
// // hide properties c and d
// ASSetPropFlags(myObject,"c,d",1);
// // ASSetPropFlags(myObject,["c","d"],1); // (Flash 5)
// for(a in myObject)trace(a); // output: a,b,e
//
// // unhide property c
// ASSetPropFlags(myObject,"c",0,1);
// // ASSetPropFlags(myObject,["c"],8); // (Flash 5)
// for(a in myObject)trace(a); // output: a,b,c,e
//
// 3
// obj={}
// obj.f = function(){ return "The original f!!"; }
//
// // protect obj.f from being overwritten
// ASSetPropFlags(obj,"f",4);
//
// // try and overwrite obj.f
// obj.f = function(){ return "A replacement f!!"; }
//
// // unprotect obj.f from being overwritten
// ASSetPropFlags(obj,"f",0,4);
//
// // try and overwrite obj.f
// obj.f = function(){ return "A replacement f!!"; }
//
// Further research
// Flash MX internally sometimes uses an '8th bit' for the n parameter. It is not yet known what this does, or if the 4th, 5th, 6th or 7th bits are functional.
AptValue *AptActionInterpreter::cbCallMethod_ASSetPropFlags(AptValue *pContext, int nParams)
{
    APT_UNREF(pContext);
    APT_UNREF(nParams);
    APT_ASSERT(nParams <= 3); // Can Have 3 or 4 params.

    // TODO: not implementing this just yet... it will take up too much memory...
    return gpUndefinedValue;
}

enum NameStringType { NameString_Slash, NameString_Dot };
static void _getNameString(AptCIH *pContext, AptNativeString &sBuf, NameStringType eNameStringType)
{
    APT_ASSERT(pContext->IsSpriteInstBase() || pContext->IsButtonInst() || pContext->IsLevelInst() || pContext->IsDynamicTextInst());
    const char *szSep = (eNameStringType == NameString_Slash ? "/" : ".");

    if (pContext->GetDisplayListParent() == NULL)
    {
        APT_ASSERT(pContext->IsSpriteInstBase() || pContext->IsButtonInst() || pContext->IsLevelInst() || pContext->IsDynamicTextInst());
        if ((eNameStringType == NameString_Slash && pContext->GetDepth()!= 0)
            || (eNameStringType == NameString_Dot))
        {
            char szTemp[16];

            sprintf(szTemp, "_level%d", pContext->GetDepth());
            sBuf = szTemp;
        }
        return;
    }
    else
    {
        // get the name of everything up to pContext
        AptCIH *pParent = pContext->GetDisplayListParent();
        _getNameString(pParent, sBuf, eNameStringType);

        if (pContext->GetInstanceName().IsEmpty() == false)
        {
            sBuf += szSep + pContext->GetInstanceName();
        }
        else
        {
            int nInstanceNumber = pContext->GetDepth();

            AptNativeString sNewName;
            sBuf += szSep;
            sNewName.Format("instance%ld", nInstanceNumber);
            sBuf += sNewName;

            pContext->SetInstanceName( sNewName );

            pParent->GetCharacterInst()->GetNativeHash()->Set(&sNewName, pContext);
        }
    }
}

void AptActionInterpreter::getName2(AptCIH *pCIH, AptNativeString &sBuf)
{
    sBuf = "";
    _getNameString(pCIH, sBuf, NameString_Slash);
    if (sBuf.Size() == 0)
    {
        sBuf = "/";
    }
}

void AptActionInterpreter::getName(AptCIH *pCIH, AptNativeString &sBuf)
{
    sBuf = "";
    _getNameString(pCIH, sBuf, NameString_Dot);
    APT_ASSERT(sBuf.Size() != 0);
}

// This function will create duplicate of the sprite.
AptValue *AptActionInterpreter::_doCloneSprite(AptCIH *pCurrentCIH, AptValue *pWith, AptValue *pSource,
                                          AptValue *pTarget, int nDepthInt, AptValue * pInitObject)
{
    // pInitObject is defualted to NULL.
    AptValue *pSourceContext = NULL;
    valueToObject(pCurrentCIH, pWith, pSource, &pSourceContext);
    TO_STRING(pTarget, psBuf);

    if (pSourceContext)
    {
        AptCIH *pSourceCIH = pSourceContext->c_cih();
        if (!pSourceCIH->GetDisplayListParent())
        {
            // if parent is not present just return.
            return gpUndefinedValue;
        }

        AptCIH *pInserted = pSourceCIH->GetDisplayListParent()->InsertChild(pSourceCIH, pSourceCIH->GetCharacterInst()->GetCharacterWritable(), nDepthInt, const_cast<AptNativeString *>(psBuf), pInitObject);

        // Copies all state over.
        pInserted->GetCharacterInst()->CopyRenderDataFrom(pSourceCIH->GetCharacterInst());
        if (pInitObject && pInserted->ContainsNativeHashVirtual())
        {
            AptNativeHash *pObjHash = pInitObject->GetNativeHashVirtual();
            if (pObjHash)
            {
                for (AptHashItem *pInitItem = pObjHash->GetFirstItem(); pInitItem; pInitItem = pObjHash->GetNextItem(pInitItem))
                {
                    // TODO: theoretically, on every hash key there's supposed to be a DontEnum/DontDelete flag; we don't have that so hardcode some dontenum's here..
                    if( (pInitItem->Key.Equal(*StringPool::GetString(SC___proto__))) ||
                        (pInitItem->Key.Equal(*StringPool::GetString(SC_prototype))) )
                    {
                        continue;
                    }
                    gAptActionInterpreter.setVariable(pInserted, NULL, &pInitItem->Key, pInitItem->mValue, true);
                }
            }
        }

        GetTarget()->GetAnimationTarget()->TickNewInsts();

        return (pInserted);
    }
    return gpUndefinedValue;
}

// This function will retrieve a value from the passed in pCurrentContext.
//
// This function is used to handle the getting of variables for all Apt objects.
AptValue *AptActionInterpreter::getVariable(AptValue *pCurrentContext,
                                            AptValue *pWith,
                                            const AptNativeString * pVarName,
                                            int bGlobal,
                                            int bLookInFunctionScope,
                                            int bIsMember)
{
    AptValue *      pContext;
    AptNativeString sVar;
    const AptNativeString* sVar1 = NULL;

    if(pCurrentContext == gpUndefinedCIH)    // simply return undefined if the context is gpUndefinedCIH
    {
        return gpUndefinedValue;
    }

    // For localization, we load strings of the form $xyz into MovieClip.prototype when in Flash.
    // These become variables (that start with a $) that are worked with directly in Flash.
    // But, we don't do this in the game, so want them to evaluate to themselves so that they
    // can be fiddled with, and then the game can localize normally.
    if (*pVarName->c_str() == '$')
    {
        AptString *pString = AptString::Create();
        pString->cpy(pVarName);
        return pString;
    }

    bool bRet = false;
    if(!bIsMember)
    {
        bRet = getContext(pCurrentContext, pWith, pVarName, &pContext, sVar);
        sVar1 = &sVar;
    }
    else
    {
        pContext = pCurrentContext;
        sVar1 = pVarName;
    }

    // A path without a name at its end, like "/menu/", is the object itself.
    if (sVar1->IsEmpty())
    {
        return pContext ? pContext : gpUndefinedValue;
    }

    AptValue *pRet = NULL;
    if (bRet == true && pContext)
    {
        // if bRet is true that means context has a '/' at beginning so call findchild on it.
        pRet = pContext->findChild(sVar1, pWith);
        if (pRet != NULL)
        {
            return  (pRet);
        }
    }
    //  Search local first

     if (bLookInFunctionScope && mpCurrentFunction)
    {
        pRet = mpCurrentFunction->GetInScopeChain((AptNativeString *)sVar1);
        if (pRet != NULL)
        {
            return  (pRet);
        }
    }

    if ((pContext == NULL) || pContext->isUndefined())
    {
        //  The context is NULL or undefined
        // try without 'with' if we didn't get anything
        return (pWith?  getVariable(pCurrentContext, NULL, pVarName, bGlobal) : gpUndefinedValue);
    }

    //  From now on the context is not NULL, we don't need to test it anymore

    //  Search the member lookup
    pRet = pContext->objectMemberLookup(pContext, sVar1);

    if (pRet != NULL)
    {
        return  (pRet);
    }

    pRet = pContext->findChild(sVar1, pWith);

    if (pRet != NULL)
    {
        return  (pRet);
    }

    if (pWith != NULL)
    {
        //  Do the same search with pWith == NULL
        return  (getVariable(pCurrentContext, NULL, pVarName, bGlobal));
    }

    if(!pContext->isCIH() && (mpCurrentFunction) && !bIsMember)
    {
        AptNativeHash * pThisNativeHash = mpCurrentFunction->mpParentAnim->GetNativeHashVirtual();
        if(pThisNativeHash != NULL)
        {
            pRet = pThisNativeHash->Lookup(sVar1);
            if (pRet)
            {
                return (pRet);
            }
        }
    }

    return  (gpUndefinedValue);
}

void AptActionInterpreter::valueToObject(AptValue *pCurrentContext, AptValue *pWith, AptValue *pVal, AptValue **ppInst)
{
    if (pVal->isCIH() || pVal->ContainsNativeHashVirtual())
    {
        *ppInst = pVal;
    }
    else if (pVal->isString())
    {
        *ppInst = getObject(pCurrentContext, pWith, pVal->c_string()->GetInternalString());
    }
    else
    {
        APT_ASSERT(NOT_REACHED);
    }
}

// calls the given function and removes the given number of parameters from the stack
// always pushes a return value
void AptActionInterpreter::callFunction(AptValue *pContext,
                                        AptValue *pFuncDef,
                                        int nStackParams,
                                        AptValue *pOverrideThis,
                                        AptValue *pOverrideSuper)
{
    int i;
    int nStackElementsPre = stack.GetSize() - nStackParams;

    if (pFuncDef && (pFuncDef->isNativeFunction() || pFuncDef->isExternalFunction()))
    {
        AptConstantPool origConstantPool = constantPool;

        AptValue *pRetValue = NULL;
        if (pFuncDef->isNativeFunction())
        {
            AptNativeFunction *pNativeFunction = pFuncDef->c_nativefunction();
            pRetValue = pNativeFunction->Call(pContext, nStackParams);
        }
        else if (pFuncDef->isExternalFunction())
        {
            AptExternalFunction* externalFunction = pFuncDef->c_externalfunction();
            pRetValue = externalFunction->Call(nStackParams);   // No context passed to these
        }
        else
        {
            APT_FAIL("Not a function");
        }

        stack.PopAndPush(nStackParams, pRetValue);
        constantPool = origConstantPool;
    }
    else if (pFuncDef && pFuncDef->isScriptFunction())
    {
        AptConstantPool origConstantPool = constantPool;
        AptScriptFunctionBase * pPreviousFunction = mpCurrentFunction;

        mpCurrentFunction = pFuncDef->c_scriptfunction();
        constantPool      = mpCurrentFunction->GetConstantPool();

        bool bInvalidCall = false;

        AptCIH             *pCIH            = mpCurrentFunction->mpCIH;
        if(pCIH->isCIH())
        {
            AptCIH::AptCIHState eCIHState = pCIH->GetCIHState();

            bInvalidCall |= pCIH->isUndefined();
            bInvalidCall |= (eCIHState == AptCIH::AptCIHState_Unloaded);
            bInvalidCall |= (pCIH->IsLevelInst() && ((eCIHState == AptCIH::AptCIHState_Normal) || (eCIHState == AptCIH::AptCIHState_Zombie)));
        }

        if (bInvalidCall)
        {
            stack.Pop(nStackParams);
            stack.PushNoInc(gpUndefinedValue);
            APT_DECSAFE(mpCurrentFunction->mpCIH);
            mpCurrentFunction->mpCIH = gpUndefinedCIH;
        }
        else
        {
            thisStack.push(pContext);

            AptScriptFunctionState pFuncState;

            // DC-- Whoa, watch out, an Actionscript function can remove itself from while it is executing.
            // Make sure that the reference count does not hit zero until we finish running it.
            APT_INC(mpCurrentFunction);
            mpCurrentFunction->SetupBeforeExecution(&pFuncState, pContext, pOverrideThis, pOverrideSuper);

            {
                int nExpectedArgs = mpCurrentFunction->GetNumArguments();
                int nMin = nExpectedArgs < nStackParams ? nExpectedArgs : nStackParams;

                if (nMin > stack.GetSize())
                {
                    APT_ASSERT(nMin <= stack.GetSize() && "Number of arguments passed on stack are fewer than expected number of parameters for Actionscript function being executed") ;
                    nMin = stack.GetSize() ;
                    nStackParams = nMin ;
                    nStackElementsPre = nMin ;
                }

                // pass up to nMin from the Stack.
                for (i = 0; i < nMin; i++)
                {
                    AptValue *pParam = stack.At(i);
                    mpCurrentFunction->SetArgument(pParam, i);
                }

                // The Rest (if Any) are undefined Values.
                for ( /* continue */ ; i < nExpectedArgs; i++)
                {
                    mpCurrentFunction->SetArgument(gpUndefinedValue, i);
                }

                // No need to Increment them because they are already placed on functions as arguments.
                stack.Pop(nStackParams);
            }

            // run the function
            {
                AptCIH * pRoot = mpCurrentFunction->mpParentAnim->GetRootAnimation() ;
                AptCharacterInst * pCharacterInst = pRoot ? pRoot->GetAnimationInst() : NULL ;
                runStream(mpCurrentFunction->GetByteCodeBase(), mpCurrentFunction->mpCIH, mpCurrentFunction->GetByteCodeSize(), pCharacterInst) ;
            }

            mpCurrentFunction->CleanupAfterExecution(&pFuncState);
            APT_DEC(mpCurrentFunction);

            thisStack.pop();
        }

        mpCurrentFunction = pPreviousFunction;
        constantPool = origConstantPool;
    }
    else
    {
        stack.Pop(nStackParams);
        stack.PushNoInc(gpUndefinedValue);
    }

    int nStackElementsPost = stack.GetSize();

    if(doUnwindStack() )
    {
        // Throw away anything that was added after we started.
        if( nStackElementsPost > nStackElementsPre )
            stack.Pop(nStackElementsPost - nStackElementsPre);
    }
    else
    {
        APT_ASSERT( nStackElementsPost == nStackElementsPre ||
            nStackElementsPost == (nStackElementsPre+1));
    }
}

// This function does generic setup tasks / checks after an Actionscript block.
//
// This is only called before base level calls, i.e. the top level user calls this before calling
// an actionscript function, not by call function or run stream internally.
//
// This is not getting used now, we can remove it later.
void *AptActionInterpreter::PrepareForExecution(const char * pszLocationinfo)
{
    APT_ASSERT(!hasThrownValue());
    return AptScriptFunctionBase::PushStaticData();
}

// This function does generic setup tasks / checks after an Actionscript block.
//
// This is only called before base level calls, i.e. the top level user calls this before calling
// an actionscript function, not by call function or run stream internally.
//
// This function is now used before all calls to runstream.
void *AptActionInterpreter::PrepareForExecution(AptActionSetup * pActionSetup)
{
    APT_ASSERT(!hasThrownValue());

    return AptScriptFunctionBase::PushStaticData();
}

// This function does generic cleanup tasks / checks after an Actionscript block.
//
// This is only called after base level calls, i.e. the top level user calls this after finishing
// an actionscript function, not by call function or run stream internally.
void AptActionInterpreter::CleanupAfterExecution(const char * pszLocationinfo, void* pPassedValue)
{
    if(hasThrownValue())
            {
        AptValue *pThrown = getThrownValue();
        TO_STRING(pThrown, pAns);
        APT_DEBUGPRINT(APT_DEBUG_MSG_WARNING_LVL, "<WARNING> Actionscript un-caught exception encountered during \"%s\"\n", pszLocationinfo );
        APT_DEBUGPRINT(APT_DEBUG_MSG_WARNING_LVL, "<WARNING> Actionscript error message: \"%s\"\n", pAns->c_str() );
        clearThrownValue();
            }

    AptScriptFunctionBase::PopStaticData(pPassedValue);
}

// This function does generic cleanup tasks / checks after an Actionscript block.
//
// This is only called after base level calls, i.e. the top level user calls this after finishing
// an actionscript function, not by call function or run stream internally.
//
// This version gets called now.
void AptActionInterpreter::CleanupAfterExecution(void* pPassedValue, AptActionSetup * pActionSetup)
{
    if(hasThrownValue())
    {
        AptValue *pThrown = getThrownValue();
        TO_STRING(pThrown, pAns);

        APT_DEBUGPRINT(APT_DEBUG_MSG_WARNING_LVL, "<WARNING> Actionscript un-caught exception encountered\n");
        APT_DEBUGPRINT(APT_DEBUG_MSG_WARNING_LVL, "<WARNING> Actionscript error message: \"%s\"\n", pAns->c_str() );
        clearThrownValue();
    }

    AptScriptFunctionBase::PopStaticData(pPassedValue);
}

// Creates a new Actionscript Object based on the passed in class / object / function name.
//
// The try, catch and finally blocks do not use end tags to mark the end of their respective blocks.
// ActionThrow pops the value to be thrown off the stack.
//
// IMPORTANT!!!! the return value has an extra INCREMENT applied. This is because we don't want
// the object to be deleted via reference counts. callers MUST manually APT_DEC the returned object
// after it has been put where it is going to go.

// XXX BUGBUG WARNING: this function INCs the return value (because the constructor may do something that causes is it to be DECd prematurely)
AptValue *AptActionInterpreter::_createObject(const uint8_t * instruction, AptValue *pCurrentContext, AptValue *pCurWith, const AptNativeString * szObject, int nParams, bool bRunConstructor)
{
    AptObject *pObject = NULL;

    AptValue *pConstructor = getVariable(pCurrentContext, pCurWith, szObject);

    // Check if szObject refers to an AptExtObject.
    // _createObject can instantiate an AptExtObject if it
    // has a constructor, which we assume is named __New__.
    if (!pConstructor->isUndefined() && pConstructor->getVtblIndex() == AptVFT_Extension)
    {
        APT_ASSERT( !pConstructor->CanCreateScriptObject() );
        AptValue* pFunction = static_cast<AptExtObject*>(pConstructor)->Lookup(StringPool::GetString(SC___New__));
        if ( pFunction )
        {
            // Create a new instance of that subclass of AptExtObject.
            callFunction(pConstructor, pFunction, nParams);
            AptValue *pNewObject = stackGetPop();
            APT_INC(pNewObject);

            return pNewObject;
        }
        else
        {
            // On the C++ side, your Apt Extension Object
            // needs a method named __New__ in order to be
            // instantiable.
            // This assert is harmless, but your object
            // just won't get instantiated.
            APT_ASSERT(false);
        }
    }

    if (!pConstructor->isUndefined() && pConstructor->CanCreateScriptObject() )
    {
        if (szObject->EqualNoCase("Sound"))
        {
            pObject = new AptSound(pCurrentContext->c_cih());
        }
        else
        if (szObject->EqualNoCase("Array"))
        {
            AptArray *pArray = new AptArray();

            if( nParams == 1 &&
                ((stackAt(0)->isInteger() && stackAt(0)->toInteger() >= 0) ||
                 (stackAt(0)->isFloat()   && (fmod(stackAt(0)->toFloat(), 1.f)==0.f) ) ) // is it an integer in disguise?
                )
            {
                int nElements = stackAt(0)->toInteger();
                APT_ASSERT(nElements >= 0); // Must be positive integer.
                // This creates the needed objects.
                pArray->set(nElements-1, gpUndefinedValue );
            }
            else
            {
                // In this case the params are stack element values.
                for (int i = 0; i < nParams; i++)
                {
                    pArray->set(i, stackAt(i));
                }
            }
            pObject = pArray;
        }
        else if (szObject->EqualNoCase("String"))
        {
            AptString * pString = AptString::Create();
            if (nParams == 1)
                stackAt(0)->Append_ToString(pString->str);

            // Watch out, mostly global objects are either implementable (Error,Array,Sound,Date, etc)
            // or they are global instances of object that are not (and cannot be) instantiated in actionscript
            // (i.e. Global, Key, XML, etc) String is both! I.e. you can do String.fromKeyCode() but still
            // instantiate a new string object. To resolve this, getVariable will return the global string object
            // but in this case we need to get the string constructor instead!
            pConstructor = gpGlobalGlobalObject->Lookup(StringPool::GetString(SC_String));
            pObject = new AptStringObject(pString);
        }
        else if (szObject->EqualNoCase("Date"))
        {
            AptDate *pDate = new AptDate(
                nParams > 0 ? stackAt(0)->toInteger() : -1,
                nParams > 1 ? stackAt(1)->toInteger() : -1,
                nParams > 2 ? stackAt(2)->toInteger() : -1,
                nParams > 3 ? stackAt(3)->toInteger() : -1,
                nParams > 4 ? stackAt(4)->toInteger() : -1,
                nParams > 5 ? stackAt(5)->toInteger() : -1,
                nParams > 6 ? stackAt(6)->toInteger() : -1);
            pObject = pDate;
        }
        else if (szObject->EqualNoCase("TextFormat"))
        {
            AptTextFormat *pTextFormat = new AptTextFormat(
                nParams > 0 ? stackAt(0)               : gpUndefinedValue, // Font name
                nParams > 1 ? stackAt(1)->toFloat()    : -1,               // Font size
                nParams > 2 ? stackAt(2)->toInteger()  : -1,               // Font color
                nParams > 3 ? stackAt(3)->toInteger()  : -1,               // bold
                nParams > 4 ? stackAt(4)->toInteger()  : -1,               // italic
                nParams > 5 ? stackAt(5)->toInteger()  : -1,               // underline
                nParams > 6 ? stackAt(6)->toInteger()  : 0,                // url
                nParams > 7 ? stackAt(7)->toInteger()  : 0,                // target
                nParams > 8 ? stackAt(8)               : gpUndefinedValue, // Alignment
                nParams > 9 ? stackAt(9)->toInteger()  : -1,               // lMargin
                nParams >10 ? stackAt(10)->toInteger() : -1,               // rMargin
                nParams >11 ? stackAt(11)->toInteger() : -1,               // Indent
                nParams >12 ? stackAt(12)->toInteger() : TextFormat::UNDEFINED_LEADING_VALUE  // Leading
            );
            pObject = pTextFormat;
        }
        else if (szObject->EqualNoCase("Color"))
        {
            AptValue *pValue = stackAt(0);
            if (pValue->isString())                 // #748 When string is passed to Color class constructor
            {
                AptValue * pCIH = getObject(pCurrentContext, NULL, pValue->c_string()->GetInternalString()) ;
                pObject = new AptScriptColour(pCIH);
            }
            else
            {
                pObject = new AptScriptColour(pValue);
            }
        }
        else if (szObject->EqualNoCase("MovieClip"))
        {
            pObject = new AptMovieClip();
        }
        else if (szObject->EqualNoCase("XML"))
        {
            if (nParams == 1)
                pObject = new AptXml(stackAt(0));
            else
                pObject = new AptXml();
        }
        else if (szObject->EqualNoCase("LoadVars"))
        {
                pObject = new AptLoadVars();
        }
        // Added support for Global Error Object.
        else if (szObject->EqualNoCase("Error"))
        {
            if (nParams == 1)
            {
                TO_STRING(stackAt(0), psMessage);
                pObject = new AptError(*psMessage);
            }
            else
            {
                pObject = new AptError();
            }
        }
        else
        {
            pObject = new AptObject(AptVFT_Object);
        }
        APT_INC(pObject);
        AptNativeHash * pNativeHash = pConstructor->GetNativeHashVirtual();
        AptValue *pConstructorPrototype = pNativeHash->GetPrototype();

        if (pConstructorPrototype == NULL)
        {
            AptPrototype * pTemp = new AptPrototype();
            pTemp->SetSuperConstructor(pConstructor);
            pConstructorPrototype = pTemp;
            pNativeHash->SetPrototype(pConstructorPrototype);
        }

        pObject->SetHasClass(1);
        pObject->setInMainInst(1);
        pObject->Set__Proto__(pConstructorPrototype);

        // Added support for tracking implemented interfaces.
        if(pConstructor->isObject() || pConstructor->isScriptFunction())
        {
            int nImplementedObjects;
            AptArray *prototypes = ((AptObject*)pConstructor)->GetImplementedObjects(&nImplementedObjects);
            if(nImplementedObjects > 0)
            {
                pObject->SetImplementedObjects(prototypes, nImplementedObjects);
            }
        }

        if(bRunConstructor)
        {
            // Need to put the object on the this stack so that member operations will work during the constructor.
            thisStack.push(pObject);

            // push object onto stack so that super constructor(s) can find it
            createdObjectsStack.push( pObject );

            callFunction(pObject, pConstructor, nParams);

            APT_ASSERT( createdObjectsStack.top() == pObject );
            createdObjectsStack.pop();

            stack.Pop(); // throw away return value from ctor
            thisStack.pop();

        }

        pObject->setInMainInst(0);
    }
    else
    {
        stackSafePop(nParams); // pop all the object parameters off of stack
    }

    return pObject;
}

// Enumerates thru all the members of hashtable inside the object, like "for each" loop in AS
void AptActionInterpreter::_doEnumerate(AptValue *pCurrentContext, AptValue *pCurWith)
{
    AptValue *pObject = stackAt(0);

    if (pObject->isString()) // this is Enumerate
    {
        pObject = getVariable(pCurrentContext, pCurWith, pObject->c_string()->GetInternalString());
    }
    else
    {
        // this is Enumerate2
    }

    stackPopNoDec();  // Don't Dec pObject,  Will Decrement it Later!
    stackPushNoInc(gpUndefinedValue);

    AptNativeHash *pNativeHash = pObject->GetNativeHashVirtual();
    while (pNativeHash)
    {
        for (AptHashItem *pItem = pNativeHash->GetFirstItem(); pItem; pItem = pNativeHash->GetNextItem(pItem))
        {
            // TODO: theoretically, on every hash key there's supposed to be a DontEnum/DontDelete flag; we don't have that so hardcode some dontenum's here..
            if( (pItem->Key.EqualNoCase(*StringPool::GetString(SC___proto__))) ||
                (pItem->Key.EqualNoCase(*StringPool::GetString(SC_prototype))) )
            {
                continue;
            }
            AptString * pString = AptString::Create();
            pString->cpy(&pItem->Key);
            stackPush(pString);
        }
        AptValue *pProto = pNativeHash->Get__Proto__();
        pNativeHash = pProto ? pProto->GetNativeHashVirtual() : 0;
    }

    APT_DEC(pObject);    // Left over Decrement from above.
}

static AptString *_concatAsStrings(AptValue *pA, AptValue *pB)
{
    AptString *pBA = AptString::Create();

    pB->Append_ToString(pBA->str);
    pA->Append_ToString(pBA->str);

    return pBA;
}

    #define FILL_ACTION(action, function)   {   function    }

AptActionInterpreter::FunctionTable    AptActionInterpreter::sGlobalTable[LastAptAction] =
{
// 0x000
    FILL_ACTION(AptActionEnd, AptActionInterpreter::_FunctionAptActionEnd),
    FILL_ACTION(AptActionInvalid,   NULL   ),
    FILL_ACTION(AptActionInvalid,   NULL   ),
    FILL_ACTION(AptActionInvalid,   NULL   ),
    FILL_ACTION(AptActionNextFrame, &AptActionInterpreter::_FunctionAptActionNextFrame   ),
    FILL_ACTION(AptActionPrevFrame, &AptActionInterpreter::_FunctionAptActionPrevFrame   ),
    FILL_ACTION(AptActionPlay, &AptActionInterpreter::_FunctionAptActionPlay ),
    FILL_ACTION(AptActionStop, &AptActionInterpreter::_FunctionAptActionStop ),
// 0x008
    FILL_ACTION(AptActionToggleQuality, &AptActionInterpreter::_FunctionAptActionToggleQuality   ),
    FILL_ACTION(AptActionStopSounds, &AptActionInterpreter::_FunctionAptActionStopSounds ),
    FILL_ACTION(AptActionAdd, &AptActionInterpreter::_FunctionAptActionAdd   ),
    FILL_ACTION(AptActionSubtract, &AptActionInterpreter::_FunctionAptActionSubtract ),
    FILL_ACTION(AptActionMultiply, &AptActionInterpreter::_FunctionAptActionMultiply ),
    FILL_ACTION(AptActionDivide, &AptActionInterpreter::_FunctionAptActionDivide ),
    FILL_ACTION(AptActionEquals, &AptActionInterpreter::_FunctionAptActionEquals ),
    FILL_ACTION(AptActionLessThan, &AptActionInterpreter::_FunctionAptActionLessThan ),
// 0x010
    FILL_ACTION(AptActionAnd, &AptActionInterpreter::_FunctionAptActionAnd   ),
    FILL_ACTION(AptActionOr, &AptActionInterpreter::_FunctionAptActionOr ),
    FILL_ACTION(AptActionNot, &AptActionInterpreter::_FunctionAptActionNot   ),
    FILL_ACTION(AptActionStringEquals, &AptActionInterpreter::_FunctionAptActionStringEquals ),
    FILL_ACTION(AptActionStringLength, &AptActionInterpreter::_FunctionAptActionStringLength ),
    FILL_ACTION(AptActionSubString, &AptActionInterpreter::_FunctionAptActionSubString   ),
    FILL_ACTION(AptActionInvalid,   NULL   ),
    FILL_ACTION(AptActionPop, &AptActionInterpreter::_FunctionAptActionPop   ),
// 0x018
    FILL_ACTION(AptActionToInteger, &AptActionInterpreter::_FunctionAptActionToInteger   ),
    FILL_ACTION(AptActionInvalid,   NULL   ),
    FILL_ACTION(AptActionInvalid,   NULL   ),
    FILL_ACTION(AptActionInvalid,   NULL   ),
    FILL_ACTION(AptActionGetVariable, &AptActionInterpreter::_FunctionAptActionGetVariable   ),
    FILL_ACTION(AptActionSetVariable, &AptActionInterpreter::_FunctionAptActionSetVariable   ),
    FILL_ACTION(AptActionInvalid,   NULL   ),
    FILL_ACTION(AptActionInvalid,   NULL   ),
// 0x020
    FILL_ACTION(AptActionSetTarget2, &AptActionInterpreter::_FunctionAptActionSetTarget2 ),
    FILL_ACTION(AptActionStringAdd, &AptActionInterpreter::_FunctionAptActionStringAdd   ),
    FILL_ACTION(AptActionGetProperty, &AptActionInterpreter::_FunctionAptActionGetProperty   ),
    FILL_ACTION(AptActionSetProperty, &AptActionInterpreter::_FunctionAptActionSetProperty   ),
    FILL_ACTION(AptActionCloneSprite, &AptActionInterpreter::_FunctionAptActionCloneSprite   ),
    FILL_ACTION(AptActionRemoveSprite, &AptActionInterpreter::_FunctionAptActionRemoveSprite ),
    FILL_ACTION(AptActionTrace, &AptActionInterpreter::_FunctionAptActionTrace   ),
    FILL_ACTION(AptActionStartDragMovie, &AptActionInterpreter::_FunctionAptActionStartDragMovie ),
// 0x028
    FILL_ACTION(AptActionStopDragMovie,  &AptActionInterpreter::_FunctionAptActionStopDragMovie   ),
    FILL_ACTION(AptActionStringLessThan, &AptActionInterpreter::_FunctionAptActionStringLessThan ),
    FILL_ACTION(AptActionThrow,          &AptActionInterpreter::_FunctionAptActionThrow ),
    FILL_ACTION(AptActionCastOp,         &AptActionInterpreter::_FunctionAptActionCastOp ),
    FILL_ACTION(AptActionImplementsOp,   &AptActionInterpreter::_FunctionAptActionImplementsOp ),
    FILL_ACTION(AptActionInvalid,   NULL   ),
    FILL_ACTION(AptActionInvalid,   NULL   ),
    FILL_ACTION(AptActionInvalid,   NULL   ),
// 0x030
    FILL_ACTION(AptActionRandom, &AptActionInterpreter::_FunctionAptActionRandom ),
    FILL_ACTION(AptActionMBLength, &AptActionInterpreter::_FunctionAptActionMBLength ),
    FILL_ACTION(AptActionCharToAscii, &AptActionInterpreter::_FunctionAptActionCharToAscii   ),
    FILL_ACTION(AptActionAsciiToChar, &AptActionInterpreter::_FunctionAptActionAsciiToChar   ),
    FILL_ACTION(AptActionGetTimer, &AptActionInterpreter::_FunctionAptActionGetTimer ),
    FILL_ACTION(AptActionMBSubString, &AptActionInterpreter::_FunctionAptActionMBSubString   ),
    FILL_ACTION(AptActionMBCharToAscii, &AptActionInterpreter::_FunctionAptActionMBCharToAscii   ),
    FILL_ACTION(AptActionMBAsciiToChar, &AptActionInterpreter::_FunctionAptActionMBAsciiToChar   ),
// 0x038
    FILL_ACTION(AptActionInvalid,   NULL   ),
    FILL_ACTION(AptActionInvalid,   NULL   ),
    FILL_ACTION(AptActionDelete, &AptActionInterpreter::_FunctionAptActionDelete ),
    FILL_ACTION(AptActionDelete2, &AptActionInterpreter::_FunctionAptActionDelete2   ),
    FILL_ACTION(AptActionDefineLocal, &AptActionInterpreter::_FunctionAptActionDefineLocal   ),
    FILL_ACTION(AptActionCallFunction, &AptActionInterpreter::_FunctionAptActionCallFunction ),
    FILL_ACTION(AptActionReturn, &AptActionInterpreter::_FunctionAptActionReturn ),
    FILL_ACTION(AptActionModulo, &AptActionInterpreter::_FunctionAptActionModulo ),
// 0x040
    FILL_ACTION(AptActionNewObject, &AptActionInterpreter::_FunctionAptActionNewObject   ),
    FILL_ACTION(AptActionDefineLocal2, &AptActionInterpreter::_FunctionAptActionDefineLocal2 ),
    FILL_ACTION(AptActionInitArray, &AptActionInterpreter::_FunctionAptActionInitArray   ),
    FILL_ACTION(AptActionInitObject, &AptActionInterpreter::_FunctionAptActionInitObject ),
    FILL_ACTION(AptActionTypeOf, &AptActionInterpreter::_FunctionAptActionTypeOf ),
    FILL_ACTION(AptActionTargetPath, &AptActionInterpreter::_FunctionAptActionTargetPath ),
    FILL_ACTION(AptActionEnumerate, &AptActionInterpreter::_FunctionAptActionEnumerate   ),
    FILL_ACTION(AptActionAdd2, &AptActionInterpreter::_FunctionAptActionAdd2 ),
// 0x048
    FILL_ACTION(AptActionLessThan2, &AptActionInterpreter::_FunctionAptActionLessThan2   ),
    FILL_ACTION(AptActionEquals2, &AptActionInterpreter::_FunctionAptActionEquals2   ),
    FILL_ACTION(AptActionToNumber, &AptActionInterpreter::_FunctionAptActionToNumber ),
    FILL_ACTION(AptActionToString, &AptActionInterpreter::_FunctionAptActionToString ),
    FILL_ACTION(AptActionPushDuplicate, &AptActionInterpreter::_FunctionAptActionPushDuplicate   ),
    FILL_ACTION(AptActionStackSwap, &AptActionInterpreter::_FunctionAptActionStackSwap   ),
    FILL_ACTION(AptActionGetMember, &AptActionInterpreter::_FunctionAptActionGetMember   ),
    FILL_ACTION(AptActionSetMember, &AptActionInterpreter::_FunctionAptActionSetMember   ),
// 0x050
    FILL_ACTION(AptActionIncrement, &AptActionInterpreter::_FunctionAptActionIncrement   ),
    FILL_ACTION(AptActionDecrement, &AptActionInterpreter::_FunctionAptActionDecrement   ),
    FILL_ACTION(AptActionCallMethod,&AptActionInterpreter::_FunctionAptActionCallMethod ),
    FILL_ACTION(AptActionNewMethod, &AptActionInterpreter::_FunctionAptActionNewMethod  ),
    FILL_ACTION(AptActionInstanceOf,&AptActionInterpreter::_FunctionAptActionInstanceOf),
    FILL_ACTION(AptActionEnumerate2, &AptActionInterpreter::_FunctionAptActionEnumerate2 ),
    FILL_ACTION(AptActionPushThis,   &AptActionInterpreter::_FunctionAptActionPushThis ),
    FILL_ACTION(AptActionInvalid,   NULL   ),
// 0x058
    FILL_ACTION(AptActionPushGlobal, &AptActionInterpreter::_FunctionAptActionPushGlobal),
    FILL_ACTION(AptActionPush0, &AptActionInterpreter::_FunctionAptActionPush0),
    FILL_ACTION(AptActionPush1, &AptActionInterpreter::_FunctionAptActionPush1),
    FILL_ACTION(AptActionCallFuncAndPop, &AptActionInterpreter::_FunctionAptActionCallFuncAndPop),
    FILL_ACTION(AptActionCallFuncSetVar, &AptActionInterpreter::_FunctionAptActionCallFuncSetVar),
    FILL_ACTION(AptActionCallMethodPop, &AptActionInterpreter::_FunctionAptActionCallMethodPop),
    FILL_ACTION(AptActionCallMethodSetVar, &AptActionInterpreter::_FunctionAptActionCallMethodSetVar),
    FILL_ACTION(AptActionInvalid,   NULL   ),
// 0x060
    FILL_ACTION(AptActionBitAnd, &AptActionInterpreter::_FunctionAptActionBitAnd ),
    FILL_ACTION(AptActionBitOr, &AptActionInterpreter::_FunctionAptActionBitOr   ),
    FILL_ACTION(AptActionBitXor, &AptActionInterpreter::_FunctionAptActionBitXor  ),
    FILL_ACTION(AptActionBitLShift, &AptActionInterpreter::_FunctionAptActionBitLShift   ),
    FILL_ACTION(AptActionBitRShift, &AptActionInterpreter::_FunctionAptActionBitRShift   ),
    FILL_ACTION(AptActionBitURShift, &AptActionInterpreter::_FunctionAptActionBitURShift ),
    FILL_ACTION(AptActionStrictEquals, &AptActionInterpreter::_FunctionAptActionStrictEquals ),
    FILL_ACTION(AptActionGreater, &AptActionInterpreter::_FunctionAptActionGreater   ),
// 0x068
    FILL_ACTION(AptActionInvalid,   NULL   ),
    FILL_ACTION(AptActionExtends,  &AptActionInterpreter::_FunctionAptActionExtends ),
    FILL_ACTION(AptActionInvalid,   NULL   ),
    FILL_ACTION(AptActionInvalid,   NULL   ),
    FILL_ACTION(AptActionInvalid,   NULL   ),
    FILL_ACTION(AptActionInvalid,   NULL   ),
    FILL_ACTION(AptActionInvalid,   NULL   ),
    FILL_ACTION(AptActionInvalid,   NULL   ),
// 0x070
    FILL_ACTION(AptActionPushThisVariable,   &AptActionInterpreter::_FunctionAptActionPushThisVariable  ),
    FILL_ACTION(AptActionPushGlobalVariable,   &AptActionInterpreter::_FunctionAptActionPushGlobalVariable  ),
    FILL_ACTION(AptActionPushZeroSetVar, &AptActionInterpreter::_FunctionAptActionPushZeroSetVar ),
    FILL_ACTION(AptActionPushTrue,   &AptActionInterpreter::_FunctionAptActionPushTrue   ),
    FILL_ACTION(AptActionPushFalse,   &AptActionInterpreter::_FunctionAptActionPushFalse   ),
    FILL_ACTION(AptActionPushNULL,   &AptActionInterpreter::_FunctionAptActionPushNULL   ),
    FILL_ACTION(AptActionPushUndefined,   &AptActionInterpreter::_FunctionAptActionPushUndefined  ),
    FILL_ACTION(AptActionTraceStart,   &AptActionInterpreter::_FunctionAptActionTraceStart  ),
// 0x078
    FILL_ACTION(AptActionInvalid,   NULL   ),
    FILL_ACTION(AptActionInvalid,   NULL   ),
    FILL_ACTION(AptActionInvalid,   NULL   ),
    FILL_ACTION(AptActionInvalid,   NULL   ),
    FILL_ACTION(AptActionInvalid,   NULL   ),
    FILL_ACTION(AptActionInvalid,   NULL   ),
    FILL_ACTION(AptActionInvalid,   NULL   ),
    FILL_ACTION(AptActionInvalid,   NULL   ),
// 0x080
    FILL_ACTION(AptActionInvalid,   NULL   ),
    FILL_ACTION(AptActionGotoFrame, &AptActionInterpreter::_FunctionAptActionGotoFrame   ),
    FILL_ACTION(AptActionInvalid,   NULL   ),
    FILL_ACTION(AptActionGetUrl, &AptActionInterpreter::_FunctionAptActionGetUrl ),
    FILL_ACTION(AptActionInvalid,   NULL   ),
    FILL_ACTION(AptActionInvalid,   NULL   ),
    FILL_ACTION(AptActionInvalid,   NULL   ),
    FILL_ACTION(AptActionStoreRegister, &AptActionInterpreter::_FunctionAptActionStoreRegister   ),
// 0x088
    FILL_ACTION(AptActionDefineDictionary, &AptActionInterpreter::_FunctionAptActionDefineDictionary ),
    FILL_ACTION(AptActionInvalid,   NULL   ),
    FILL_ACTION(AptActionWaitForFrame,     &AptActionInterpreter::_FunctionAptActionWaitForFrame ),
    FILL_ACTION(AptActionSetTarget,        &AptActionInterpreter::_FunctionAptActionSetTarget   ),
    FILL_ACTION(AptActionGotoLabel,        &AptActionInterpreter::_FunctionAptActionGotoLabel   ),
    FILL_ACTION(AptActionInvalid,   NULL   ),
    FILL_ACTION(AptActionDefineFunction2,  &AptActionInterpreter::_FunctionAptActionDefineFunction2),
    FILL_ACTION(AptActionTry,              &AptActionInterpreter::_FunctionAptActionTry ),
// 0x090
    FILL_ACTION(AptActionInvalid,   NULL   ),
    FILL_ACTION(AptActionInvalid,   NULL   ),
    FILL_ACTION(AptActionInvalid,   NULL   ),
    FILL_ACTION(AptActionInvalid,   NULL   ),
    FILL_ACTION(AptActionWith, &AptActionInterpreter::_FunctionAptActionWith ),
    FILL_ACTION(AptActionInvalid,   NULL   ),
    FILL_ACTION(AptActionPush, &AptActionInterpreter::_FunctionAptActionPush ),
    FILL_ACTION(AptActionInvalid,   NULL   ),
// 0x098
    FILL_ACTION(AptActionInvalid,   NULL   ),
    FILL_ACTION(AptActionBranchAlways, &AptActionInterpreter::_FunctionAptActionBranchAlways ),
    FILL_ACTION(AptActionGetUrl2, &AptActionInterpreter::_FunctionAptActionGetUrl2   ),
    FILL_ACTION(AptActionDefineFunction, &AptActionInterpreter::_FunctionAptActionDefineFunction ),
    FILL_ACTION(AptActionInvalid,   NULL   ),
    FILL_ACTION(AptActionBranchIfTrue, &AptActionInterpreter::_FunctionAptActionBranchIfTrue ),
    FILL_ACTION(AptActionCallFrame, &AptActionInterpreter::_FunctionAptActionCallFrame   ),
    FILL_ACTION(AptActionGotoFrame2, &AptActionInterpreter::_FunctionAptActionGotoFrame2 ),
// 0x0A0
    FILL_ACTION(AptActionInvalid,   NULL   ),
    FILL_ACTION(AptActionPushString, &AptActionInterpreter::_FunctionAptActionPushString),
    FILL_ACTION(AptActionPushStringDictByte, &AptActionInterpreter::_FunctionAptActionPushStringDictByte),
    FILL_ACTION(AptActionPushStringDictWord, &AptActionInterpreter::_FunctionAptActionPushStringDictWord),
    FILL_ACTION(AptActionPushStringGetVar, &AptActionInterpreter::_FunctionAptActionPushStringGetVar),
    FILL_ACTION(AptActionPushStringGetMember, &AptActionInterpreter::_FunctionAptActionPushStringGetMember),
    FILL_ACTION(AptActionPushStringSetVar, &AptActionInterpreter::_FunctionAptActionPushStringSetVar),
    FILL_ACTION(AptActionPushStringSetMember, &AptActionInterpreter::_FunctionAptActionPushStringSetMember),
// 0x0A8
    FILL_ACTION(AptActionInvalid,   NULL   ),
    FILL_ACTION(AptActionInvalid,   NULL   ),
    FILL_ACTION(AptActionInvalid,   NULL   ),
    FILL_ACTION(AptActionInvalid,   NULL   ),
    FILL_ACTION(AptActionInvalid,   NULL   ),
    FILL_ACTION(AptActionInvalid,   NULL   ),
    FILL_ACTION(AptActionStringDictByteGetVar, &AptActionInterpreter::_FunctionAptActionStringDictByteGetVar),
    FILL_ACTION(AptActionStringDictByteGetMember, &AptActionInterpreter::_FunctionAptActionStringDictByteGetMember),
// 0x0B0
    FILL_ACTION(AptActionDictCallFuncPop, &AptActionInterpreter::_FunctionAptActionDictCallFuncPop),
    FILL_ACTION(AptActionDictCallFuncSetVar, &AptActionInterpreter::_FunctionAptActionDictCallFuncSetVar),
    FILL_ACTION(AptActionDictCallMethodPop, &AptActionInterpreter::_FunctionAptActionDictCallMethodPop),
    FILL_ACTION(AptActionDictCallMethodSetVar, &AptActionInterpreter::_FunctionAptActionDictCallMethodSetVar),
    FILL_ACTION(AptActionPushFloat, &AptActionInterpreter::_FunctionAptActionPushFloat),
    FILL_ACTION(AptActionPushByte, &AptActionInterpreter::_FunctionAptActionPushByte),
    FILL_ACTION(AptActionPushWord, &AptActionInterpreter::_FunctionAptActionPushWord),
    FILL_ACTION(AptActionPushDWord, &AptActionInterpreter::_FunctionAptActionPushDWord),
// 0x0B8
    FILL_ACTION(AptActionBranchIfFalse, &AptActionInterpreter::_FunctionAptActionBranchIfFalse ),
    FILL_ACTION(AptActionPushRegister, &AptActionInterpreter::_FunctionAptActionPushRegister ),

    FILL_ACTION(AptActionBreakpoint, &AptActionInterpreter::_FunctionAptActionBreakpoint ),
};

// Executes a group of actioncodes (up to ActionEnd or nMaxStreamBytes).
const uint8_t *AptActionInterpreter::runStream(const uint8_t *aActionStream, AptCIH *pCurrentContext, int nMaxStreamBytes, AptCharacterInst * pParentCharacter)
{
    if (nMaxStreamBytes == -1 && pCurrentContext)
    {
        thisStack.push(pCurrentContext);
    }

    LocalContextT context;
    context.pCurrentContext = pCurrentContext;
    context.pCurWith = NULL;
    context.pInstruction = aActionStream;
    context.pRemoveWithAt = NULL;
    // do this only one time and keep the super ready for comparisons.
    context.pSuper = getVariable(pCurrentContext, NULL, StringPool::GetString(SC_super));
    context.bEncounteredReturn = false;
    context.pParentCharacter = pParentCharacter ;
    Actions eAction = AptActionInvalid; // $fr827 - MCB - Apt20 optimization - need to initialize eAction since we may read the value before setting it for the first time.
    bool bMaxStreamBytesGreaterThanEqualToZero = ( nMaxStreamBytes >= 0 ? true : false); // $fr827 - MCB - Apt20 optimization - do compare once and save result to use later.
    const uint8_t *pEndOfActionStream = aActionStream + nMaxStreamBytes; // $fr827 - MCB - Apt20 optimization - Set pointer to end of bytecode stream to test in while loop if we have passed the end of the stream.

    {
        int nPrevoiousStackFrameBase = mnStackFrameBase;
        mnStackFrameBase = stack.GetSize();

        // This will stop execution when an exception is thrown (or whenever we need to unwind the stack.
        while( doUnwindStack() == false )
        {
            APT_ASSERT(!context.pRemoveWithAt || context.pInstruction <= context.pRemoveWithAt);
            if ((context.pInstruction == context.pRemoveWithAt) && context.pRemoveWithAt) // $fr827 - MCB - Apt20 optimization - changed order of operations, most of the time the first comparison will fail, causing the second comparison to not occur (saving cycles)
            {
                APT_DEC(context.pCurWith);
                context.pCurWith = NULL;
                context.pRemoveWithAt = NULL;
            }

            // Jump out of loop if we encountered AptActionReturn or AptActionEnd (both will set this boolean to TRUE to break out).
            if (context.bEncounteredReturn) // $fr827 - MCB - Apt20 optimization - when AptActionEnd is executed, this variable will be set to true. This eliminates an extra else-if statement that used to be here.
            {
                if ((eAction == AptActionEnd) && bMaxStreamBytesGreaterThanEqualToZero)
                {
                    stackPush(gpUndefinedValue);
                }
                break;
            }

            eAction = (Actions)*context.pInstruction++; // $fr827 - MCB - Apt20 optimization - moved down so eAction retains old value for AptActionEnd check above.

            if ((context.pInstruction > pEndOfActionStream) && bMaxStreamBytesGreaterThanEqualToZero) // $fr827 - MCB - Apt20 optimization - changed order of operations, most of the time the first comparison will fail, causing the second comparison to not occur (saving cycles)
            {
                stackPush(gpUndefinedValue);
                break;
            }

            APT_ASSERT(pCurrentContext == NULL || pCurrentContext->getRefCount() > 0);

            //  Call the corresponding method
            sGlobalTable[eAction].mFunctionPointer(this, &context);                 // -- Execute byte code
        }

        // Added Stack Frames. When any stream is completed, we pull ensure we go back to the previous frame.
        int nStackSizePost = stack.GetSize();

        // $fr827 - MCB - Apt20 optimization - changed order of operations, most of the time the first comparison will fail, causing the second comparison to not occur (saving cycles). Also removed extra else-if statement.
        if(nStackSizePost > mnStackFrameBase)
        {
            if(bMaxStreamBytesGreaterThanEqualToZero)
            {
                stack.Pop( nStackSizePost - mnStackFrameBase - 1 );
            }
            else
            {
                stack.Pop( nStackSizePost - mnStackFrameBase );
            }
        }
        // Restore the previous stack Frame value.
        mnStackFrameBase = nPrevoiousStackFrameBase;
    }

    if (nMaxStreamBytes == -1)
    {
        thisStack.pop();
    }

    int32_t iStackSize = stack.GetSize();
    bool    bRelease = false;

    if (iStackSize == 0)
    {
        //  The stack is empty, we can remove all the intermediate objects
        bRelease = true;
    }
    else if ((iStackSize == 1) && (stack.At(0) == gpUndefinedValue))
    {
        //  The stack contains one element, but it's undefined value
        bRelease = true;
    }

    if (bRelease)
    {
        if (gpValuesToRelease->GetNumValues() != 0)
        {
            //  There are some values to collect, we do it
            //  The same test is done internally but by doing that we avoid to call this function
            //  if not needed
            gpValuesToRelease->ReleaseValues();
        }
    }

    return context.pInstruction;
}

// Simple replacement for isascii(), which is not available on all platforms
static inline bool IsAsciiChar(int32_t c)
{
    return (c <= 127) && (c >= 0);
}

// Converts escape sequences
void _escape(AptNativeString & sEsc)
{
    char strBuffer[6] = "";
    char strBuffer1[2] = "";
    AptNativeString sUnescapedCopy;
    sUnescapedCopy.Reserve(sEsc.Size() * 3);        // The escaped string could be at the max 3 times same size of the original string

    const char * pBuffer = sEsc.c_str();
    unsigned char cChar;
    strBuffer1[1] = 0 ;
    for (;;)
    {
        cChar = *pBuffer++;
        if (cChar == 0)
        {
            break;
        }
        if (!IsAsciiChar(cChar) || !isalnum(cChar))
        {
            sprintf(strBuffer, "%%%X", cChar) ;
            sUnescapedCopy += strBuffer;
        }
        else
        {
            strBuffer1[0] = cChar;
            sUnescapedCopy += strBuffer1 ;
        }
    }
    sEsc = sUnescapedCopy;
}

static char _escape2Char(const char a, const char b)
{
    if (!isxdigit(a))
    {
        return b; // i.e. "50% accuracy" would be "50accuracy"; same behavior as Flash.
    }

    APT_ASSERT(isxdigit(b));

    char sBuf[3];
    sBuf[0] = a;
    sBuf[1] = b;
    sBuf[2] = 0;

    unsigned long x = strtoul(sBuf, 0, 16);
    return (char)x;
}

// Converts a string with HTML ESC-sequences to one without.
//  The Unicode is not ambiguous with standard ASCII code, so no need to use here UTF8 functions
void _unEscape(AptNativeString & sEsc)
{
    char strBuffer[2] = "*";
    AptNativeString sUnescapedCopy;
    sUnescapedCopy.Reserve(sEsc.Size());        // The unescaped string should be around the same size of the original string

    const char * pBuffer = sEsc.c_str();
    unsigned char cChar;

    for (;;)
    {
        cChar = *pBuffer++;
        if (cChar == 0)
        {
            break;
        }
        if (cChar == '+')
        {
            strBuffer[0] = ' ';
        }
        else if (cChar == '%' && (*pBuffer) != 0)
        {
            strBuffer[0] = _escape2Char(*pBuffer, *(pBuffer + 1));
            pBuffer += 2;
        }
        else
        {
            strBuffer[0] = cChar;
        }
        sUnescapedCopy += strBuffer;
    }

    sEsc = sUnescapedCopy;
}

//  The Unicode is not ambiguous with standard ASCII code, so no need to use here UTF8 functions
const char *AptActionInterpreter::urlDecode(const char *szURL, AptNativeString &sKey, AptNativeString &sValue)
{
    APT_ASSERT(szURL != NULL);

    const char *szCur = szURL;
    const char *szEquals = NULL;
    sKey.Clear();
    sValue.Clear();
    for ( ; szCur && *szCur && *szCur != '&'; szCur++)
    {
        if (*szCur == '=')
        {
            szEquals = szCur;
        }
    }
    if (szEquals)
    {
        sKey.Append(szURL, szEquals - szURL);
        _unEscape(sKey);
        ++szEquals;
        sValue.Append(szEquals, szCur - szEquals);
        _unEscape(sValue);
        if (*szCur == '&')
        {
            szCur++;
        }
    }
    else
    {
        szCur = NULL;
    }
    return szCur;
}

bool AptActionInterpreter::isFSCommand(const char *szCommand)
{
    // Check to see if it is an actual FSCommand
    if (strncmp(szCommand, FSCOMMAND, strlen(FSCOMMAND)) == 0)
        return true;

    return false;
}

int AptActionInterpreter::doFSCommand(const char *szCommand, const char *szParams)
{
    // Check to see if it is an actual FSCommand
    APT_ASSERT(isFSCommand(szCommand));

    szCommand = &szCommand[strlen(FSCOMMAND)];
    gAptFuncs.pfnCommand(szCommand, szParams);

    return 1;
}

// END Tag, (Opcode 0x00)
//
// The End tag marks the end of a file. This must always be the last tag in a file. The End tag is also
// required to end a sprite definition. Note that runstrream detects the END tag as an exit condition,
// so this should never be executed.
void    AptActionInterpreter::_FunctionAptActionEnd(AptActionInterpreter * const pInterpreter, LocalContextT * const pLocalContext)
{
    // $fr827 - MCB - Apt20 optimization - when AptActionEnd is executed, set context.bEncounteredReturn to true to break out of
    // runStream while loop after the next iteration (saves an extra "else-if" for each loop in runStream).
    pLocalContext->bEncounteredReturn = 1;
    return;
}

// Handles the NextFrame opcode.
void    AptActionInterpreter::_FunctionAptActionNextFrame(AptActionInterpreter * const pInterpreter, LocalContextT * const pLocalContext)
{
    AptCIH *pCIH = pLocalContext->pCurrentContext->c_cih();
    pCIH->jumpToFrame(pCIH->GetSpriteInstBase()->mnFrame + 1);
    pCIH->SetIsPlaying(false);
}

// Handles the previous frame opcode.
void    AptActionInterpreter::_FunctionAptActionPrevFrame(AptActionInterpreter * const pInterpreter, LocalContextT * const pLocalContext)
{
    AptCIH *pCIH = pLocalContext->pCurrentContext->c_cih();
    pCIH->jumpToFrame(pCIH->GetSpriteInstBase()->mnFrame - 1);
    pCIH->SetIsPlaying(false);
}

// Handles the Play opcode.
void    AptActionInterpreter::_FunctionAptActionPlay(AptActionInterpreter * const pInterpreter, LocalContextT * const pLocalContext)
{
    AptCIH *    pCurrentContext = pLocalContext->pCurrentContext;
    if(!pCurrentContext->isUndefined() && !pCurrentContext->IsLevelInst())
    {
        if(pLocalContext->pCurWith && pLocalContext->pCurWith->isCIH())
        {
            pLocalContext->pCurWith->c_cih()->SetIsPlaying(true);
        }
        else if(pLocalContext->pCurrentContext->isCIH() )
        {
            pCurrentContext->c_cih()->SetIsPlaying(true);
        }
    }
}

// Handles the stop opcode.
void    AptActionInterpreter::_FunctionAptActionStop(AptActionInterpreter * const pInterpreter, LocalContextT * const pLocalContext)
{
    AptCIH *    pCurrentContext = pLocalContext->pCurrentContext;
    if (!pCurrentContext->isUndefined() && !pCurrentContext->IsLevelInst() && pCurrentContext->GetCharacterInst() != NULL)
    {
        pCurrentContext->c_cih()->SetIsPlaying(false);
    }
}

// Handles the ToggleQuality opcode.
//
// Not implemented yet.
void    AptActionInterpreter::_FunctionAptActionToggleQuality(AptActionInterpreter * const pInterpreter, LocalContextT * const pLocalContext)
{
    APT_ASSERT(false && " [APT] \"Toggle Quality\" is NOT supported. Please do not use this in your actionscript\n");              // Not implemented
}

// Handles the StopSounds opcode.
//
// Not implemented yet it looks like. RJS NOTE: Why no assert?
void    AptActionInterpreter::_FunctionAptActionStopSounds(AptActionInterpreter * const pInterpreter, LocalContextT * const pLocalContext)
{
}

// Handles the add opcode.
void    AptActionInterpreter::_FunctionAptActionAdd(AptActionInterpreter * const pInterpreter, LocalContextT * const pLocalContext)
{
    AptValue *pA = pInterpreter->stackAt(0);
    AptValue *pB = pInterpreter->stackAt(1);
    AptValue *pResult = NULL;

    // : for AS1, value is converted to a number and evaluated therefrom (undef is converted to zero)
    // : for AS2, if value is undefined, the operation is undefined
    if(AptGetSwfVersion()>=7)
    {
        // if either value is undefined, the ADD operation is not defined, so return undefined
        if( pA->isUndefined() || pB->isUndefined() )
        {
            pResult = gpUndefinedValue;
        }
    }

    if(pResult==NULL)
    {
        // If they are both integers don't waste time with float arithmetic.
        if(pA->isInteger() && pB->isInteger())
        {
            int  iA = pA->c_integer()->GetInt();  // No conversion needed.
            int  iB = pB->c_integer()->GetInt();
            pResult = AptInteger::Create(iA + iB);
        }
        else
        {
            float fA = pA->toFloat();  // Conversion may be needed.
            float fB = pB->toFloat();
            pResult = AptFloat::Create(fA + fB);
        }
    }

    pInterpreter->stackPop(2);
    pInterpreter->stackPush(pResult);
}

// Handles the subtract opcode.
void    AptActionInterpreter::_FunctionAptActionSubtract(AptActionInterpreter * const pInterpreter, LocalContextT * const pLocalContext)
{
    AptValue *pA = pInterpreter->stackAt(0);
    AptValue *pB = pInterpreter->stackAt(1);
    AptValue *pResult = NULL;

    // : for AS1, value is converted to a number and evaluated therefrom (undef is converted to zero)
    // : for AS2, if value is undefined, the operation is undefined
    if(AptGetSwfVersion()>=7)
    {
        // if either value is undefined, the ADD operation is not defined, so return undefined
        if( pA->isUndefined() || pB->isUndefined() )
        {
            pResult = gpUndefinedValue;
        }
    }

    if(pResult==NULL)
    {
        // If they are both integers don't waste time with float arithmetic.
        if(pA->isInteger() && pB->isInteger())
        {
            int  iA = pA->c_integer()->GetInt();  // No conversion needed.
            int  iB = pB->c_integer()->GetInt();
            pResult = AptInteger::Create(iB - iA);
        }
        else
        {
            float fA = pA->toFloat();  // Conversion may be needed.
            float fB = pB->toFloat();
            pResult = AptFloat::Create(fB - fA);
        }
    }

    pInterpreter->stackPop(2);
    pInterpreter->stackPush(pResult);
}

// Handles the multiply opcode.
void    AptActionInterpreter::_FunctionAptActionMultiply(AptActionInterpreter * const pInterpreter, LocalContextT * const pLocalContext)
{
    AptValue *pA = pInterpreter->stackAt(0);
    AptValue *pB = pInterpreter->stackAt(1);
    AptValue *pResult   = NULL;

    // : for AS1, value is converted to a number and evaluated therefrom (undef is converted to zero)
    // : for AS2, if value is undefined, the operation is undefined
    if(AptGetSwfVersion()>=7)
    {
        // if either value is undefined, the ADD operation is not defined, so return undefined
        if( pA->isUndefined() || pB->isUndefined() )
        {
            pResult = gpUndefinedValue;
        }
    }

    if(pResult==NULL)
    {
        // If they are both integers don't waste time with float arithmetic.
        if(pA->isInteger() && pB->isInteger())
        {
            int  iA = pA->c_integer()->GetInt();  // No conversion needed.
            int  iB = pB->c_integer()->GetInt();
            pResult = AptInteger::Create(iA * iB);
        }
        else
        {
            float fA = pA->toFloat();  // Conversion may be needed.
            float fB = pB->toFloat();
            pResult = AptFloat::Create(fA * fB);
        }
    }

    pInterpreter->stackPop(2);
    pInterpreter->stackPush(pResult);
}

// Handles the divide opcode.
void    AptActionInterpreter::_FunctionAptActionDivide(AptActionInterpreter * const pInterpreter, LocalContextT * const pLocalContext)
{
    AptValue *pA = pInterpreter->stackAt(0);
    AptValue *pB = pInterpreter->stackAt(1);
    AptValue *pResult = NULL;
    float fFloat1;
    float fFloat2;

    // : for AS1, value is converted to a number and evaluated therefrom (undef is converted to zero)
    // : for AS2, if value is undefined, the operation is undefined
    if(AptGetSwfVersion()>=7)
    {
        // if either value is undefined, the ADD operation is not defined, so return undefined
        if( pA->isUndefined() || pB->isUndefined() )
        {
            pResult = gpUndefinedValue;
        }
    }

    if(pResult==NULL)
    {
        fFloat1 = pA->toFloat();
        fFloat2 = pB->toFloat();

        if (fFloat1 == 0.f)
        {
            pResult = gpUndefinedValue;
        }
        else
        {
            // Can't do integer division here even if they are integers.
            pResult = AptFloat::Create( fFloat2 / fFloat1 );
        }
    }

    pInterpreter->stackPop(2);
    pInterpreter->stackPush(pResult);
}

// Handles the equals opcode.
void    AptActionInterpreter::_FunctionAptActionEquals(AptActionInterpreter * const pInterpreter, LocalContextT * const pLocalContext)
{
    AptValue *pA = pInterpreter->stackAt(0);
    AptValue *pB = pInterpreter->stackAt(1);
    AptValue *pResult = NULL;

    // : for AS1, value is converted to a number and evaluated therefrom (undef is converted to zero)
    // : for AS2, if value is undefined, the operation is undefined
    if(AptGetSwfVersion()>=7)
    {
        // if either value is undefined, the ADD operation is not defined, so return undefined
        if( pA->isUndefined() || pB->isUndefined() )
        {
            pResult = gpUndefinedValue;
        }
    }

    if(pResult==NULL)
    {
        // If they are both integers don't waste time with float arithmetic.
        if(pA->isInteger() && pB->isInteger())
        {
            int  iA = pA->c_integer()->GetInt();  // No conversion needed.
            int  iB = pB->c_integer()->GetInt();
            pResult = AptBoolean::Create( iA == iB );
        }
        else
        {
            float fA = pA->toFloat();  // Conversion may be needed.
            float fB = pB->toFloat();
            pResult = AptBoolean::Create(fabsf(fA - fB) < APT_EPSILON);
        }
    }

    pInterpreter->stackPop(2);
    pInterpreter->stackPush(pResult);
}

// Handles the less than opcode.
void    AptActionInterpreter::_FunctionAptActionLessThan(AptActionInterpreter * const pInterpreter, LocalContextT * const pLocalContext)
{
    AptValue *pA = pInterpreter->stackAt(0);
    AptValue *pB = pInterpreter->stackAt(1);
    AptValue *pResult = NULL;

    // : for AS1, value is converted to a number and evaluated therefrom (undef is converted to zero)
    // : for AS2, if value is undefined, the operation is undefined
    // lif(7==((AptCharacterAnimationInst*)pLocalContext->pCurrentContext->pData)->getSwfVersion())
    if(AptGetSwfVersion()>=7)
    {
        // if either value is undefined, the ADD operation is not defined, so return undefined
        if( pA->isUndefined() || pB->isUndefined() )
        {
            pResult = gpUndefinedValue;
        }
    }

    if(pResult==NULL)
    {
        // If they are both integers don't waste time with float arithmetic.
        if(pA->isInteger() && pB->isInteger())
        {
            int  iA = pA->c_integer()->GetInt();  // No conversion needed.
            int  iB = pB->c_integer()->GetInt();
            pResult = AptBoolean::Create(iB < iA);
        }
        else
        {
            float fA = pA->toFloat();  // Conversion may be needed.
            float fB = pB->toFloat();
            pResult = AptBoolean::Create(fB < fA);
        }
    }

    pInterpreter->stackPop(2);
    pInterpreter->stackPush(pResult);
}

// Handles the And opcode.
void    AptActionInterpreter::_FunctionAptActionAnd(AptActionInterpreter * const pInterpreter, LocalContextT * const pLocalContext)
{
    AptValue *pA = pInterpreter->stackAt(0);
    AptValue *pB = pInterpreter->stackAt(1);
    AptValue *pResult = NULL;

    // : for AS1, value is converted to a number and evaluated therefrom (undef is converted to zero)
    // : for AS2, if value is undefined, the operation is undefined
    if(AptGetSwfVersion()>=7)
    {
        // if either value is undefined, the ADD operation is not defined, so return undefined
        if( pA->isUndefined() || pB->isUndefined() )
        {
            pResult = gpUndefinedValue;
        }
    }

    if(pResult==NULL)
    {
        // If they are both integers don't waste time with float arithmetic.
        if(pA->isInteger() && pB->isInteger())
        {
            int  iA = pA->c_integer()->GetInt();  // No conversion needed.
            int  iB = pB->c_integer()->GetInt();
            pResult = AptBoolean::Create(iA && iB);
        }
        else
        {
            float fA = pA->toFloat();  // Conversion may be needed.
            float fB = pB->toFloat();
            pResult = AptBoolean::Create((fA != 0.f && fB != 0.f) ? true : false);
        }
    }

    pInterpreter->stackPop(2);
    pInterpreter->stackPush(pResult);
}

// Handles the or opcode
void    AptActionInterpreter::_FunctionAptActionOr(AptActionInterpreter * const pInterpreter, LocalContextT * const pLocalContext)
{
    AptValue *pA = pInterpreter->stackAt(0);
    AptValue *pB = pInterpreter->stackAt(1);
    AptValue *pResult = NULL;

    // : for AS1, value is converted to a number and evaluated therefrom (undef is converted to zero)
    // : for AS2, if value is undefined, the operation is undefined
    if(AptGetSwfVersion()>=7)
    {
        // if either value is undefined, the ADD operation is not defined, so return undefined
        if( pA->isUndefined() || pB->isUndefined() )
        {
            pResult = gpUndefinedValue;
        }
    }

    if(pResult==NULL)
    {
        // If they are both integers don't waste time with float arithmetic.
        if(pA->isInteger() && pB->isInteger())
        {
            int  iA = pA->c_integer()->GetInt();  // No conversion needed.
            int  iB = pB->c_integer()->GetInt();
            pResult = AptBoolean::Create(iA || iB);
        }
        else
        {
            float fA = pA->toFloat();  // Conversion may be needed.
            float fB = pB->toFloat();
            pResult = AptBoolean::Create((fA != 0.f || fB != 0.f) ? true : false);
        }
    }

    pInterpreter->stackPop(2);
    pInterpreter->stackPush(pResult);
}

// Handles ActionNot (Opcode 0x12)
//
// Performs a logical NOT of the item on the top of the stack. It then pushes the result on to the
// stack.
void    AptActionInterpreter::_FunctionAptActionNot(AptActionInterpreter * const pInterpreter, LocalContextT * const pLocalContext)
{
    AptValue *pValue = pInterpreter->stackAt(0);

    AptValue *pRetValue = AptBoolean::Create( !pValue->toBool() );

    pInterpreter->stackPop();
    pInterpreter->stackPush( pRetValue );
}

// Handles ActionStringEquals (opcode 0x13).
//
// ActionStringEquals does the following:
// 1 Pops value A off the stack.
// 2 Pops value B off the stack.
// 3 Compares A and B as strings. The comparison is case-sensitive.
// 4 If the strings are equal, a 1 (TRUE) is pushed to the stack.
// 5 Otherwise, a 0 is pushed to the stack.
void    AptActionInterpreter::_FunctionAptActionStringEquals(AptActionInterpreter * const pInterpreter, LocalContextT * const pLocalContext)
{
    AptValue *pA = pInterpreter->stackAt(0);
    AptValue *pB = pInterpreter->stackAt(1);

    AptValue    *pResult    = NULL;
    int         nResult     = 0;

    // : for AS1, value is converted to a number and evaluated therefrom (undef is converted to zero)
    // : for AS2, if value is undefined, the operation is undefined
    if(AptGetSwfVersion()>=7)
    {
        if( pA->isUndefined() )
        {
            nResult++;
        }
        if( pB->isUndefined() )
        {
            nResult++;
        }

        switch(nResult){
            case    0:
                        // neither one is undefined, so drop thru
                        break;
            case    1:
                        // if only one value is undefined, return undefined
                        pResult = gpUndefinedValue;
                        break;
            case    2:
                        // if both values are undefined, they are equal!
                        pResult = AptBoolean::Create(true);
                        break;
            }
    }

    if(pResult == NULL)
    {
        TO_STRING(pA, psAString);
        TO_STRING(pB, psBString);
        pResult = AptBoolean::Create(*psAString == *psBString);
    }

    pInterpreter->stackPop(2);
    pInterpreter->stackPush(pResult);
}

// Handles ActionStringLength (opcode 0x14).
//
// ActionStringLength does the following:
// 1 Pops a string off the stack.
// 2 Calculates the length of the string and pushes it to the stack.
void    AptActionInterpreter::_FunctionAptActionStringLength(AptActionInterpreter * const pInterpreter, LocalContextT * const pLocalContext)
{
    AptValue *pA = pInterpreter->stackAt(0);
    TO_STRING(pA, psAString);
    AptInteger *pResult = AptInteger::Create(psAString->GetLength());
    pInterpreter->stackPop(1);
    pInterpreter->stackPush(pResult);
}

// Handles the sub-string opcode.
void    AptActionInterpreter::_FunctionAptActionSubString(AptActionInterpreter * const pInterpreter, LocalContextT * const pLocalContext)
{
    AptValue *pCount = pInterpreter->stackAt(0);
    AptValue *pIndex = pInterpreter->stackAt(1);
    AptValue *pStr = pInterpreter->stackAt(2);

    int nCount, nIndex;
    nCount = pCount->toInteger();
    nIndex = pIndex->toInteger();

    --nIndex;       // 1 based instead of 0
    if (nIndex < 0)
    {
        nIndex = 0;
    }

    TO_STRING(pStr, psString);

    AptString *pSubStr = AptString::Create();
    if (nCount == 0)
    {
        pSubStr->str.Clear();
    }
    else if (nCount < 0)
    {
        pSubStr->str = psString->UTF8_Mid(nIndex);
    }
    else
    {
        pSubStr->str = psString->UTF8_Mid(nIndex, nCount);
    }

    pInterpreter->stackPop(3);
    pInterpreter->stackPush(pSubStr);
}

// Handles the pop opcode.
void    AptActionInterpreter::_FunctionAptActionPop(AptActionInterpreter * const pInterpreter, LocalContextT * const pLocalContext)
{
    int32_t stackElements = pInterpreter->stack.GetSize();

    // Added code to prevent AS code from popping beyond the current stack frame. Unfortunately Flash does this
    // way to often. Note that the check is only for the AS opcode, not for our internal pops, we are handling
    // the stack correctly, it is only the AS compiler being lazy.
    if (stackElements > pInterpreter->mnStackFrameBase)
    {
        pInterpreter->stackPop();
    }
    if (stackElements == 1)
    {
        //  The stack is empty, we can remove all the intermediate objects
        if (gpValuesToRelease->GetNumValues() != 0)
        {
            //  There are some values to collect, we do it
            //  The same test is done internally but by doing that we avoid to call this function
            //  if not needed
            gpValuesToRelease->ReleaseValues();
        }
    }
}

// Handles the ToInteger opcode.
void    AptActionInterpreter::_FunctionAptActionToInteger(AptActionInterpreter * const pInterpreter, LocalContextT * const pLocalContext)
{
    AptValue *pValue = pInterpreter->stackAt(0);

    int nInt;
    AptValue *pResult = NULL;

    // : for AS1, value is converted to a number and evaluated therefrom (undef is converted to zero)
    // : for AS2, if value is undefined, the operation is undefined
    if(AptGetSwfVersion()>=7)
    {
        // if either value is undefined, the ADD operation is not defined, so return undefined
        if( pValue->isUndefined() )
        {
            pResult = gpUndefinedValue;
        }
    }

    if(pResult == NULL)
    {
        nInt    = pValue->toInteger();
        pResult = AptInteger::Create(nInt);
    }

    pInterpreter->stackPop();
    pInterpreter->stackPush(pResult);
}

// Handles the getVariable opcode.
void    AptActionInterpreter::_FunctionAptActionGetVariable(AptActionInterpreter * const pInterpreter, LocalContextT * const pLocalContext)
{
    AptValue *  pName = pInterpreter->stackAt(0);

    if (!pName->isUndefined())
    {
        AptValue *pValue = NULL;
        TO_STRING(pName, psBuf);
        pValue = pInterpreter->getVariable(pLocalContext->pCurrentContext, pLocalContext->pCurWith, psBuf, true);
        pInterpreter->stackPop();
        pInterpreter->stackPush(pValue);
    }
    else
    {
        // undef is on top of the stack, do not push or pop anything since top of the stack already is a undef
    }
}

// Handles the setVariable opcode.
void    AptActionInterpreter::_FunctionAptActionSetVariable(AptActionInterpreter * const pInterpreter, LocalContextT * const pLocalContext)
{
    AptValue *pValue = pInterpreter->stackAt(0);
    AptValue *pName = pInterpreter->stackAt(1);

    TO_STRING(pName, psBuf);

    pInterpreter->setVariable(pLocalContext->pCurrentContext, pLocalContext->pCurWith, psBuf, pValue, true);
    pInterpreter->stackPop(2);

    if ((gpValuesToRelease->GetNumValues() != 0) && (pInterpreter->stack.GetSize() == 0))
    {
        //  There are some values to collect, we do it
        //  The same test is done internally but by doing that we avoid to call this function
        //  if not needed
        gpValuesToRelease->ReleaseValues();
    }
}

// Handles the SetTarget2 opcode.
void    AptActionInterpreter::_FunctionAptActionSetTarget2(AptActionInterpreter * const pInterpreter, LocalContextT * const pLocalContext)
{
    AptValue *pObject = pInterpreter->stackAt(0);

    TO_STRING(pObject, psBuf);

    if (0 == psBuf->Size())
        {
            APT_DECSAFE(pLocalContext->pCurWith);
            pLocalContext->pCurWith = 0;
        }
        else
        {
            APT_ASSERT(!pLocalContext->pCurWith);
            AptValue *pTarget = getObject(pLocalContext->pCurrentContext, pLocalContext->pCurWith, psBuf);
            APT_ASSERT(pTarget);
            pLocalContext->pRemoveWithAt = 0;
            pLocalContext->pCurWith = pTarget;
            APT_INC(pLocalContext->pCurWith);
        }

    pInterpreter->stackPop();
}

// Handles the string add opcode.
void    AptActionInterpreter::_FunctionAptActionStringAdd(AptActionInterpreter * const pInterpreter, LocalContextT * const pLocalContext)
{
    AptValue *pA = pInterpreter->stackAt(0);
    AptValue *pB = pInterpreter->stackAt(1);

    AptValue *pResult = NULL;

    pResult = _concatAsStrings(pA, pB);

    pInterpreter->stackPop(2);
    pInterpreter->stackPush(pResult);
}

// Handles the GetProperty opcode.
void    AptActionInterpreter::_FunctionAptActionGetProperty(AptActionInterpreter * const pInterpreter, LocalContextT * const pLocalContext)
{
    AptValue *pIndex = pInterpreter->stackAt(0);
    AptValue *pTarget = pInterpreter->stackAt(1);

    AptValue *pObject;
    valueToObject(pLocalContext->pCurrentContext, pLocalContext->pCurWith, pTarget, &pObject);

    if (pObject)
    {
        unsigned int nInt = pIndex->toInteger(); // they're normally floats, but sometimes ints from what i can tell. they're always actually integral numbers.

        APT_ASSERT(nInt < (sizeof(gaszPropertyNames)/sizeof(gaszPropertyNames[0])));
        AptValue *pPropValue = pInterpreter->getVariable(pObject, pLocalContext->pCurWith, StringPool::GetString(gaszPropertyNames[nInt]), true);

        pInterpreter->stackPop(2);
        pInterpreter->stackPush(pPropValue);
    }
    else
    {
        pInterpreter->stackPop(2);
        pInterpreter->stackPush(gpUndefinedValue);
    }
}

// Handles the setproperty opcode.
void    AptActionInterpreter::_FunctionAptActionSetProperty(AptActionInterpreter * const pInterpreter, LocalContextT * const pLocalContext)
{
    AptValue *pValue = pInterpreter->stackAt(0);
    AptValue *pIndex = pInterpreter->stackAt(1);
    AptValue *pTarget = pInterpreter->stackAt(2);

    AptValue *pObject;
    valueToObject(pLocalContext->pCurrentContext, pLocalContext->pCurWith, pTarget, &pObject);
    unsigned int nInt = pIndex->toInteger(); // they're normally floats, but sometimes ints from what i can tell. they're always actually integral numbers.
    if (pObject)
    {
        APT_ASSERT(nInt < (sizeof(gaszPropertyNames)/sizeof(gaszPropertyNames[0])));
        pInterpreter->setVariable(pObject, pLocalContext->pCurWith, StringPool::GetString(gaszPropertyNames[nInt]), pValue, true);
    }

    pInterpreter->stackPop(3);
}

// Handles the CloneSprite  opcode.
void    AptActionInterpreter::_FunctionAptActionCloneSprite(AptActionInterpreter * const pInterpreter, LocalContextT * const pLocalContext)
{
    AptValue *pDepth = pInterpreter->stackAt(0);
    AptValue *pTarget = pInterpreter->stackAt(1);
    AptValue *pSource = pInterpreter->stackAt(2);
    int nDepthInt = pDepth->toInteger();

    pInterpreter->_doCloneSprite(pLocalContext->pCurrentContext, pLocalContext->pCurWith, pSource, pTarget, nDepthInt);

    pInterpreter->stackPop(3);
}

// Handles the remove sprite opcode.
void    AptActionInterpreter::_FunctionAptActionRemoveSprite(AptActionInterpreter * const pInterpreter, LocalContextT * const pLocalContext)
{
    AptValue *pPath = pInterpreter->stackAt(0);
    AptValue *pObject;

    if(!pPath->isUndefined())               // this is to allow Apt to continue executing if the path is not found
    {
        valueToObject(pLocalContext->pCurrentContext, pLocalContext->pCurWith, pPath, &pObject);
        if (pObject && pObject->isCIH())
        {
            AptCIH *pCIH = pObject->c_cih();
            AptCharacterSpriteInstBase *pParentInst = pCIH->GetDisplayListParent()->GetSpriteInstBase();
            pParentInst->mDisplayList.removeClonedObject(pCIH);
        }
    }
    pInterpreter->stackPop();
}

// Handles the trace opcode.
void    AptActionInterpreter::_FunctionAptActionTrace(AptActionInterpreter * const pInterpreter, LocalContextT * const pLocalContext)
{
    AptValue    *pValue = pInterpreter->stackAt(0);

    TO_STRING(pValue, psBuf);

    {
        gAptFuncs.pfnDebugPrint("AptTrace: %s", psBuf->ConstRawPtr());

    }

    pInterpreter->stackPop();
}

// Handles the StartDragMovie opcode.
//
// Implemented.
void    AptActionInterpreter::_FunctionAptActionStartDragMovie(AptActionInterpreter * const pInterpreter, LocalContextT * const pLocalContext)
{
    AptValue *pTarget = pInterpreter->stackAt(0);

    if(pTarget->isString())
    {
        AptValue *pContext = NULL;
        AptNativeString sVar;
        getContext(pLocalContext->pCurrentContext, pLocalContext->pCurWith, pTarget->c_string()->GetInternalString(), &pContext, sVar);
        pTarget = pInterpreter->getVariable(pContext, pLocalContext->pCurWith, &sVar, true);
    }

    APT_ASSERT(pTarget->isCIH());
    int nParams = 3;

    APT_INC(pTarget);
    GetTarget()->GetAnimationTarget()->SetDragMC(pTarget);                 // Set pDragMC to new target
    GetTarget()->GetAnimationTarget()->GetDragPos()->tx = 0.f;                  // Reset mDragPos Matrix
    GetTarget()->GetAnimationTarget()->GetDragPos()->ty = 0.f;
    GetTarget()->GetAnimationTarget()->GetDragPos()->a = -9999.f;
    GetTarget()->GetAnimationTarget()->GetDragPos()->b = -9999.f;
    GetTarget()->GetAnimationTarget()->GetDragPos()->c = -9999.f;
    GetTarget()->GetAnimationTarget()->GetDragPos()->d = -9999.f;

#if defined(_WINDOWS)
    if(pTarget->c_cih()->IsSpriteInst())
    {
        pTarget->c_cih()->GetSpriteInst()->SetDropTarget("");
    }
#endif

    // If lockCenter parameter is false, set the offset vector
    if(!pInterpreter->stackAt(1)->isInteger())
    {
        GetTarget()->GetAnimationTarget()->GetDragPos()->tx = GetTarget()->GetAnimationTarget()->GetXMousePos() - pTarget->c_cih()->GetPositionMatrixConst()->tx;
        GetTarget()->GetAnimationTarget()->GetDragPos()->ty = GetTarget()->GetAnimationTarget()->GetYMousePos() - pTarget->c_cih()->GetPositionMatrixConst()->ty;
    }

    // If the boundary box parameters are set, update the mDragPos matrix
    if(pInterpreter->stackAt(2)->isInteger())
    {
        nParams += 4;
        GetTarget()->GetAnimationTarget()->GetDragPos()->d = pInterpreter->stackAt(3)->toFloat();
        GetTarget()->GetAnimationTarget()->GetDragPos()->c = pInterpreter->stackAt(4)->toFloat();
        GetTarget()->GetAnimationTarget()->GetDragPos()->b = pInterpreter->stackAt(5)->toFloat();
        GetTarget()->GetAnimationTarget()->GetDragPos()->a = pInterpreter->stackAt(6)->toFloat();
    }
    pInterpreter->stackPop(nParams);
}

// Handles the StopDragMovie opcode.
//
// Implemented.
void    AptActionInterpreter::_FunctionAptActionStopDragMovie(AptActionInterpreter * const pInterpreter, LocalContextT * const pLocalContext)
{
    AptValue *pDrag = GetTarget()->GetAnimationTarget()->GetDragMC();
    APT_DECSAFE(pDrag);

#if defined(_WINDOWS)

    if(pDrag->isCIH() && pDrag->c_cih()->IsSpriteInst())
    {
        AptCIH  *pDragCIH = pDrag->c_cih();
        AptRect aRect;
        float   fStopX = pDragCIH->GetProceduralProperty(AptProceduralProperty_X);
        float   fStopY = pDragCIH->GetProceduralProperty(AptProceduralProperty_Y);

        // Look for the first symbol (sprite, movie clip, text, custom control... ) under the dragged symbol
        AptCIH *pCur = GetTarget()->GetAnimationTarget()->GetDisplayList()->pState->GetFirstItem();
        bool bFound = false;

        while (pCur && !bFound)
        {
            const AptCIH *pChild = pCur->GetFirstChild();
            while(pChild && !bFound)
            {
                if (pChild != pDragCIH && !pChild->IsShapeInst() )
                {
                    pChild->GetBoundingRect(&aRect);
                    if (aRect.fBottom >= fStopY && aRect.fTop <= fStopY && aRect.fLeft <= fStopX && aRect.fRight >= fStopX)
                    {
                        AptNativeString nameWithPath;
                        getName2((AptCIH *)pChild, nameWithPath);
                        pDragCIH->GetSpriteInst()->SetDropTarget(nameWithPath);
                        bFound = true;
                    }
                }
                pChild = pChild->GetDisplayListNext();
            }
            pCur = pCur->GetDisplayListNext();
        }
    }
#endif

    GetTarget()->GetAnimationTarget()->SetDragMC(gpUndefinedValue);         // Set pDragMC to undefined
}

// Handles the StringLessThan opcode.
//
// Not implemented yet.
void    AptActionInterpreter::_FunctionAptActionStringLessThan(AptActionInterpreter * const pInterpreter, LocalContextT * const pLocalContext)
{
    APT_ASSERT(false);              // Not implemented
}

// Handles the Random opcode.
void    AptActionInterpreter::_FunctionAptActionRandom(AptActionInterpreter * const pInterpreter, LocalContextT * const pLocalContext)
{
    AptValue *pMax = pInterpreter->stackAt(0);
    int nRand = pMax->isUndefined() ? 0 : pMax->toInteger();

    if (nRand != 0)
    {
        nRand = AptRand() % nRand;
    }

    AptInteger *pRand = AptInteger::Create(nRand);
    pInterpreter->stackPop();
    pInterpreter->stackPush(pRand);
}

// Handles the MBLength opcode.
//
// Not implemented yet.
void    AptActionInterpreter::_FunctionAptActionMBLength(AptActionInterpreter * const pInterpreter, LocalContextT * const pLocalContext)
{
    APT_ASSERT(false);              // Not implemented
}

// Handles ActionCharToAscii (opcode 0x32).
//
// Converts character code to ASCII.
//
// It does the following:
// 1 Pops a value off the stack.
// 2 Converts the first character of the value to a numeric ASCII character code.
// 3 Pushes the resulting character code to the stack.
//
// Not implemented yet.
void    AptActionInterpreter::_FunctionAptActionCharToAscii(AptActionInterpreter * const pInterpreter, LocalContextT * const pLocalContext)
{
    APT_ASSERT(false);              // Not implemented
}

// Handles ActionAsciiToChar (Opcode 0x33).
//
// Converts a value to an character code.
//
// It does the following:
// 1 Pops a value off the stack.
// 2 Converts the value from a number to the corresponding ASCII character.
// 3 Pushes the resulting character to the stack.
void    AptActionInterpreter::_FunctionAptActionAsciiToChar(AptActionInterpreter * const pInterpreter, LocalContextT * const pLocalContext)
{
    AptValue *pVal = pInterpreter->stackAt(0);
    if (!pVal->isUndefined())
    {
        AptString *pTargetString = AptString::Create();
        pTargetString->str = AptNativeString(pVal->toInteger(), 1);
        pInterpreter->stackPop();
        pInterpreter->stackPush(pTargetString);
    }
    else
    {
        pInterpreter->stackPop();
        pInterpreter->stackPush(gpUndefinedValue);
    }
}

// Handles the getTimer opcode.
void    AptActionInterpreter::_FunctionAptActionGetTimer(AptActionInterpreter * const pInterpreter, LocalContextT * const pLocalContext)
{
    pInterpreter->stackPush(AptInteger::Create(gnCurTick));
}

// Handles the MBSubString opcode.
//
// Not implemented yet.
void    AptActionInterpreter::_FunctionAptActionMBSubString(AptActionInterpreter * const pInterpreter, LocalContextT * const pLocalContext)
{
    APT_ASSERT(false);              // Not implemented
}

// Handles ActionMBCharToAscii (Opcode 0x36).
// Converts character code to ASCII, multi-byte aware.
//
// It does the following:
// 1 Pops a value off the stack.
// 2 Converts the first character of the value to a numeric character code. If the first character of the
// value is a double-byte character, a 16-bit value is constructed with the first byte as the high order
// byte and the second byte as the low order byte.
// 3 Pushes the resulting character code to the stack.
//
// Not implemented yet.
void    AptActionInterpreter::_FunctionAptActionMBCharToAscii(AptActionInterpreter * const pInterpreter, LocalContextT * const pLocalContext)
{
    APT_ASSERT(false);              // Not implemented
}

// Handles ActionMBAsciiToChar (Opcode 0x37).
//
// It does the following:
// 1 Pops a value off the stack.
// 2 Converts the value is from a number to the corresponding character. If the character is a 16-bit
// value (>= 256), a double-byte character is constructed with the first byte containing the highorder
// byte, and the second byte containing the low-order byte.
// 3 Pushes the resulting character to the stack.
//
// Not implemented yet.
void    AptActionInterpreter::_FunctionAptActionMBAsciiToChar(AptActionInterpreter * const pInterpreter, LocalContextT * const pLocalContext)
{
    APT_ASSERT(false);              // Not implemented
}

// Handles the Delete opcode.
void    AptActionInterpreter::_FunctionAptActionDelete(AptActionInterpreter * const pInterpreter, LocalContextT * const pLocalContext)
{
    AptValue *pName = pInterpreter->stackAt(0);
    AptValue *pObject = pInterpreter->stackAt(1);

    if (pObject->ContainsNativeHashVirtual())
    {
        TO_STRING(pName, psBuf);
        // ActionDelete deletes a named property from a ScriptObject.
        // Flags:
        //   bGlobal=1
        //   bLookInFunctionScope=1
        //   bIsMember=1
        // Flash only looks in the object itself. Apt also follows a path in the name.
        AptValue *      pContext;
        AptNativeString sVar;
        getContext(pObject, pLocalContext->pCurWith, psBuf, &pContext, sVar);
        pInterpreter->setVariable(pContext, pLocalContext->pCurWith, &sVar, NULL, 1, 1, 1);
    }

    pInterpreter->stackPop(2);
    pInterpreter->stackPush(AptInteger::Create(1)); // TODO this is the success of the delete, which we always assume succeeded (it shouldn't for, say, "delete _x;" in a MC)
}

// Hanldes the Delete2 opcode.
void    AptActionInterpreter::_FunctionAptActionDelete2(AptActionInterpreter * const pInterpreter, LocalContextT * const pLocalContext)
{
    AptValue *pName = pInterpreter->stackAt(0);

    TO_STRING(pName, psBuf);

    // ActionDelete2 deletes a named property. Flash Player first looks for the property in the
    // current scope, and if the property cannot be found, continues to search in the encompassing scopes.
    // Flags:
    //   bGlobal=1
    //   bLookInFunctionScope=1
    //   bIsMember=0
    pInterpreter->setVariable(pLocalContext->pCurrentContext, pLocalContext->pCurWith, psBuf, NULL, 1, 1, 0);

    pInterpreter->stackPop();
    pInterpreter->stackPush(AptInteger::Create(1));
}

// Handles the DefineLocal opcode.
void    AptActionInterpreter::_FunctionAptActionDefineLocal(AptActionInterpreter * const pInterpreter, LocalContextT * const pLocalContext)
{
    AptValue *pValue = pInterpreter->stackAt(0);
    AptValue *pVariable = pInterpreter->stackAt(1);

    if(pInterpreter->mpCurrentFunction)
    {
        pInterpreter->mpCurrentFunction->SetInLocalScope(pVariable->c_string()->GetInternalString(), pValue);
    }
    else
    {
    pInterpreter->setVariable(pLocalContext->pCurrentContext, pLocalContext->pCurWith, pVariable->c_string()->GetInternalString(), pValue, false);
    }

    pInterpreter->stackPop(2);
}

// Handles the CallFunction opcode.
void    AptActionInterpreter::_FunctionAptActionCallFunction(AptActionInterpreter * const pInterpreter, LocalContextT * const pLocalContext)
{
    AptValue *pName = pInterpreter->stackAt(0);
    AptValue *pParams = pInterpreter->stackAt(1);

    AptNativeString     sVar;                 // From pName
    int nParams       = pParams->toInteger(); // From pParams

    AptValue *pFunctionValue = 0;
    AptValue *pContext = 0;

    if (pName->isArray())
    {
        pName = pName->c_array()->get(0);
    }

    if (pName->isString())
    {
        // If we are in a constructor and calling super, we need to use ActionCallMethod instead of ActionCallFunction. ActionCallMethod is
        // designed to run on instanced methods, and also has a lot of special handling for super calls already in place. Usually, the byte
        // code in the data would already be setup to call ActionCallMethod. However, if the swf is published with debugging enabled, we get
        // an ActionCallFunction code here. As far as I can tell, this is a bug in Flash that is hacked in FlashPlayer. So, I am hacking it
        // here also. (xclark)
        if (pName->c_string()->GetInternalString()->Equal(*StringPool::GetString(SC_super)))
        {
            // We need to adjust the stack to be what ActionCallMethod expects it to be.
            pInterpreter->stackPop(); // Pop the function name
            pInterpreter->stackPush(pInterpreter->thisStack.top()->GetNativeHashVirtual()->Get__Proto__()); // Push the object's prototype
            pInterpreter->stackPush(gpUndefinedValue); // Push undefined for the function name (this is expected behavior when a constructor calls super)

            _FunctionAptActionCallMethod(pInterpreter, pLocalContext);
                    return ;
                }

        getContext(pLocalContext->pCurrentContext, pLocalContext->pCurWith, pName->c_string()->GetInternalString(), &pContext, sVar);
        pFunctionValue = pInterpreter->getVariable(pContext, pLocalContext->pCurWith, &sVar, true);
    }
    else
    {
        pFunctionValue = pName;
    }

    APT_INC(pFunctionValue);

    // pop the name and number of parameters off
    pName   = NULL;  // After the pop, these may be deleted
    pParams = NULL;  // After the pop, these may be deleted
    pInterpreter->stackPop(2);

    pInterpreter->callFunction(pContext ? pContext : pLocalContext->pCurrentContext, pFunctionValue, nParams);

    APT_DEC(pFunctionValue);

}

// Handles the return opcode.
void    AptActionInterpreter::_FunctionAptActionReturn(AptActionInterpreter * const pInterpreter, LocalContextT * const pLocalContext)
{
    pLocalContext->bEncounteredReturn = 1;
}

// Handles the modulo opcode.
void    AptActionInterpreter::_FunctionAptActionModulo(AptActionInterpreter * const pInterpreter, LocalContextT * const pLocalContext)
{
    AptValue *pA = pInterpreter->stackAt(0);
    AptValue *pB = pInterpreter->stackAt(1);
    AptValue *pResult   = NULL;

    float fFloat1;

    // : for AS1, value is converted to a number and evaluated therefrom (undef is converted to zero)
    // : for AS2, if value is undefined, the operation is undefined
    if(AptGetSwfVersion()>=7)
    {
        // if either value is undefined, the MOD operation is not defined, so return undefined
        if( pA->isUndefined() || pB->isUndefined() )
        {
            pResult = gpUndefinedValue;
        }
    }

    if(pResult==NULL)
    {
        fFloat1 = pA->toFloat();

        if (fFloat1 == 0.f)
        {
            pResult = gpUndefinedValue;
        }
        else
        {
            pResult = AptFloat::Create(fmodf(pB->toFloat(), fFloat1));
        }
    }

    pInterpreter->stackPop(2);
    pInterpreter->stackPush(pResult);
}

// Implements the ActionNewObject opcode (SWF opcode 0x40)
//
// Invokes a constructor function. A new object is created and passed to the constructor function as
// the this keyword. In addition, arguments may optionally be specified to the constructor
// function on the stack. The return value of the constructor function is discarded. The newly
// constructed object is pushed to the stack. Similar to ActionCallFunction and ActionNewMethod.
//
// ActionNewObject does the following:
// 1 Pops the object name (STRING) this from the stack.
// 2 Pops numArgs (int) from the stack.
// 3 Pops the arguments off the stack.
// 4 Invokes the named object as a constructor function, passing it the specified arguments and a
// newly constructed object as the this keyword.
// 5 The return value of the constructor function is discarded.
// 6 The newly constructed object is pushed to the stack.
//
// For all of the call actions (ActionCallMethod, ActionNewMethod, ActionNewObject, and
// ActionCallFunction) and initialization actions (ActionInitObject and ActionInitArray), the
// arguments of the function are pushed onto the stack in reverse order, with the rightmost
// argument first and the leftmost argument last. The arguments are subsequently popped off in
// order (first to last).
void    AptActionInterpreter::_FunctionAptActionNewObject(AptActionInterpreter * const pInterpreter, LocalContextT * const pLocalContext)
{
    AptValue *pObjectName = pInterpreter->stackAt(0);
    AptValue *pParams = pInterpreter->stackAt(1);

    int              nParams; // From pParams

    TO_STRING(pObjectName, psObject);  // From pObjectName
    nParams = pParams->toInteger();

    pObjectName = NULL;  // May be deleted after Pop.
    pParams     = NULL;  // May be deleted after Pop.
    pInterpreter->stackPop(2);

    AptValue* pObject = pInterpreter->_createObject(pLocalContext->pInstruction, pLocalContext->pCurrentContext, pLocalContext->pCurWith, psObject, nParams);

    if (pObject)
    {
        pInterpreter->stackPush(pObject);
        APT_DEC(pObject);  // need to dec because of APT_INC in _createObject.
    }
    else
    {
        pInterpreter->stackPush(gpUndefinedValue);
    }
}

// Handles the DefineLocal2 opcode.
void    AptActionInterpreter::_FunctionAptActionDefineLocal2(AptActionInterpreter * const pInterpreter, LocalContextT * const pLocalContext)
{
    AptValue *pVariable = pInterpreter->stackAt(0);
    AptNativeString *pName = pVariable->c_string()->GetInternalString();
    AptValue *pOldValue = gpUndefinedValue;

    if( pInterpreter->mpCurrentFunction )
    {
        AptScriptFunctionBase * pFunc = pInterpreter->mpCurrentFunction;

        if(!pFunc->ExistsInLocalScope(pName))
        {
            pFunc->SetInLocalScope(pName, gpUndefinedValue);
        }
    }
    else
    {
        pOldValue = pInterpreter->getVariable(pLocalContext->pCurrentContext, pLocalContext->pCurWith, pName, false);
        if (pOldValue->isUndefined())
        {
            pInterpreter->setVariable(pLocalContext->pCurrentContext, pLocalContext->pCurWith, pName, gpUndefinedValue, false);
        }
    }
    pInterpreter->stackPop();
}

// Handles the InitArray opcode.
void    AptActionInterpreter::_FunctionAptActionInitArray(AptActionInterpreter * const pInterpreter, LocalContextT * const pLocalContext)
{
    AptValue *pNumElements = pInterpreter->stackAt(0);
    int nNumElements       = pNumElements->toInteger();

    pNumElements = NULL; // May be deleted in pop.

    pInterpreter->stackPop();

    // (MZ) call _createObject() to create the array but pass it 0 parameters
    // to prevent it from behaving as if a single numerical element is passed to Array constructor
    // (it will interpret 'var a = [ 20 ]' as 'new Array(20)' which is incorrect in the context
    // of 'initArray', but correct in the context of 'new' opcode
    AptValue* pArray = pInterpreter->_createObject(pLocalContext->pInstruction,
                                                   pLocalContext->pCurrentContext,
                                                   pLocalContext->pCurWith,
                                                   StringPool::GetString(SC_Array),
                                                   0);

    if(pArray)
    {
        AptArray* _pArray = static_cast<AptArray*>(pArray);

        for(int i = 0; i < nNumElements; ++i)
    {
            _pArray->set(i, pInterpreter->stackAt(i));
    }

    pInterpreter->stackSafePop(nNumElements);
        pInterpreter->stackPush(pArray);
        APT_DEC(pArray);
    }
    else
    {
        pInterpreter->stackSafePop(nNumElements);
        pInterpreter->stackPush(gpUndefinedValue);
    }
}

// Initializes an Object in a ScriptObject (SWF Opcode 0x43).
//
// Similar to ActionInitArray. The newly created object is pushed to the stack. The stack is the only
// existing reference to the newly created object. A subsequent SetVariable or SetMember action may
// store the newly created object in a variable.
//
// It does the following:
// 1 Pops the number of initial properties from the stack.
// 2 Initializes the object as a ScriptObject.
// 3 Sets the object type to Object.
// 4 Pops each initial property off the stack. For each initial property, the value of the property is
// popped off the stack, then the name of the property is popped off the stack. The name of the
// property is converted to a string. The value may be of any type.
//
// Pops elems off of the stack. Pops [value1, name1, , valueN, nameN] off the stack.
//
// For all of the call actions (ActionCallMethod, ActionNewMethod, ActionNewObject, and
// ActionCallFunction) and initialization actions (ActionInitObject and ActionInitArray), the
// arguments of the function are pushed onto the stack in reverse order, with the rightmost
// argument first and the leftmost argument last. The arguments are subsequently popped off in
// order (first to last).
void    AptActionInterpreter::_FunctionAptActionInitObject(AptActionInterpreter * const pInterpreter, LocalContextT * const pLocalContext)
{
    AptValue *pNumElements = pInterpreter->stackAt(0);
    int nNumElements       = pNumElements->toInteger();

    pNumElements = NULL;     // May be deleted after Pop.
    pInterpreter->stackPop();

    AptValue *pObject = pInterpreter->_createObject(pLocalContext->pInstruction, pLocalContext->pCurrentContext, pLocalContext->pCurWith, StringPool::GetString(SC_Object));

    if (pObject)
    {
        // The InitObject action should never be invoked for an
        // AptExtObject.  But just to be safe, we add some checks below.
        // _createObject only returns AptObject* or AptExtObject*,
        // so if pObject is not an AptExtObject*, then it's safe to
        // cast as an AptObject* below.  And if for some strange reason
        // we do have an AptExtObj here, we just basically do nothing.

        bool bIsAptExtObject = (pObject->getVtblIndex()==AptVFT_Extension);
        APT_ASSERT(!bIsAptExtObject);
        if (!bIsAptExtObject)
        {
            for (int i = 0, stkReg=0; i < nNumElements; i++, stkReg += 2)
            {
                AptValue *pValue = pInterpreter->stackAt(stkReg);
                AptValue *pName  = pInterpreter->stackAt(stkReg+1);
                TO_STRING(pName, psBuf);
                static_cast<AptObject*>(pObject)->Set(psBuf, pValue);
            }
        }

        pInterpreter->stackPop(2 * nNumElements);
        pInterpreter->stackPush(pObject);
        APT_DEC(pObject);  // need to dec because of APT_INC in _createObject.
    }
    else
    {
        pInterpreter->stackSafePop(2 * nNumElements);
        pInterpreter->stackPush(gpUndefinedValue);
    }
}

// Handles the TypeOf opcode.
void    AptActionInterpreter::_FunctionAptActionTypeOf(AptActionInterpreter * const pInterpreter, LocalContextT * const pLocalContext)
{
    AptValue *pValue = pInterpreter->stackAt(0);
    AptString *pString = AptString::Create();

    if (pValue->getIsDefined())
    {
        if (pValue->isInteger() || pValue->isFloat())
            pString->cpy(*StringPool::GetString(SC_Number));
        else if (pValue->isBoolean())
            pString->cpy(*StringPool::GetString(SC_Boolean));
        else if (pValue->isString())
            pString->cpy(*StringPool::GetString(SC_String));
        else if (pValue->isObject() || pValue->isArray())
            pString->cpy(*StringPool::GetString(SC_Object));
        else if (pValue->isCIH())
        {
            if(pValue->c_cih()->IsSpriteInst() || pValue->c_cih()->IsAnimationInst())       // Only SpriteInst are MovieClips
            {
                pString->cpy(*StringPool::GetString(SC_MovieClip));
            }
            else if (pValue->c_cih()->IsLevelInst())
            {
                pString->cpy(*StringPool::GetString(SC_Undefined));
            }
            else
            {
                pString->cpy(*StringPool::GetString(SC_Object));
            }
        }
        else if (pValue->isNone())
            pString->cpy(*StringPool::GetString(SC_null));
        else if (pValue->isUndefined())
            pString->cpy(*StringPool::GetString(SC_Undefined));
        else if (pValue->isFunction())
            pString->cpy(*StringPool::GetString(SC_Function));
    }
    else
    {
        pString->cpy(*StringPool::GetString(SC_Undefined));
    }
    pInterpreter->stackPop();
    pInterpreter->stackPush(pString) ;
}

// Handles the TargetPath opcode.
void    AptActionInterpreter::_FunctionAptActionTargetPath(AptActionInterpreter * const pInterpreter, LocalContextT * const pLocalContext)
{
    AptNativeString sBuf;
    AptValue *pObject = pInterpreter->stackAt(0);
    AptValue *pContext;

    valueToObject(pLocalContext->pCurrentContext, pLocalContext->pCurWith, pObject, &pContext);

    if (pContext)
    {
        if (pContext->isCIH())
        {
            getName(pContext->c_cih(), sBuf);
        }
        else
        {
            sBuf = "";
        }

        AptString *pTargetString = AptString::Create();
        pTargetString->str = sBuf;

        pInterpreter->stackPop();
        pInterpreter->stackPush(pTargetString);
    }
    else
    {
        pInterpreter->stackPop();
        pInterpreter->stackPush(gpUndefinedValue);
    }
}

// Handles the enumerate opcode.
void    AptActionInterpreter::_FunctionAptActionEnumerate(AptActionInterpreter * const pInterpreter, LocalContextT * const pLocalContext)
{
    pInterpreter->_doEnumerate(pLocalContext->pCurrentContext, pLocalContext->pCurWith);
}

// Handles the Add2 opcode.
void    AptActionInterpreter::_FunctionAptActionAdd2(AptActionInterpreter * const pInterpreter, LocalContextT * const pLocalContext)
{
    // stupid instruction that's sometimes Add, and sometimes StringAdd.. why they didn't remove some, we're not sure..
    AptValue *pA = pInterpreter->stackAt(0);
    AptValue *pB = pInterpreter->stackAt(1);
    int     nSwfVersion = AptGetSwfVersion();

    if (pA->isString() || pB->isString())
    {
        AptString *pBA = _concatAsStrings(pA, pB);
        pInterpreter->stackPop(2);
        pInterpreter->stackPush(pBA);
    }
    else if ((pA->isInteger() || pB->isInteger()) && (!pA->isFloat() && !pB->isFloat()))
    {
        // : for AS1, value is converted to a number and evaluated therefrom (undef is converted to zero)
        // : for AS2, if value is undefined, the operation is undefined
        if(nSwfVersion >= 7)
        {
            if( pA->isUndefined() || pB->isUndefined() )
            {
                pInterpreter->stackPop(2);
                pInterpreter->stackPush(gpUndefinedValue);
                return;
            }
        }
        int nInt1 = pA->toInteger();
        int nInt2 = pB->toInteger();
        pInterpreter->stackPop(2);
        pInterpreter->stackPush(AptInteger::Create(nInt1 + nInt2));
    }
    else
    {
        if(nSwfVersion >= 7)
        {
            if( pA->isUndefined() || pB->isUndefined() )
            {
                pInterpreter->stackPop(2);
                pInterpreter->stackPush(gpUndefinedValue);
                return;
            }
        }
        float fFloat1 = pA->toFloat();
        float fFloat2 = pB->toFloat();
        pInterpreter->stackPop(2);
        pInterpreter->stackPush(AptFloat::Create(fFloat1 + fFloat2));
    }
}

// Handles the ActionLess2 (swf opcode 0x48).
//
// Calculates whether arg1 is less than arg2. Pushes a Boolean return value to the stack. This action
// is similar to ActionLess, but performs the comparison differently according to the data types of
// the arguments.
//
// It does the following:
// 1 Pops arg1 off of the stack.
// 2 Pops arg2 off of the stack.
// 3 Compares arg2 < arg1.
// 4 Pushes the return value (a Boolean) onto the stack.
//
// The comparison x < y, where x and y are values, produces true, false, or undefined (which indicates that
// at least one operand is NaN). Such a comparison is performed as follows:
// 1. Call ToPrimitive(x, hint Number).
// 2. Call ToPrimitive(y, hint Number).
// 3. If Type(Result(1)) is String and Type(Result(2)) is String, go to step 16. (Note that this step differs
// from step 7 in the algorithm for the addition operator + in using and instead of or.)
// 4. Call ToNumber(Result(1)).
// 5. Call ToNumber(Result(2)).
// 6. If Result(4) is NaN, return undefined.
// 7. If Result(5) is NaN, return undefined.
// 8. If Result(4) and Result(5) are the same number value, return false.
// 9.  [Not Impelemented] -- If Result(4) is +0 and Result(5) is -0, return false.
// 10. [Not Impelemented] -- If Result(4) is -0 and Result(5) is +0, return false.
// 11. [Not Impelemented] -- If Result(4) is +8, return false.
// 12. [Not Impelemented] -- If Result(5) is +8, return true.
// 13. [Not Impelemented] -- If Result(5) is -8, return false.
// 14. [Not Impelemented] -- If Result(4) is -8, return true.
// 15. If the mathematical value of Result(4) is less than the mathematical value of Result(5)note that
// these mathematical values are both finite and not both zeroreturn true. Otherwise, return false.
// 16.If Result(2) is a prefix of Result(1), return false. (A string value p is a prefix of string value q if q
// can be the result of concatenating p and some other string r. Note that any string is a prefix of itself,
// because r may be the empty string.)
// 17. If Result(1) is a prefix of Result(2), return true.
// 18. Let k be the smallest nonnegative integer such that the character at position k within Result(1) is
// different from the character at position k within Result(2). (There must be such a k, for neither string
// is a prefix of the other.)
// 19. Let m be the integer that is the code point value for the character at position k within Result(1).
// 20. Let n be the integer that is the code point value for the character at position k within Result(2).
// 21. If m < n, return true. Otherwise, return false.
//
// The comparison of strings uses a simple lexicographic ordering on sequences of code point value values.
// There is no attempt to use the more complex, semantically oriented definitions of character or string
// equality and collating order defined in the Unicode specification. Therefore strings that are canonically
// equal according to the Unicode standard could test as unequal. In effect this algorithm assumes that
// both strings are already in normalised form.
void    AptActionInterpreter::_FunctionAptActionLessThan2(AptActionInterpreter * const pInterpreter, LocalContextT * const pLocalContext)
{
    AptValue *pA = pInterpreter->stackAt(0);
    AptValue *pB = pInterpreter->stackAt(1);
    int nResult = 0;
    // : for AS1, value is converted to a number and evaluated therefrom (undef is converted to zero)
    // : for AS2, if value is undefined, the operation is undefined
    if(AptGetSwfVersion()>=7)
    {
        // if either value is 'undefined', return 'undefined'
        if( pA->isUndefined() ||  pB->isUndefined() )
        {
            pInterpreter->stackPop(2);
            pInterpreter->stackPush(gpUndefinedValue);
            return;
        }
    }

    if (pA->isString() && pB->isString())
    {
        nResult = strcmp(pB->c_string()->GetInternalString()->c_str(), pA->c_string()->GetInternalString()->c_str()) < 0;
    }
    else if(_isNaN(pA) || _isNaN(pB))
    {
        pInterpreter->stackPop(2);
        pInterpreter->stackPush(gpUndefinedValue);
        return;
    }
    else if (pA->isFloat() || pB->isFloat())
    {
        nResult = (pB->toFloat() < pA->toFloat());
    }
    else
    {
        nResult = (pB->toInteger() < pA->toInteger());
    }
    AptBoolean *pResult = AptBoolean::Create(nResult != 0);
    pInterpreter->stackPop(2);
    pInterpreter->stackPush(pResult);
}

// Handles ActionEquals2 (SWF opcode 0x49).
//
// Similar to ActionEquals, but ActionEquals2 knows about types. The equality comparison
// algorithm from ECMA-262 Section 11.9.3 is applied (below is a copy of the algorithm).
//
// The comparison x == y, where x and y are values, produces true or false. Such a comparison is
// performed as follows:
// 1.  If Type(x) is different from Type(y), go to step 14 (in code this is first if block).
// 2.  If Type(x) is Undefined, return true.
// 3.  If Type(x) is Null, return true.
// 4.  If Type(x) is not Number, go to step 11.
// 5.  If x is NaN, return false.
// 6.  If y is NaN, return false.
// 7.  If x is the same number value as y, return true.
// 8.  If x is +0 and y is -0, return true.
// 9.  If x is -0 and y is +0, return true.
// 10. Return false.
// 11. If Type(x) is String, then return true if x and y are exactly the same sequence of characters (same
// length and same characters in corresponding positions). Otherwise, return false.
// 12. If Type(x) is Boolean, return true if x and y are both true or both false. Otherwise, return false.
// 13. Return true if x and y refer to the same object or if they refer to objects joined to each other (see
// 13.1.2). Otherwise, return false.
// 14. If x is null and y is undefined, return true.
// 15. If x is undefined and y is null, return true.
// 16. If Type(x) is Number and Type(y) is String,
// return the result of the comparison x == ToNumber(y).
// 17. If Type(x) is String and Type(y) is Number,
// return the result of the comparison ToNumber(x) == y.
// 18. If Type(x) is Boolean, return the result of the comparison ToNumber(x) == y.
// 19. If Type(y) is Boolean, return the result of the comparison x == ToNumber(y).
// 20. If Type(x) is either String or Number and Type(y) is Object,
// return the result of the comparison x == ToPrimitive(y).
// 21. If Type(x) is Object and Type(y) is either String or Number,
// return the result of the comparison ToPrimitive(x) == y.
// 22. Return false.
//
// This does the following:
// 1 Pops arg1 off the stack.
// 2 Pops arg2 off the stack.
// 3 Pushes the return value to the stack.
//
// Given the above definition of equality:
// String comparison can be forced by:"" + a == "" + b.
// Numeric comparison can be forced by: a - 0 == b - 0.
// Boolean comparison can be forced by: !a == !b.
// The equality operators maintain the following invariants:
// A != B is equivalent to !(A == B).
// A == B is equivalent to B == A, except in the order of evaluation of A and B.
// The equality operator is not always transitive.
// For example, there might be two distinct String objects,
// each representing the same string value; each String object would be considered equal to the string
// value by the == operator, but the two String objects would not be equal to each other.
// Comparison of strings uses a simple equality test on sequences of code point value values. There is no
// attempt to use the more complex, semantically oriented definitions of character or string equality and
// collating order defined in the Unicode 2.0 specification. Therefore strings that are canonically equal
// according to the Unicode standard could test as unequal. In effect this algorithm assumes that both
// strings are already in normalised form.
void    AptActionInterpreter::_FunctionAptActionEquals2(AptActionInterpreter * const pInterpreter, LocalContextT * const pLocalContext)
{
    AptValue *pA = pInterpreter->stackAt(0);
    AptValue *pB = pInterpreter->stackAt(1);
    int nResult = 0;

    if(pA->isCIH() && pA->c_cih()->IsLevelInst())
    {
        pA = gpUndefinedValue;
    }
    if(pB->isCIH() && pB->c_cih()->IsLevelInst())
    {
        pB = gpUndefinedValue;
    }

    // : for AS1, value is converted to a number and evaluated therefrom (undef is converted to zero)
    // : for AS2, if value is undefined, the operation is undefined
    if(AptGetSwfVersion()>=7)
    {
        // if either value is 'undefined'...
        if( pA->isUndefined() )
        {
            nResult++;
        }
        if( pB->isUndefined() )
        {
            nResult++;
        }
        if( nResult > 0 )
        {
            // if nResult == 1: false
            // if nResult == 2: true
            pInterpreter->stackPop(2);
            pInterpreter->stackPush(AptBoolean::Create(nResult==2));
            return;
        }
    }

    if( ((pA->isInteger() || pA->isFloat() || pA->isBoolean() || pA->isString()) &&
        (pB->isInteger() || pB->isFloat()|| pB->isBoolean() || pB->isString())) ||
        (pA->getVtblIndex() == pB->getVtblIndex()) )
    {
        if(pA->isUndefined())                                   // for Null and Undefined return true
        {
            nResult = 1;
        }
        else if(pA->isInteger() && pB->isInteger())             // both are ints
        {
            nResult = (pA->toInteger() == pB->toInteger());
        }
        else if(pA->isFloat() && pB->isFloat())                 // both are floats
        {
            nResult = FLOAT_EQUALS(pA->toFloat(), pB->toFloat());
        }
        else if(pA->isString() && pB->isString())               // both are strings
        {
            if (*pB->c_string()->GetInternalString() == *pA->c_string()->GetInternalString())
            {
                nResult = 1;
            }
        }
        else if(((pA->isInteger() || pA->isFloat()) && !_isNaN(pB)) || ((pB->isInteger() || pB->isFloat()) && !_isNaN(pA)))
        {
            // if either are Numbers check equality
            bool fStrAIsFloat = false;
            bool fStrBIsFloat = false;
            if  (pA->isString() || pA->isFloat())       // check if pA is float
            {
                if  (pA->isFloat() || (pA->c_string()->GetInternalString()->Find('.') != -1))
                {
                    fStrAIsFloat = true;
                }
            }
            if(pB->isString() || pB->isFloat())     // check if pB is float
            {
                if  (pB->isFloat() || (pB->c_string()->GetInternalString()->Find('.') != -1))
                {
                    fStrBIsFloat = true;
                }
            }
            if(pA->isInteger())
            {
                int nA = pA->toInteger();
                if(fStrBIsFloat)
                {
                    float fB = pB->toFloat();
                    nResult = fabsf(nA - fB) < 0.001f;
                }
                else
                {
                    int nB = pB->toInteger();
                    nResult = (nA == nB);
                }
            }
            else if(pB->isInteger())
            {
                int nB = pB->toInteger();
                if(fStrAIsFloat)
                {
                    float fA = pA->toFloat();
                    nResult = fabsf(fA - nB) < 0.001f;
                }
                else
                {
                    int nA = pA->toInteger();
                    nResult = (nA == nB);
                }
            }
            else
            {
                float fA = pA->toFloat();
                float fB = pB->toFloat();
                nResult = fabsf(fA - fB) < 0.001f;
            }
        }
        else                                            // neither are numbers
        {
            if(pA->isString() && !pB->isBoolean())
            {
                TO_STRING(pA, psAString);
                TO_STRING(pB, psBString);

                nResult = *psAString == *psBString ? 1 : 0;
            }
            else if ((pA->isBoolean() && !pB->isString()) || (pB->isBoolean() && !pA->isString()))
            {
                nResult = pA->toInteger() == pB->toInteger() ? 1 : 0;
            }
            else
            {
                nResult = (pA == pB);                   // here we are talking objects of some sort, so check if same object
            }
        }
    }
    else
    {
        if (pA->isUndefined() && pB->isUndefined()) // if both are undef, then they're equal
        {
            nResult = 1;
        }
    }

    pInterpreter->stackPop(2);
    pInterpreter->stackPush(AptBoolean::Create(nResult != 0));
}

// Handles the ToNumber opcode.
void    AptActionInterpreter::_FunctionAptActionToNumber(AptActionInterpreter * const pInterpreter, LocalContextT * const pLocalContext)
{
    AptValue *pValue = pInterpreter->stackAt(0);
    if (!pValue->isFloat() && !pValue->isInteger())
    {
        AptValue *pNew = gpUndefinedValue;
        if(!_isNaN(pValue))                             // Checks for isNaN first, if true, return undef
        {
            if(AptGetSwfVersion()>=7)
            {
                if(pValue->isUndefined())
                {
                    pInterpreter->stackPop();
                    pInterpreter->stackPush(pNew);
                    return;
                }
            }

            TO_STRING(pValue, psBuf);

            int place = psBuf->UTF8_Find(".");
            if (place != -1 && place != psBuf->Size())
            {
                pNew = AptFloat::Create(pValue->toFloat());
            }
            else
            {
                pNew = AptInteger::Create(pValue->toInteger());
            }
        }
        pInterpreter->stackPop();
        pInterpreter->stackPush(pNew);
    }
    else
    {
        // do not push or pop anything since top of the stack already is a number
    }
}

// Handles the ToString opcode.
void    AptActionInterpreter::_FunctionAptActionToString(AptActionInterpreter * const pInterpreter, LocalContextT * const pLocalContext)
{
    AptValue *pValue = pInterpreter->stackAt(0);
    if (!pValue->isString())
    {
        AptString *pStr = AptString::Create();
        pValue->Append_ToString(pStr->str);
        pInterpreter->stackPop();
        pInterpreter->stackPush(pStr);
    }
    else
    {
        // do not push or pop anything since top of stack is already a string
    }
}

// Handles the PushDuplicate opcode.
void    AptActionInterpreter::_FunctionAptActionPushDuplicate(AptActionInterpreter * const pInterpreter, LocalContextT * const pLocalContext)
{
    AptValue *pValue = pInterpreter->stackAt(0);
    pInterpreter->stackPush(pValue);
}

// Handles ActionStackSwap  (opcode 0x4D).
//
// Swaps the top two Items on the stack.
//
// Not implemented yet.
void    AptActionInterpreter::_FunctionAptActionStackSwap(AptActionInterpreter * const pInterpreter, LocalContextT * const pLocalContext)
{
    AptValue * pValue1 = pInterpreter->stackAt(0);
    AptValue * pValue2 = pInterpreter->stackAt(1);

    pInterpreter->stackPopNoDec();
    pInterpreter->stackPopNoDec();
    pInterpreter->stackPushNoInc(pValue1);
    pInterpreter->stackPushNoInc(pValue2);
}

// Handles ActionGetMember (opcode0x4E).
//
// Retrieves a named property from an object, and pushes the value of the property onto the stack.
//
// It does the following:
// 1 Pops the name of the member function.
// 2 Pops the ScriptObject object off of the stack.
// 3 Pushes the value of the property on to the stack.
//
// For example, if obj is an object, and it is assigned a property, foo, as follows:
//
// then ActionGetMember with object set to obj and name set to foo will push 3 on to the
// stack. If the specified property does not exist, undefined is pushed to the stack.
// The object parameter may not actually be an object type. If the object parameter is a primitive
// type such as number, boolean or string, it is converted automatically to a temporary wrapper
// object of class Number, Boolean or String. Thus, methods of wrapper objects may be invoked on
// values of primitive types. For example:
//
// will correctly print 5. In this case, the variable, x, contains the primitive string, "Hello".
// When x.length is retrieved, a temporary wrapper object for x is created using the type, String,
// which has a length property.
void    AptActionInterpreter::_FunctionAptActionGetMember(AptActionInterpreter * const pInterpreter, LocalContextT * const pLocalContext)
{
    AptValue *pName   = pInterpreter->stackAt(0);
    AptValue *pObject = pInterpreter->stackAt(1);

    if (pObject->isUndefined() || pName->isUndefined())
    {
        pInterpreter->stackPop(2);
        pInterpreter->stackPush(gpUndefinedValue);
    }
    else if (pObject->isArray() && (pName->isInteger() || pName->isFloat()))
    {
        AptArray *pArray = pObject->c_array();
        AptValue *pValue = pArray->get(pName->toInteger());

        pInterpreter->stackPopAndPush(2, pValue);
    }
    else if (pObject->isExtern())
    {
        AptValue *pValue = gAptFuncs.pfnGetExternVariable(pName->c_string()->GetInternalString()->c_str());
        pInterpreter->stackPopAndPush(2, pValue);
    }
    else
    {
        TO_STRING(pName, psBuf);

        AptValue *pValue = pInterpreter->getVariable(pObject, NULL, psBuf, true, false, true);

        pInterpreter->stackPopAndPush(2, pValue);
    }
}

// Handles the setMember opcode.
void    AptActionInterpreter::_FunctionAptActionSetMember(AptActionInterpreter * const pInterpreter, LocalContextT * const pLocalContext)
{
    AptValue *pValue = pInterpreter->stackAt(0);
    AptValue *pName = pInterpreter->stackAt(1);
    AptValue *pObject = pInterpreter->stackAt(2);

    if (pObject->isArray() && (pName->isInteger() || pName->isFloat()))
    {
        AptArray *pArray = pObject->c_array();
        pArray->set(pName->toInteger(), pValue);
    }
    else if (pObject->ContainsNativeHashVirtual() || pObject->isCIH())
    {
        if (pName->isString())
        {
            AptNativeString *sBuf = pName->c_string()->GetInternalString();
            pInterpreter->setVariable(pObject, pLocalContext->pCurWith, sBuf, pValue, true, false, true);

            // Super Fix:  Since you can change a class hierarchy by simply changing an objects __proto__ property, we need to check here if this is done.
            if( (*sBuf == *StringPool::GetString(SC___proto__)) && (pObject->isObject() || pObject->isCIH()) )
            {
                pObject->SetHasClass(1);
            }
        }
        else
        {
            AptNativeString sBuf;
            pName->toString(sBuf);
            pInterpreter->setVariable(pObject, pLocalContext->pCurWith, &sBuf, pValue, true, false, true);

            // Super Fix:  Since you can change a class hierarchy by simply changing an objects __proto__ property, we need to check here if this is done.
            if( (sBuf == *StringPool::GetString(SC___proto__)) && (pObject->isObject() || pObject->isCIH()) )
            {
                pObject->SetHasClass(1);
            }
        }
    }
    else if (pObject->isExtern())
    {
        TO_STRING(pValue, psBuf);
        gAptFuncs.pfnSetExternVariable(*pName->c_string()->GetInternalString(), *psBuf);
    }

    pInterpreter->stackPop(3);

    if ((gpValuesToRelease->GetNumValues() != 0) && (pInterpreter->stack.GetSize() == 0))
    {
        //  There are some values to collect, we do it
        //  The same test is done internally but by doing it here
        //  we avoid to call this function if not needed
        gpValuesToRelease->ReleaseValues();
    }
}

// Handles the increment opcode.
void    AptActionInterpreter::_FunctionAptActionIncrement(AptActionInterpreter * const pInterpreter, LocalContextT * const pLocalContext)
{
    AptValue *pNumber = pInterpreter->stackAt(0);
    AptValue *pNew      = NULL;

    // : for AS1, value is converted to a number and evaluated therefrom (undef is converted to zero)
    // : for AS2, if value is undefined, the operation is undefined
    if(AptGetSwfVersion()>=7)
    {
        // if value is 'undefined'...
        if( pNumber->isUndefined() )
        {
            pNew = gpUndefinedValue;
        }
    }

    if(pNew==NULL)
    {
        if (pNumber->isInteger())
        {
            pNew = AptInteger::Create(pNumber->toInteger() + 1);
        }
        else
        {
            pNew = AptFloat::Create(pNumber->toFloat() + 1.f);
        }
    }

    pInterpreter->stackPop();
    pInterpreter->stackPush(pNew);
}

// Handles the decrement opcode.
void    AptActionInterpreter::_FunctionAptActionDecrement(AptActionInterpreter * const pInterpreter, LocalContextT * const pLocalContext)
{
    AptValue *pNumber = pInterpreter->stackAt(0);
    AptValue    *pNew       = NULL;

    // : for AS1, value is converted to a number and evaluated therefrom (undef is converted to zero)
    // : for AS2, if value is undefined, the operation is undefined
    if(AptGetSwfVersion()>=7)
    {
        // if value is 'undefined'...
        if( pNumber->isUndefined() )
        {
            pNew = gpUndefinedValue;
        }
    }

    if(pNew==NULL)
    {
        if (pNumber->isInteger())
        {
            pNew = AptInteger::Create(pNumber->toInteger() - 1);
        }
        else
        {
            pNew = AptFloat::Create(pNumber->toFloat() - 1.f);
        }
    }

    pInterpreter->stackPop();
    pInterpreter->stackPush(pNew);
}

// Handles the CallMethod opcode.
void    AptActionInterpreter::_FunctionAptActionCallMethod(AptActionInterpreter * const pInterpreter, LocalContextT * const pLocalContext)
{
    AptValue *pFunction = pInterpreter->stackAt(0);
    AptValue *pObject = pInterpreter->stackAt(1);
    AptValue *pParams = pInterpreter->stackAt(2);
    int nParams       = pParams->toInteger();
    AptNativeString * sFunction = NULL;
    bool bPushed = false;
    AptValue *pFunctionValue = NULL ;
    AptValue* pOverrideThis = NULL;
    AptValue* pOverrideSuper = NULL;
    AptNativeString sBuf;
    // when definefunction2 is used and super() is called in that case pFunction is passed as
    // undefined value and so ignore it and execute the the pObject function itself so added
    // this extra check.
    if (pFunction == gpUndefinedValue)
    {
        sFunction = (AptNativeString *) StringPool::GetString(SC_super);
        // If we are here the compiler wants to run the super constructor. Setup the function value
        // with what is stored in the prototype.
        if(pObject->isPrototype())
        {
            pFunctionValue = pObject->c_prototype()->GetSuperConstructor();

            // The super constructor must use the actual object being constructed
            // as its context-- not the prototype.
            // So, if a member is set in the super constructor, it will be
            // set for the object instance, not as a "static" class member.

            bool bStackEmpty;
            bStackEmpty = (pInterpreter->createdObjectsStack.size() == 0);
            APT_ASSERT( !bStackEmpty );
            if ( !bStackEmpty )
            {
                pOverrideThis = pInterpreter->createdObjectsStack.top();
                if ( !pOverrideThis->isObject() )
                {
                    pOverrideThis = NULL;
                }
            }
        }
        else
        {
            pFunctionValue = pObject;
        }
    }

    if (!pObject->isUndefined())
    {
        AptValue * pObjectSave = pObject;
        AptValue * pParamSave  = pParams;

        pInterpreter->thisStack.push(pLocalContext->pCurrentContext);

        if(pFunctionValue == NULL || pFunctionValue == gpUndefinedValue)
        {
            if (pFunction->isString())
            {
                sFunction = pFunction->c_string()->GetInternalString();
                if (pObject->getVtblIndex() == AptVFT_Extension)
                {
                    // we do not have to do all the work getVariable in this case, as there is no AS inheritance in this case
                    // also no need to do findchild, getcontext that is done inside getVariable-> We can directly do a
                    // Hashlookup to see if the function exists inside AptExtObject or not.
                    AptNativeHash *pNativeHash = pObject->GetNativeHashVirtual();
                    APT_ASSERT(pNativeHash != NULL);
                    pFunctionValue = pNativeHash->Lookup(sFunction);
                }
                else
                {
                    // Not a member lookup: a method the object does not have is searched in _global.
                    pFunctionValue = pInterpreter->getVariable(pObject, NULL, sFunction, 1, 1, 0);
                }
            }
            else
            {
                pFunction->toString(sBuf);
                pFunctionValue = pInterpreter->getVariable(pObject, NULL, &sBuf);
                sFunction = &sBuf;
            }
        }

        // pop everything but parameters
        pFunction = NULL;         // May be deleted after Pop.

        pInterpreter->stackPop();
        pInterpreter->stackPopNoDec();  // Don't Decrement pObject (Saved to pObjectSave), We will do this at the end.
        pInterpreter->stackPopNoDec();  // Don't Decrement pParams (Saved to pParamSave ), We will do this at the end.

        // Function.apply and Function.call
        if (!pFunctionValue || pFunctionValue->isUndefined())
        {
            APT_ASSERT(sFunction);
            // function is not found so check if it's name is 'apply' or 'call'
            if ( (sFunction->EqualNoCase("apply")) || (sFunction->EqualNoCase("call")) )
            {
                // this is a case of apply or call
                pFunctionValue = pObject ;  // pObject is the actual function we want to execute

                // now check if 2 param on stack is a object or a integer telling number of params.
                if (pParams->isInteger() || pParams->isFloat())
                {
                    // also we need to remove the extra 'this' parameter sent to function
                    if (nParams > 0)
                    {
                        AptValue *pThisObj = pInterpreter->stackAt(0);
                        // no need to push extra 'this' object on thisStack
                        if (!pThisObj || pThisObj->isUndefined())
                        {
                            pObject = gpUndefinedValue ;    // user really want a null as 'this' obj
                        }
                        else
                        {
                            pObject = pThisObj ;
                        }
                        // pop of that 'thisObj' and also decrement the number of params to function
                        pInterpreter->stackPop();
                        nParams -- ;
                    }
                    else
                    {
                        pObject = gpUndefinedValue ;    // user really want a null as 'this' obj
                    }
                    // everything is set to go now
                }
                else
                {
                    // 3rd parameter is not a integer but an object itself so params is next parameter.
                    pObject = pParams ;
                    AptValue *pActualParams = pInterpreter->stackAt(0);
                    nParams = pActualParams->toInteger() ;
                    if (nParams > 1)
                    {
                        AptValue *pThisObj = pInterpreter->stackAt(1);
                        if (!pThisObj || pThisObj->isUndefined())
                        {
                            // do not change pObject now as the 'thisObj' specified as first param is null
                            // so pObject will be pushed as this later in callFunction.
                            // pObject = pInterpreter->thisStack.at(0);    // now we have to change pObject to this.
                        }
                        else
                        {
                            // here also we do not have to push pThisObj on to thisStack even if this is specifically
                            // specified by user to be used as 'this' inside the object.
                            // just by setting pObject will take care of that later in CallFunction.
                            pObject = pThisObj ;
                        }

                        // pop of params and that 'thisObj' and also decrement the number of params to function
                        pInterpreter->stackPop();
                        nParams -- ;
                    }
                    pInterpreter->stackPop();
                }
                // now if the function is 'apply' then separate out the array into individual parameters
                if (sFunction->EqualNoCase("apply"))
                {
                    AptValue * pValue1 = pInterpreter->stackAt(0);
                    if (pValue1->isArray())
                    {
                        pInterpreter->stackPop();
                        AptArray * pArrayObj = pValue1->c_array() ;
                        int nLength = pArrayObj->length() ;
                        nParams = (nParams - 1) + nLength ;
                        for (int i = nLength-1; i >= 0; i--)
                        {
                            pInterpreter->stackPush(pArrayObj->GetAt(i));
                        }
                    }
                }
            }
            // otherwise just continue as normal.
        }

        if(pObject->GetHasClass())
        {
            // Now, if pObject is either an object or a sprite and has class hierarchy, we do this....
            bool bIsGood = true;
            AptValue *pTmpPushValue = pObject;

            // If the current object is the super of the current context, then we have to get the "this" context of the super
            if(pInterpreter->withStack.size() == 0)
            {
                if(pTmpPushValue == pLocalContext->pSuper)
                {
                    pTmpPushValue = pInterpreter->getVariable(pLocalContext->pCurrentContext, NULL, StringPool::GetString(SC_this));
                }
            }
            // If the withStack is zero, no need to make these checks, just put it on top already.
            else if(pInterpreter->withStack.size() != 0)
            {
                AptValue *pWithStkTop = pInterpreter->withStack.top();
                if(pTmpPushValue->isCIH() && pTmpPushValue->c_cih()->GetDisplayListParent() == pWithStkTop)
                {
                    // Do nothing
                }
                else if(pTmpPushValue != pWithStkTop)
                {
                    // we need to make sure that the current object is not in the class hierarchy of the guy on top of the withStack,
                    //  if it is, then we want to keep the current object on top of the withStack
                    AptNativeHash *pNativeHash = pWithStkTop->GetNativeHashVirtual();

                    while(pNativeHash)
                    {
                        AptValue *pValue = pNativeHash->Get__Proto__();
                        if(pValue && pValue == pTmpPushValue)
                        {
                            bIsGood = false;
                            break;
                        }
                        pNativeHash = pValue ? pValue->GetNativeHashVirtual() : 0;
                    }
                }
            }

            if(bIsGood == true)
            {
                bPushed = true;
                if(pTmpPushValue->isObject())
                {
                    pTmpPushValue->c_object()->setInMainInst(1);
                }
                pInterpreter->withStack.push(pTmpPushValue);
            }
        }
        // End super code block

        //   - In the case of 2, it gets interesting.  When we call sFunction,
        //     we'll pass pObject on the stack as the "this" pointer, but we must
        //     also pass a superclass prototype, so that the "super" keyword
        //     works correctly inside the method.  Normally (case 1) we pass in
        //     the superclass prototype of pObject.  However, for case 2, we
        //     need to identify the prototype that actually implements sFunction,
        //     and pass onto the stack the super prototype of that prototype.

        APT_ASSERT(sFunction);
        if ( !sFunction->Equal( *StringPool::GetString(SC_super) ) )
        {
            bool bHasMethod = HasMethodImplementation( pObject, sFunction );
            if ( !bHasMethod )
            {
                // pObject itself does not implement sFunction.  So we search
                // up the __proto__ chain until we find a prototype that does
                // implement sFunction.
                 AptValue* pProto = FindSuperImplementor( pObject, sFunction );
                 if ( pProto )
                 {
                    pOverrideSuper = GetNextProto( pProto );
                    pObject = pProto;
                 }
            }
            else
            {
                if (pObject->isCIH() && pObject->c_cih()->IsInCtor())
                {
                    AptValue* objectClass = pOverrideSuper = GetNextProto( pObject );
                    if (objectClass)
                    {
                        pOverrideSuper = GetNextProto(objectClass);
        }
        }
            }
        }

        bool bStayAlive = false;
        if(pObject->getRefCount() == 1)
        {
            APT_INC(pObject);               // Make sure this is not removed before used... for 313
            bStayAlive = true;
        }

        if(pObject->isMCInParentChain())
        {
            // The following super bug code checks if the pObject is the actual MovieClip class prototype,
            //  if so, update pObject to the previous context on thisStack.  This is because we want the context
            //  of the function to run from the actual sprite, not the MovieClip class context

            // use prestored Movieclip.prototype
            if(pObject == gpGlobalMovieclipPrototype)
            {
                pObject = pInterpreter->thisStack.at(1);
            }
            if (pObject == pLocalContext->pSuper)
            {
                // this extra comparison if pFunctionValue is scriptfunction is done as
                // in some weird cases of super along with definefunction2 it is not scriptfunction.
                APT_ASSERT(pFunctionValue);
                if (pFunctionValue && pFunctionValue->isScriptFunction())
                {
                    AptScriptFunctionBase * pFuncBase = pFunctionValue->c_scriptfunction() ;
                    AptCIH * pOldCIH = pFuncBase->mpCIH ;
                    pFuncBase->mpCIH = pLocalContext->pCurrentContext ;

                    pInterpreter->callFunction(pObject, pFunctionValue, nParams, NULL, pOverrideSuper);

                    pFuncBase->mpCIH = pOldCIH ;
                }
                else
                {
                    pInterpreter->callFunction(pObject, pFunctionValue, nParams, NULL, pOverrideSuper);
                }
            }
            else
            {
                pInterpreter->callFunction(pObject, pFunctionValue, nParams, NULL, pOverrideSuper);
            }
        }
        else
        {
            pInterpreter->callFunction( pObject, pFunctionValue, nParams, pOverrideThis, pOverrideSuper);
        }

        if(bPushed == true)
        {
            AptValue *pTmpTopVal = pInterpreter->withStack.top();
            if(pTmpTopVal->isObject())
            {
                pTmpTopVal->c_object()->setInMainInst(0);
            }
            if ( pTmpTopVal->getRefCount() == 1 )
            {
                if ( (pTmpTopVal == pObjectSave) ||
                     (pTmpTopVal->isCIH() && pTmpTopVal->c_cih()->GetInRemList()) )
                {
                    // We don't want withStack.pop() to delete pTmpTopVal because that
                    // would cause APT_DEC(pObjectSave) to double-delete the same object.
                    APT_INC(pTmpTopVal);
                }
            }

            pInterpreter->withStack.pop();
        }

        if (bStayAlive)
        {
            APT_DEC(pObject);           // Make sure this is removed after used...
        }

        if(pInterpreter->stack.Top() != gpUndefinedValue && pObject->isArray() && (sFunction->EqualNoCase("pop")||sFunction->EqualNoCase("shift")) )
        {
            APT_DEC(pInterpreter->stack.Top());
        }
        // $hack code end$

        pInterpreter->thisStack.pop();

        APT_DEC(pObjectSave);
        APT_DEC(pParamSave);
    }
    else
    {
        // toss all stack + parameters
        pInterpreter->stackPop(nParams + 3);
        // push an undef so there's something for the caller to pop
        pInterpreter->stackPushNoInc(gpUndefinedValue);
    }
}

// Handles ActionNewMethod (opcode 0x53).
//
// Invokes a constructor function to create a new object. A new object is constructed and passed to
// the constructor function as the value of the this keyword. Arguments may be specified to the
// constructor function. The return value from the constructor function is discarded. The newly
// constructed object is pushed to the stack. Similar to ActionCallMethod and ActionNewObject.
//
// ActionNewMethod does the following:
// 1 Pops the name of the method from the stack.
// 2 Pops the ScriptObject from the stack. If the name of the method is blank, the ScriptObject is
// treated as a function object which is invoked as the constructor function. If the method name
// is not blank, the named method of the ScriptObject is invoked.
// 3 Pops the number of arguments from the stack.
// 4 Executes the method call.
// 5 Pushes the newly constructed object to the stack. Note, if there is no appropriate return value
// (i.e: the function does not have a return statement), a push undefined is generated by the
// compiler and is pushed to the stack. The undefined return value should be popped off
// the stack.
//
// For all of the call actions (ActionCallMethod, ActionNewMethod, ActionNewObject, and
// ActionCallFunction) and initialization actions (ActionInitObject and ActionInitArray), the
// arguments of the function are pushed onto the stack in reverse order, with the rightmost
// argument first and the leftmost argument last. The arguments are subsequently popped off in
// order (first to last).
void    AptActionInterpreter::_FunctionAptActionNewMethod(AptActionInterpreter * const pInterpreter, LocalContextT * const pLocalContext)
{
    AptValue *pMethodName = pInterpreter->stackAt(0);
    AptValue *pScriptObjectName = pInterpreter->stackAt(1);
    AptValue *pParams = pInterpreter->stackAt(2);
    int nParams;

    TO_STRING(pMethodName, psObject);
    nParams = pParams->toInteger();

    pInterpreter->stackPop(); // pop and dec pMethodName - done with it.
    pInterpreter->stackPopNoDec(); // pop pScriptObjectName but don't allow GC to delete it, _createObject uses it.
    pInterpreter->stackPop(); // pop and dec pParams - done with it.

    AptValue* pObject = pInterpreter->_createObject(pLocalContext->pInstruction, pScriptObjectName, pLocalContext->pCurWith, psObject, nParams);

    APT_DEC(pScriptObjectName);

    if (pObject)
    {
        pInterpreter->stackPush(pObject);
        APT_DEC(pObject);  // need to dec because of APT_INC in _createObject.
    }
    else
    {
        pInterpreter->stackPush(gpUndefinedValue);
    }
}

// Handles the Enumerate2 opcode.
void    AptActionInterpreter::_FunctionAptActionEnumerate2(AptActionInterpreter * const pInterpreter, LocalContextT * const pLocalContext)
{
    pInterpreter->_doEnumerate(pLocalContext->pCurrentContext, pLocalContext->pCurWith);
}

// Function handler for byte code AptActionBitAnd
void    AptActionInterpreter::_FunctionAptActionBitAnd(AptActionInterpreter * const pInterpreter, LocalContextT * const pLocalContext)
{
    AptValue *pA = pInterpreter->stackAt(0);
    AptValue *pB = pInterpreter->stackAt(1);
    AptValue *pResult   = NULL;

    // : for AS1, value is converted to a number and evaluated therefrom (undef is converted to zero)
    // : for AS2, if value is undefined, the operation is undefined
    if(AptGetSwfVersion()>=7)
    {
        // if value is 'undefined'...
        if( pA->isUndefined() || pB->isUndefined() )
        {
            pResult = gpUndefinedValue;
        }
    }

    if(pResult==NULL)
    {
        int nA = pA->toInteger();
        int nB = pB->toInteger();
        pResult = AptInteger::Create(nA & nB);
    }

    pInterpreter->stackPopAndPush(2, pResult);
}

// Handles the BitOr opcode.
void    AptActionInterpreter::_FunctionAptActionBitOr(AptActionInterpreter * const pInterpreter, LocalContextT * const pLocalContext)
{
    AptValue *pA = pInterpreter->stackAt(0);
    AptValue *pB = pInterpreter->stackAt(1);
    AptValue *pResult   = NULL;

    // : for AS1, value is converted to a number and evaluated therefrom (undef is converted to zero)
    // : for AS2, if value is undefined, the operation is undefined
    if(AptGetSwfVersion()>=7)
    {
        // if value is 'undefined'...
        if( pA->isUndefined() || pB->isUndefined() )
        {
            pResult = gpUndefinedValue;
        }
    }

    if(pResult==NULL)
    {
        int nA = pA->toInteger();
        int nB = pB->toInteger();
        pResult = AptInteger::Create(nA | nB);
    }
    pInterpreter->stackPopAndPush(2, pResult);
}

// Handles the BitXor opcode.
void    AptActionInterpreter::_FunctionAptActionBitXor(AptActionInterpreter * const pInterpreter, LocalContextT * const pLocalContext)
{
    AptValue *pA = pInterpreter->stackAt(0);
    AptValue *pB = pInterpreter->stackAt(1);
    AptValue *pResult   = NULL;

    // : for AS1, value is converted to a number and evaluated therefrom (undef is converted to zero)
    // : for AS2, if value is undefined, the operation is undefined
    if(AptGetSwfVersion()>=7)
    {
        // if value is 'undefined'...
        if( pA->isUndefined() || pB->isUndefined() )
        {
            pResult = gpUndefinedValue;
        }
    }

    if(pResult==NULL)
    {
        int nA = pA->toInteger();
        int nB = pB->toInteger();
        pResult = AptInteger::Create(nA ^ nB);
    }

    pInterpreter->stackPopAndPush(2, pResult);
}

// Handles the BitLShift opcode.
void    AptActionInterpreter::_FunctionAptActionBitLShift(AptActionInterpreter * const pInterpreter, LocalContextT * const pLocalContext)
{
    AptValue *pShiftCount = pInterpreter->stackAt(0);
    AptValue *pValue = pInterpreter->stackAt(1);
    AptValue *pResult       = NULL;

    // : for AS1, value is converted to a number and evaluated therefrom (undef is converted to zero)
    // : for AS2, if value is undefined, the operation is undefined
    if(AptGetSwfVersion()>=7)
    {
        // if either value is 'undefined'...
        if( pValue->isUndefined() || pShiftCount->isUndefined() )
        {
            pResult = gpUndefinedValue;
        }
    }

    if(pResult==NULL)
    {
        int nShiftCount = pShiftCount->toInteger();
        int nValue = pValue->toInteger();
        pResult = AptInteger::Create(nValue << nShiftCount);
    }

    pInterpreter->stackPopAndPush(2, pResult);
}

// Handles the BitRShift opcode.
void    AptActionInterpreter::_FunctionAptActionBitRShift(AptActionInterpreter * const pInterpreter, LocalContextT * const pLocalContext)
{
    AptValue *pShiftCount = pInterpreter->stackAt(0);
    AptValue *pValue = pInterpreter->stackAt(1);
    AptValue *pResult   = NULL;

    // : for AS1, value is converted to a number and evaluated therefrom (undef is converted to zero)
    // : for AS2, if value is undefined, the operation is undefined
    if(AptGetSwfVersion()>=7)
    {
        // if value is 'undefined'...
        if( pValue->isUndefined() || pShiftCount->isUndefined() )
        {
            pResult = gpUndefinedValue;
        }
    }

    if(pResult==NULL)
    {
        int nShiftCount = pShiftCount->toInteger();
        int nValue = pValue->toInteger();
        pResult = AptInteger::Create(nValue >> nShiftCount);
    }

    pInterpreter->stackPopAndPush(2, pResult);
}

// Handles the BitURShift opcode.
//
// Not implemented yet.
void    AptActionInterpreter::_FunctionAptActionBitURShift(AptActionInterpreter * const pInterpreter, LocalContextT * const pLocalContext)
{
    APT_ASSERT(false);              // Not implemented
}

// Handles the StrictEquals opcode.
void    AptActionInterpreter::_FunctionAptActionStrictEquals(AptActionInterpreter * const pInterpreter, LocalContextT * const pLocalContext)
{
    AptValue *pA = pInterpreter->stackAt(0);
    AptValue *pB = pInterpreter->stackAt(1);

    int nResult         = 0;

    if(pA->isCIH() && pA->c_cih()->IsLevelInst())
    {
        pA = gpUndefinedValue;
    }

    if(pB->isCIH() && pB->c_cih()->IsLevelInst())
    {
        pB = gpUndefinedValue;
    }

    // : for AS1, value is converted to a number and evaluated therefrom (undef is converted to zero)
    // : for AS2, if value is undefined, the operation is undefined
    if(AptGetSwfVersion()>=7)
    {
        // if value is 'undefined'...
        if( pA->isUndefined() )
        {
            nResult++;
        }
        // if value is 'undefined'...
        if( pB->isUndefined() )
        {
            nResult++;
        }
        if( nResult > 0 )
        {
            // if nResult == 1: false
            // if nResult == 2: true
            pInterpreter->stackPopAndPush(2, AptBoolean::Create(nResult==2));
            return;
        }
    }

    if (((pA->isInteger() || pA->isFloat()) && (pB->isInteger() || pB->isFloat())) || pA->getVtblIndex() == pB->getVtblIndex())
    {
        switch(pA->getVtblIndex())
        {
        case AptVFT_StringValue:
        case AptVFT_StringObject:
            {
                if (pB->c_string()->GetInternalString()->Equal(*pA->c_string()->GetInternalString()))
                {
                    nResult = 1;
                }
                break;
            }
        case AptVFT_Float:
            {
                float fA = pA->toFloat();
                if(pB->isInteger())
                {
                    int nB = pB->toInteger();
                    nResult = fabsf(fA - nB) < 0.001f;
                }
                else
                {
                    float fB = pB->toFloat();
                    nResult = fabsf(fA - fB) < 0.001f;
                }
                break;
            }
        case AptVFT_Boolean:
        case AptVFT_Integer:
            {
                int nA = pA->toInteger();
                if(pB->isInteger())
                {
                    int nB = pB->toInteger();
                    nResult = (nA == nB);
                }
                else
                {
                    float fB = pB->toFloat();
                    nResult = fabsf(nA - fB) < 0.001f;
                }
                break;
            }
        default:
            {
                nResult = (pA == pB);
                break;
            }
        }
    }

    pInterpreter->stackPopAndPush(2, AptBoolean::Create(nResult != 0));
}

// Handles ActionGreater (SWF opcode 0x67).
//
// Exact opposite of ActionLess2. Originally there was no ActionGreater, because it can be emulated
// by reversing the order of argument pushing, then performing an ActionLess followed by an
// ActionNot. However, this argument reversal resulted in a reversal of the usual order of evaluation
// of arguments, which in a few cases led to surprises.
//
// It does the following:
// 1 Pops arg1 and then arg2 off of the stack.
// 2 Compares if arg2 > arg1.
// 3 Pushes the return value, a Boolean, onto the stack.
//
// See _FunctionAptActionLessThan2 for a full description fot the comparison algorithm
void    AptActionInterpreter::_FunctionAptActionGreater(AptActionInterpreter * const pInterpreter, LocalContextT * const pLocalContext)
{
    AptValue *pA = pInterpreter->stackAt(0);
    AptValue *pB = pInterpreter->stackAt(1);

    // : for AS1, value is converted to a number and evaluated therefrom (undef is converted to zero)
    // : for AS2, if value is undefined, the operation is undefined
    if(AptGetSwfVersion()>=7)
    {
        // if either value is 'undefined', return 'undefined'
        if( pA->isUndefined() ||  pB->isUndefined() )
        {
            pInterpreter->stackPop(2);
            pInterpreter->stackPush(gpUndefinedValue);
            return;
        }
    }

    int nResult = 0;
    if (pA->isString() && pB->isString())
    {
        nResult = strcmp(pA->c_string()->GetInternalString()->c_str(), pB->c_string()->GetInternalString()->c_str()) < 0;
    }
    else if (pA->isFloat() || pB->isFloat())
    {
        nResult = (pB->toFloat() > pA->toFloat());
    }
    else
    {
        nResult = (pB->toInteger() > pA->toInteger());
    }

    pInterpreter->stackPopAndPush(2, AptBoolean::Create(nResult != 0));
}

// Handles the GotoFrame opcode.
void    AptActionInterpreter::_FunctionAptActionGotoFrame(AptActionInterpreter * const pInterpreter, LocalContextT * const pLocalContext)
{
    AptCIH *pCIH = NULL;
    _TONEXTALIGNED(pLocalContext->pInstruction);
    const AptAction_GotoFrame *pData = (AptAction_GotoFrame *)pLocalContext->pInstruction;
    pLocalContext->pInstruction += sizeof(AptAction_GotoFrame);

    // Added support to use the current With (target) if it is out there.
    if(pLocalContext->pCurWith && pLocalContext->pCurWith->isCIH())
    {
        pCIH = pLocalContext->pCurWith->c_cih();
    }
    else if(pLocalContext->pCurrentContext->isCIH() )
    {
        pCIH = pLocalContext->pCurrentContext->c_cih();
    }

    if(pCIH && !pCIH->isNone())    // don't do this id gpUndefinedCIH
    {
        pCIH->jumpToFrame(pData->nFrame);
        pCIH->SetIsPlaying(false);
    }

    if ((gpValuesToRelease->GetNumValues() != 0) && (pInterpreter->stack.GetSize() == 0))
    {
        //  There are some values to collect, we do it
        //  The same test is done internally but by doing that we avoid to call this function
        //  if not needed
        gpValuesToRelease->ReleaseValues();
    }
}

// Handles the ActionGetUrl opcode.
void    AptActionInterpreter::_FunctionAptActionGetUrl(AptActionInterpreter * const pInterpreter, LocalContextT * const pLocalContext)
{
    _TONEXTALIGNED(pLocalContext->pInstruction);
    const AptAction_GetUrl *pData = (AptAction_GetUrl *)pLocalContext->pInstruction;
    pLocalContext->pInstruction += sizeof(AptAction_GetUrl);

    if (pInterpreter->isFSCommand(pData->szUrl))
    {
        pInterpreter->doFSCommand(pData->szUrl, pData->szWin);
    }
    else
    {
        GetTarget()->GetLinker()->Load(pData->szUrl, AptNativeString(pData->szWin));
        }
        }

// Handles the StoreRegister opcode.
void    AptActionInterpreter::_FunctionAptActionStoreRegister(AptActionInterpreter * const pInterpreter, LocalContextT * const pLocalContext)
{
    _TONEXTALIGNED(pLocalContext->pInstruction);

    const AptAction_StoreRegister *pData = (AptAction_StoreRegister *)pLocalContext->pInstruction;
    pLocalContext->pInstruction += sizeof(AptAction_StoreRegister);

    AptScriptFunctionBase::SetRegisterValue(pData->nRegister, pInterpreter->stackAt(0));
}

// Handles the DefineDictionary opcode.
void    AptActionInterpreter::_FunctionAptActionDefineDictionary(AptActionInterpreter * const pInterpreter, LocalContextT * const pLocalContext)
{
    _TONEXTALIGNED(pLocalContext->pInstruction);
    const AptAction_Push *pData = (AptAction_Push *)pLocalContext->pInstruction;    // these actually are _Push; the struct is exactly the same
    pLocalContext->pInstruction += sizeof(AptAction_Push);

    // Overwrite the old pool
    pInterpreter->constantPool = pData->items;
}

// Handles the WaitForFrame opcode.
//
// Not implemented yet.  RJS NOTE: Why is there no assert?
void    AptActionInterpreter::_FunctionAptActionWaitForFrame(AptActionInterpreter * const pInterpreter, LocalContextT * const pLocalContext)
{
}

// Handles the ActionSetTarget (opcode 0x8B).
//
// Instructs Flash Player to change the context of subsequent actions, so they apply to a named
// object (TargetName) rather than the current movie.
//
// For example, the SetTarget action can be used to control the Time-line of a sprite object. The
// following sequence of actions sends a sprite called spinner to the first frame in its Time-line:
//
// 1 SetTarget "spinner"
// 2 GotoFrame zero
// 3 SetTarget "" (empty string)
// 4 End of actions. (Action code = 0)
//
// All actions following SetTarget spinner apply to the spinner object until SetTarget ,
// which sets the action context back to the current movie. For a complete discussion of target
// names see DefineSprite.
//
// input can use "/" (current movie) or "../" (Parent Movie) in the target NAme.
// but the / and ../ cannot be used in conjunction with a name.
// i.e.
// "/"     - Current Context
// "../"   - Parent of current Context
// "..\..\"- Parent of parent "Context
//
// you get the idea.
void    AptActionInterpreter::_FunctionAptActionSetTarget(AptActionInterpreter * const pInterpreter, LocalContextT * const pLocalContext)
{
    _TONEXTALIGNED(pLocalContext->pInstruction);
    const AptAction_SetTarget *pData = (AptAction_SetTarget *)pLocalContext->pInstruction;
    pLocalContext->pInstruction += sizeof(AptAction_SetTarget);

    if (pData->szTarget[0] == 0)
    {
        APT_DECSAFE(pLocalContext->pCurWith);
        pLocalContext->pCurWith = NULL;
    }
    else
    {
        APT_ASSERT(!pLocalContext->pCurWith);   // Should not have a current Target (With);
        AptNativeString strTarget(pData->szTarget);
        AptValue *      pTarget;

        if( (pData->szTarget[0] == '/') || (pData->szTarget[0] == '.'))
        {
            const char * p = pData->szTarget;
            AptCIH     * t = pLocalContext->pCurrentContext;

            while( p[0] == '.' && p[1] == '.' &&
                   t->GetDisplayListParent() != NULL)
            {
                t = t->GetDisplayListParent(); // go up one level for each ".."
                p += 2;         // Advance passed ".."
            }
            pTarget = t;
        }
        else
        {
            strTarget.TrimRight("/"); // names can have a trailing '/'
            pTarget = getObject(pLocalContext->pCurrentContext, NULL, &strTarget);
        }

        APT_ASSERT(pTarget);                    // Setting Target to an Object that we can't find!
        pLocalContext->pRemoveWithAt = NULL;
        pLocalContext->pCurWith = pTarget;
        APT_INC(pLocalContext->pCurWith);
    }
}

// Handles the GotoLabel opcode.
void    AptActionInterpreter::_FunctionAptActionGotoLabel(AptActionInterpreter * const pInterpreter, LocalContextT * const pLocalContext)
{
    _TONEXTALIGNED(pLocalContext->pInstruction);
    const AptAction_GotoLabel *pData = (AptAction_GotoLabel *)pLocalContext->pInstruction;
    pLocalContext->pInstruction += sizeof(AptAction_GotoLabel);

    AptNativeString pLabelName = pData->szLabel;
    AptCIH * pTarget;

    if(pLocalContext->pCurWith && pLocalContext->pCurWith->isCIH())
    {
        pTarget = pLocalContext->pCurWith->c_cih();
    }
    else
    {
        pTarget = pLocalContext->pCurrentContext;
    }

    int nFrame = pTarget->GetSpriteInstBase()->GetCharacterConst()->sprite.movie.labelToFrame(&pLabelName) + 1;

    if(nFrame - 1 >= 0)
    {
        pTarget->jumpToFrame(nFrame - 1);
        pTarget->SetIsPlaying(false);
    }
}

// Handles the With opcode.
void    AptActionInterpreter::_FunctionAptActionWith(AptActionInterpreter * const pInterpreter, LocalContextT * const pLocalContext)
{
    _TONEXTALIGNED(pLocalContext->pInstruction);
    const AptAction_With *pData = (AptAction_With *)pLocalContext->pInstruction;
    pLocalContext->pInstruction += sizeof(AptAction_With);

    AptValue *  pWithValue = pInterpreter->stackAt(0);
    if (pWithValue->isUndefined())
    {
        pLocalContext->pCurWith = NULL;
        pLocalContext->pInstruction = pData->pEnd;
    }
    else
    {
        AptValue *pWith;
        valueToObject(pLocalContext->pCurrentContext, NULL, pWithValue, &pWith);
        APT_ASSERT(pWith);
        APT_ASSERT(!pLocalContext->pCurWith);
        {
            pLocalContext->pRemoveWithAt = pData->pEnd;
            pLocalContext->pCurWith = pWith;
            APT_INC(pLocalContext->pCurWith);
        }
    }
    pInterpreter->stackPop();
}

// Handles the push opcode.
void    AptActionInterpreter::_FunctionAptActionPush(AptActionInterpreter * const pInterpreter, LocalContextT * const pLocalContext)
{
    _TONEXTALIGNED(pLocalContext->pInstruction);
    const AptAction_Push *pData = (AptAction_Push *)pLocalContext->pInstruction;
    pLocalContext->pInstruction += sizeof(AptAction_Push);

    for (int i = 0; i < pData->items.nItems; i++)
    {
        pInterpreter->stackPushIndirect(pData->items.apItems[i]);
    }
}

// Handles the GetUrl2 opcode.
void    AptActionInterpreter::_FunctionAptActionGetUrl2(AptActionInterpreter * const pInterpreter, LocalContextT * const pLocalContext)
{
    AptValue *pA = pInterpreter->stackAt(0);
    AptValue *pB = pInterpreter->stackAt(1);
    AptNativeString sAString;
    AptNativeString sBString;

    pB->toString(sBString);

    if (pInterpreter->isFSCommand(sBString.ConstRawPtr()))
    {
        pA->toString(sAString);
        pInterpreter->doFSCommand(sBString.ConstRawPtr(), sAString.ConstRawPtr());
    }
    else
    {
        int nLength = sBString.Size();
        AptNativeString sBuf = sBString;
        AptValue *pContext = NULL;

        // if it's an unload (empty) or the extension is .swf then load as an animation
        // TODO: Not sure how this is supposed to interact with loading Textures
        if (nLength == 0 || sBuf.EndWithIgnoreCase(".swf"))
        {
            pA->toString(sAString);

            // try to convert to a full path if possible
            AptValue *pVal = pInterpreter->getVariable(pLocalContext->pCurrentContext, pLocalContext->pCurWith, &sAString);
            if (pVal->isCIH())
            {
                getName(pVal->c_cih(), sAString);
            }

            // these are poped before because linker->load calls clearCIH that cleans the gpValueToRelease.
            pInterpreter->stackPop(2);
            GetTarget()->GetLinker()->Load(sBuf, sAString);
            return ;
        }
        else
        {
            // is the 2nd parameter a string of a class or an actual class?
            if (pA->isString())
            {
                pContext = pInterpreter->getVariable(pLocalContext->pCurrentContext, pLocalContext->pCurWith, pA->c_string()->GetInternalString(), true);
            }
            else
            {
                pContext = pA;
            }

            pInterpreter->loadVariables(pContext, pLocalContext->pCurWith, &sBString);
        }
    }

    pInterpreter->stackPop(2);
}

// Handles DefineFunction bytecode
//
// Changes were made to check if the defined function was previously created, if so, we want to
// use the old function rather than re-create it.
void    AptActionInterpreter::_FunctionAptActionDefineFunction(AptActionInterpreter * const pInterpreter, LocalContextT * const pLocalContext)
{
    _TONEXTALIGNED(pLocalContext->pInstruction);
    const AptAction_DefineFunction *pData = (AptAction_DefineFunction *)pLocalContext->pInstruction;
    pLocalContext->pInstruction += sizeof(AptAction_DefineFunction);
    pLocalContext->pInstruction += pData->nCodeSize;
    pData->constantPool = pInterpreter->constantPool;

    AptScriptFunction1 *pFuncDef;
    AptCIH *            pCIH = pLocalContext->pCurrentContext;

    pFuncDef = new AptScriptFunction1(pInterpreter->mpCurrentFunction,
                                      pData,
                                      // pParentAnimation,
                                      pCIH);

    if (pData->szName[0] == '\0')
    {
        pInterpreter->stackPush(pFuncDef);
    }
    else
    {
        AptNativeString strName(pData->szName);
        pInterpreter->setVariable(pLocalContext->pCurrentContext, pLocalContext->pCurWith, &strName, pFuncDef, true);
    }
}

// Implementation for action tag DefineFunction2
void    AptActionInterpreter::_FunctionAptActionDefineFunction2(AptActionInterpreter * const pInterpreter, LocalContextT * const pLocalContext)
{
    _TONEXTALIGNED(pLocalContext->pInstruction);
    const AptAction_DefineFunction2 *pData = (AptAction_DefineFunction2 *)pLocalContext->pInstruction;
    pLocalContext->pInstruction += sizeof(AptAction_DefineFunction2);
    pLocalContext->pInstruction += pData->nCodeSize;
    pData->constantPool = pInterpreter->constantPool;

    AptCIH *            pCIH      = pLocalContext->pCurrentContext;

    {
    }

    AptScriptFunction2 *pFuncDef = new AptScriptFunction2(pInterpreter->mpCurrentFunction,
                                                          pData,
                                                          // pParentAnimation,
                                                          pCIH);

    if (pData->szName[0] == '\0')
    {
        pInterpreter->stackPush(pFuncDef);
    }
    else
    {
        AptNativeString strName(pData->szName);
        pInterpreter->setVariable(pLocalContext->pCurrentContext, pLocalContext->pCurWith, &strName, pFuncDef, true);
    }
}

// Handles ActionIf (Opcode 0x9D)
//
// Branches if the value on the top of the stack evaluates to true.
void    AptActionInterpreter::_FunctionAptActionBranchIfTrue(AptActionInterpreter * const pInterpreter, LocalContextT * const pLocalContext)
{
    _TONEXTALIGNED(pLocalContext->pInstruction);
    const AptAction_BranchAddress *pData = (AptAction_BranchAddress *)pLocalContext->pInstruction;
    pLocalContext->pInstruction += sizeof(AptAction_BranchAddress);

    AptValue *pCondition = pInterpreter->stackAt(0);

    if ( pCondition->toBool() == true)
    {
        pLocalContext->pInstruction += pData->nTargetDelta;
    }

    pInterpreter->stackPop();

    if ((gpValuesToRelease->GetNumValues() != 0) && (pInterpreter->stack.GetSize() == 0))
    {
        //  There are some values to collect, we do it
        //  The same test is done internally but by doing that we avoid to call this function
        //  if not needed
        gpValuesToRelease->ReleaseValues();
    }
}

// Handles bytecode CallFrame
void    AptActionInterpreter::_FunctionAptActionCallFrame(AptActionInterpreter * const pInterpreter, LocalContextT * const pLocalContext)
{
    AptValue *pFrame = pInterpreter->stackAt(0);

    int nFrame = -1;
    if (pFrame->isString())
    {
        AptValue *      pLabelContext;
        AptNativeString sName;

        getContext(pLocalContext->pCurrentContext, pLocalContext->pCurWith, pFrame->c_string()->GetInternalString(), &pLabelContext, sName);
        nFrame = pLabelContext->c_cih()->GetCharacterInst()->GetCharacterConst()->sprite.movie.labelToFrame(&sName);
    }
    else if (pFrame->isInteger())
    {
        nFrame = pFrame->toInteger() - 1;  // Frame number is 0-based but the parameter is 1-based
    }
    else
    {
        APT_ASSERT(NOT_REACHED);
    }
    pInterpreter->stackPop();

    // run frames actions
    if (nFrame != -1)
    {
        pLocalContext->pCurrentContext->GetCharacterInst()->GetCharacterConst()->sprite.movie.runFrameActions(pLocalContext->pCurrentContext, nFrame);
    }
}

// Handles bytecode GotoFrame2
void    AptActionInterpreter::_FunctionAptActionGotoFrame2(AptActionInterpreter * const pInterpreter, LocalContextT * const pLocalContext)
{
    _TONEXTALIGNED(pLocalContext->pInstruction);
    const AptAction_GotoFrame2 *pData = (AptAction_GotoFrame2 *)pLocalContext->pInstruction;
    pLocalContext->pInstruction += sizeof(AptAction_GotoFrame2);
    AptValue *pFrame = pInterpreter->stackAt(0);
    AptCIH *pCIH = NULL;

    // Added support to use the current With (target) if it is out there.
    if(pLocalContext->pCurWith && pLocalContext->pCurWith->isCIH())
    {
        pCIH = pLocalContext->pCurWith->c_cih();
    }
    else if(pLocalContext->pCurrentContext->isCIH() )
    {
        pCIH = pLocalContext->pCurrentContext->c_cih();
    }

    int nFrame = -1;
    if (pFrame->isString())
    {
        AptValue *      pLabelContext;
        AptNativeString sName;

        getContext(pLocalContext->pCurrentContext, pLocalContext->pCurWith, pFrame->c_string()->GetInternalString(), &pLabelContext, sName);
        if (pLabelContext->isCIH() && pLabelContext->c_cih()->IsSpriteInstBase())
        {
            nFrame = pLabelContext->c_cih()->GetSpriteInstBase()->GetCharacterConst()->sprite.movie.labelToFrame(&sName);
        }
    }
    else if (pFrame->isInteger())
    {
        nFrame = pFrame->toInteger() - 1;  // Frame number is 0 based but the parameter is 1 based
    }

    // Ignore action if invalid frame
    if (nFrame != -1 && pCIH)
    {
        pCIH->jumpToFrame(nFrame);
        pCIH->SetIsPlaying(pData->bPlay != 0);
    }
    pInterpreter->stackPop();
}

// Handles BranchAlways bytecode
void    AptActionInterpreter::_FunctionAptActionBranchAlways(AptActionInterpreter * const pInterpreter, LocalContextT * const pLocalContext)
{
    _TONEXTALIGNED(pLocalContext->pInstruction);
    const AptAction_BranchAddress *pData = (AptAction_BranchAddress *)pLocalContext->pInstruction;
    pLocalContext->pInstruction += sizeof(AptAction_BranchAddress);

    pLocalContext->pInstruction += pData->nTargetDelta;

    if ((gpValuesToRelease->GetNumValues() != 0) && (pInterpreter->stack.GetSize() == 0))
    {
        //  There are some values to collect, we do it
        //  The same test is done internally but by doing that we avoid to call this function
        //  if not needed
        gpValuesToRelease->ReleaseValues();
    }
}

// Handles PushThis bytecode
void    AptActionInterpreter::_FunctionAptActionPushThis(AptActionInterpreter * const pInterpreter, LocalContextT * const pLocalContext)
{
    AptString * pString = AptString::Create();
    pString->str = *StringPool::GetString(SC_this);
    pInterpreter->stackPush(pString);
}

// Handles PushGlobal bytecode
void    AptActionInterpreter::_FunctionAptActionPushGlobal(AptActionInterpreter * const pInterpreter, LocalContextT * const pLocalContext)
{
    AptString * pString = AptString::Create();
    pString->str = *StringPool::GetString(SC__global);
    pInterpreter->stackPush(pString);
}

// Handles push0 bytecode
void    AptActionInterpreter::_FunctionAptActionPush0(AptActionInterpreter * const pInterpreter, LocalContextT * const pLocalContext)
{
    pInterpreter->stackPush(AptInteger::Create(0));
}

// Handles push1 bytecode
void    AptActionInterpreter::_FunctionAptActionPush1(AptActionInterpreter * const pInterpreter, LocalContextT * const pLocalContext)
{
    pInterpreter->stackPush(AptInteger::Create(1));
}

// Handles PushTrue bytecode
void AptActionInterpreter::_FunctionAptActionPushTrue(AptActionInterpreter * const pInterpreter, LocalContextT * const pLocalContext)
{
    pInterpreter->stackPush(AptBoolean::Create(true));
}

// Handles PushFalse bytecode
void AptActionInterpreter::_FunctionAptActionPushFalse(AptActionInterpreter * const pInterpreter, LocalContextT * const pLocalContext)
{
    pInterpreter->stackPush(AptBoolean::Create(false));
}

// Handles PushNull bytecode
void AptActionInterpreter::_FunctionAptActionPushNULL(AptActionInterpreter * const pInterpreter, LocalContextT * const pLocalContext)
{
    pInterpreter->stackPush(gpUndefinedValue);
}

// Handles PushUndefined bytecode
void AptActionInterpreter::_FunctionAptActionPushUndefined(AptActionInterpreter * const pInterpreter, LocalContextT * const pLocalContext)
{
    pInterpreter->stackPush(gpUndefinedValue);
}

// This opcode marks the bytecodes up to the next trace, so that an interpreter can skip them. This one does not.
// It only removes the parameters of the call to AptTrace from the stack, which comes before the actual trace call.
void AptActionInterpreter::_FunctionAptActionTraceStart(AptActionInterpreter * const pInterpreter, LocalContextT * const pLocalContext)
{
    AptValue *pParams = pInterpreter->stackAt(0);
    pInterpreter->stackPop(1);
    if (pParams == gpGlobalGlobalObject)
    {
        // that means that the call was actually made _global.AptTrace(), in that case we first pop of _global
        // and then look for actual number of params for AptTrace(...)
        pParams = pInterpreter->stackAt(0);
        pInterpreter->stackPop(1);
    }
    if (pParams->isInteger())
    {
        int nParams = pParams->c_integer()->GetInt();
        pInterpreter->stackPop(nParams);
    }

    pLocalContext->pInstruction += 4;       // the offset behind the trace
}

// Handles CallFuncAndPop bytecode
void    AptActionInterpreter::_FunctionAptActionCallFuncAndPop(AptActionInterpreter * const pInterpreter, LocalContextT * const pLocalContext)
{
    _FunctionAptActionCallFunction(pInterpreter, pLocalContext);
    pInterpreter->stackPop();

    if ((gpValuesToRelease->GetNumValues() != 0) && (pInterpreter->stack.GetSize() == 0))
    {
        //  There are some values to collect, we do it
        //  The same test is done internally but by doing that we avoid to call this function
        //  if not needed
        gpValuesToRelease->ReleaseValues();
    }
}

// Handles CallFuncSetVar bytecode
void    AptActionInterpreter::_FunctionAptActionCallFuncSetVar(AptActionInterpreter * const pInterpreter, LocalContextT * const pLocalContext)
{
    _FunctionAptActionCallFunction(pInterpreter, pLocalContext);
    _FunctionAptActionSetVariable(pInterpreter, pLocalContext);

    if ((gpValuesToRelease->GetNumValues() != 0) && (pInterpreter->stack.GetSize() == 0))
    {
        //  There are some values to collect, we do it
        //  The same test is done internally but by doing that we avoid to call this function
        //  if not needed
        gpValuesToRelease->ReleaseValues();
    }
}

// Handles CallMethodPop bytecode
void    AptActionInterpreter::_FunctionAptActionCallMethodPop(AptActionInterpreter * const pInterpreter, LocalContextT * const pLocalContext)
{
    _FunctionAptActionCallMethod(pInterpreter, pLocalContext);
    pInterpreter->stackPop();

    if ((gpValuesToRelease->GetNumValues() != 0) && (pInterpreter->stack.GetSize() == 0))
    {
        //  There are some values to collect, we do it
        //  The same test is done internally but by doing that we avoid to call this function
        //  if not needed
        gpValuesToRelease->ReleaseValues();
    }
}

// Handles CallMethodSetVar bytecode
void    AptActionInterpreter::_FunctionAptActionCallMethodSetVar(AptActionInterpreter * const pInterpreter, LocalContextT * const pLocalContext)
{
    _FunctionAptActionCallMethod(pInterpreter, pLocalContext);
    _FunctionAptActionSetVariable(pInterpreter, pLocalContext);

    if ((gpValuesToRelease->GetNumValues() != 0) && (pInterpreter->stack.GetSize() == 0))
    {
        //  There are some values to collect, we do it
        //  The same test is done internally but by doing that we avoid to call this function
        //  if not needed
        gpValuesToRelease->ReleaseValues();
    }
}

// Handles PushThisVariable bytecode
void    AptActionInterpreter::_FunctionAptActionPushThisVariable(AptActionInterpreter * const pInterpreter, LocalContextT * const pLocalContext)
{
    AptValue *      pValue = pInterpreter->getVariable(pLocalContext->pCurrentContext, pLocalContext->pCurWith, StringPool::GetString(SC_this), true);
    pInterpreter->stackPush(pValue);
}

// Handles PushGlobalVariable bytecode
void    AptActionInterpreter::_FunctionAptActionPushGlobalVariable(AptActionInterpreter * const pInterpreter, LocalContextT * const pLocalContext)
{
    pInterpreter->stackPush(gpGlobalGlobalObject);
}

// Handles PushZeroSetVar bytecode
void    AptActionInterpreter::_FunctionAptActionPushZeroSetVar(AptActionInterpreter * const pInterpreter, LocalContextT * const pLocalContext)
{
    AptInteger *    pInteger = AptInteger::Create(0);
    pInterpreter->stackPush(pInteger);

    _FunctionAptActionSetVariable(pInterpreter, pLocalContext);
}

// Handles PushString bytecode
void    AptActionInterpreter::_FunctionAptActionPushString(AptActionInterpreter * const pInterpreter, LocalContextT * const pLocalContext)
{
    _TONEXTALIGNED(pLocalContext->pInstruction);
    const AptAction_PushString *pData = (AptAction_PushString *)pLocalContext->pInstruction;
    pLocalContext->pInstruction += sizeof(AptAction_PushString);

        AptString * pString = AptString::Create();
        pString->str = pData->szStringToBePushed ;
        pInterpreter->stackPush(pString);
}

// Handles PushStringDictByte bytecode
void    AptActionInterpreter::_FunctionAptActionPushStringDictByte(AptActionInterpreter * const pInterpreter, LocalContextT * const pLocalContext)
{
    unsigned char   uDictionary = *pLocalContext->pInstruction++;
    AptValue *      pValue = pInterpreter->constantPool.apItems[uDictionary];
    pInterpreter->stackPush(pValue);
}

// Handles PushStringDictWord bytecode
void    AptActionInterpreter::_FunctionAptActionPushStringDictWord(AptActionInterpreter * const pInterpreter, LocalContextT * const pLocalContext)
{
    const uint8_t *  pI = pLocalContext->pInstruction;

    union
    {
        uint16_t    uDictionary;
        struct
        {
            char    c0;
            char    c1;
        }   S;
    }   Var;

    Var.S.c0 = *pI++;
    Var.S.c1 = *pI++;
    pLocalContext->pInstruction = pI;
    AptValue *      pValue = pInterpreter->constantPool.apItems[Var.uDictionary];
    pInterpreter->stackPush(pValue);
}

// Handles PushStringGetVar bytecode
void    AptActionInterpreter::_FunctionAptActionPushStringGetVar(AptActionInterpreter * const pInterpreter, LocalContextT * const pLocalContext)
{
    _TONEXTALIGNED(pLocalContext->pInstruction);
    const AptAction_PushString *pData = (AptAction_PushString *)pLocalContext->pInstruction;
    pLocalContext->pInstruction += sizeof(AptAction_PushString);

    gstrTempString = pData->szStringToBePushed ;

    AptValue *      pValue = pInterpreter->getVariable(pLocalContext->pCurrentContext, pLocalContext->pCurWith, &gstrTempString, true);
    pInterpreter->stackPush(pValue);
}

// Handles PushStringGetMember bytecode
void    AptActionInterpreter::_FunctionAptActionPushStringGetMember(AptActionInterpreter * const pInterpreter, LocalContextT * const pLocalContext)
{
    _TONEXTALIGNED(pLocalContext->pInstruction);
    const AptAction_PushString *pData = (AptAction_PushString *)pLocalContext->pInstruction;
    pLocalContext->pInstruction += sizeof(AptAction_PushString);

    AptString * pString = AptString::Create();
    pString->str = pData->szStringToBePushed ;
    pInterpreter->stackPush(pString);

    _FunctionAptActionGetMember(pInterpreter, pLocalContext);

    // pString->str.Clear();   //  We delete here the content of the string
                            //  So there is now only one reference of the string in memory (in gstrTempString)
                            //  So the allocated buffer stays always in memory
}

// Handles PushStringSetVar bytecode
void    AptActionInterpreter::_FunctionAptActionPushStringSetVar(AptActionInterpreter * const pInterpreter, LocalContextT * const pLocalContext)
{
    _TONEXTALIGNED(pLocalContext->pInstruction);
    const AptAction_PushString *pData = (AptAction_PushString *)pLocalContext->pInstruction;
    pLocalContext->pInstruction += sizeof(AptAction_PushString);

    AptString * pString = AptString::Create();
    pString->str = pData->szStringToBePushed ;
    pInterpreter->stackPush(pString);

    _FunctionAptActionSetVariable(pInterpreter, pLocalContext);

    // pString->str.Clear();   //  We delete here the content of the string
                            //  So there is now only one reference of the string in memory (in gstrTempString)
                            //  So the allocated buffer stays always in memory
}

// Handles PushStringSetMember bytecode
void    AptActionInterpreter::_FunctionAptActionPushStringSetMember(AptActionInterpreter * const pInterpreter, LocalContextT * const pLocalContext)
{
    _TONEXTALIGNED(pLocalContext->pInstruction);
    const AptAction_PushString *pData = (AptAction_PushString *)pLocalContext->pInstruction;
    pLocalContext->pInstruction += sizeof(AptAction_PushString);

    AptString * pString = AptString::Create();
    pString->str = pData->szStringToBePushed ;
    pInterpreter->stackPush(pString);

    _FunctionAptActionSetMember(pInterpreter, pLocalContext);

    // pString->str.Clear();   //  We delete here the content of the string
                            //  So there is now only one reference of the string in memory (in gstrTempString)
                            //  So the allocated buffer stays always in memory
}

// Handles StringDictByteGetVar bytecode
void    AptActionInterpreter::_FunctionAptActionStringDictByteGetVar(AptActionInterpreter * const pInterpreter, LocalContextT * const pLocalContext)
{
    unsigned char   uDictionary = *pLocalContext->pInstruction++;
    AptValue *      pString = pInterpreter->constantPool.apItems[uDictionary];

    AptValue *      pValue = pInterpreter->getVariable(pLocalContext->pCurrentContext, pLocalContext->pCurWith, pString->c_string()->GetInternalString(), true);
    pInterpreter->stackPush(pValue);
}

// Handles StringDictByteGetMember bytecode
void    AptActionInterpreter::_FunctionAptActionStringDictByteGetMember(AptActionInterpreter * const pInterpreter, LocalContextT * const pLocalContext)
{
    unsigned char   uDictionary = *pLocalContext->pInstruction++;
    AptValue *      pValue = pInterpreter->constantPool.apItems[uDictionary];
    pInterpreter->stackPush(pValue);
    _FunctionAptActionGetMember(pInterpreter, pLocalContext);
}

// Handles DictCallFuncPop bytecode
void    AptActionInterpreter::_FunctionAptActionDictCallFuncPop(AptActionInterpreter * const pInterpreter, LocalContextT * const pLocalContext)
{
    unsigned char   uDictionary = *pLocalContext->pInstruction;
    AptValue *      pValue = pInterpreter->constantPool.apItems[uDictionary];

    pInterpreter->stackPush(pValue);
    _FunctionAptActionCallFunction(pInterpreter, pLocalContext);
    pLocalContext->pInstruction++;
    pInterpreter->stackPop();

    if ((gpValuesToRelease->GetNumValues() != 0) && (pInterpreter->stack.GetSize() == 0))
    {
        //  There are some values to collect, we do it
        //  The same test is done internally but by doing that we avoid to call this function
        //  if not needed
        gpValuesToRelease->ReleaseValues();
    }
}

// Handles DictCallFuncSetVar bytecode
void    AptActionInterpreter::_FunctionAptActionDictCallFuncSetVar(AptActionInterpreter * const pInterpreter, LocalContextT * const pLocalContext)
{
    unsigned char   uDictionary = *pLocalContext->pInstruction;
    AptValue *      pValue = pInterpreter->constantPool.apItems[uDictionary];
    pInterpreter->stackPush(pValue);
    _FunctionAptActionCallFunction(pInterpreter, pLocalContext);
    pLocalContext->pInstruction++;
    _FunctionAptActionSetVariable(pInterpreter, pLocalContext);

    if ((gpValuesToRelease->GetNumValues() != 0) && (pInterpreter->stack.GetSize() == 0))
    {
        //  There are some values to collect, we do it
        //  The same test is done internally but by doing that we avoid to call this function
        //  if not needed
        gpValuesToRelease->ReleaseValues();
    }
}

// Handles DictCallMethodPop bytecode
void    AptActionInterpreter::_FunctionAptActionDictCallMethodPop(AptActionInterpreter * const pInterpreter, LocalContextT * const pLocalContext)
{
    unsigned char   uDictionary = *pLocalContext->pInstruction;
    AptValue *      pValue = pInterpreter->constantPool.apItems[uDictionary];
    pInterpreter->stackPush(pValue);
    _FunctionAptActionCallMethod(pInterpreter, pLocalContext);
    pLocalContext->pInstruction++;
    pInterpreter->stackPop();

    if ((gpValuesToRelease->GetNumValues() != 0) && (pInterpreter->stack.GetSize() == 0))
    {
        //  There are some values to collect, we do it
        //  The same test is done internally but by doing that we avoid to call this function
        //  if not needed
        gpValuesToRelease->ReleaseValues();
    }
}

// Handles DictCallMethodSetVar bytecode
void    AptActionInterpreter::_FunctionAptActionDictCallMethodSetVar(AptActionInterpreter * const pInterpreter, LocalContextT * const pLocalContext)
{
    unsigned char   uDictionary = *pLocalContext->pInstruction;
    AptValue *      pValue = pInterpreter->constantPool.apItems[uDictionary];
    pInterpreter->stackPush(pValue);
    _FunctionAptActionCallMethod(pInterpreter, pLocalContext);
    pLocalContext->pInstruction++;
    _FunctionAptActionSetVariable(pInterpreter, pLocalContext);

    if ((gpValuesToRelease->GetNumValues() != 0) && (pInterpreter->stack.GetSize() == 0))
    {
        //  There are some values to collect, we do it
        //  The same test is done internally but by doing that we avoid to call this function
        //  if not needed
        gpValuesToRelease->ReleaseValues();
    }
}

// Handles PushFloat bytecode
void    AptActionInterpreter::_FunctionAptActionPushFloat(AptActionInterpreter * const pInterpreter, LocalContextT * const pLocalContext)
{
    const uint8_t * pI = pLocalContext->pInstruction;

    union
    {
        float   fValue;
        struct
        {
            char    c0;
            char    c1;
            char    c2;
            char    c3;
        }   S;
    }   Var;

    Var.S.c0 = *pI++;
    Var.S.c1 = *pI++;
    Var.S.c2 = *pI++;
    Var.S.c3 = *pI++;
    pLocalContext->pInstruction = pI;

    pInterpreter->stackPush(AptFloat::Create(Var.fValue));
}

// Handles PushByte opcode
void    AptActionInterpreter::_FunctionAptActionPushByte(AptActionInterpreter * const pInterpreter, LocalContextT * const pLocalContext)
{
    signed char c = *pLocalContext->pInstruction++;
    pInterpreter->stackPush(AptInteger::Create(c));
}

// Handles PushWord opcode
void    AptActionInterpreter::_FunctionAptActionPushWord(AptActionInterpreter * const pInterpreter, LocalContextT * const pLocalContext)
{
    const uint8_t *  pI = pLocalContext->pInstruction;

    union
    {
        int16_t nValue;
        struct
        {
            unsigned char   c0;
            unsigned char   c1;
        }   S;
    }   Var;

    Var.S.c0 = *pI++;
    Var.S.c1 = *pI++;
    pLocalContext->pInstruction = pI;

    pInterpreter->stackPush(AptInteger::Create(Var.nValue));
}

// Handles PushWord bytecode
void    AptActionInterpreter::_FunctionAptActionPushDWord(AptActionInterpreter * const pInterpreter, LocalContextT * const pLocalContext)
{
    const uint8_t *  pI = pLocalContext->pInstruction;

    volatile union
    {
        int32_t nValue;
        struct
        {
            unsigned char   c0;
            unsigned char   c1;
            unsigned char   c2;
            unsigned char   c3;
        }   S;
    }   Var;

    // Warning I have had nightmares at previous jobs doing this with unions on GCC's optimizer.
    // I made the union volatile to prevent this from ruining other peoples weekends/holidays.
    // For those who want to the know what the problem I saw was: GCC optimizer does dependency checking
    // based on the pointer value, so Var.S.c0 modifications effect Var.S.nValue but Var.S.c1, c2,c3
    // are all at different memory locations, and thus can be after modified after any assignments to
    // Var.nValue... makeing this volatile should not pose any major performance problem but will prevent
    // any of those *crafty* optimizers from shifting the accesses around.
    Var.S.c0 = *pI++;
    Var.S.c1 = *pI++;
    Var.S.c2 = *pI++;
    Var.S.c3 = *pI++;
    pLocalContext->pInstruction = pI;

    pInterpreter->stackPush(AptInteger::Create(Var.nValue));
}

// Handles PushRegister bytecode
//
// push r:regnum opcode used to take 1 + 4 + 4 + alignment = probably max of 12 bytes just to push a register.
// And because Atack already separates out all the pushes, these 9 to 12 bytes can be saved.
// So created a new bytecode called pushregister - 0xb9 with 1 byte opcode + 1 byte register number = 2 bytes total length.
// This will have 3 benifits
// - save aout 20% on size of .Apt depending on how much heavy actionscript is and if there is lot of register usage,
// which is generally true for all AS 2.0 scripts/Flash 7 compiler.
// - saves time at time of loading SWF file in Apt (parsestream) as it does not have to create a new register and does not have to go thru Push bytecode.
// This can be a big time savings.
// - while executing the bytecode, it will be little faster as it does not have to do extra lookup from static RegisterArray.
void AptActionInterpreter::_FunctionAptActionPushRegister(AptActionInterpreter * const pInterpreter, LocalContextT * const pLocalContext)
{
    unsigned char cRegNum = *pLocalContext->pInstruction++;
    AptValue * pPushValue = AptScriptFunctionBase::GetRegisterValue((int) cRegNum);
    pInterpreter->stack.Push(pPushValue);
}

// Handles Optimized ActionIfNot (Opcode 0xB8)
//
// Branches if the value on the top of the stack evaluates to true.
//
// This is not part of the Flash Spec, This is an opcode added by the aTack optimizer.
void    AptActionInterpreter::_FunctionAptActionBranchIfFalse(AptActionInterpreter * const pInterpreter, LocalContextT * const pLocalContext)
{
    _TONEXTALIGNED(pLocalContext->pInstruction);
    AptAction_BranchAddress *pData = (AptAction_BranchAddress *)pLocalContext->pInstruction;
    pLocalContext->pInstruction += sizeof(AptAction_BranchAddress);

    AptValue *pCondition = pInterpreter->stackAt(0);

    if ( pCondition->toBool() == false)
    {
        pLocalContext->pInstruction += pData->nTargetDelta;
    }

    pInterpreter->stackPop();

    if ((gpValuesToRelease->GetNumValues() != 0) && (pInterpreter->stack.GetSize() == 0))
    {
        //  There are some values to collect, we do it
        //  The same test is done internally but by doing that we avoid to call this function
        //  if not needed
        gpValuesToRelease->ReleaseValues();
    }
}

// Implements the ActionScript extends keyword (SWF Opcode 0x69).
//
// ActionExtends creates an inheritance relationship between two classes, called the subclass and
// the superclass. SWF 7 adds ActionExtends to the file format in order to avoid spurious calls to
// the superclass constructor function (which would occur when inheritance was established under
// ActionScript 1.0).
//
// It does the following:
// 1 Pops the ScriptObject superclass constructor off the stack.
// 2 Pops the ScriptObject subclass constructor off the stack.
// 4 Sets the subclass.prototype.__proto__ property to the superclass prototype property.
// 5 Sets the subclass.prototype.SuperConstructor member to the superclass Object.
//
// These steps are the equivalent to the following ActionScript:
// Subclass.prototype = new Object();
// Subclass.prototype.__proto__ = Superclass.prototype;  // This is the class we are extending.
// Subclass.prototype.constructor = Superclass;      // This is the class we are implementing
//
// object.prototype       = Class we are implementing and it's implementation (shared by all who implement this class)
// object.__proto__       = Super class' implementation (shared by all who inherit the same super class)
// object.__constructor__ = Pointer to constructor function  (Not implemented in Apt).
// object.constructor     = Looks like a copy of __constructor__ (Not Implemented in Apt).
//
// Consider the following code:
//
// Prior to the existence of ActionExtends, this code would result in a spurious call to the
// super-constructor function Superclass. Now, ActionExtends is generated by the ActionScript
// compiler when the code class A extends B is encountered, to set up the inheritance
// relationship between A and B.
void    AptActionInterpreter::_FunctionAptActionExtends(AptActionInterpreter * const pInterpreter, LocalContextT * const pLocalContext)
{
    APT_ASSERT(pInterpreter->stack.GetSize() >= 2);
    AptValue *pSuperClass = pInterpreter->stackAt(0); // Step 1.
    AptValue *pSubClass   = pInterpreter->stackAt(1); // Step 2. This is the Class that extends the Super it should exist already.

    // Nothing to do if these are not Objects.
    if (pSuperClass->ContainsNativeHashVirtual() && pSubClass->isScriptFunction())
    {
        AptNativeHash * pSuperHash      = pSuperClass->GetNativeHashVirtual();
        AptNativeHash * pSubHash        = pSubClass->GetNativeHashVirtual();
        AptValue      * pSuperPrototype = pSuperHash->GetPrototype();
        AptValue      * pSubPrototype   = pSubHash->GetPrototype();

        if (!pSuperPrototype)
        {
            pSuperPrototype = new AptPrototype();
            pSuperHash->SetPrototype(pSuperPrototype);
        }
        if (!pSubPrototype)                                                                      // Step 4. Set Sub.protoype to a new Prototype if it does not have one already.
        {
            pSubPrototype = new AptPrototype();
            pSubHash->SetPrototype(pSubPrototype);
        }

        APT_ASSERT( pSubPrototype->isPrototype() && "Object Extending has invalid prototype object!");
        pSubPrototype->c_prototype()->SetSuperConstructor(pSuperClass);

        pSuperClass->SetHasClass(1);
        pSubClass->SetHasClass(1);

        pSubPrototype->GetNativeHashVirtual()->Set__Proto__(  pSuperPrototype);                 // Step 5. Set Sub.prototype.__proto__ to the super class prototype
    }
    else
    {
        APT_DEBUGPRINT(APT_DEBUG_MSG_WARNING_LVL, "--AptWarning-- Actionscript is attempting to use invalid objects in Extends Opcode.");
    }

    pInterpreter->stackPop(2);
}

// Checks different if the interface is an somehow inherited or implemented by the object
//
// Walks up the __proto__ chain to see if any prototypes match the compare object's prototype.
bool AptActionInterpreter::isObjectOfType(AptValue* pObject, AptValue* pInterface)
{
    bool      bIsOfType = false;

    // If we have an actionscript object, check it's prototype.
    if( pObject->ContainsNativeHashVirtual() && pInterface->ContainsNativeHashVirtual() )
    {
        AptValue * pFuncPrototype = pInterface->GetNativeHashVirtual()->GetPrototype();

        APT_ASSERT(pFuncPrototype->isPrototype());

        if( pObject->isCIH() )
        {
            // Look up the prototype Chain.
            AptValue *pProto = pObject->GetNativeHashVirtual()->Get__Proto__();
            while(pProto)
            {
                if( pProto == pFuncPrototype )
                {
                    bIsOfType = true;
                }

                pProto = pProto->GetNativeHashVirtual()->Get__Proto__();
            }
        }
        else
        {
            if(pObject->isObject())
            {
                if( ((AptObject*)pObject)->DoesImplementObject( pFuncPrototype ) )
                {
                    bIsOfType = true;
                }
            }
            else
            {
                AptValue *pProto = pObject->GetNativeHashVirtual()->Get__Proto__();

                while(pProto)
                {
                    if( pProto == pFuncPrototype )
                    {
                        bIsOfType = true;
                        return bIsOfType ;
                    }

                    if(pProto->ContainsNativeHashVirtual())
                    {
                        pProto = pProto->GetNativeHashVirtual()->Get__Proto__();
                    }
                    else
                    {
                        break;
                    }
                }
                bIsOfType = false;
            }
        }
    }
    // Else if it isn't an actionscript object or script function it is probably a native object,
    // just compare data types.
    else if( !pObject->isScriptFunction() && !pObject->isObject() &&
        pObject->getVtblIndex() == pInterface->getVtblIndex() )
    {
        bIsOfType = true;
    }

    return bIsOfType;
}

// Implements the ActionScript instanceof operator (SWF Opcode 0x54).
//
// This is a Boolean operator that indicates whether the left operand (typically an object)
// is an instance of the class represented by a constructor function passed as the right operand.
// Additionally, with SWF 7 or later, ActionInstanceOf also supports with interfaces. If the right
// operand constructor is a reference to an interface object, and the left operand implements this
// interface, ActionInstanceOf will accurately report that the left operand is an instance of the right
// operand.
//
// It does the following:
// 1 Pops constructor (super Object or interface) off of the stack.
// 2 Pops test object off of the stack.
// 3 Determines if test object is an instance of constructor object.
// 4 Pushes the return value (a Boolean) onto the stack.
void    AptActionInterpreter::_FunctionAptActionInstanceOf(AptActionInterpreter * const pInterpreter, LocalContextT * const pLocalContext)
{
    AptValue *pObject;
    AptValue *pInterface;
    bool      retVal;
    APT_ASSERT(pInterpreter->stack.GetSize() >= 2);

    if( pInterpreter->stack.GetSize() < 2)
    {
        APT_ASSERT(false && "[APT] Actionscript InstanceOf Op did not find enough parameters. Check Script code.");
        pInterpreter->stackPopAndPush(pInterpreter->stack.GetSize(), gpUndefinedValue);
        return;
    }

    pObject     = pInterpreter->stackAt(1);
    pInterface  = pInterpreter->stackAt(0);

    retVal      = isObjectOfType(pObject, pInterface);

    pInterpreter->stackPopAndPush(2,  AptBoolean::Create(retVal) );
}

// Implements the ActionScript cast operator (SWF Opcode 0x2B).
//
// This allows the casting from one data type to another. ActionCastOp pops an object off the stack
// and attempts to convert the object to an instance of the class or to the interface represented by
// the constructor function.
//
// It does the following:
// 1 Pops the ScriptObject to cast off the stack.
// 2 Pops the constructor function off the stack.
// 3 Determines if object is an instance of constructor (doing the same comparison as
// ActionInstanceOf).
// 4 If the object is an instance of constructor, the popped ScriptObject is pushed onto the stack. If
// the object is not an instance of constructor, a null value is pushed onto the stack.
void    AptActionInterpreter::_FunctionAptActionCastOp(AptActionInterpreter * const pInterpreter, LocalContextT * const pLocalContext)
{
    AptValue *pObject;
    AptValue *pInterface;

    if( pInterpreter->stack.GetSize() < 2)
    {
        APT_ASSERT(false && "[APT] Actionscript Cast Op did not find enough parameters. Check Script code.");
        pInterpreter->stackPopAndPush(pInterpreter->stack.GetSize(), gpUndefinedValue);
        return;
    }

    pObject    = pInterpreter->stackAt(0);
    pInterface = pInterpreter->stackAt(1);

    if( isObjectOfType(pObject, pInterface) )
    {
        pInterpreter->stackPopAndPush(2, pObject);
    }
    else
    {
        pInterpreter->stackPop(2);
        pInterpreter->stackPushNoInc(gpUndefinedValue);
    }
}

// Implements the ActionScript implements keyword (SWF Opcode 0x2C).
//
// The ActionImplementsOp action specifies the interfaces a class implements, for use by ActionCastOp.
// ActionImplementsOp can also specify the interfaces an interface implements, as interfaces can
// extend other interfaces.
//
// It does the following:
// 1 Pops constructor function off the stack. The constructor function represents the class that will
// implement the interfaces. The constructor function must have a prototype property.
// 2 Pops the count of implemented interfaces off the stack.
// 3 For each interface count, pops a constructor function off of the stack. The constructor function
// represents an interface.
// 4 Sets the constructor functions list of interfaces to the array collected in the previous step, and
// sets the count of interfaces to the count popped in step 2.
void    AptActionInterpreter::_FunctionAptActionImplementsOp(AptActionInterpreter * const pInterpreter, LocalContextT * const pLocalContext)
{
    AptValue  *pObject = NULL;
    int        nInterfaces;
    AptValue  *pTemp;
    AptNativeString sTemp;

    APT_ASSERT(pInterpreter->stack.GetSize() > 2);

    {
        pObject= pInterpreter->stackAt(0);
        pTemp  = pInterpreter->stackAt(1);
        nInterfaces = pTemp->toInteger();
    }

    if(!pObject->isFunction())
    {
        APT_FAIL("Implements Opcode attempting to mess with invalid object.");
        pInterpreter->stackPop(2+nInterfaces);
        return;
    }

    APT_ASSERT(nInterfaces > 0);

    AptArray *pA = new AptArray();
    int nInterfacesFound = 0;
    for(int i = 0; i < nInterfaces; i++)
    {
        pTemp= pInterpreter->stackAt(i+2);
        // if undefined value if pushed on stack then basically SWF compiler is not able to find interface definition at time of publishing
        // the class. But in Flash it just continues to execute fine.
        APT_ASSERTM( pTemp != gpUndefinedValue, "One of the interface definitions was not available at time of publishing class definition" );
        APT_ASSERT( pTemp->ContainsNativeHashVirtual() );

        if (pTemp != gpUndefinedValue && pTemp->ContainsNativeHashVirtual())
        {
            AptNativeHash * pNativeHash    = pTemp->GetNativeHashVirtual();
            AptValue      * pFuncPrototype = pNativeHash->GetPrototype();

            if(!pFuncPrototype)
            {
                pFuncPrototype = new AptPrototype();
                pNativeHash->SetPrototype(pFuncPrototype);
            }

            pA->set(nInterfacesFound, pFuncPrototype);
            nInterfacesFound++;
        }
    }
    if(pObject->GetNativeHashVirtual() != NULL)
    {
        AptObject *pObjectTemp = (AptObject *)pObject;
        pObjectTemp->SetImplementedObjects(pA, nInterfacesFound);
    }
    AptObject *pObjectTemp = (AptObject *)pObject;
    pObjectTemp->SetImplementedObjects(pA, nInterfacesFound);

    // The fact that this is based off of AptObject is Asserted earlier.
    pInterpreter->stackPop(2+nInterfaces);
}

// Implements the ActionScript try, catch and finally constructs (SWF Opcode 0x8F).
//
// Creates 3 action groups one is the main execution (the try block) one is executed if there is
// an exception thrown and one executes following the try block whether or not an exception is thrown.
//
// The try, catch and finally blocks do not use end tags to mark the end of their respective blocks.
// Instead, the length of a block is set by the TrySize, CatchSize and FinallySize values.
//
// See
void    AptActionInterpreter::_FunctionAptActionTry(AptActionInterpreter * const pInterpreter, LocalContextT * const pLocalContext)
{
    uint32_t nPreStackSize = pInterpreter->stack.GetSize();
    _TONEXTALIGNED(pLocalContext->pInstruction);
    const AptAction_TryCatchFinallyBlock * pTry = (AptAction_TryCatchFinallyBlock *)pLocalContext->pInstruction;

    pLocalContext->pInstruction += sizeof(AptAction_TryCatchFinallyBlock);

    pLocalContext->pInstruction += pTry->uTryCodeSize;
    pLocalContext->pInstruction += pTry->uCatchCodeSize;
    pLocalContext->pInstruction += pTry->uFinallyCodeSize;

    {
        pInterpreter->runStream( pTry->getTryBlockBase() , pLocalContext->pCurrentContext , pTry->uTryCodeSize, pLocalContext->pParentCharacter);
    }
    if ( pInterpreter->hasThrownValue() && pTry->hasCatchBlock() )
    {
        AptValue * pThrown = pInterpreter->getThrownValue();

        // Note that the objects do not need to be cleaned up. I have demonstrated that objects declared in try / catch / finally
        // blocks are all accessable outside the blocks... including the thrown object itself... crazy, but hey its Macromedia?
        if( pTry->putCaughtObjectInRegister() )
        {
            AptScriptFunctionBase::SetRegisterValue(pTry->uCaughtRegister,pThrown);  // This internally handles Reference counts.
        }
        else
        {
            AptNativeString strParam(pTry->szCaughtVarName);

            if(pInterpreter->mpCurrentFunction)
            {
            pInterpreter->mpCurrentFunction->SetInLocalScope( &strParam, pThrown);
        }
            else
            {
                pInterpreter->setVariable(pLocalContext->pCurrentContext, 0, &strParam, pThrown);
            }
        }

        pInterpreter->clearThrownValue();

        pInterpreter->runStream( pTry->getCatchBlockBase() , pLocalContext->pCurrentContext, pTry->uCatchCodeSize, pLocalContext->pParentCharacter);
    }
    if( pTry->hasFinallyBlock() )
    {
        // What if catch thew a new object, or the same object to another handler... Pass it on.
        AptValue * pThrown = pInterpreter->getThrownValue();
        if(pThrown)
        {
            APT_INC(pThrown);
            pInterpreter->clearThrownValue();
        }

        pInterpreter->runStream( pTry->getFinallyBlockBase() , pLocalContext->pCurrentContext, pTry->uFinallyCodeSize, pLocalContext->pParentCharacter);

        if(pThrown != NULL && pInterpreter->hasThrownValue() == false)
        {
            pInterpreter->throwValue(pThrown);
            APT_DEC(pThrown);
        }
    }

    uint32_t nPostStackSize = pInterpreter->stack.GetSize();
    if( nPostStackSize > nPreStackSize)
    {
        // We need clean up the stack if anything was left after the stack unwind.
        pInterpreter->stack.Pop(nPostStackSize - nPreStackSize);
    }

    APT_ASSERT((uint32_t)pInterpreter->stack.GetSize() == nPreStackSize);
}

// implements the ActionScript throw keyword (SWF bytecode 0x2A).
//
// ActionThrow is used to signal, or throw, an exceptional condition, which will be handled by the
// exception handlers declared with ActionTry. If any code within the try block throws an object,
// control passes to the catch block, if one exists, then to the finally block, if one exists.
// The finally block always executes, regardless of whether an error was thrown. If an exceptional
// condition occurs within a function and the function does not include a catch handler, the function
// and any caller functions are exited until a catch block is found (executing all finally handlers
// at all levels).
//
// The try, catch and finally blocks do not use end tags to mark the end of their respective blocks.
// ActionThrow pops the value to be thrown off the stack.
void    AptActionInterpreter::_FunctionAptActionThrow(AptActionInterpreter * const pInterpreter, LocalContextT * const pLocalContext)
{
    APT_ASSERT(pInterpreter->stack.GetSize() >= 1);

    pInterpreter->throwValue( pInterpreter->stackAt(0) );

    pInterpreter->stackPop();
}

// Gets the __proto__ of the given object's native hash.
//
// Called via _FunctionAptActionCallMethod.
AptValue* AptActionInterpreter::GetNextProto( AptValue* pObject )
{
    AptNativeHash* pNativeHash = pObject->GetNativeHashVirtual();
    if ( pNativeHash )
    {
        AptValue* pProto = pNativeHash->Get__Proto__();
        return pProto;
    }
    return NULL;
}

// Determines if the given object implements the given method.  Superclass implementations
// are not considered.
//
// Called via _FunctionAptActionCallMethod.
bool AptActionInterpreter::HasMethodImplementation( AptValue* pObject, const AptNativeString* psFunction )
{
    AptValue* pProto = NULL;
    AptValue* pMember = NULL;
    if ( pObject->isPrototype() )
    {
        pProto = pObject;
    }
    else if ( pObject->isCIH() || pObject->isObject() )
    {
        pProto = GetNextProto( pObject );
    }
    if ( pProto )
    {
        AptNativeHash* pNativeHash = pProto->GetNativeHashVirtual();
        if ( pNativeHash )
        {
            pMember = pNativeHash->Lookup(psFunction);
        }
    }
    return (pMember != NULL);
}

// Finds the __proto__ where the given method is implemented, in the given object's
// class hierarchy.  We start looking in the given object superclass, and iterate
// up its superclasses.
//
// Called via _FunctionAptActionCallMethod.
AptValue* AptActionInterpreter::FindSuperImplementor( AptValue* pObject, const AptNativeString* psFunction )
{
    AptValue* pProto = GetNextProto( pObject );
    while( pProto )
    {
        if ( HasMethodImplementation( pProto, psFunction ) )
        {
            return pProto;
        }
        pProto = GetNextProto( pProto );
    }
    return NULL;
}

// AptActionInterpreter::_FunctionAptActionBreakpoint
//
// Process AptActionBreakpoint instruction and execute the original
// instruction which is replaced by breakpoint.
void    AptActionInterpreter::_FunctionAptActionBreakpoint(AptActionInterpreter * const pInterpreter, LocalContextT * const pLocalContext)
{
}
