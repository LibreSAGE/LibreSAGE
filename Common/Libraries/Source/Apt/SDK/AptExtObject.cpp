// (c) 2004 Electronic Arts Inc.

#include "_Apt.h"
#include "MainInline.h"
#include "AptExtObject.h"

void * AptExtObject::operator new(size_t size)
{
    AptExtObject * retValue = 0;
    retValue = (AptExtObject *) APT_GC_NEW( size );
    retValue->mnObjectSize = static_cast<uint32_t>(size); // Fill this in here. It should be safe.
    return retValue;
}

// Sets a function pointer by name in the extension object.  This is used by the
// APTEXT_FUNCTION_INIT macro to register the user's AptNativeFunction in the extension
// object's hash table.
void AptExtObject::SetFunction(const char *pKey, AptNativeFunction *pFunction)
{
    AptNativeString pTmpStr(pKey);
    mpNativeHash->Set(&pTmpStr, (AptValue *)pFunction);
}

// Constructs an AptExtObject with the specified initial hash table size.  The hash table
// <i>can</i> grow as necessary, but it is recommended that you initialize it to the
// expected number of elements it will contain.  At the very least, it should be set to
// the number of C++ functions belonging to the object.
//
// We explicitly do NOT initialize mnObjectSize, it was initialized in the new operator!
AptExtObject::AptExtObject(const int32_t iNumMembers)
 :  AptValueGC(AptVFT_Extension)
{
    APT_ASSERT(mnObjectSize != 0x00000000);
    APT_ASSERT(mnObjectSize != 0xcdcdcdcd); // Dogma initializes allocated memory to cd's.
                                            // This assert typically will fire if AptExtObject is using
                                            // multiple inheritance (bad) or if an AptExtObject Based
                                            // class defines it's own new delete operators (also bad).
                                            // Feel free to contact the Apt team for clarification on this.

    mpNativeHash = new AptNativeHash(iNumMembers);

    // don't let Ext objects be placed on the deferred vector. Not sure what thread they are deleted in.
    SetAllowDelayedDeletion(false);
}

// Destructs the extension object and its hash table.
AptExtObject::~AptExtObject()
{
    delete mpNativeHash;
}

// Looks up a variable in the extension object's hash table
AptValue *AptExtObject::objectMemberLookup(AptValue * const pContext, const AptNativeString * const pName) const
{
    AptValue *pVal = (mpNativeHash->Lookup(pName));
    return pVal;
}

// Sets a variable in the extension object's hash table if it does not already exist.
bool AptExtObject::objectMemberSet(AptValue * const pContext, const AptNativeString * const pName, AptValue * const pValue)
{
    mpNativeHash->SetIfNotExists(pName, pValue);
    return true;
}

// Returns the native hash of this object
AptNativeHash * AptExtObject::GetNativeHashVirtual()
{
    return  (mpNativeHash);
}

// Returns the native hash of this object
bool            AptExtObject::ContainsNativeHashVirtual() const
{
    return  (true);
}

// This calls our parent version and then tells the native hash to register it's.
void            AptExtObject::RegisterReferences()
{
    // Right now This function is not defined up the inheritance tree.
    // So we aren't calling it. if at some point in time the function is implementes at the
    // base class level we need to uncomment this line.
    // AptValueGC::RegisterReferences();

    mpNativeHash->RegisterReferences(this);
}

// This calls our parent version and then tells the native hash to destroy it's.
void            AptExtObject::DestroyGCPointers()
{
    // Go up the Chain.
    AptValueGC::DestroyGCPointers();

    // Now now what we need to do.
    mpNativeHash->DestroyGCPointers();
}

AptValue *              AptExtObject::Lookup( const AptNativeString * const pKey) const
{
    AptValue *pVal = mpNativeHash->Lookup(pKey);
    return pVal;
}

void                    AptExtObject::Set(const AptNativeString * const pKey, AptValue * const pValue)
{
    mpNativeHash->SetIfNotExists(pKey, pValue);
}

// Apt C++ extension functions get two parameters passed to them.  pThis and nParams.  pThis
// is the function's context, which is usually the AptExtObject containing the function.
// nParams is the number of parameters passed to the function when it is called.  GetParam will
// return an AptValue pointer to the parameter at index iParam.
//
// GetParam retrieves the parameters from the Apt interpreter's stack.  If you call GetParam
// with an invalid index (one greater than nParams), you will get back invalid pointers
// and your code may crash.
AptValue *AptExtObject::GetParam(const int32_t iParam)
{
    APT_ASSERT(iParam >= 0);
    // Undefined is a valid parameter
    return (gAptActionInterpreter.stackAt(iParam));
}

AptValue *AptExtObject::GetUndefinedValue(void)
{
    return (gpUndefinedValue);
}

AptValue *AptExtObject::CreateNewAptObject(void)
{
    return (new AptObject(AptVFT_Object));
}

AptValue *AptExtObject::CreateNewAptObject(const int32_t iHashSize)
{
    return (new AptObject(AptVFT_Object, iHashSize));
}

// This is used by the APTEXT_FUNCTION_INIT macro to register the user's AptNativeFunction
// in the extension object's hash table.
AptNativeFunction *AptExtObject::CreateNewAptFunction(AptExtFunctionPtr pAptExtFnc)
{
    return (new AptNativeFunction((AptNativeFunctionPointer)pAptExtFnc));
}

// Looks up a variable in the specified context, and returns a pointer to that
// object if it is found, or NULL.  The variable can be any AptValue object.
AptValue *AptExtObject::GetVariable(AptValue *pContext, const AptNativeString * const pVariable)
{
    AptValue *pValue = gAptActionInterpreter.getVariable(pContext, NULL, pVariable, true, false, true);
    if (pValue && pValue->getIsDefined())
    {
        return pValue;
    }
    return NULL;
}

// Sets a variable in the specified context, and returns success or failure.
bool AptExtObject::SetVariable(AptValue *pContext, const AptNativeString * const pName, AptValue * const pValue)
{
    return (gAptActionInterpreter.setVariable(pContext, NULL, pName, pValue, true, false, true));
}
