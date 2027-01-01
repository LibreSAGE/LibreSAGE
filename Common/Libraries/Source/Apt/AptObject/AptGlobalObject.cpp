// (c) 2004 Electronic Arts Inc.

#include "_Apt.h"
#include "AptObject/AptGlobalObject.h"
#include "AptObject/AptGlobalExtensionObject.h"
#include "MainInline.h"
#include "AptObjects.h"

AptGlobal *gpGlobalGlobalObject = NULL;

// objectMemberLookup - Looks up a global member
AptValue *AptGlobal::objectMemberLookup(AptValue * const pContext, const AptNativeString * const pName) const
{
    APT_ASSERT(this == gpGlobalGlobalObject);

    AptValue* pValue = NULL;

    // look up built-in global members before looking in hashtable
    Objects* pObjects = ObjectIndex::in_word_set(pName->c_str(), pName->Size());
    if ( pObjects )
    {
        pValue = Lookup( pObjects->nIndex );
    }

    if ( !pValue )
    {
        pValue = gpGlobalExtensionObject->Lookup(pName);

        if (pValue && (pValue->isUndefined() == false))
        {
            return  (pValue);
        }
        pValue = gpGlobalGlobalObject->Lookup(pName);
    }
    return  (pValue);
}

bool AptGlobal::objectMemberSet(AptValue * const pContext, const AptNativeString * const pName, AptValue * const pValue)
{
    APT_ASSERT(this == gpGlobalGlobalObject);

    if (gpGlobalExtensionObject->Lookup(pName))
    {
        //  The member exists in the extension object, we don't want to override it
        //  So we do only a lookup
        return  (true);
    }

    Set(pName, pValue);
    return  (true);
}

// GetGperfIndex      - This function exists because we can only #include the generated header
// AptObjects.h once, so we couldn't call ObjectIndex::in_word_set() from more
// than one .cpp file. We need to lookup gperf index by name from both AptGlobal
// and AptValue::findChild, therefore this function was created.
int AptGlobal::GetGperfIndex(const AptNativeString * const name) const
{
    int idx = -1;
    Objects* pObjects = ObjectIndex::in_word_set(name->c_str(), name->Size());
    if ( pObjects )
    {
        idx = pObjects->nIndex;
    }
    return idx;
}
