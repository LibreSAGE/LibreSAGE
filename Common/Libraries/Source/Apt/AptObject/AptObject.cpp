// (c) 2004 Electronic Arts Inc.

// Implements AptObject methods.

#include "_Apt.h"
#include "AptObject/AptObject.h"
#include "MainInline.h"

// Enumerator. Gets the number of elements stored in the hash table.
unsigned int AptValueWithHash::GetNumAptValues()
{
    unsigned int uNumKeys = 0;

    for (AptHashItem *pInitItem = mNativeHash.GetFirstItem(); pInitItem; pInitItem = mNativeHash.GetNextItem(pInitItem))
    {
        uNumKeys++;
    }

    return uNumKeys;
}

// Enumerator. Gets the value of keyIndex element in the hash table.
const AptValue* AptValueWithHash::GetKeyValuePair(unsigned int uKeyIndex, AptNativeString& keyName)
{
    APT_ASSERT(uKeyIndex < GetNumAptValues());

    unsigned int uCurrentIndex = 0;
    const AptValue* pAptValue = NULL;
    keyName = "";

    for (AptHashItem *pInitItem = mNativeHash.GetFirstItem(); pInitItem; pInitItem = mNativeHash.GetNextItem(pInitItem))
    {
        if(uKeyIndex == uCurrentIndex)
        {
            keyName = pInitItem->Key;
            pAptValue = pInitItem->mValue;
            break;
        }
        uCurrentIndex++;
    }

    return pAptValue;
}

// class-specific operator new
void *AptPrototype::operator new(size_t size)
{
    return APT_GC_NEW(size);
}

// class-specific operator delete
void AptPrototype::operator delete(void *p, size_t size)
{
    AptValueGC::VerifyAptValueGC();
    APT_GC_DELETE(p, size);
}

// Cleans up all references.
void AptPrototype::DestroyGCPointers()
{
    APT_DECSAFE(mp__constructor__);
    mp__constructor__ = NULL;
    AptValueWithHash::DestroyGCPointers();
}

// registers all references.
void AptPrototype::RegisterReferences()
{

    AptValueWithHash::RegisterReferences();

    APT_REGISTER_REFERENCE_SAFE( mp__constructor__ , "SuperConstructor", APT_REFREG_IS_APTVALUE);
    return;
}

// $feature396 - (MCB) - Overloaded objectMemberSet to handle setting the super constructor
AptValue *  AptPrototype::objectMemberLookup(AptValue * const pContext, const AptNativeString * const pName) const
{
    if(pName->Equal("__constructor__"))
    {
        return GetSuperConstructor();
    }
    else
    {
        return AptValueWithHash::objectMemberLookup(pContext,pName);
    }
}

// $feature396 - (MCB) - Overloaded objectMemberSet to handle setting the super constructor
bool        AptPrototype::objectMemberSet(AptValue * const pContext, const AptNativeString * const pName, AptValue * const pValue)
{
    if(pName->Equal("__constructor__"))
    {
        SetSuperConstructor(pValue);
        return(true);
    }
    else
    {
        return AptValueWithHash::objectMemberSet(pContext, pName, pValue);
    }
}

// Sets a new Super Constructor
void AptPrototype::SetSuperConstructor(AptValue * pNewSuperConstructor )
{
    AptValue * pOldSuperConstructor = mp__constructor__;
    mp__constructor__ = pNewSuperConstructor;

    APT_INCSAFE(pNewSuperConstructor);
    APT_DECSAFE(pOldSuperConstructor);
}

// class-specific operator new
void *AptObject::operator new(size_t size)
{
    return APT_GC_NEW(size);
}

// class-specific operator delete
void AptObject::operator delete(void *p, size_t size)
{
    AptValueGC::VerifyAptValueGC();
    APT_GC_DELETE(p, size);
}

// Returns the AptValue for the context and the member name.
AptValue *    AptObject::objectMemberLookup(AptValue * const pContext, const AptNativeString * const pName) const
{
    if (*pName == "registerClass")
    {
        return gpObjRegistrationFunc ;
    }
    return 0;
}

// Register all references.
void  AptObject::RegisterReferences()
{

    AptValueWithHash::RegisterReferences();

    return;
}

// Cleans up all references (in preparation for object deletion)
void    AptObject::DestroyGCPointers()
{
    AptValueWithHash::DestroyGCPointers();
    return;
}

// This sets the currently implemented interface of this object
void AptObject::SetImplementedObjects(AptArray *paImplementedObjects, int nNumObjects)
{
    AptNativeString sTmp("__INTERFACEs__");
    mNativeHash.Set(&sTmp, paImplementedObjects);
    mnImplementedObjects  = nNumObjects;
}

// Gets a list of the objects this implements.
//
// The returned array should not be held onto for any length of time.
AptArray* AptObject::GetImplementedObjects(int * nOutNumObjects) const
{
    *nOutNumObjects = mnImplementedObjects;
    if(mnImplementedObjects > 0)
    {
        AptNativeString sTmp("__INTERFACES__");
        return mNativeHash.Lookup(&sTmp)->c_array();
    }
    else
    {
        return NULL;
    }
}

// looks through the list of implemented objects and returns true if the passed Object is found.
bool AptObject::DoesImplementObject(AptValue * pPrototype) const
{
    AptValue *pProto = mNativeHash.Get__Proto__();

    while(pProto)
    {
        if( pProto == pPrototype )
        {
            return true;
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

    if(mnImplementedObjects > 0)
    {
        AptNativeString sTmp("__INTERFACES__");
        AptArray *pTmp = mNativeHash.Lookup(&sTmp)->c_array();
        APT_ASSERT(pTmp != NULL);
        for(uint32_t i = 0; i < mnImplementedObjects; i++)
        {
            if(pTmp->GetAt(i) == pPrototype)
            {
                return true;
            }
        }
    }

    return false;
}

// Makes a deep copy of the object. It actually creates new AptValues inside this object
//
// This function will go through the hashtable of the object and make a copy of each and
// every key-value pair into new object
//
// Key strings will not be copied, only reference count will be incremented.
AptObject * AptObject::Clone(bool bRecursive)   const
{
    AptObject * pNewObject = new AptObject(AptVFT_Object);

    APT_ASSERT(pNewObject);

    // copy internal members
    pNewObject->SetHasClass(this->GetHasClass());
    pNewObject->setInMainInst(this->getInMainInst());

    // have to cast this pointer to AptObject * even though AptObject is derived from AptValueWithHash because function is defined as const
    AptNativeHash *pObjHash = ((AptObject *)this)->GetNativeHashVirtual();
    AptNativeHash *pNewObjHash = pNewObject->GetNativeHashVirtual();

    // copy proto and prototypes
    pNewObjHash->Set__Proto__(pObjHash->Get__Proto__());
    pNewObjHash->SetPrototype(pObjHash->GetPrototype());

    for (AptHashItem *pInitItem = pObjHash->GetFirstItem(); pInitItem; pInitItem = pObjHash->GetNextItem(pInitItem))
    {
        // Right now we only make a copy of int, float, bool, string.
        // $TODO - We need to refactor this.  Each subclass of AptObject (such as AptArray) and probably AptNativeHash could have
        //         its own implementation of Clone. We shouldn't be checking the type in a big list, we could just call pObj->Clone().

        AptValue * pOldValue = pInitItem->mValue;
        if (pOldValue->isInteger())
        {
            pNewObjHash->Set(&pInitItem->Key, AptInteger::Create(pOldValue->c_integer()->GetInt()));
        }
        else if (pOldValue->isFloat())
        {
            pNewObjHash->Set(&pInitItem->Key, AptFloat::Create(pOldValue->c_float()->GetFloat()));
        }
        else if (pOldValue->isBoolean())
        {
            pNewObjHash->Set(&pInitItem->Key, AptBoolean::Create(pOldValue->c_boolean()->GetBool()));
        }
        else if (pOldValue->isString())
        {
            // We must copy the contents of the string instead of calling StringPool::GetFromPool. Otherwise
            // asserts will occur in StringPool::Teardown at shutdown. The reason for the assert isn't immediately clear.
            AptString* pNewString = AptString::Create(pOldValue->c_string()->GetInternalString()->c_str());
            pNewObjHash->Set(&pInitItem->Key, pNewString);
        }
        else if (pOldValue->isArray())
        {
            AptArray* pArray = pOldValue->c_array();
            AptArray* pNewArray = new AptArray;
            int32_t nLen = static_cast<int32_t>( pArray->length() );
            for ( int32_t i=0; i<nLen; ++i )
            {
                AptValue* pVal = pArray->GetAt(i);
                if ( bRecursive )
                {
                    if (pVal->isInteger())
                    {
                        pNewArray->set(i, AptInteger::Create(pVal->c_integer()->GetInt()));
                    }
                    else if (pVal->isFloat())
                    {
                        pNewArray->set(i, AptFloat::Create(pVal->c_float()->GetFloat()));
                    }
                    else
                    {
                        APT_ASSERT( false && "Cannot copy other AptValue types from AptArray" );
                    }
                }
                else
                {
                    pNewArray->set(i, pVal);
                }
            }
            pNewObjHash->Set(&pInitItem->Key, pNewArray);
        }
        else if (pOldValue == gpUndefinedValue)
        {
            pNewObjHash->Set(&pInitItem->Key, gpUndefinedValue);
        }
        else
        {
            APT_ASSERT(false && "Not supporting any other AptValue types for clone operation");
        }
    }
    return pNewObject;
}

