// (c) 2004 Electronic Arts Inc.

// This source contains the methods definition to manage the Garbage Collection.

#include <algorithm>
#include <unordered_map>

#include "_Apt.h"
#include "AptTarget.h"
#include "AptAnimationTarget.h"
#include "AptGlobal.h"
#include "AptValue/AptValueVector.h"
#include "AptValue/AptBoolean.h"
#include "AptValue/AptInteger.h"
#include "AptValue/AptFloat.h"
#include "MainInline.h"

#include "AptValueGCAllocator.h"

extern AptValueGC_PoolManager  * gpGCPoolManager;

void RemoveReferences(AptValue ** pAllocatedValues, int32_t nItemsInArray);

// The places of the values in the array that RemoveReferences walks over
static std::unordered_map<AptValue *, AptValue **> g_pAllocatedValues;

// Initializes the Garbage Collection.
void    AptGC::Initialize()
{
}

// Callback for marking the GC objects in first phase of garbage collection.
void    AptGC::sReferenceRegistrationCb(const AptValue * pFromRef, AptValue * &pToRef, const char * pReferenceName, int32_t bFlag)
{
    if(!pToRef->getGCMark())
    {
        if (pToRef->IsGarbageCollected())
        {
            APT_ASSERT(pToRef->mValueBitfield.mbIsAllocated && "Reached deallocated item in Garbage Collection list!");
            pToRef->setGCMark(true);
            pToRef->RegisterReferences();
        }
    }
}

// This will delete any object not reachable by a "root" object.
//
// This just calls RegisterReferences on all root objects then AptRegisterGlobalReferences.
// These should do the job of recursively marking all of the objects that they touch. At the end
// of this we call DestroyGCPointers on all un-marked objects, after this we delete them. Note that
// we need to call DestroyGCPointers on all objects before we start deleting any of them this is
// because DestroyGCPointers will likely touch other objects that are going to be deleted.
// Note also that we have to prevent the AptValue release function from deleting Garbage collected
// objects while we call the Destroy GC objects, this is for the same reason, if we do not
// DestroyGCPointers will start touching objects previously deleted.
//
// Remember, Having two forms of deletion at the same time, (reference counting and garbage
// collecting) can cause issues that we need to be aware of. Also complicating the matter is that
// some objects are solely reference counted, others are solely garbage collected. Just be sure to
// clean up all of your references in DestroyGCPointers and don't delete any objects that are GC'd
// until all of the references are cleaned and you will be fined.
void    AptGC::CleanUnreachable()
{
    gpValuesToRelease->ReleaseValues();

    // Step 1.
    {
        //  Now find all the roots and mark them recursively
        AptValue *  pObject = gpGCPoolManager->GetFirstAptValue();

        // Setup the callback if you are using one.
        void (*pOldValue) (const AptValue * pFromRef, AptValue * &pToRef, const char * pReferenceName, int32_t bFlag) = AptValue::sReferenceRegistrationCb;
        AptValue::sReferenceRegistrationCb = sReferenceRegistrationCb;

        while (pObject != NULL)
        {
            if (pObject->getGCRoot() != 0)
            {
                if (pObject->getGCMark() == false)
                {
                    pObject->setGCMark(true);
                    pObject->RegisterReferences();
                }
            }
            pObject = gpGCPoolManager->GetNextAptValue(pObject);
        }

        //  Mark from all the other traceable objects
        AptRegisterGlobalReferences();

        // return the original Callback if needed.
        AptValue::sReferenceRegistrationCb = pOldValue;
    }

    // Step 2.
    {
        AptValue *  pObject = gpGCPoolManager->GetFirstAptValue();

        // Clean up all references on objects that are about to be deleted. Note that this
        // can theoretically cause a number of marked objects to be deleted immediately (RefCounts=0).
        bool bOldVal = AptValue::sbSuspendRefcountDeletions; // Disable Defered vector for the process.
        AptValue::sbSuspendRefcountDeletions = true;

        while (pObject != NULL)
        {
            if (pObject->getGCMark() == false)
            {
                //  We need to sweep the object
                pObject->PreDestroy();
                pObject->DestroyGCPointers();
            }

            // No need to cache the next apt value, this one isn't being deleted yet.
            pObject = gpGCPoolManager->GetNextAptValue(pObject);
        }

        AptValue::sbSuspendRefcountDeletions = bOldVal;
    }

    // Step 3.
    // Sweep all the unmarked objects
    {
        AptValue *  pObject = gpGCPoolManager->GetFirstAptValue();
        while (pObject != NULL)
        {
            if (pObject->getGCMark() == false)
            {
                AptValue *  pNext = gpGCPoolManager->GetNextAptValue(pObject);
                pObject->DeleteThis();
                pObject = pNext;
            }
            else
            {
                // Clear it back out to prepare for the next GC run.
                pObject->setGCMark(false);

                pObject = gpGCPoolManager->GetNextAptValue(pObject);
            }
        }
    }

    gpValuesToRelease->ReleaseValues();

    //  At the end of the garbage collection, we also release the base type pools
    AptInteger::ClearPool();
    AptFloat::ClearPool();
    StringPool::ClearTemporaryPool();
}

// Deletes all Apt Objects.
//
// Note that we still need to destroy GC pointers to clean up objects that are only reference
// counted (and not GC'd).
void    AptGC::CleanAll()
{
    AptValue *  pObject;
    int nNumDeleted = 0;

    gpValuesToRelease->ReleaseValues();

    {
        pObject = gpGCPoolManager->GetFirstAptValue();

        // Clean up all references on objects that are about to be deleted. Note that this
        // can theoretically cause a number of marked objects to be deleted immediately (RefCounts=0).
        bool bOldVal = AptValue::sbSuspendRefcountDeletions; // Disable Defered vector for the process.
        AptValue::sbSuspendRefcountDeletions = true;

        while (pObject != NULL)
        {
            //  We need to sweep the object
            pObject->PreDestroy();
            pObject->DestroyGCPointers();
            pObject = gpGCPoolManager->GetNextAptValue(pObject);
            nNumDeleted ++;
        }

        AptValue::sbSuspendRefcountDeletions = bOldVal;
    }

    gpValuesToRelease->ReleaseValues();

    pObject = gpGCPoolManager->GetFirstAptValue();

    while ( pObject != NULL)
    {
        AptValue *  pNext = gpGCPoolManager->GetNextAptValue(pObject);
        pObject->DeleteThis();
        pObject = pNext;
    }

    gpValuesToRelease->ReleaseValues();

    // At the end of the garbage collection, we also release the base type pools
    AptInteger::ClearPool();
    AptFloat::ClearPool();
    StringPool::ClearTemporaryPool();
}

static AptValue *gpReferenceValue = NULL;
static AptValue *gpReferenceValueReplace = NULL;
static int32_t  pnRefCount = 0;

// Goes through all values in Apt and replaces a given reference with something else
//
// This function can be used to find all instances of one reference and replace it with anything other
// reference you want.  This is used by the AptValue::sReferenceRegistrationCb call back mechanism.  It uses
// gpReferenceValue as the value to check and gpReferenceValueReplace as the value to replace it with.
static void ReferenceReplaceCb(const AptValue * pFromRef, AptValue * &pToRef, const char * pReferenceName, int32_t bFlag)
{
    if(pToRef != gpReferenceValue)
        return;

    APT_ASSERT(bFlag != APT_REFREG_IS_DISPLAYLIST);
    if(bFlag == APT_REFREG_IS_DISPLAYLIST)
    {
        APT_DEBUGPRINT(APT_DEBUG_MSG_WARNING_LVL, "THIS SHOULD NOT HAPPEN, PLEASE CONTACT APT TEAM");
        return;
    }

    // We are removing the reference, dec the object so that at the end we know we got them all.
    // But make sure not to dec the object until we are done with it.
    AptValue* pHoldCIH = pToRef;

    if(pToRef->isCIH(true))
    {
        if(gpReferenceValueReplace == NULL)
        {
            if(pFromRef == NULL || !pFromRef->isScriptFunction())
            {
                pToRef = (bFlag == APT_REFREG_IS_APTCIH) ? gpUndefinedCIH : (AptValue *)gpUndefinedValue;
            }
            else if(pFromRef != NULL && pFromRef->isScriptFunction())
            {
                if(pFromRef->c_scriptfunction()->mpParentAnim == pToRef)
                {
                    pToRef->c_cih(true)->DecZombieCount();
                }
                pToRef = gpUndefinedCIH;
            }
        }
        else
        {
            if(pFromRef == NULL || !pFromRef->isScriptFunction())
            {
                if(bFlag == APT_REFREG_IS_APTCIH && !gpReferenceValueReplace->isCIH())
                {
                    pToRef = gpUndefinedCIH;        // Can't do it!
                }
                else
                {
                    pToRef = (AptValue *)gpReferenceValueReplace;
                    APT_INC(gpReferenceValueReplace);
                    pnRefCount--;
                }
            }
            else if(pFromRef != NULL && pFromRef->isScriptFunction())
            {
                if((pFromRef->c_scriptfunction()->mpParentAnim == pToRef) && pToRef->c_cih(true)->GetCIHState() != AptCIH::AptCIHState_Zombie)
                {
                    pToRef->c_cih(true)->DecZombieCount();
                    pToRef = (!gpReferenceValueReplace->isCIH()) ? gpUndefinedCIH : (AptValue *)gpReferenceValueReplace;
                    if(pToRef == gpReferenceValueReplace)
                    {
                        APT_INC(gpReferenceValueReplace);
                    }
                }
            }
        }
    }
    else
    {
        if(gpReferenceValueReplace == NULL)
        {
            pToRef = (AptValue *)gpUndefinedValue;
        }
        else
        {
            pToRef = (AptValue *)gpReferenceValueReplace;
            APT_INC(gpReferenceValueReplace);
        }
    }
    APT_ASSERT(pnRefCount >= 0);
    if(pToRef != pHoldCIH)
    {
        APT_DEC(pHoldCIH);              // Decrement the object we replaced.
    }
    else
    {
        // IF we didn't replace anything, make sure we had a good reason.
        APT_ASSERT(pToRef->c_cih(true)->GetCIHState() == AptCIH::AptCIHState_Zombie);
    }
}

// Used to replace all references of pValue with pNewObj
void AptGC::ReplaceReferences(AptValue *pValue, AptValue *pNewObj)
{
    gpReferenceValue = pValue;
    gpReferenceValueReplace = pNewObj;
    pnRefCount = pValue->getRefCount();
    uint32_t nTempRefCount = pnRefCount;

    AptValue *pObject = gpGCPoolManager->GetFirstAptValue();
    void (*pOldValue) (const AptValue * pFromRef, AptValue * &pToRef, const char * pReferenceName, int32_t bFlag) = AptValue::sReferenceRegistrationCb;
    AptValue::sReferenceRegistrationCb = ReferenceReplaceCb;

    // first try to go through various pools in animationpooldata and then see if there is need to go thru all objects.
    GetTarget()->GetAnimationTarget()->RemoveCIHReferences();
    AptRegisterGlobalReferences();

    while (pObject != NULL && pnRefCount > 0 && pValue->getRefCount() > 1)
    {
        pObject->RegisterReferences();
        pObject = gpGCPoolManager->GetNextAptValue(pObject);
    }

    if(pNewObj != NULL)
    {
        pNewObj->setRefCount(pNewObj->getRefCount() + (nTempRefCount - pnRefCount));            // Set ref count to the replaced Object's ref count
    }

    gpReferenceValue = NULL;
    gpReferenceValueReplace = NULL;
    pnRefCount = 0;

    // return the original Callback if needed.
    AptValue::sReferenceRegistrationCb = pOldValue;
}

// Goes through all values in Apt and removes AptCIH references that have been GC-marked and are on
// the animation target's delayed release list
//
// This function is pretty much same as ReferenceReplaceCb but only works on AptCIHs that
// have been GC-marked and need to be deleted.
static void RemoveReferenceRegistrationCb(const AptValue * pFromRef, AptValue * &pToRef, const char * pReferenceName, int32_t bFlag)
{
    if(pToRef->getGCMark() == false)
    {
        return;
    }

    APT_ASSERT(bFlag != APT_REFREG_IS_DISPLAYLIST);
    if(bFlag == APT_REFREG_IS_DISPLAYLIST)
    {
        APT_DEBUGPRINT(APT_DEBUG_MSG_WARNING_LVL, "THIS SHOULD NOT HAPPEN, PLEASE CONTACT APT TEAM");
        return;
    }

    // We are removing the reference, dec the object so that at the end we know we got them all.
    // But make sure not to dec the object until we are done with it.
    AptValue* pHoldCIH = pToRef;

    if(pToRef->isCIH(true))
    {
        if(pFromRef != NULL && pFromRef->isScriptFunction())
        {
            if(pFromRef->c_scriptfunction()->mpParentAnim == pToRef)
            {
                pToRef->c_cih(true)->DecZombieCount();
            }
            pToRef = gpUndefinedCIH;
        }
        else
        {
            pToRef = (bFlag == APT_REFREG_IS_APTCIH) ? gpUndefinedCIH : (AptValue *)gpUndefinedValue;
        }
    }
    else
    {
        pToRef = (AptValue *)gpUndefinedValue;
    }
    if(pToRef != pHoldCIH)
    {
        if (pHoldCIH->getRefCount() == 1)
        {
            // The object is about to be deleted: remove it from the lists that are walked over.
            AptAnimationCihList &delayedReleaseList = AptAnimationTarget::GetDelayedReleaseList();
            AptAnimationCihList::iterator listIter = std::find(delayedReleaseList.begin(), delayedReleaseList.end(), pHoldCIH);
            APT_ASSERT(listIter != delayedReleaseList.end());
            if (listIter != delayedReleaseList.end())
            {
                *listIter = NULL;
            }

            std::unordered_map<AptValue *, AptValue **>::iterator allocIter = g_pAllocatedValues.find(pHoldCIH);
            if (allocIter != g_pAllocatedValues.end())
            {
                *allocIter->second = NULL;
            }
        }

        APT_DEC(pHoldCIH);              // Decrement the object we replaced.
    }
    else
    {
        // IF we didn't replace anything, make sure we had a good reason.
        APT_ASSERT(pToRef->c_cih(true)->GetCIHState() == AptCIH::AptCIHState_Zombie);
    }
}

// Used to remove all references to items in Animation Target's Delayed Release list.
// NOTE: Items in the delayed release list should first have their GC mark set to true.
//
// This gets called from AptAnimationTarget::CleanRemList() to replace all the references
// to AptCIHs that are getting deleted.
//
// - Basically all the GC object pointers are stored in a linera array
// - RegisterReferences is called on all those objects which recursively goes thru all the
// GC objects and call RemoveReferenceRegistrationCb thru APT_REGISTER_REFERENCE_XXX calls.
// - RemoveReferenceRegistrationCb only replaces AptCIHs that has GC-mark and ignore all other
// values.
// - This gives tremendous performance improvement for the operation of AptAnimationTarget::CleanRemList()
// especially when screen are shutting down and lot of AptCIHs are getting deleted but
// do not get deleted thru natural reference counting mechanism and needs to be replaced
// everywhere.
// - Previously we use to call ReplaceReferences on every AptCIH and it use to go thru all
// all GCed object for every AptCIHs that needs to be deleted.
void RemoveReferences(AptValue ** pAllocatedValues, int32_t nItemsInArray)
{
    for (int32_t i = 0; i < nItemsInArray; ++i)
    {
        g_pAllocatedValues[pAllocatedValues[i]] = &pAllocatedValues[i];
    }

    void (*oldCallback) (const AptValue * pFromRef, AptValue * &pToRef, const char * pReferenceName, int32_t bFlag) = AptValue::sReferenceRegistrationCb;
    AptValue::sReferenceRegistrationCb = RemoveReferenceRegistrationCb;

    // first try to go through various pools in animationpooldata and then see if there is need to go thru all objects.
    GetTarget()->GetAnimationTarget()->RemoveCIHReferences();
    AptRegisterGlobalReferences();

    for (int32_t nArrayIndex=0; nArrayIndex < nItemsInArray; nArrayIndex++)
    {
        AptValue* pObject = pAllocatedValues[nArrayIndex];
        if (pObject != NULL && pObject->mValueBitfield.mbIsAllocated)
        {
            pObject->RegisterReferences();
        }
    }

    g_pAllocatedValues.clear();

    // return the original Callback if needed.
    AptValue::sReferenceRegistrationCb = oldCallback;
}
