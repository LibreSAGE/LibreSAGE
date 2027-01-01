// (c) 2005 Electronic Arts Inc.

#include "_Apt.h"
#include "string/StringPool.h"
#include "Display/AptRenderingContext.h"
#include "AptFrameStack.h"
#include "AptGlobal.h"
#include "AptValue/AptValueVector.h"
#include "AptObject/AptStringObject.h"
#include "AptObject/AptDate.h"
#include "AptObject/AptMathObj.h"
#include "AptObject/AptKey.h"
#include "AptObject/AptLoadVars.h"
#include "AptObject/AptSound.h"
#include "AptObject/AptMouse.h"
#include "AptObject/AptError.h"
#include "AptObject/AptStage.h"
#include "AptObject/AptGlobalObject.h"
#include "AptObject/AptGlobalExtensionObject.h"
#include "MainInline.h"

static const int AptObject_target = 1;
static const int AptObjectthis = 2;
static const int AptObject_root = 3;
static const int AptObjectKey = 4;
static const int AptObjectMath = 5;
static const int AptObject_level0 = 6;
static const int AptObject_level1 = 7;
static const int AptObject_level2 = 8;
static const int AptObject_level3 = 9;
static const int AptObject_level4 = 10;
static const int AptObject_level5 = 11;
static const int AptObject_level6 = 12;
static const int AptObject_level7 = 13;
static const int AptObject_level8 = 14;
static const int AptObject_level9 = 15;
static const int AptObjectparent = 16;
static const int AptObjectextern = 17;
static const int AptObjectsuper = 18;
static const int AptObject_global = 19;
static const int AptObjectMouse = 20;
static const int AptObject_level10 = 21;
static const int AptObject_level11 = 22;
static const int AptObject_level12 = 23;
static const int AptObject_level13 = 24;
static const int AptObject_level14 = 25;
static const int AptObject_level15 = 26;
static const int AptObject_level16 = 27;
static const int AptObject_level17 = 28;
static const int AptObject_level18 = 29;
static const int AptObject_level19 = 30;
static const int AptObject_level20 = 31;
static const int AptObject_level21 = 32;
static const int AptObject_level22 = 33;
static const int AptObject_level23 = 34;
static const int AptObject_level24 = 35;
static const int AptObject_String  = 36;
static const int AptObject_Stage  = 37;

AptMatrix gIdentityMatrix;
AptCXForm gIdentityCXForm;
AptNativeFunction *gpCBsetInterval;
AptNativeFunction *gpCBclearInterval;
AptNativeFunction *gpCBisNaN;
AptNativeFunction *gpCBunescape;
AptNativeFunction *gpCBescape;
AptNativeFunction *gpCBboolean ;
AptNativeFunction *gpASSetPropFlags;

AptMathObj *    gpGlobalMathObject;
AptKey *        gpGlobalKeyObject;
AptMouse *      gpGlobalMouseObject;
AptNone *       gpUndefinedValue;
AptCIHNone*     gpUndefinedCIH;
AptExtern *     gpExternValue;
AptStage *      gpGlobalStageObject;
AptString *     gpGlobalStringObject;    // Global String Object Added for Flash Player 7 / AS 2.0 support.

AptRenderingContext *gpRenderingContext;
AptValue * gpGlobalObjectPrototype ;
AptValue * gpGlobalMovieclipPrototype ;

// This is required to keep the hash table of Object.registerClass() registration
// it first gets created in object.registerclass
AptNativeHash     * gpObjRegistrationHash ;
AptNativeFunction * gpObjRegistrationFunc ;

int gbLeaksInPool;

bool AptValue::sbSuspendRefcountDeletions = false;

void  (*AptValue::sReferenceRegistrationCb) (const AptValue * pFromRef, AptValue * &pToRef, const char * pReferenceName, int32_t bFlag)= NULL;

AptValue::AptValue(AptVirtualFunctionTable_Indices eType)
{
    setVtblIndex(eType);
    setRefCount(0);
    setIsDefined(1);
    setGCMark(false);
    setGCRoot(0);
    SetAllowDelayedDeletion(true);

    //  All the newly created values are flagged
    //  So they are automatically destroyed at the end of the frame
    //  if not used anymore
    // Extension objects and native functions should not be placed in the deferred vector
    if(eType == AptVFT_Prototype || eType == AptVFT_ScriptFunction1 || eType == AptVFT_ScriptFunction2 || eType == AptVFT_NativeFunction || eType == AptVFT_Extension || eType == AptVFT_ExternalFunction)
    {
        ClearReleaseAtEnd();
    }
    else
    {
        SetReleaseAtEnd();
        gpValuesToRelease->PushValue(this);
    }
    SetMaxRefCountHit(false);
}

// For CIH we use this constructor, so the pointer is not pushed on for defered release
AptValue::AptValue(AptVirtualFunctionTable_Indices eType, const CIH_ONLY eCIH)
{
    setVtblIndex(eType);
    setRefCount(0);
    setIsDefined(1);
    setGCMark(false);
    setGCRoot(0);
    SetAllowDelayedDeletion(false);

    SetMaxRefCountHit(false);
    ClearReleaseAtEnd();
}

// This tells Apt Value internals whether or not the object should be put on the deferred vector.
void         AptValue::SetAllowDelayedDeletion(bool bAllowed)
{
    mValueBitfield.mbAllowsDelayedDeletion = bAllowed ? 1 : 0;
}

// Sets the object's reference count
void AptValue::setRefCount(uint32_t n)
{
    if(n > MAX_REFCOUNT)
    {
        SetMaxRefCountHit(true);
        n = MAX_REFCOUNT;
    }

    mValueBitfield.mnReferenceCount = n;
}

// set the vtbl index (type) of the object
void AptValue::setVtblIndex(AptVirtualFunctionTable_Indices n)
{
    APT_ASSERT(n > AptVFT_xxx);
    APT_ASSERT(n < AptVFT_NumVFTs);
    mValueBitfield.meValueType = n;
}

// Set whether or not the object is defined
void AptValue::setIsDefined(bool bDefined)
{
    mValueBitfield.mbIsDefined = bDefined ? 1 : 0;
}

// Sets the GC mark value for the object
void AptValue::setGCMark(bool bMark)
{
    mValueBitfield.mbHasRegisterReferenceMark = bMark ? 1 : 0;
}

// Set the GC root counter for the object
void AptValue::setGCRoot(uint32_t nRoot)
{
    APT_ASSERT(nRoot <= MAX_GCROOT);
    mValueBitfield.mnGCRootCount = nRoot;
}
// increment the GC root counter for the object
void AptValue::incGCRoot()
{
    APT_ASSERT(mValueBitfield.mnGCRootCount < MAX_GCROOT);

    if( mValueBitfield.mnGCRootCount < MAX_GCROOT )
        mValueBitfield.mnGCRootCount++;
}

// decrement the GC root counter for the object
void AptValue::decGCRoot()
{
    APT_ASSERT(mValueBitfield.mnGCRootCount > 0);
    if( mValueBitfield.mnGCRootCount > 0)
        mValueBitfield.mnGCRootCount--;
}

void AptValue::SetReleaseAtEnd()
{
    mValueBitfield.mbIsInDeferredVector = 1;
}

void AptValue::ClearReleaseAtEnd()
{
    mValueBitfield.mbIsInDeferredVector = 0;
}

AptString *AptValue::c_string() const
{
    APT_ASSERT(isString());
    AptVirtualFunctionTable_Indices t = getVtblIndex();

    if(t == AptVFT_StringValue )
    {
        return (AptString *)this;
    }
    else
    {
        return ((AptStringObject*)this)->mpStringObject;
    }
}
// Converts the AptValue to an integer
//
// -Added bug fix 545 String Hex values not converting to numbers correctly
int AptValue::toInteger(void) const
{
    if (isUndefined())
    {
        return 0;
    }

    switch(getVtblIndex())
    {
        case AptVFT_StringObject:
        case AptVFT_StringValue:
        {
            AptString       *pString = c_string();
            AptNativeString *sBuf    = pString->GetInternalString();
            if(sBuf->Size() > 2 && sBuf->operator[](0) == '0' && sBuf->operator[](1) == 'x')
            {
                return strtol(sBuf->c_str(), NULL, 16);
            }
            return atoi(sBuf->c_str());
        }
        break;
        case AptVFT_Boolean:
        {
            return ((AptBoolean *)this)->GetBool();
        }
        break;
        case AptVFT_Integer:
        {
            return ((AptInteger *)this)->GetInt();
        }
        break;
        case AptVFT_Float:
        {
            float fVal = (((AptFloat *)this)->GetFloat());
            if (fVal >= (float)INT32_MAX)
            {
                return INT32_MAX;
            }
            // NaN becomes the same value as with the conversion of x86 processors.
            return (fVal >= (float)INT32_MIN) ? (int32_t)fVal : INT32_MIN;
        }
        break;
        default:
        {
            // Objects are "true" if they are defined (or in this case not undefined)
            return (this != gpUndefinedValue) ? 1 : 0;
        }
    }
}

// Converts the AptValue to a float.
float AptValue::toFloat(void) const
{
    if (isUndefined())
    {
        return 0.f;
    }

    switch(getVtblIndex())
    {
        case AptVFT_StringValue:
        case AptVFT_StringObject:
        {
            return (float)Apt_atoff( c_string()->GetInternalString()->c_str());
        }
        break;
        case AptVFT_Boolean:

        {
            return c_boolean()->GetBool()     ? 1.0f : 0.0f;
        }
        break;
        case AptVFT_Integer:

        {
            return (float) c_integer()->GetInt();
        }
        break;
        case AptVFT_Float:

        {
            return c_float()->GetFloat();
        }
        break;
        default:
        {
            // Objects are "true" if they are defined (or in this case not undefined)
            return (this != gpUndefinedValue) ? 1.0f : 0.0f;
        }
    }
}

// Converts the AptValue to a boolean. Note that This conversion is slightly different for
// Flash 7 Files.
bool AptValue::toBool(void) const
{
    switch(getVtblIndex())
    {
    case AptVFT_StringValue:
    case AptVFT_StringObject:
        {
            if(AptGetSwfVersion()>=7)
            {
                // Much simpler Conversion in Flash 7 thankfully.
                return !c_string()->str.IsEmpty() ;
            }
            else
            {
                // Must convert to Int or string in Flash 6 (which sux)
                // we first handle Hex numbers (must be integers), if not hex, we convert to a float.
                AptString       *pString = c_string();
                AptNativeString *sBuf    = pString->GetInternalString();
                if(sBuf->Size() > 2 && sBuf->operator[](0) == '0' && sBuf->operator[](1) == 'x')
                {
                    return strtol(sBuf->c_str(), NULL, 16) != 0;
                }
                else
                {
                    return Apt_atoff( c_string()->GetInternalString()->c_str()) != 0.0f;
                }
            }
        }
    case AptVFT_Boolean:
        {
            return c_boolean()->GetBool();
        }
    case AptVFT_Integer:
        {
            return c_integer()->GetInt() != 0;
        }
    case AptVFT_Float:
        {
            return c_float()->GetFloat() != 0.0f;
        }
    default:
        {
            // Objects are "true" if they are defined (or in this case not undefined)
            return (this != gpUndefinedValue);
        }
    }
}

void AptValue::toString(char *szBuf) const
{
    AptNativeString sBuf;
    toString(sBuf);
    strcpy(szBuf, sBuf.ConstRawPtr());
}

// Returns the string value of the AptValue
//
// -Added support for all AptVFT types.
void AptValue::toString(AptNativeString &sBuf) const
{
    if (isUndefined())
    {
        if(AptGetSwfVersion() >= 7)
        {
            sBuf = *StringPool::GetString(SC_Undefined);
        }
        else
        {
            sBuf.Clear();
        }
        return;
    }

    // XXX be careful that all the sprintfs below are able to fit here!
    char szTemp[128];

    switch(getVtblIndex())
    {
        case AptVFT_StringValue:
        case AptVFT_StringObject:
        {
            sBuf = *(c_string()->GetInternalString());
            break;
        }
        case AptVFT_Boolean :
        {
            if (((AptBoolean *)this)->GetBool())
            {
                sBuf = *StringPool::GetString(SC_true);
            }
            else
            {
                sBuf = *StringPool::GetString(SC_false);
            }
            break ;
        }
        case AptVFT_Integer :
        {
            sprintf(szTemp, "%d", ((AptInteger *)this)->GetInt());
            sBuf = szTemp;
            break;
        }
        case AptVFT_Float :
        {
            AptFloat *pF = (AptFloat *)this;
            if (fmod(pF->GetFloat(), 1.f) == 0.f)
            {
                sprintf(szTemp, "%d", (int)pF->GetFloat());
            }
            else
            {
                sprintf(szTemp, "%f", pF->GetFloat());
            }
            sBuf = szTemp;
            break;
        }
        case AptVFT_Array :
        {
            AptArray *pA = this->c_array();
            pA->toString(sBuf);
            break;
        }
        case AptVFT_Sound :
        {
            sBuf = "[sound]";
            break;
        }
        case AptVFT_NativeFunction :
        {
            sBuf = "[native function]";
            break;
        }
        case AptVFT_ScriptFunction1 :
        case AptVFT_ScriptFunction2 :
        case AptVFT_ScriptFunctionByteCodeBlock :
        {
            sBuf = "[function]";
            break;
        }
        case AptVFT_Global :
        case AptVFT_Math :
        case AptVFT_Key :
        case AptVFT_Object :
        case AptVFT_ScriptColour :
        case AptVFT_TextFormat :
        case AptVFT_Stage:
        case AptVFT_LoadVars:
        case AptVFT_Mouse:
        {
            sBuf = "[object Object]";
            break;
        }
        case AptVFT_Xml:
        case AptVFT_XmlAttributes:
        case AptVFT_XmlNode:
        {
            sBuf = "[object]";
            break;
        }
        case AptVFT_Prototype :
        {
            sBuf = "[object (prototype)]";
            break;
        }
        case AptVFT_Date :
        {
            AptDate *pA = this->c_date();
            pA->toString(sBuf);
            break;
        }
        case AptVFT_MovieClip :
        {
            sBuf = "[MovieClip]";
            break;
        }
        case AptVFT_Register:
        {
            sBuf = "[Register]";
            break;
        }
        case AptVFT_Lookup :
        {
            sBuf = "[Lookup]";
            break;
        }
        case AptVFT_Extern:
        {
            sBuf = "[Extern]";
            break;
        }
        case AptVFT_FrameStack :
        {
            sBuf = "[FrameStack]";
            break;
        }
        case AptVFT_Extension :
        {
            sBuf = "[Extension]";
            break;
        }
        case AptVFT_GlobalExtension :
        {
            sBuf = "[GlobalExtension]";
            break;
        }
        case AptVFT_Error: // Error Object Added for Flash Player 7 / AS 2.0 support.
        {
            AptError * pError = (AptError*)this;
            sBuf = pError->msMessage;
            break;
        }
        case AptVFT_CharacterInstHandle:
        {
            // Get NAme only works on These Types.
            AptCIH * pCIH = c_cih();
            if(pCIH->GetCharacterInst() == NULL)
                sBuf = pCIH->GetInstanceName();
            else if(pCIH->IsSpriteInstBase() || pCIH->IsButtonInst() || pCIH->IsDynamicTextInst() || pCIH->IsStaticTextInst() || pCIH->IsLevelInst())
                AptActionInterpreter::getName(c_cih(), sBuf);
            else if(pCIH->IsShapeInst())
                sBuf = "Shape Instance";
            else
                sBuf = "No Instance Name";
            break;
        }
        case AptVFT_ExternalFunction :
        {
            sBuf = "[external function]";
            break;
        }
        default:
        {
            sprintf(szTemp, "[Type=0x%X]", getVtblIndex());
            sBuf = szTemp;
            break;
        }
    }
}

void AptValue::dumpToString(AptNativeString & sBuf)
{
    AptNativeString string_value;
    AptNativeHash *pNativeHash = GetNativeHashVirtual();
    if(pNativeHash)
    {
        AptHashItem *pHashItem = pNativeHash->GetFirstItem();
        sBuf += "{";
        while (pHashItem != NULL)
        {
            sBuf += pHashItem->Key.c_str();
            sBuf += "=";

            pHashItem->mValue->toString(string_value);
            sBuf += string_value;

            pHashItem = pNativeHash->GetNextItem(pHashItem);
            if(pHashItem != NULL)
            {
                sBuf += ",";
            }
        }
        sBuf += "}";
    }
}

static AptValue *_constructorObject(AptValue *pThis, int nParams)
{
    return gpUndefinedValue;
}

// This is a global function that gets called when Object.registerClass is called.
static AptValue *_gObjRegistrationFunc(AptValue *pThis, int nParams)
{
    if (nParams != 2)
        return AptBoolean::Create(false) ;

    AptValue *pParam1 = gAptActionInterpreter.stackAt(0);
    // assuming that first parameter has to be a quoted string
    if (pParam1->getIsDefined() && pParam1->isString())
    {
        AptValue *pParam2 = gAptActionInterpreter.stackAt(1);
        if (pParam1->isUndefined())
            return AptBoolean::Create(false) ;

        if (!gpObjRegistrationHash)
        {
            // first create gpObjRegistrationHash
            gpObjRegistrationHash = new AptNativeHash(APT_OBJECTHASHSIZE);
        }
        if (pParam2->isNone())
        {
            // unregister the class - so remove the entry from hash
            gpObjRegistrationHash->Unset(pParam1->c_string()->GetInternalString()) ;
        }
        else
        {
            gpObjRegistrationHash->Set(pParam1->c_string()->GetInternalString(), pParam2) ;
        }
        return AptBoolean::Create(true) ;
    }
    return AptBoolean::Create(false) ;
}

AptPrototype * gpObjectPrototype = NULL; // Prototype of "Object", Cached to prevent constant lookups.
AptPrototype * gpFunctionPrototype = NULL; // Prototype of "Function", Cached to prevent constant lookups.

// Helper for _constructBuiltInObjects
AptValue * _constructBuiltInObject(StringCode sc, AptValue * proto=NULL)
{
    const AptNativeString *pName = StringPool::GetString(sc);
    AptPrototype *pPrototype = new AptPrototype();
    pPrototype->setGCRoot(1);

    AptValue * pBuiltIn = new AptNativeFunction(_constructorObject);
    pBuiltIn->GetNativeHashVirtual()->SetPrototype(pPrototype);
    if (proto)
    {
        pBuiltIn->GetNativeHashVirtual()->Set__Proto__(proto);
    }
    pBuiltIn->setGCRoot(1);
    gpGlobalGlobalObject->Set(pName, pBuiltIn);

    return pBuiltIn;
}

// Builds the native functions for all of the build in actionscript types
static void _constructBuiltInObjects(void)
{
    //  Clean the vector for temporary construction
    gpValuesToRelease->ReleaseValues();

    // create prototype objects for all these builtin object
    // also point their __proto__ properties to Object.prototype
    // XXX - there might be need to set __proto__ property of all newly created prototypes
    // to Object.prototype.

    AptValue *pObject = _constructBuiltInObject(SC_Object);
    gpGlobalObjectPrototype = gpObjectPrototype = static_cast<AptPrototype*>(pObject->GetNativeHashVirtual()->GetPrototype());
    _constructBuiltInObject(SC_Array, gpObjectPrototype);
    _constructBuiltInObject(SC_Sound, gpObjectPrototype);
    _constructBuiltInObject(SC_Color, gpObjectPrototype);
    _constructBuiltInObject(SC_Date, gpObjectPrototype);
    _constructBuiltInObject(SC_TextFormat, gpObjectPrototype);
    pObject = _constructBuiltInObject(SC_MovieClip, gpObjectPrototype);
    gpGlobalMovieclipPrototype = static_cast<AptPrototype*>(pObject->GetNativeHashVirtual()->GetPrototype());
    _constructBuiltInObject(SC_XML, gpObjectPrototype);
    _constructBuiltInObject(SC_LoadVars, gpObjectPrototype);
    _constructBuiltInObject(SC_Error, gpObjectPrototype);
    _constructBuiltInObject(SC_String, gpObjectPrototype);

    AptValue * pFunction = _constructBuiltInObject(SC_Function);
    gpFunctionPrototype = static_cast<AptPrototype*>(pFunction->GetNativeHashVirtual()->GetPrototype());
    gpFunctionPrototype->GetNativeHashVirtual()->Set__Proto__(gpObjectPrototype); // Functions ARE objects.  (String and others above probably should be doing this!)
    pFunction->GetNativeHashVirtual()->Set__Proto__(gpFunctionPrototype); // in Flash, Function.__proto__ == Function.prototype  this is not true of other built-in classes like String.

    // XXX how above objects get deleted? - get deleted when gpGlobalGlobalObject gets deleted.

    // also create basic native functions of Object class.
    // this function cannot be declared with NATIVE macro because AptNativeFunction is derived from
    // AptObject and then it becomes recursive.
    // So for functions of 'Object' class define them globally and return pointer to those functions
    // from objectMemberLookup
    gpObjRegistrationFunc = new AptNativeFunction(_gObjRegistrationFunc);
    gpObjRegistrationFunc->setGCRoot(1);
    APT_INC(gpObjRegistrationFunc) ;

    //  Clean the vector for temporary construction
    gpValuesToRelease->ReleaseValues();
}

// Sets up the Apt Value global landscape.
void AptValueInitialize(void)
{
    APT_ASSERT(AptVFT_NumVFTs <= 0x003f && "Number of VFT indexes must be expanded to fit the number of types");

    gpUndefinedValue = new AptNone();

    AptBoolean::Initialize();
    AptLookup::Initialize() ;
    AptRegister::Initialize() ;

    AptCharacterHelper::Initialize();

    gpUndefinedCIH = new AptCIHNone();
    gpUndefinedCIH->SetInstanceName( "EmptyCIH" );

    gpRenderingContext = new AptRenderingContext();

    gpExternValue = new AptExtern();

    gpGlobalMathObject = new AptMathObj;
    APT_INC(gpGlobalMathObject);
    gpGlobalKeyObject = new AptKey;
    APT_INC(gpGlobalKeyObject);
    gpGlobalMouseObject = new AptMouse;
    APT_INC(gpGlobalMouseObject);

    gpGlobalStageObject = new AptStage;
    APT_INC(gpGlobalStageObject);

    gpGlobalGlobalObject = new AptGlobal;
    APT_INC(gpGlobalGlobalObject);

    gpGlobalExtensionObject = new AptGlobalExtensionObject;
    APT_INC(gpGlobalExtensionObject);

    gpGlobalStringObject = AptString::Create();
    gpGlobalStringObject->setGCRoot(1);
    APT_INC(gpGlobalStringObject); // Prevent Deletion!

    gpObjRegistrationHash = NULL ;      // this is initialized only if object.registerclass gets called.

    _constructBuiltInObjects();

    AptColorHelperScale& vColorMul4 = gIdentityCXForm.scale;
    AptColorHelperTranslate& vColorAdd4 = gIdentityCXForm.translate;

    vColorMul4.SetValuef(AptColorHelper::Red, 255.f);
    vColorMul4.SetValuef(AptColorHelper::Green, 255.f );
    vColorMul4.SetValuef(AptColorHelper::Blue, 255.f );
    vColorMul4.SetValuef(AptColorHelper::Alpha, 255.f );
    vColorAdd4.SetValuef(AptColorHelper::Red, 0.f);
    vColorAdd4.SetValuef(AptColorHelper::Green, 0.f);
    vColorAdd4.SetValuef(AptColorHelper::Blue, 0.f);
    vColorAdd4.SetValuef(AptColorHelper::Alpha, 0.f);

    gIdentityMatrix.a = 1.f;
    gIdentityMatrix.b = 0.f;
    gIdentityMatrix.c = 0.f;
    gIdentityMatrix.d = 1.f;
    gIdentityMatrix.tx = 0.f;
    gIdentityMatrix.ty = 0.f;

    // set/clear interval
    // SetInterval, ClearInterval, isNan, unescape, escape, Boolean, AssetPropFlags are now reference counted

    gpCBsetInterval = new AptNativeFunction(AptActionInterpreter::cbCallMethod_setInterval);
    gpCBsetInterval->setGCRoot(1);
    APT_INC(gpCBsetInterval);
    gpCBclearInterval = new AptNativeFunction(AptActionInterpreter::cbCallMethod_clearInterval);
    gpCBclearInterval->setGCRoot(1);
    APT_INC(gpCBclearInterval);
    gpCBisNaN = new AptNativeFunction(AptActionInterpreter::cbCallMethod_isNaN);
    gpCBisNaN->setGCRoot(1);
    APT_INC(gpCBisNaN);
    gpCBunescape = new AptNativeFunction(AptActionInterpreter::cbCallMethod_unescape);
    gpCBunescape->setGCRoot(1);
    APT_INC(gpCBunescape);
    gpCBescape = new AptNativeFunction(AptActionInterpreter::cbCallMethod_escape);
    gpCBescape->setGCRoot(1);
    APT_INC(gpCBescape);
    gpCBboolean = new AptNativeFunction(AptActionInterpreter::cbCallMethod_boolean);
    gpCBboolean->setGCRoot(1);
    APT_INC(gpCBboolean);
    gpASSetPropFlags = new AptNativeFunction(AptActionInterpreter::cbCallMethod_ASSetPropFlags);
    gpASSetPropFlags->setGCRoot(1);
    APT_INC(gpASSetPropFlags);

    //  Clean the vector for temporary construction
    gpValuesToRelease->ReleaseValues();
}

// Undoes what was done in init.
//
// Releases all memory and sets everything up so that the next call to init will succeed.
void AptValueShutdown(int bQuiet)
{
    if (gpObjRegistrationHash)
    {
        gpObjRegistrationHash->DestroyGCPointers();
        delete gpObjRegistrationHash;
        gpObjRegistrationHash = NULL ;
    }

    gpGlobalExtensionObject->DestroyGCPointers();
    APT_DEC(gpGlobalExtensionObject);
    gpGlobalExtensionObject = NULL;
    gpGlobalGlobalObject->DestroyGCPointers();
    APT_DEC(gpGlobalGlobalObject);
    gpGlobalGlobalObject = NULL;
    // Always force delete GlobalObject first, and then destroy pointers for global Math etc object
    // This mirrors the AptValueInitialize() sequence

    gpGlobalMathObject->DestroyGCPointers();
    APT_DEC(gpGlobalMathObject);
    gpGlobalMathObject = NULL;
    gpGlobalKeyObject->DestroyGCPointers();
    APT_DEC(gpGlobalKeyObject);
    gpGlobalKeyObject = NULL;
    gpGlobalMouseObject->DestroyGCPointers();
    APT_DEC(gpGlobalMouseObject);
    gpGlobalMouseObject = NULL;

    gpGlobalStageObject->DestroyGCPointers();
    APT_DEC(gpGlobalStageObject);
    gpGlobalStageObject = NULL;

    gpGlobalStringObject->DestroyGCPointers();
    APT_DEC(gpGlobalStringObject);
    gpGlobalStringObject = NULL;
    delete  gpRenderingContext;

    gpCBsetInterval->DestroyGCPointers();
    APT_DEC(gpCBsetInterval);
    gpCBsetInterval = NULL;
    gpCBclearInterval->DestroyGCPointers();
    APT_DEC(gpCBclearInterval);
    gpCBclearInterval = NULL;
    gpCBisNaN->DestroyGCPointers();
    APT_DEC(gpCBisNaN);
    gpCBisNaN = NULL;
    gpCBunescape->DestroyGCPointers();
    APT_DEC(gpCBunescape);
    gpCBunescape = NULL;
    gpCBescape->DestroyGCPointers();
    APT_DEC(gpCBescape);
    gpCBescape = NULL;
    gpCBboolean->DestroyGCPointers();
    APT_DEC(gpCBboolean);
    gpCBboolean = NULL ;
    gpASSetPropFlags->DestroyGCPointers();
    APT_DEC(gpASSetPropFlags);
    gpASSetPropFlags = NULL;

    gpObjRegistrationFunc->DestroyGCPointers();
    APT_DEC(gpObjRegistrationFunc);
    gpObjRegistrationFunc = NULL;

}

void AptValueShutdownRemaining()
{
    gpUndefinedValue->ForceDelete();
    AptBoolean::Shutdown();
    AptLookup::Shutdown() ;
    AptRegister::Shutdown() ;
    AptCharacterHelper::Shutdown();
    gpExternValue->ForceDelete();
}

// This function encodes all the properties of a given AptValue into a AptNativeString object.
// All these values are concatenated by & character
// This gets called from LoadVar object also from customControl render case for AptCIH::render.
AptNativeString AptValue::urlEncode()
{
    AptNativeString sProperties ;
    if (!this->getIsDefined())
    {
        return sProperties ;
    }

    AptNativeHash *pObjHash = GetNativeHashVirtual();
    if (!pObjHash)
        return sProperties ;

    AptNativeString sValueBuf;

    for (AptHashItem *pInitItem = pObjHash->GetFirstItem(); pInitItem; pInitItem = pObjHash->GetNextItem(pInitItem))
    {
        // TODO: theoretically, on every hash key there's supposed to be a DontEnum/DontDelete flag; we don't have that so hardcode some dontenum's here..
        if( (pInitItem->Key.EqualNoCase(*StringPool::GetString(SC___proto__))) ||
            (pInitItem->Key.EqualNoCase(*StringPool::GetString(SC_prototype))) )
        {
            continue;
        }

        pInitItem->mValue->toString(sValueBuf) ;
        sProperties += pInitItem->Key;
        sProperties += "=" ;
        sProperties += sValueBuf ;
        sProperties += "&" ;
    }
    sProperties.EndWithRemove("&");

    return sProperties ;
}

// URL encodes custom render properties.
//
// Parses the property list for the AptValue object and filters out anything that is not a custom
// render property.  These are identified by the fact they start with an '_' and are not "_type"
// and not a function
AptNativeString AptValue::urlEncodeCustomRender()
{
    AptNativeString sProperties ;
    if (!this->getIsDefined())
    {
        return sProperties ;
    }

    AptNativeHash *pObjHash = GetNativeHashVirtual();
    if (!pObjHash)
        return sProperties ;

    AptNativeString sValueBuf;

    for (AptHashItem *pInitItem = pObjHash->GetFirstItem(); pInitItem; pInitItem = pObjHash->GetNextItem(pInitItem))
    {
        AptNativeString strKey = pInitItem->Key;
        if (strKey[0] == '_')
        {
            const char *    pStrBuffer = strKey.c_str() + 1;
            if (strcmp(pStrBuffer, "_proto__") == 0)
            {
                continue;
            }
            if (strcmp(pStrBuffer, "type") == 0)
            {
                continue;
            }

            AptValue *  pValue = pInitItem->mValue;
            if (!pValue->isNativeFunction() && !pValue->isExternalFunction())
            {
                pValue->toString(sValueBuf);
                sProperties += strKey;
                sProperties += "=";
                sProperties += sValueBuf;
                sProperties += "&";
            }
        }
    }
    sProperties.EndWithRemove("&");
    return sProperties ;
}

// Looks for the string name to see if it is a global keyword.
AptValue *AptValue::findChild(const AptNativeString * pName, AptValue * pWith)
{
    AptValue *pCur = pWith ? pWith : this;

    // The names of the built-in objects win over members with the same name.
    int gperfIndex = gpGlobalGlobalObject->GetGperfIndex(pName);

    {
    if (gperfIndex >= 0)
    {
        switch(gperfIndex)
        {
            case AptObjectthis:
            {
                // added hack for super.
                AptValue * pValue = gAptActionInterpreter.thisStack.top();
                // now check if pValue is actually a any of the super of 'this' if not then return pValue
                AptValue * pThis = this ;
                if (pValue == pThis)
                    return pThis ;

                if(gAptActionInterpreter.withStack.size() > 0 && !gAptActionInterpreter.withStack.top()->isUndefined())
                {
                    AptValue *pWithStkTop = gAptActionInterpreter.withStack.top();
                    APT_ASSERT(pWithStkTop != NULL);
                    APT_ASSERT(pWithStkTop->ContainsNativeHashVirtual());

                    if(pValue == pWithStkTop)
                    {
                        return pValue;
                    }

                    AptNativeHash *pNativeHash = pWithStkTop->GetNativeHashVirtual();
                        AptValue *pTempValue;

                        while(pNativeHash)
                        {
                            pTempValue = pNativeHash->Get__Proto__();
                            if(pTempValue)
                            {
                                if(pTempValue == pValue)
                                {
                                    // This case is true, then we found that pObject is in the class hierarchy of pInterpreter->withStack.top()!!!
                                return pWithStkTop;
                                }
                                pNativeHash = pTempValue->GetNativeHashVirtual();
                            }
                            else
                            {
                                break;
                            }
                        }
                }

                AptNativeHash *pNativeHash = pThis->GetNativeHashVirtual();
                while(pNativeHash)
                {
                    AptValue *pValue1 = pNativeHash->Get__Proto__();
                    if (pValue1)
                    {
                        if (pValue1 == pValue)
                            return this ;
                        else
                            pNativeHash = pValue1->GetNativeHashVirtual();
                    }
                    else
                        break ;
                }

                return gAptActionInterpreter.thisStack.top();
            }

            break;
            case AptObject_root:
            {
                AptCIH * pParentAnim = NULL;
                if (pCur->isCIH())
                {
                    pParentAnim = pCur->c_cih();
                }
                else
                {
                    if ( gAptActionInterpreter.mpCurrentFunction &&
                         gAptActionInterpreter.mpCurrentFunction->mpParentAnim &&
                         gAptActionInterpreter.mpCurrentFunction->mpParentAnim->isCIH() )
                    {
                        pParentAnim = gAptActionInterpreter.mpCurrentFunction->mpParentAnim;
                    }
                }

                if ( pParentAnim )
                {
                    // repeatedly set pParentAnim to its own display list parent,
                    // until we reach the root
                    while (pParentAnim->GetDisplayListParent())
                    {
                        pParentAnim = pParentAnim->GetDisplayListParent();
                    }
                    return pParentAnim;
                }
                return NULL;
            }

            break;
            case AptObject_global:
            {
                return gpGlobalGlobalObject;
            }

            break;
            case AptObjectKey:
            {
                // Note: this case could probably be moved into AptGlobal::Lookup().
                return gpGlobalKeyObject;
            }
            break;
            case AptObjectMouse:
            {
                return gpGlobalMouseObject;
            }
            break;
            case AptObjectMath:
            {
                // Note: this case could probably be moved into AptGlobal::Lookup().
                return gpGlobalMathObject;
            }

            break;
            case AptObject_String:
            {
                return gpGlobalStringObject;
            }

            break;
            case AptObject_Stage:
            {
                // Note: this case could probably be moved into AptGlobal::Lookup().
                   return gpGlobalStageObject;
            }

            case AptObjectextern:
            {
                return gpExternValue;
            }

            //  super fix - needs more testing
            break;
            case AptObjectsuper:
            {
                AptValue * pStackTop = gAptActionInterpreter.thisStack.top() ;

                if (pStackTop->ContainsNativeHashVirtual())
                {
                    AptNativeHash *pNativeHash = pStackTop->GetNativeHashVirtual();
                    AptValue *pValue = pNativeHash->Get__Proto__();
                    if (pValue)
                    {
                        if ((pStackTop != this) && !pStackTop->isCIH() && (pStackTop->isMCInParentChain()))
                        {
                            if((pStackTop->isObject() && pStackTop->c_object()->getInMainInst()))
                            {
                                pNativeHash = pValue->GetNativeHashVirtual();
                                if (pNativeHash)
                                {
                                    pValue = pNativeHash->Get__Proto__();
                                    if (pValue)
                                    {
                                        return pValue;
                                    }
                                }
                            }
                            return pValue ;
                        }
                        else if(pStackTop->isPrototype())
                        {
                            return pValue;
                        }

                        // This Hacks a problem with AS 2.0 objects where this would call every other
                        // super constructor. This is here because of how the constructors run in Apt which is
                        // in and of itself hacky. In any case this Hack just turns off the hack added for AS 1.0
                        // below that gets the __proto__'s __proto__ beucase that hack is not needed in AS 2.0 objexcts.
                        // Hopefully if we encapsulate these things in Apt 19 this won't be a problem any more.

                        if(pValue->isPrototype() && pValue->c_prototype()->GetSuperConstructor())
                        {
                            if ((gAptActionInterpreter.withStack.size() > 0) && (gAptActionInterpreter.withStack.top() == pStackTop))
                            {
                                if (pStackTop->isCIH())
                                {
                                    if (!pStackTop->c_cih()->IsInCtor())    // gets set thru AptCIH::AssociateInstToClass
                                    {
                                        return (pValue->GetNativeHashVirtual()->Get__Proto__()) ;
                                    }
                                }
                                else if (pStackTop->isObject())
                                {
                                    if (pStackTop->GetHasClass())
                                    {
                                        return (pValue->GetNativeHashVirtual()->Get__Proto__()) ;
                                    }
                                }
                            }
                            return pValue ;
                        }
                        else
                        {
                            pNativeHash = pValue->GetNativeHashVirtual();
                            if (pNativeHash)
                            {
                                pValue = pNativeHash->Get__Proto__();
                                if (pValue)
                                {
                                    return pValue;
                                }
                            }
                        }
                    }
                }
                return gpUndefinedValue;
            }

            break;
            case AptObjectparent:
            {
                if (pCur->isCIH())
                {
                    return pCur->c_cih()->GetDisplayListParent();
                }
            }

            break;
            case AptObject_target:
            {
                return NULL;
            }
            case AptObject_level0:
            case AptObject_level1:
            case AptObject_level2:
            case AptObject_level3:
            case AptObject_level4:
            case AptObject_level5:
            case AptObject_level6:
            case AptObject_level7:
            case AptObject_level8:
            case AptObject_level9:
            case AptObject_level10:
            case AptObject_level11:
            case AptObject_level12:
            case AptObject_level13:
            case AptObject_level14:
            case AptObject_level15:
            case AptObject_level16:
            case AptObject_level17:
            case AptObject_level18:
            case AptObject_level19:
            case AptObject_level20:
            case AptObject_level21:
            case AptObject_level22:
            case AptObject_level23:
            case AptObject_level24:
            {
                int32_t nLevel = static_cast<int32_t>(atoi(pName->c_str() + 6));

                return _AptGetAnimationAtLevel(nLevel);
            }
            break ;

            case AptGlobal::setIntervalIdx:
            case AptGlobal::clearIntervalIdx:
            {
                return gpGlobalGlobalObject->Lookup(gperfIndex);
            }

            default:
                APT_ASSERT(NOT_REACHED);
            break;
        }
        return NULL;
    }
    else
    {
        if (pCur->isUndefined())
        {
            return NULL;
        }
        else
        {
            AptNativeHash *pNativeHash = pCur->GetNativeHashVirtual();

            // Fixed instance where we would not be able to access certain members, i.e. we needed to chain.
            if(pNativeHash == NULL && (pCur->isCIH() && pCur->c_cih()->IsButtonInst()))
            {
                pNativeHash = pCur->c_cih()->GetNativeHash();      // buttons now have a hash
            }

            while (pNativeHash)
            {
                AptValue *pRet = pNativeHash->Lookup(pName);
                if (pRet) return pRet;
                AptValue *pProto = pNativeHash->Get__Proto__();
                if (pProto)
                {
                    pNativeHash = pProto->GetNativeHashVirtual();
                }
                else
                {
                    break;
                }
            }

            AptValue *pRet = gpGlobalExtensionObject->Lookup(pName);
            if (pRet == NULL && this != pWith)
            {
                pRet = gpGlobalGlobalObject->Lookup(pName);
            }
            return pRet;
        }
    }}
}

// checks if MovieClip.prototype is in hierarchy chain
int AptValue::isMCInParentChain() const
{
    // pcurr might not be used
    int iRet = 0 ;

    // these can be made global ready to use variables to optimize here.
    AptValue *pPrototypeMovieClip = gpGlobalMovieclipPrototype;

    AptValue *pPrototypeObject = gpGlobalObjectPrototype;

    if (this == pPrototypeMovieClip)
        return 1 ;
    AptNativeHash *pNativeHash = ((AptValue *)this)->GetNativeHashVirtual();
    while(pNativeHash)
    {
        AptValue *pValue = pNativeHash->Get__Proto__();
        if (pValue)
        {
            if (pValue == pPrototypeMovieClip)
                return 1 ;
            else if (pValue == pPrototypeObject)
                return 0 ;

            pNativeHash = pValue->GetNativeHashVirtual();
        }
        else
            break ;
    }
    return iRet ;
}

// Returns true if this object is capable of being the type of a dynamic scriptObject.
bool AptValue::CanCreateScriptObject() const
{
    switch(getVtblIndex())
    {
    case AptVFT_Object:
    case AptVFT_NativeFunction:
    case AptVFT_ScriptFunction1:
    case AptVFT_ScriptFunction2:
    case AptVFT_StringValue:
    case AptVFT_StringObject:
    case AptVFT_Sound:
    case AptVFT_Array:
    case AptVFT_Date:
    case AptVFT_TextFormat:
    case AptVFT_ScriptColour:
    case AptVFT_MovieClip:
    case AptVFT_Xml:
    case AptVFT_LoadVars:
    case AptVFT_ExternalFunction:
    case AptVFT_Error:
        return true;
    default:
        return false;
    }
}

// This increments the reference counter.
//
// There are a variety of switches you can turn on to track certain things, look at the function body
// to see what is there. Note that there are parameters if APT_INC_DEC_MESSAGES is defined, but all of
// the parameters are automatically generated, so you really don't need to worry about them.

void    AptValue::AddRef()
{

    IncrementAptValue();
}

// Takes care of atomically incrementing an apt value
int32_t AptValue::IncrementAptValue()
{
    uint32_t n = getRefCount() + 1;
    if(n > MAX_REFCOUNT)
    {
        SetMaxRefCountHit(true);
        n = MAX_REFCOUNT;
    }
    mValueBitfield.mnReferenceCount = n;
    return n;
}

// Takes care of atomically incrementing an apt value
int32_t AptValue::DecrementAptValue()
{
    uint32_t n = getRefCount() - 1;
    mValueBitfield.mnReferenceCount = n;
    return n;
}

// This decrements the ref count on the AptValue.
//
// If it reaches zero then depending on current capacity of deferred vector
// it is either deleted right away or pushed in to deferred vector. If sbSuspendRefcountDeletions is
// true it won't actually delete any garbage collected objects (this is used mainly by the garbage
// collector.
    void    AptValue::Release()
{
    if (GetMaxRefCountHit()) // don't try to release if the max ref count was hit, we just don't know how many references there were
        return;

    int32_t nRefCount = DecrementAptValue();

    APT_ASSERT(nRefCount + 1 > 0);

    if(nRefCount==0)
    {
        _ForceDeleteIfNecessary();
    }
}

// I moved some of the functionality of AptValue::Release() that doesn't usually get hit into this
// helper function, which allows the compiler to avoid a Load-Hit-Store on the Link Register in the
// majority of cases... Which itself is caused by virtual functions IsGarBageCollected() and ForceDelete()
void AptValue::_ForceDeleteIfNecessary()
    {
    if (sbSuspendRefcountDeletions==false || IsGarbageCollected() == false)
        {
        if((!GetMaxRefCountHit()) && GetAllowDelayedDeletion())
        {
            //  There is a chance we want to delete this object at the end of the frame
            if (IsReleaseAtEnd() == false)
            {
                // here we check first if the vector is full otherwise just delete it right away.
                if (!gpValuesToRelease->IsVectorFull())
                {
                    //  Flag not already set, we set the flag
                    //  So we will try to delete this instane at the end of the frame
                    SetReleaseAtEnd();
                    gpValuesToRelease->PushValue(this);
                }
                else
                {
                    this->ForceDelete();
                }
            }
        }
        else
        {
            ForceDelete();
        }
    }
}

// Returns the native hash of this object
AptNativeHash * AptValueWithHash::GetNativeHashVirtual()
{
    return  (&mNativeHash);
}

// Returns the native hash of this object
bool            AptValueWithHash::ContainsNativeHashVirtual() const
{
    return  (true);
}

// This calls our parent version and then tells the native hash to register it's.
void            AptValueWithHash::RegisterReferences()
{

    // Right now This function is not defined up the inheritance tree.
    // So we aren't calling it. if at some point in time the function is implementes at the
    // base class level we need to uncomment this line.
    // AptValueGC::RegisterReferences();

    mNativeHash.RegisterReferences(this);
    return;
}

// This calls our parent version and then tells the native hash to destroy it's.
void            AptValueWithHash::DestroyGCPointers()
{
    // Go up the Chain.
    AptValueGC::DestroyGCPointers();

    // Now now what we need to do.
    mNativeHash.DestroyGCPointers();
}

bool        AptExtern::objectMemberSet(AptValue * const pContext, const AptNativeString * const pName, AptValue * const pValue)
{
    AptNativeString sBuf;
    pValue->toString(sBuf);
    gAptFuncs.pfnSetExternVariable(pName->c_str(), sBuf);
    return  (true);
}

// Helper functions for more efficient string handling
const AptNativeString *AptValue::Get_ToString(AptNativeString &sPotentialBuffer)
{
    const AptNativeString *pStr = &sPotentialBuffer;
    if (isString())
        pStr = c_string()->GetInternalString();
    else
        toString(sPotentialBuffer);
    return pStr;
}

// Helper functions for more efficient string handling
void AptValue::Append_ToString(AptNativeString &sString) const
{
    if (isString())
        sString += *(c_string()->GetInternalString());
    else if (sString.IsEmpty())
        toString(sString);
    else
    {
        AptNativeString sAppend;
        toString(sAppend);
        sString += sAppend;
    }
}

// The inline functions of AptValue.h are only defined inside of the library. This makes MSVC emit
// them, so that the game can call them.
#if defined(_MSC_VER)
namespace AVOIDLINKERROR
{
    typedef AptInteger*(AptValue::* P1)()const;
    P1 p1 = &AptValue::c_integer;

    typedef AptFloat*(AptValue::* P2)()const;
    P2 p2 = &AptValue::c_float;

    typedef AptBoolean*(AptValue::* P3)()const;
    P3 p3 = &AptValue::c_boolean;

    typedef AptObject*(AptValue::* P4)()const;
    P4 p4 = &AptValue::c_object;

    typedef bool (AptBoolean::* P5)()const;
    P5 p5 = &AptBoolean::GetBool;
}
#endif
