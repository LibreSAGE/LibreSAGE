// (c) 2005 Electronic Arts Inc.

// Defines data structures and methods for operating on the display list

#include "Display/AptDisplayList.h"
#include "Display/AptDisplayListState.h"
#include "Display/AptRenderingContext.h"
#include "_Apt.h"
#include "AptTarget.h"
#include "AptAnimationTarget.h"
#include "AptGlobal.h"
#include "AptValue/AptValueVector.h"
#include "TextFormat.h"

#include "MainInline.h"

// Contructor
//
// Copies the data from a PlaceObject2 tag into our own internal structure
AptPseudoData2T::AptPseudoData2T(AptControl *pControl, int32_t nFrame, AptCharacter *pNewCharacter)
{
    AptControlPlaceObject2 *pPlaceObject2 = &pControl->placeObject2;
    nFrameCreated = nFrame;
    eFlags = pPlaceObject2->eFlags;
    pCharacter = pNewCharacter;
    nClipDepth = pControl->placeObject2.nClipDepth;
    if(pPlaceObject2->eFlags & AptPlaceObjectFlag_Matrix)
    {
        matrix = &pPlaceObject2->matrix;
    }
    else
    {
        matrix = NULL;
    }
    ncxform = (pPlaceObject2->eFlags & AptPlaceObjectFlag_CXForm) ? &pPlaceObject2->ncxform : NULL;
    pActions = (pPlaceObject2->eFlags & AptPlaceObjectFlag_Actions) ? pPlaceObject2->pActions : NULL;
    fRatio = (pPlaceObject2->eFlags & AptPlaceObjectFlag_Ratio) ? pPlaceObject2->fRatio : 0.f;
}

// AptSudoDisplayList cotr
AptPseudoCIH_t::AptPseudoCIH_t(AptControl *pNewControl, int32_t nFrame, int32_t nDpth, AptCharacter *pNewCharacter)
{
    pControlInfo2 = NULL;
    pControl = pNewControl;
    nDepth = nDpth;
    if(pNewControl)
    {
        if( pNewControl->eType == AptControlType_PlaceObject2 )
        {
            pControlInfo2 = new AptPseudoData2T(pNewControl, nFrame, pNewCharacter);
        }
    }
    pNext = NULL;
    pPrev = NULL;
}

// AptPseudoCIH_t dtor
AptPseudoCIH_t::~AptPseudoCIH_t()
{
    pNext = NULL;
    pPrev = NULL;
    delete pControlInfo2;
    pControl = NULL;
}

// Deletes everything in the display list
void AptPseudoDisplayList::ClearList()
{
    AptPseudoCIHT *pTmpNext = pHead->GetDisplayListNext(), *pTmp = NULL;
    while(pTmpNext != NULL)
    {
        pTmp = pTmpNext->GetDisplayListNext();
        delete pTmpNext;
        pTmpNext = pTmp;
    }
}

void AptPseudoDisplayList::FindInst(int32_t nDepth, AptPseudoCIHT **ppPrev, AptPseudoCIHT **ppItem)
{
    APT_ASSERT(ppPrev);
    APT_ASSERT(ppItem);
    APT_ASSERT(nDepth >= 0);

    AptPseudoCIHT *pCur = pHead->GetDisplayListNext();
    AptPseudoCIHT *pLast = pHead;

    while(pCur && pCur->nDepth < nDepth)
    {
        pLast = pCur;
        pCur = pCur->GetDisplayListNext();
    }

    if(pCur && pCur->nDepth == nDepth)
    {
        *ppItem = pCur;
    }
    else
    {
        *ppItem = NULL;
    }
    *ppPrev = pLast;
}

// Inserts the given item at its depth
//
// This function will remove any item that is at the depth we want to insert at.
void AptPseudoDisplayList::Insert(AptPseudoCIHT *pItem)
{
    AptPseudoCIHT *pPrev, *pOldItem;
    FindInst(pItem->nDepth, &pPrev, &pOldItem);
    if(pOldItem != NULL)
    {
        Remove(pOldItem);
        FindInst(pItem->nDepth, &pPrev, &pOldItem);
        Insert(pPrev, pItem);
    }
    else
    {
        Insert(pPrev, pItem);
    }
}

// Inserts item based on the pPrev pointer
//
// This function saves time if the pPrev and pOldItem are already given to us, other wise we need to find the item at the given depth and then do our work,
// which is what the function above does.
void AptPseudoDisplayList::Insert(AptPseudoCIHT *pNewItem, AptPseudoCIHT *pPrev, AptPseudoCIHT *pOldItem)
{
    if(pOldItem != NULL)
    {
        Remove(pOldItem);
        Insert(pPrev, pNewItem);
    }
    else
    {
        Insert(pPrev, pNewItem);
    }
}

// This function finally inserts the item into the display list
void AptPseudoDisplayList::Insert(AptPseudoCIHT *pPrev, AptPseudoCIHT *pNewItem)
{
    pNewItem->SetDisplayListNext(pPrev->GetDisplayListNext());
    pNewItem->SetDisplayListPrevious(pPrev);

    if(pNewItem->GetDisplayListNext())
    {
        pNewItem->GetDisplayListNext()->SetDisplayListPrevious(pNewItem);
    }
    pNewItem->GetDisplayListPrevious()->SetDisplayListNext(pNewItem);
}

// Removes an item at the given depth
void AptPseudoDisplayList::Remove(int32_t nDepth)
{
    AptPseudoCIHT *pPrev, *pItem;
    FindInst(nDepth, &pPrev, &pItem);
    Remove(pItem);
}

// Finds the item in the display list and deletes it
void AptPseudoDisplayList::Remove(AptPseudoCIHT *pItem)
{
    APT_ASSERT(pItem != NULL);

    if(pItem->GetDisplayListPrevious())
    {
        APT_ASSERT(pItem->GetDisplayListPrevious()->GetDisplayListNext() == pItem);
        pItem->GetDisplayListPrevious()->SetDisplayListNext( pItem->GetDisplayListNext() );
    }
    if(pItem->GetDisplayListNext())
    {
        APT_ASSERT(pItem->GetDisplayListNext()->GetDisplayListPrevious() == pItem);
        pItem->GetDisplayListNext()->SetDisplayListPrevious( pItem->GetDisplayListPrevious() );
    }
    delete pItem;
}

// fusionchange - modifying the implementation so that it lines up with the header, otherwise we get a link error
// with the snc linker.
void AptDisplayListState::findInst(int nDepth, const AptNativeString * pName, AptCIH **ppPrev, AptCIH **ppItem)
{
    APT_ASSERT(ppPrev);
    APT_ASSERT(ppItem);
    APT_ASSERT(nDepth >= 0);

    AptCIH *pCur = GetFirstItem();
    AptCIH *pLast = NULL;

    if(pCur == NULL)
    {
        *ppItem = pCur;
        *ppPrev = pLast;
        return;
    }

    if (pName)
    {
        while (pCur)
        {
            if (pCur->isUndefined() && (*pName == pCur->GetInstanceName()))
            {
                *ppItem = pCur;
                *ppPrev = pLast;
                return;
            }

            pLast = pCur;
            pCur = pCur->GetDisplayListNext();
        }
    }

    pCur = GetFirstItem();
    pLast = NULL;

    while (pCur && pCur->GetDepth() < nDepth)
    {
        pLast = pCur;
        pCur = pCur->GetDisplayListNext();
    }

    if (pCur && pCur->GetDepth() == nDepth)
    {
        *ppItem = pCur;
    }
    else
    {
        *ppItem = NULL;
    }

    *ppPrev = pLast;
}

void AptDisplayListState::findInst(int nDepth, const AptNativeString * pName, AptCIH **ppItem)
{
    AptCIH * pPrevious = NULL; // Not used.
    findInst(nDepth, pName, &pPrevious, ppItem);
}

int AptDisplayListState::getLength()
{
    int nLength = 0 ;
    AptCIH * pTemp =  pHead ;
    while (pTemp)
    {
        nLength ++ ;
        pTemp = pTemp->GetDisplayListNext() ;
    }
    return nLength ;
}

AptCIH * AptDisplayListState::getValue(int nIndex)
{
    AptCIH * pTemp = pHead ;
    while (pTemp && (nIndex > 0))
    {
        pTemp =pTemp->GetDisplayListNext() ;
        nIndex--;
    }

    return pTemp;
}

void AptDisplayListState::RegisterReferences(const AptValue * pFrom)
{
    AptCIH * pTemp =  pHead ;
    while (pTemp)
    {
        AptCIH *pNextTmp = pTemp->GetDisplayListNext();
        APT_REGISTER_REFERENCE_FROM(pFrom, pTemp,     "AptDisplayListState::DisplayListItem", APT_REFREG_IS_DISPLAYLIST);
        pTemp = pNextTmp;
    }
    return ;
}

// swaps the depths of the passed objects, and moves them in the list to match that depth.
void AptDisplayListState::swapDepths(AptCIH *p0, AptCIH *p1)
{
    AptCIH *p0Next = p0->GetDisplayListNext();
    AptCIH *p0Prev = p0->GetDisplayListPrevious();
    AptCIH *p1Next = p1->GetDisplayListNext();
    AptCIH *p1Prev = p1->GetDisplayListPrevious();

    if(p0Next == p1)
    {
        // If p1 is next item to p0
        p0->SetDisplayListNext(p1Next);
        if(p1Next)
            p1Next->SetDisplayListPrevious(p0);

        p1->SetDisplayListNext(p0);
        p0->SetDisplayListPrevious(p1);

        p1->SetDisplayListPrevious(p0Prev);
        if(p0Prev)
            p0Prev->SetDisplayListNext(p1);
    }
    else if(p0Prev == p1)
    {
        // If p1 is previous item to p0
        p1->SetDisplayListNext(p0Next);
        if(p0Next)
            p0Next->SetDisplayListPrevious(p1);

        p0->SetDisplayListNext(p1);
        p1->SetDisplayListPrevious(p0);

        p0->SetDisplayListPrevious(p1Prev);
        if(p1Prev)
            p1Prev->SetDisplayListNext(p0);
    }
    else
    {
        // p0 and p1 are not next to eachother
        p0->SetDisplayListNext(p1Next);
        if(p1Next)
            p1Next->SetDisplayListPrevious(p0);
        p0->SetDisplayListPrevious(p1Prev);
        if(p1Prev)
            p1Prev->SetDisplayListNext(p0);

        p1->SetDisplayListNext(p0Next);
        if(p0Next)
            p0Next->SetDisplayListPrevious(p1);
        p1->SetDisplayListPrevious(p0Prev);
        if(p0Prev)
            p0Prev->SetDisplayListNext(p1);
    }

    int nTemp = p0->GetDepth();
    p0->SetDepth( p1->GetDepth() );
    p1->SetDepth( nTemp );

   if(pHead == p0 || pHead == p1)
    {
        // If either p0 or p1 where the head item, update the parents first child
        if(pHead == p0)
            pHead = p1;
        else if(pHead == p1)
            pHead = p0;
    }

    return;
}

// inserts the passed item after the passed previous item.
//
// if pPrev is NULL then it is assumed that the intent is to insert at the head.
AptCIH *AptDisplayListState::insert(AptCIH *pPrev, AptCIH *pNewItem)
{
    APT_ASSERT(pNewItem->isCIH() && (pPrev == NULL ||pPrev->isCIH()) );
    APT_ASSERT(pPrev == NULL || (pNewItem->GetDisplayListParent() == pPrev->GetDisplayListParent()));
    APT_ASSERT(pNewItem->GetCharacterInst() != NULL);

    if(pPrev)
    {
        // Not the head item. Simple insertion path.

        AptCIH * pNext = pPrev->GetDisplayListNext();

        pNewItem->SetDisplayListNext(     pNext );
        pNewItem->SetDisplayListPrevious( pPrev );

        pPrev->SetDisplayListNext( pNewItem );
        if(pNext)
        {
            pNext->SetDisplayListPrevious( pNewItem );
        }
    }
    else
    {
        // Is the new head.
        pNewItem->SetDisplayListPrevious( NULL );

        if(pHead)
        {
            // Is replacing another head.
            pNewItem->SetDisplayListNext( pHead );
            pHead->SetDisplayListPrevious( pNewItem );
        }
        else
        {
            pNewItem->SetDisplayListNext( NULL );
        }
        pHead = pNewItem;
    }

    APT_INC(pNewItem);

    return pNewItem;
}

AptCIH *AptDisplayListState::insert(int nDepth, AptCharacter *pCharacter, AptCIH *pParent, AptCIH *pPrev, AptCIH *pItemAtDepth)
{
    AptCIH *pNewItem = NULL;

    pNewItem = new AptCIH(pCharacter, pParent);

    APT_ASSERT(pItemAtDepth == NULL || pItemAtDepth->isUndefined());

    pNewItem->SetDepth(nDepth);

    return insert(pPrev, pNewItem);
}

AptCIH *AptDisplayListState::insert(int nDepth, AptCharacter *pCharacter, AptCIH *pParent)
{
    AptCIH *pPrev, *pItem;
    AptCIH *pNewItem = NULL;

    pNewItem = new AptCIH(pCharacter, pParent);

    findInst(nDepth, NULL, &pPrev, &pItem);
    APT_ASSERT(pItem == NULL || pItem->isUndefined());

    pNewItem->SetDepth(nDepth);

    return insert(pPrev, pNewItem);
}

AptCIH *AptDisplayListState::insert(int nDepth, AptCIH *pItem)
{
    AptCIH *pPrev, *pOldItem;

    findInst(nDepth, NULL, &pPrev, &pOldItem);
    APT_ASSERT(pOldItem == NULL || pOldItem->isUndefined());

    AptCIH *pNewItem = insert(pPrev, pItem);
    pNewItem->SetDepth(nDepth);
    return pNewItem;
}

// Updates the depth of the passed in AptCIH
AptCIH *AptDisplayListState::ChangeDepth(int nDepth, AptCIH *pItem)
{
    AptCIH *pPrev, *pOldItem;

    APT_ASSERT(pItem != NULL);

    AptCIH * pNext   = pItem->GetDisplayListNext();
    AptCIH * pPrev1   = pItem->GetDisplayListPrevious();

    // It removes the lotion from the basket
    if (pPrev1)
    {
        APT_ASSERT(pPrev1->GetDisplayListNext() == pItem);
        pPrev1->SetDisplayListNext( pNext );
    }
    if (pItem->GetDisplayListNext())
    {
        APT_ASSERT(pNext->GetDisplayListPrevious() == pItem);
        pNext->SetDisplayListPrevious( pPrev1 );
    }

    // If we remove the first item, be sure to update the head.
    if (pHead == pItem)
    {
        pHead = pNext;
    }

    pItem->SetDisplayListPrevious(NULL);
    pItem->SetDisplayListNext(NULL);

    // It places the lotion in the basket
    findInst(nDepth, NULL, &pPrev, &pOldItem);
    APT_ASSERT(pOldItem == NULL || pOldItem->isUndefined());

    if(pPrev)
    {
        // Not the head item. Simple insertion path.
        AptCIH * pNext = pPrev->GetDisplayListNext();
        pItem->SetDisplayListNext(      pNext );
        pItem->SetDisplayListPrevious(  pPrev );
        pPrev->SetDisplayListNext(      pItem );
        if(pNext)
        {
            pNext->SetDisplayListPrevious( pItem );
        }
    }
    else
    {
        // Is the new head.
        pItem->SetDisplayListPrevious( NULL );

        if(pHead)
        {
            // Is replacing another head.
            pItem->SetDisplayListNext( pHead );
            pHead->SetDisplayListPrevious( pItem );
        }
        else
        {
            pItem->SetDisplayListNext( NULL );
        }
        pHead = pItem;
    }

    pItem->SetDepth( nDepth );

    return pItem;
}

AptCIH *AptDisplayListState::insert(int nDepth, AptCIH *pParent, AptCIH *pItem, AptCIH *pPrev, AptCIH *pItemAtDepth)
{
    APT_ASSERT(pItemAtDepth == NULL || pItemAtDepth->isUndefined());

    AptCIH *pNewItem = insert(pPrev, pItem);
    pNewItem->SetDepth(nDepth) ;
    return pNewItem;
}

AptCIH *AptDisplayListState::remove(int nDepth)
{
    AptCIH *pPrev, *pItem;
    findInst(nDepth, NULL, &pPrev, &pItem);
    return remove(pItem);
}

AptCIH *AptDisplayListState::removeItem(AptCIH *pItem)
{
    APT_ASSERT(pItem != NULL);
    AptCIH * pNext   = pItem->GetDisplayListNext();
    AptCIH * pPrev   = pItem->GetDisplayListPrevious();

    if (pPrev)
    {
        APT_ASSERT(pPrev->GetDisplayListNext() == pItem);
        pPrev->SetDisplayListNext( pNext );
    }
    if (pItem->GetDisplayListNext())
    {
        APT_ASSERT(pNext->GetDisplayListPrevious() == pItem);
        pNext->SetDisplayListPrevious( pPrev );
    }

    // If we remove the first item, be sure to update the head.
    if (pHead == pItem)
    {
        pHead = pNext;
    }

    pItem->SetDisplayListPrevious(NULL);
    pItem->SetDisplayListNext(NULL);

    return pItem;
}

AptCIH *AptDisplayListState::remove(AptCIH *pItem)
{
    AptCIH * pParent = pItem->GetDisplayListParent();
    AptDisplayListState * pState = pParent ? pParent->GetDisplayListState() : GetTarget()->GetAnimationTarget()->GetDisplayList()->pState;

    APT_ASSERT(pState);
    return pState? pState->removeItem(pItem) : NULL;
}

// This function removes the pItem from the display list, cleans the pItem, and puts it in the
// DelayReleaseList to be removed at the end of the AptUpdate.
//
// The reason for only calling AddToRemList when the ref count is higher than 2, is because:
// -If ref count is 1, pItem->Remove(bDestroyGC) will delete pItem
// -If ref count is 2, pItem->Remove(bDestroyGC) will decrement to ref to 1, and outer
// ptDisplayList::clear function will dec to 0
void AptDisplayListState::AddToDelayReleaseList(AptCIH *pItem, const bool bDestroyGC)
{
    APT_INC(pItem);

    removeItem(pItem);
    pItem->Remove(bDestroyGC);

    if(pItem->getRefCount() > 1)
    {
        GetTarget()->GetAnimationTarget()->AddToRemList(pItem);
    }

    APT_DEC(pItem);
}

// Added code to copy the created on frame number to the AptCIH since during a mergeState the pData (AptCharacter) which originally
// held this value can be NULL.
// - !!ATTENTION!! this is the only place where a AptCIH is added to the display list.
void AptDisplayList::instantiateCharacter(int nTargetDepth, AptCharacter *pCharacter, const AptNativeString * pName, AptCIH *pParent, int bForceNewInstance, int nClipDepth,
                                          AptCIH **ppCIH, int *pbNeedNewInst)
{
    APT_ASSERT(pParent);
    APT_ASSERT(pState);

    bool bNeedNewInst = false;
    AptCIH *pItemAtDepth, *pCurCIH = 0;

    pState->findInst(nTargetDepth, pName, &pItemAtDepth);

    // Make sure if we add and delete the only object from a file, the files doesn't get deleted.

    if (pItemAtDepth)
    {
        if (bForceNewInstance)
        {
            if(pItemAtDepth)
            {
                removeObject(pItemAtDepth);
                pItemAtDepth = NULL;
            }
            bNeedNewInst = true;
        }
        else if (pItemAtDepth->isUndefined())
        {
            if (pName && (*pName == pItemAtDepth->GetInstanceName()))
            {
                pItemAtDepth->setIsDefined(1);
                pCurCIH = pItemAtDepth;
            }
            bNeedNewInst = true;
        }
        else
        {
            pCurCIH = pItemAtDepth;
            bNeedNewInst = false;
        }
    }
    else
    {
        bNeedNewInst = true;
    }

    if (bNeedNewInst)
    {
        // Now we just insert it.
        if (pCurCIH == NULL)
        {
            pCurCIH = pState->insert(nTargetDepth, pCharacter, pParent);
        }
        else
        {
            // reinsert into correct display list depth
            if (nTargetDepth != pCurCIH->GetDepth())
            {
                AptDisplayListState::remove(pCurCIH);
                pState->insert(nTargetDepth, pCurCIH);

                // calling insert will increment the refcount on the object (but remove does not decrement)
                // Thus the remove -> insert above increments the CIH reference count without any new
                // reference being taken. This Decrement counteracts that. Note that the true fix for this
                // would be to have the remove decrement the CIH, but that has it's own problems, and would
                // require much more testing. This will work until we have time to do that.
                APT_DEC(pCurCIH);
            }

            AptCharacterInst* pNewInst = AptCharacterInst::CreateCharacterInst(pCharacter);
            pCurCIH->SetCharacterInst(pNewInst, true);
        }

        if(pParent->IsSpriteInstBase())
        {
            pCurCIH->SetCreatedOnFrame( pParent->GetSpriteInstBase()->mnFrame );
        }
        else
        {
            pCurCIH->SetCreatedOnFrame( -1 );              // if in a button
        }

        // $fr719 - moved block of code up.
        if (pName != NULL)  // if there's a name, add a reference to it to the parent display of its name and point it to the child that we're creating
        {
            pCurCIH->SetInstanceName( *pName );
            if (pName->IsEmpty() == false)
            {
                AptValue *pTmper = pParent->GetCharacterInst()->GetNativeHash()->Lookup(pName);
                if(pTmper == NULL || !pTmper->isCIH(true))
                {
                    pParent->GetCharacterInst()->GetNativeHash()->Set(pName, pCurCIH);
                }
            }
        }

        if (pCurCIH->IsSpriteInstBase() || pCurCIH->IsButtonInst())
        {
            AptAnimationTarget* pTarget = GetTarget()->GetAnimationTarget();
            // pools are allocated at runtime.
            if ( pTarget->GetNewInstSize() >= pTarget->GetMaxNewMovieClips() )
            {
                APT_FAIL("Too many new movie clips in a frame, increase AptInitParmsT::iMaxNewMovieClipsPerFrame");
            }
            else
            {
                pTarget->AddNewInst(pCurCIH);
            }
        }
        else if (pCurCIH->IsDynamicTextInst())
        {
            AptCharacterTextInst *  pTextInst = pCurCIH->GetDynamicTextInst();

            if(pTextInst->GetCharacterConst()->text.szInitialText)
                pTextInst->SetTextValue( pTextInst->GetCharacterConst()->text.szInitialText );
            else
                pTextInst->SetTextValue( "" );

            if(pTextInst->GetCharacterConst()->text.szVariable)
                pTextInst->SetVarValue( pTextInst->GetCharacterConst()->text.szVariable );
            else
                pTextInst->SetVarValue( "" );

            pTextInst->SetAlignment(pTextInst->GetCharacterConst()->text.eAlignment);
            pTextInst->SetBoxAlignment(AptStringAlignment_None) ;

            pTextInst->SetLeading(TextFormat::UNDEFINED_LEADING_VALUE);

            pTextInst->SetMultiline( pTextInst->GetCharacterConst()->text.bMultiLine > 0 );
            pTextInst->SetWordWrap( pTextInst->GetCharacterConst()->text.bWordWrap > 0 );

            pTextInst->SetText(pParent);
            pTextInst->ClearStateFlags( APT_TEXTFIELD_NONE );
            pTextInst->SetStateFlags(APT_TEXTFIELD_FUPDATE | APT_TEXTFIELD_DIRTY);
        }
    }

    APT_ASSERT(pCurCIH);

    if(bNeedNewInst == false)
    {
        // If we didn't need a new instance, we are re-using an item. make sure that the parent pointer
        // is updated. Also make sure to update the character pointer.
        if(pParent != pCurCIH->GetDisplayListParent())
        {
            APT_INC(pParent);
            APT_DECSAFE(pCurCIH->GetDisplayListParent());
            pCurCIH->SetDisplayListParent( pParent );
        }

        if(pCurCIH->GetCharacterInst()->GetCharacterConst() != pCharacter)
        {
            AptCharacterInst* pNewInst = AptCharacterInst::CreateCharacterInst(pCharacter);
            pCurCIH->SetCharacterInst(pNewInst, true);
        }
    }
    else
    {
        if(pCurCIH->GetCharacterInst()->GetCharacterConst() != pCharacter)
            pCurCIH->GetCharacterInst()->SetCharacter( pCharacter );
    }

    pCurCIH->GetCharacterInst()->SetClipDepth( nClipDepth );

    if(pCurCIH->IsButtonInst())
        pCurCIH->gotoState(AptCharacterButtonRecordState_Up);

    *ppCIH = pCurCIH;
    *pbNeedNewInst = bNeedNewInst;
}

AptCIH *AptDisplayList::placeObjectNCXForm(
    AptCIH *pItem,
    int nTargetDepth,
    AptCharacter *pCharacter,
    const AptNativeString * pName,
    AptCIH *pParent,
    int bForceNewInstance,
    int nClipDepth,
    AptUint32CXForm *pnCXForm,
    AptMatrix *pMatrix,
    AptEventActionSet *pActions,
    float fRatio
)
{
    AptCXForm cxform;
    AptCXForm *pCXForm = NULL;

    if (pnCXForm)
    {
        cxform.AptUint32CXFormCopy(pnCXForm);
        pCXForm = &cxform;
    }

    return placeObject(
            pItem,
            nTargetDepth,
            pCharacter,
            pName,
            pParent,
            bForceNewInstance,
            nClipDepth,
            pCXForm,
            pMatrix,
            pActions,
            fRatio,
            NULL);
}

void AptDisplayList::_addToSetCaches(AptCIH *pItem, int bQueueClipEvents)
{
    const AptCharacter *pCharacter = pItem->GetCharacterInst()->GetCharacterConst();

    if (pCharacter->eType == AptCharacterType_Button)
    {
        if (!GetTarget()->GetAnimationTarget()->GetButtonSet()->has(pItem)) GetTarget()->GetAnimationTarget()->GetButtonSet()->add(pItem);
    }
    else if (pCharacter->eType == AptCharacterType_Sprite)
    {
        AptCharacterSpriteInstBase *pSprInst = pItem->GetSpriteInstBase();
        AptEventActionSet *pClipActions = pSprInst->mpClipActions;

        if (pClipActions != NULL)
        {
            bool bInputEventFound = false;
            for (int i=0; i<pClipActions->nEventActions; i++)
            {
                if (pClipActions->aEventActions[i].nTriggers & AptEventActionFlag_AllEvents)
                {
                    pSprInst->SetClipAction(pClipActions->aEventActions[i].nTriggers);
                    if(pClipActions->aEventActions[i].nTriggers & (AptEventActionFlag_KeyEvents | AptEventActionFlag_MouseEvents))  // added the AptEventActionFlag_MouseEvents to handle mouse events properly
                    {
                        bInputEventFound = true;
                    }
                }
            }
            if(bInputEventFound && !GetTarget()->GetAnimationTarget()->GetInputSet()->has(pItem))
            {
                GetTarget()->GetAnimationTarget()->GetInputSet()->add(pItem);
            }
            if (bQueueClipEvents)
            {
                pSprInst->SetClipAction(AptEventActionFlag_Initialize | AptEventActionFlag_Construct);
                pItem->queueClipEvents(AptEventActionFlag_Initialize);// , gNullInput, false);
                pItem->queueClipEvents(AptEventActionFlag_Construct);// , gNullInput, false);
                pSprInst->RemoveClipAction(AptEventActionFlag_Initialize | AptEventActionFlag_Construct);
            }
        }
    }
    else if(pCharacter->eType == AptCharacterType_Text && bDefaultMouseWheel == true)
    {
        GetTarget()->GetAnimationTarget()->GetMouseListenerSet()->add(pItem);
        GetTarget()->GetAnimationTarget()->GetInputSet()->add(pItem);
    }
}

// Last parameter added as AptValue * defaulted to NULL.
// This takes care of initialing/adding new properties to newly created instance.
// This paramter will be valid mainly when called from attachmovie kind of functions
AptCIH *AptDisplayList::placeObject(AptCIH *pItem, int nTargetDepth, AptCharacter *pCharacter,
                                    const AptNativeString * pName, AptCIH *pParent, int bForceNewInstance,
                                 int nClipDepth, AptCXForm *pCXForm, AptMatrix *pMatrix,
                                 AptEventActionSet *pActions, float fRatio, AptValue * pInitObject)
{
    int bNeedNewInst = 0;

    APT_ASSERT(pCharacter || pItem);

    if (!pItem)
    {
        instantiateCharacter(nTargetDepth, pCharacter, pName, pParent, bForceNewInstance, nClipDepth, &pItem, &bNeedNewInst);
    }

    if (pItem)
    {
        if (pCXForm)
        {
            pItem->GetColorMatrixWritable()->AptCXFormCopy(pCXForm);
        }

        if (pMatrix)
        {
            pItem->GetPositionMatrixWritable()->AptMatrixCopy(pMatrix);
        }

        if (pActions)
        {
            APT_ASSERT(pItem->IsSpriteInstBase());

            pItem->GetSpriteInstBase()->mpClipActions = pActions;
        }

        if (pItem->IsMorphInst())
        {
            pItem->GetMorphInst()->SetRatio(fRatio);
        }

        if (bNeedNewInst)
        {
            _addToSetCaches(pItem);
        }

        if (bNeedNewInst && pItem->IsSpriteInstBase())      // to check if it has valid Hash init or not
        {
            if ((pInitObject) && pInitObject->getIsDefined())
            {
                // add properties to newly created pItem.
                AptNativeHash *pObjHash = pInitObject->GetNativeHashVirtual();
                // there could be need to gothru parents of initobject also.

                for (AptHashItem *pInitItem = pObjHash->GetFirstItem(); pInitItem; pInitItem = pObjHash->GetNextItem(pInitItem))
                {
                    // TODO: theoretically, on every hash key there's supposed to be a DontEnum/DontDelete flag; we don't have that so hardcode some dontenum's here..
                    if( (pInitItem->Key.Equal(*StringPool::GetString(SC___proto__))) ||
                        (pInitItem->Key.Equal(*StringPool::GetString(SC_prototype))) )
                    {
                        continue;
                    }
                    gAptActionInterpreter.setVariable(pItem, NULL, &pInitItem->Key, pInitItem->mValue, true) ;
                }
            }

            // this is required to setup relationship between the newly created character
            pItem->AssociateInstToClass() ;
        }   // end of newly added
    }
    return pItem;
}

AptCIH *AptDisplayList::placeObject(AptControlPlaceObject2 *pPlaceObject2, AptCIH *pParent)
{
    if (pPlaceObject2->eFlags & AptPlaceObjectFlag_Character)
    {
        bool bValidIndex = (pPlaceObject2->nCharacterID >= 0 && pPlaceObject2->nCharacterID < pParent->GetCharacterInst()->GetCharacterConst()->pParentAnim->animation.nCharacters);
        if(!bValidIndex)
        {
            return NULL;
        }
        AptCharacter *pCharacter = pParent->GetCharacterInst()->GetCharacterConst()->pParentAnim->animation.apCharacters[pPlaceObject2->nCharacterID];
        APT_ASSERT(pCharacter);

        AptNativeString     strName;
        AptNativeString *   pName = NULL;

        if (pPlaceObject2->eFlags & AptPlaceObjectFlag_Name)
        {
            strName = pPlaceObject2->szName;
            pName = &strName;
        }

        return placeObjectNCXForm(
            NULL,
            pPlaceObject2->nDepth,
            pCharacter,
            pName,
            pParent,
            0,
            pPlaceObject2->nClipDepth,
            pPlaceObject2->eFlags & AptPlaceObjectFlag_CXForm ? &pPlaceObject2->ncxform : NULL,
            pPlaceObject2->eFlags & AptPlaceObjectFlag_Matrix ? &pPlaceObject2->matrix : NULL,
            pPlaceObject2->eFlags & AptPlaceObjectFlag_Actions ? pPlaceObject2->pActions : NULL,
            pPlaceObject2->fRatio
            );
    }
    else if (pPlaceObject2->eFlags & AptPlaceObjectFlag_Move)
    {
        AptCIH *pCur;
        pState->findInst(pPlaceObject2->nDepth, NULL, &pCur);
        if(pCur == NULL)
        {
            bool bValidIndex = (pPlaceObject2->nCharacterID >= 0 && pPlaceObject2->nCharacterID < pParent->GetCharacterInst()->GetCharacterConst()->pParentAnim->animation.nCharacters);
            if(!bValidIndex)
            {
                return NULL;
            }
            AptCharacter *pCharacter = pParent->GetCharacterInst()->GetCharacterConst()->pParentAnim->animation.apCharacters[pPlaceObject2->nCharacterID];
            APT_ASSERT(pCharacter);

            AptNativeString     strName;
            AptNativeString *   pName = NULL;

            if (pPlaceObject2->eFlags & AptPlaceObjectFlag_Name)
            {
                strName = pPlaceObject2->szName;
                pName = &strName;
            }

            return placeObjectNCXForm(
                NULL,
                pPlaceObject2->nDepth,
                pCharacter,
                pName,
                pParent,
                0,
                pPlaceObject2->nClipDepth,
                pPlaceObject2->eFlags & AptPlaceObjectFlag_CXForm ? &pPlaceObject2->ncxform : NULL,
                pPlaceObject2->eFlags & AptPlaceObjectFlag_Matrix ? &pPlaceObject2->matrix : NULL,
                pPlaceObject2->eFlags & AptPlaceObjectFlag_Actions ? pPlaceObject2->pActions : NULL,
                pPlaceObject2->fRatio
                );
        }
        else if(!pCur->GetASChanged())
        {
            return placeObjectNCXForm(
                pCur,
                0,
                NULL,
                NULL,
                pParent,
                0,
                -1,
                pPlaceObject2->eFlags & AptPlaceObjectFlag_CXForm ? &pPlaceObject2->ncxform : NULL,
                pPlaceObject2->eFlags & AptPlaceObjectFlag_Matrix ? &pPlaceObject2->matrix : NULL,
                pPlaceObject2->eFlags & AptPlaceObjectFlag_Actions ? pPlaceObject2->pActions : NULL,
                pPlaceObject2->fRatio
                );
        }
    }
    return NULL;
}

// Takes an AptPsuedoCIHT object and creates a new instance of it in the main display list
AptCIH *AptDisplayList::placeObject(AptPseudoCIHT *pNewItem, AptCIH *pParentSprite)
{
    APT_ASSERT( pNewItem->pControl->eType == AptControlType_PlaceObject2 );

    AptNativeString     strName;
    AptNativeString *   pName = NULL;
    if (pNewItem->pControl->placeObject2.eFlags & AptPlaceObjectFlag_Name)
    {
        strName = pNewItem->pControl->placeObject2.szName;
        pName = &strName;
    }

    AptCIH *pCIH = placeObjectNCXForm(
        NULL,
        pNewItem->nDepth,
        pNewItem->pControlInfo2->pCharacter,
        pName,
        pParentSprite,
        1,
        pNewItem->pControlInfo2->nClipDepth,
        pNewItem->pControlInfo2->ncxform,
        pNewItem->pControlInfo2->matrix,
        pNewItem->pControlInfo2->pActions,
        pNewItem->pControlInfo2->fRatio
        );
    pCIH->SetCreatedOnFrame( pNewItem->pControlInfo2->nFrameCreated );
    return pCIH;
}

// This removes the AptCIH from the parents display list
//
// This eventually get called by all removeObject functions.  It will remove the name of the sprite from the parents
// hash, and then remove the sprite from the display list.
//
// -Added code to actually remove the sprite from the display list..
// -!!ATTENTION!! this should be the only place we remove the sprite from the displaylist!
void AptDisplayList::removeObject(AptCIH *pItem)
{
    if (pItem && !pItem->isUndefined()) // sometimes flash removes things that were never placed
    {
        AptValue *pParent = pItem->GetDisplayListParent();
        if (pParent)
        {
            AptNativeHash *pHash = pParent->GetNativeHashVirtual();
            if (pItem->GetInstanceName().IsEmpty() == false)
            {
                // added extra comparison to check if pHash is valid or not
                if (pHash && pHash->Lookup(&pItem->GetInstanceName()) == pItem)
                {
                    pHash->Unset(&pItem->GetInstanceName());
                }
            }
        }
        pState->AddToDelayReleaseList(pItem, true);
    }
}

void AptDisplayList::removeObject(int nRemovalDepth)
{
    AptCIH *pCur;
    pState->findInst(nRemovalDepth, NULL, &pCur);
    removeObject(pCur);
}

// Removal of AptCIH from control tag.
void AptDisplayList::removeObject(AptControlRemoveObject2 *pRemoveObject2)
{
    removeObject(pRemoveObject2->nDepth);
}

// This function will go and remove the passed in sprite from the display list
void AptDisplayList::removeClonedObject(AptCIH *pObject)
{
    AptCIH *pCur = NULL;

    pState->findInst(pObject->GetDepth(), NULL, &pCur);
    removeObject(pCur);
}

AptDisplayList::AptDisplayList()
{
    pState = new AptDisplayListState();
}

AptDisplayList::~AptDisplayList()
{
    clear();
    if (pState != NULL)
    {
        delete  pState;
    }
}

void AptDisplayList::DeallocAssetStringRecursive()
{
    AptCIH *pCur = pState->GetFirstItem();

    while (pCur)
    {
        pCur->DeallocAssetStringRecursive();
        pCur = pCur->GetDisplayListNext();
    }
}

// The clippers that are in effect, the one that ends first comes last
class SortedArrayMask
{
public:
    struct Mask
    {
        const AptCIH *pClipper;
        int nMaskDepth;
    };

    SortedArrayMask() : nElements(0) {}

    void insert(const AptCIH *pClipper, int nMaskDepth)
    {
        APT_ASSERT(nElements < APT_ARRAYSIZE(aMasks));
        int i = nElements++;
        for (; i > 0 && aMasks[i - 1].pClipper->GetCharacterInst()->GetClipDepth() < pClipper->GetCharacterInst()->GetClipDepth(); i--)
        {
            aMasks[i] = aMasks[i - 1];
        }
        aMasks[i].pClipper = pClipper;
        aMasks[i].nMaskDepth = nMaskDepth;
    }

    void removeLast()
    {
        APT_ASSERT(nElements > 0);
        nElements--;
    }

    const Mask *getLast() const
    {
        return nElements > 0 ? &aMasks[nElements - 1] : NULL;
    }

    // Returns the depth for what is inside of all the masks
    int getInnerDepth(int nOuterDepth) const
    {
        int nDepth = nOuterDepth;
        for (int i = 0; i < nElements; i++)
        {
            if (nDepth <= aMasks[i].nMaskDepth)
            {
                nDepth = aMasks[i].nMaskDepth + 1;
            }
        }
        return nDepth;
    }

private:
    Mask aMasks[32];
    int nElements;
};

// Adds a dynamic mask, which is somewhere else in the tree, or takes it away again
static void RenderDynamicMask(const AptCIH *pMask, AptRenderingContext *pRenderingContext, AptMaskRenderOperation eMaskOperation, int nMaskDepth)
{
    const AptRenderItem *pMaskItem = pMask->GetCharacterInst()->GetRenderItem();
    pMaskItem->PushRenderDataAbsolute(pRenderingContext);
    pMask->render(pRenderingContext, eMaskOperation, nMaskDepth);
    pMaskItem->PopRenderData(pRenderingContext);
}

// Displays the object pCur and all behind it in its display list. Also handles static masking
//
// The implementation of nested masks assumes that you cannot stack masks statically (i.e. all of
// these "masks" in the array are actually objects that build together to make one big mask depth.
// I have verified that you cannot in flash have one mask layer mask another mask layer in the same
// movie clip.
void AptDisplayList::render(const AptCIH *pCur, AptRenderingContext *pRenderingContext, AptMaskRenderOperation eMaskOperation, int nMaskDepth, AptAnimLevelE eAnimLevels, bool bUseDepthCompare)
{
    // Inside a mask everything is a part of the mask.
    if (eMaskOperation != AptMaskRenderOperation_None)
    {
        for (; pCur != NULL; pCur = pCur->GetDisplayListNext())
        {
            pCur->render(pRenderingContext, eMaskOperation, nMaskDepth);
        }
        return;
    }

    SortedArrayMask masks;

    // Clippers that directly follow each other build one mask together, and share a depth.
    bool addingMasks = false;
    int nClipperDepth = nMaskDepth;

    for (; pCur != NULL; pCur = pCur->GetDisplayListNext())
    {
        // filter out the levels that are not to be displayed.
        // this is used only at root levels, below root level in tree bUseDepthCompare is set to false
        if (bUseDepthCompare && !((1 << pCur->GetDepth()) & eAnimLevels))
        {
            continue;
        }

        // remove all clipping layers (Masks) that have a clip depth less then the depth of the item we are about to render.
        while (masks.getLast() != NULL && masks.getLast()->pClipper->GetCharacterInst()->GetClipDepth() < pCur->GetDepth())
        {
            masks.getLast()->pClipper->render(pRenderingContext, AptMaskRenderOperation_Subtract, masks.getLast()->nMaskDepth);
            masks.removeLast();
            addingMasks = false;
        }

        if (pCur->isUndefined() || pCur->IsLevelInst() || pCur->IsMask())
        {
            continue;
        }

        if (pCur->GetCharacterInst()->GetClipDepth() >= 0) // this obj is a clipper, not a drawn object
        {
            if (!addingMasks)
            {
                nClipperDepth = masks.getInnerDepth(nMaskDepth);
                addingMasks = true;
            }
            pCur->render(pRenderingContext, AptMaskRenderOperation_Add, nClipperDepth);
            masks.insert(pCur, nClipperDepth);
            continue;
        }

        if (!pCur->GetCharacterInst()->GetIsVisible())
        {
            continue;
        }

        addingMasks = false;
        const int nDepth = masks.getInnerDepth(nMaskDepth);
        const AptCIH *pMask = pCur->HasMask() ? pCur->GetMask() : NULL;
        if (pMask != NULL)
        {
            RenderDynamicMask(pMask, pRenderingContext, AptMaskRenderOperation_Add, nDepth);
            pCur->render(pRenderingContext, eMaskOperation, nDepth + 1);
            RenderDynamicMask(pMask, pRenderingContext, AptMaskRenderOperation_Subtract, nDepth);
        }
        else
        {
            pCur->render(pRenderingContext, eMaskOperation, nDepth);
        }
    }

    // OK, Done, clear any masks we have may have left.
    while (masks.getLast() != NULL)
    {
        masks.getLast()->pClipper->render(pRenderingContext, AptMaskRenderOperation_Subtract, masks.getLast()->nMaskDepth);
        masks.removeLast();
    }
}

void AptDisplayList::GetBoundingRect(AptRenderingContext *pRenderingContext, const AptMatrix * pCurrentTransform, AptRect *pRect) const
{
    AptCIH *pCur = pState->GetFirstItem();

    while (pCur)
    {
        if (!pCur->isUndefined() && !pCur->IsLevelInst() && pCur->GetCharacterInst()->GetClipDepth() < 0)
        {
            pCur->GetBoundingRect(pRenderingContext, pCurrentTransform, pRect);
        }

        pCur = pCur->GetDisplayListNext();
    }
}

// Goes through all the AptCIHs in this displaylist and ticks them to next frame.
uint32_t AptDisplayList::tick(AptAnimLevelE eAnimLevels, bool bUseDepthCompare)
{
    AptCIH *pCur = pState->GetFirstItem();
    uint32_t bState = 0;

    while (pCur)
    {
        AptCIH *next = pCur->GetDisplayListNext();

        // added new comparison to filter out levels to be ticked.
        // this will be used only at root levels, below root level in tree bUseDepthCompare is set to false
        if (bUseDepthCompare)
        {
            if (!(((int)(1 << pCur->GetDepth())) & eAnimLevels))
            {
                pCur = next;
                continue ;
            }
        }
        else if(pCur->GetCIHState() == AptCIH::AptCIHState_Unloaded)
        {
            pCur = next;
            continue;
        }

        if (pCur->IsSpriteInstBase() || pCur->IsButtonInst())
        {
            bState |= pCur->tick();
        }
        pCur = next;
    }
    return bState;
}

// Generalized function processing displaylist recursively.
uint32_t AptDisplayList::GeneralisedProcess(AptDisplayList * pDL, void * pVoid, AptAnimLevelE eAnimLevels, bool bUseDepthCompare)
{
    AptCIH *pCur = pDL->getState()->GetFirstItem();
    uint32_t bState = 0;

    while (pCur)
    {
        AptCIH *next = pCur->GetDisplayListNext();

        // added new comparison to filter out levels to be ticked.
        // this will be used only at root levels, below root level in tree bUseDepthCompare is set to false
        if (bUseDepthCompare)
        {
            if (!(((int)(1 << pCur->GetDepth())) & eAnimLevels))
            {
                pCur = next;
                continue ;
            }
        }

        bState |= AptCIH::GeneralisedProcess(pCur, pVoid) ;
        pCur = next;
    }
    return bState;
}

// Clear this display list, properly dereferencing pool elements and such.
// This function removes all items from the current display list.
void AptDisplayList::clear(bool bClean)
{
    if (!pState)
    {
        return ;
    }
    AptCIH *pCur = pState->GetFirstItem();
    AptCIH *pNext;

    while (pCur)
    {
        pNext = pCur->GetDisplayListNext();
        APT_INC(pCur);  // Keep pCur Alive until we are done cleaning it up!
        removeObject(pCur);
        if(bClean)
        {
            pCur->setGCRoot(0);
            pCur->ClearCIH(true);
        }
        if ((gpValuesToRelease->GetNumValues() != 0) && (gAptActionInterpreter.stack.GetSize() == 0))
        {
            //  There are some values to collect, we do it
            //  The same test is done internally but by doing that we avoid to call this function
            //  if not needed
            gpValuesToRelease->ReleaseValues();
        }
        APT_DEC(pCur);
        pCur = pNext;
    }
}

// this will be called only from GetTarget()->GetAnimationTarget()->PreDestroy to clear of the display list.
// it should also delete the pState  and set it to null so ~displayList will not try to delete/clear it again.
void AptDisplayList::PreDestroy()
{
    if(pState != NULL)
    {
        APT_ASSERT(pState);
        clear() ;
        delete  pState;
        pState = NULL;
    }
}

// Uses a new state struct.
void AptDisplayList::useState(AptDisplayListState *pNewState)
{
    pState = pNewState;
}

// Fully removes an item from the display list
//
// Removes an item from the display list, removes the object from any listener sets it was in, and
// removes the instance of it in the parent hash.
void AptDisplayList::RemoveFromDisplayList(AptNativeHash *pHash, AptCIH *pTmp)
{
    removeObject(pTmp);
}

// Adds an item to the display list
//
// This function creates a new AptCIH out of the AptPseudoCIHT object in the display list
//
// -Removed the _addToSetCaches since it gets called in placeObject
AptCIH * AptDisplayList::AddToDisplayList(AptNativeHash *pHash, AptPseudoCIHT *pNewControl, AptCIH *pParentCIH)
{
    AptCharacterAnimation *pTmpAnim = &pParentCIH->GetCharacterInst()->GetCharacterConst()->pParentAnim->animation;

    pTmpAnim->ExecuteInitActions(pParentCIH, pNewControl->pControl->placeObject2.nCharacterID);

    AptCIH *pTmp = placeObject(pNewControl, pParentCIH);

    if(pTmp->GetInstanceName().IsEmpty() == false)
    {
        pHash->Set(&pTmp->GetInstanceName(), pTmp);
    }

    GetTarget()->GetAnimationTarget()->AddNewInst(pTmp);
    return pTmp;
}

// Replaces an item in the display list with the AptPseudoCIHT object
//
// If pCharacter is a valid pointer, this will remove pOriginalItem from the display list and then add
// the new item in its place.
void AptDisplayList::ReplaceDisplyListItem(AptNativeHash *pHash, AptCIH *pOriginalItem, AptPseudoCIHT *pNewItem, AptCIH *pParent)
{
    APT_ASSERT(pNewItem->nDepth == pOriginalItem->GetDepth());

    const AptPseudoData2T *pInfo = pNewItem->pControlInfo2;

    if(pInfo != NULL && pInfo->pCharacter != NULL)
    {
        RemoveFromDisplayList(pHash, pOriginalItem);
        AddToDisplayList(pHash, pNewItem, pParent);
    }
    else if(pInfo != NULL)    // If pCharacter is NULL, then this is a placeObject control that simply updates the original cih
    {
        if(!pOriginalItem->GetASChanged() )
        {
            if(pInfo->eFlags & AptPlaceObjectFlag_CXForm)
            {
                pOriginalItem->GetColorMatrixWritable()->AptUint32CXFormCopy(pInfo->ncxform);
            }
            if(pInfo->eFlags & AptPlaceObjectFlag_Matrix)
            {
                pOriginalItem->GetPositionMatrixWritable()->AptMatrixCopy(pInfo->matrix);
            }
        }
    }
}

// Merges two display lists
//
// In the event of a GotoAndX call, Apt will have two separate display lists to merge; one being the original current display list, and the other being the
// new GotoAndX display list.  This function will then merge the two, adding or removing anything so that the final display list will represent the
// frame that was GotoAndX'ed to.
void AptDisplayList::mergeState(AptPseudoDisplayList *pNewState, AptNativeHash *pOrigObject, bool bJumpAhead)
{
    AptPseudoCIHT *pNewControl = pNewState->GetFirstItem();
    APT_ASSERT(pState);
    AptCIH *pCurrentCIH = pState->GetFirstItem();

    while(pCurrentCIH != NULL)
    {
        if (pCurrentCIH->GetDepth() >= AptDisplayList::BASE_MOVIE_DEPTH)
        {
            // If the current pCurrentCIH nDepth is >= 16384, then these are items that were places via actionscript
            //  and should always be kept in the current display list.
            while (pNewControl && pNewControl->nDepth < pCurrentCIH->GetDepth())
            {
                if(pNewControl->pControl->eType == AptControlType_PlaceObject2)                 // we only need to add the place object control
                {
                    AddToDisplayList(pOrigObject, pNewControl, pNewState->GetParentSprite());
                }
                else    // AptControlType_RemoveObject2
                {
                    // We can ignore the removeObject control here since it was never in the main display list
                }
                pNewControl = pNewControl->GetDisplayListNext();
            }
            APT_ASSERT(pNewControl == NULL);        // there should never be any dupes in the target
            break;
        }

        if(pNewControl && (pNewControl->nDepth == pCurrentCIH->GetDepth()))
        {
            // Here we have a clash of items at the same depth, we need to pick which one we want, the new or the old one
            if(pCurrentCIH->IsSpriteInstBase() && pCurrentCIH->GetSpriteInstBase()->GetCreatedDynamic())
            {
                pCurrentCIH = pCurrentCIH->GetDisplayListNext();
                pNewControl = pNewControl->GetDisplayListNext();
                continue;
            }

            AptCIH *pTmpNext = pCurrentCIH->GetDisplayListNext();

            if(pNewControl->pControl->eType == AptControlType_PlaceObject2)
            {
                int32_t nFrameCreated = -1;
                const AptCharacter* pCharacter = NULL;
                int32_t eControlFlags = 0;
                const AptMatrix* pMatrix = NULL;
                const AptUint32CXForm* pCXForm = NULL;

                bool bHaveControlInfo = false;

                if(pNewControl->pControl->eType == AptControlType_PlaceObject2 && pNewControl->pControlInfo2 )
                {
                    nFrameCreated = pNewControl->pControlInfo2->nFrameCreated;
                    pCharacter = pNewControl->pControlInfo2->pCharacter;
                    eControlFlags = pNewControl->pControlInfo2->eFlags;
                    bHaveControlInfo = true;
                    pMatrix = pNewControl->pControlInfo2->matrix;
                    pCXForm = pNewControl->pControlInfo2->ncxform;
                }

                // Here we have a placeObject2 place control, we need to make a choice as to which to keep
                if( bHaveControlInfo
                    && ((nFrameCreated == pCurrentCIH->GetCreatedOnFrame())
                    || pCurrentCIH->IsAnimationInst())
                    )
                {
                    if(pCharacter == NULL)
                    {
                        if( !pCurrentCIH->GetASChanged() )
                        {
                            if(eControlFlags & AptPlaceObjectFlag_CXForm)
                            {
                                pCurrentCIH->GetColorMatrixWritable()->AptUint32CXFormCopy(pCXForm);
                            }

                            if(eControlFlags & AptPlaceObjectFlag_Matrix)
                            {
                                pCurrentCIH->GetPositionMatrixWritable()->AptMatrixCopy(pMatrix);
                            }
                        }
                    }
                    else
                    {
                        APT_ASSERT(bHaveControlInfo);

                        if((   pCurrentCIH->GetCharacterInst()->GetCharacterType() == pCharacter->eType
                            && pCharacter == pCurrentCIH->GetCharacterInst()->GetCharacterConst()
                            && nFrameCreated == pCurrentCIH->GetCreatedOnFrame())
                            || pCurrentCIH->IsAnimationInst())
                        {
                            // Here we leave the original item and copy over the place object information.
                            if( !pCurrentCIH->GetASChanged() )
                            {
                                if(eControlFlags & AptPlaceObjectFlag_CXForm)
                                {
                                    pCurrentCIH->GetColorMatrixWritable()->AptUint32CXFormCopy(pCXForm);
                                }
                                else
                                {
                                    pCurrentCIH->GetColorMatrixWritable()->AptCXFormCopy(&gIdentityCXForm);
                                }

                                // Only move Matrix if the flag is set.
                                if(eControlFlags & AptPlaceObjectFlag_Matrix)
                                {
                                    pCurrentCIH->GetPositionMatrixWritable()->AptMatrixCopy(pMatrix);
                                }
                            }
                        }
                        else            // Replace the original item with the new one
                        {
                            ReplaceDisplyListItem(pOrigObject, pCurrentCIH, pNewControl, pNewState->GetParentSprite());
                        }
                    }
                }
                else            // Replace the original item with the new one
                {
                    ReplaceDisplyListItem(pOrigObject, pCurrentCIH, pNewControl, pNewState->GetParentSprite());
                }
            }
            else
            {
                RemoveFromDisplayList(pOrigObject, pCurrentCIH);
            }
            pNewControl = pNewControl->GetDisplayListNext();
            pCurrentCIH = pTmpNext;
        }
        else if (pNewControl == NULL || (pNewControl->nDepth > pCurrentCIH->GetDepth()))
        {
            // Depending on whether bJumpAhead is true, here we have a new item that is higher then the current CIH,
            //  so we have to catch up the pCurrentCIH pointer to the pNewControl
            AptCIH *pCurrentCIHNext = pCurrentCIH->GetDisplayListNext();
            if(bJumpAhead)
            {
                // Here, since we are starting from the original display list state, we can ignore this case since we need to keep this pCurrentCIH in the display list
                // Do nothing
            }
            else
            {
                // Here we start from frame 0, so if there are any pNewControls higher than the pCurrentCIH, we must remove them from
                //  the original display list since they no longer belong in the original display list in the frame jumped to.
                {
                    RemoveFromDisplayList(pOrigObject, pCurrentCIH);
                }
            }
            pCurrentCIH = pCurrentCIHNext;
        }
        else    // pNewControl.nDepth < pCurrentCIH.nDepth
        {
            // here we have an item we want to simply add to the main display list
            while (pNewControl)
            {
                if (pNewControl->nDepth >= pCurrentCIH->GetDepth())
                {
                    break;
                }
                if(pNewControl->pControl->eType == AptControlType_PlaceObject2)
                {
                    AddToDisplayList(pOrigObject, pNewControl, pNewState->GetParentSprite());
                }
                else
                {
                    // We have a removeObject2 so we can ignore it
                }
                pNewControl = pNewControl->GetDisplayListNext();
            }
        }
    }

    if (pNewControl)
    {
        // Now, we need add all extra items to the main display list
        while (pNewControl)
        {
            if(pNewControl->pControl->eType == AptControlType_PlaceObject2)
            {
                AddToDisplayList(pOrigObject, pNewControl, pNewState->GetParentSprite());
            }
            else
            {
                // Do nothing since we are working solely from the pseudo items
            }
            pNewControl = pNewControl->GetDisplayListNext();
        }
    }
}

void AptDisplayList::validate(AptCIH *pParent)
{
    APT_ASSERT(pState);
    AptCIH *pSourceCur = pState->GetFirstItem();

    while (pSourceCur)
    {
        if (pSourceCur->GetDisplayListParent() != pParent)
        {
            APT_ASSERT(0);
        }

        if (pParent && (pSourceCur->GetInstanceName().IsEmpty() == false) && !pSourceCur->isUndefined())
        {
            AptCIH *pParentInst = pSourceCur->GetDisplayListParent();
            APT_ASSERT(pParentInst->IsSpriteInstBase());
            AptHashItem *pItem = NULL;

            for (pItem = pParentInst->GetCharacterInst()->GetNativeHash()->GetFirstItem(); pItem != NULL; pItem = pParentInst->GetCharacterInst()->GetNativeHash()->GetNextItem(pItem))
            {
                AptValue *  pValue = pItem->mValue;
                if (!pValue->isCIH())
                    continue;

                if (pValue == pSourceCur || (pItem->Key == pSourceCur->GetInstanceName()))
                {
                    break;
                }
            }
        }

        if (pSourceCur->IsSpriteInstBase())
        {
            pSourceCur->GetSpriteInstBase()->mDisplayList.validate(pSourceCur);
        }
        if (pSourceCur->IsButtonInst())
        {
            pSourceCur->GetButtonInst()->mDisplayList.validate(pSourceCur) ;
        }

        pSourceCur = pSourceCur->GetDisplayListNext();
    }
}

// Goes thru all the nodes of list and calls HasRenderData() on every item.
// Returns true if any AptCIH item in list has a render/displayable data.
bool  AptDisplayListState::HasRenderData() const
{
    const AptCIH * pTemp =  pHead ;
    while (pTemp)
    {
        if (pTemp->HasRenderData())
        {
            return (true) ;
        }
        pTemp = pTemp->GetDisplayListNext() ;
    }
    return (false);
}

AptDisplayListState::AptDisplayListState():
    pHead(NULL)
{
}

AptDisplayListState::~AptDisplayListState()
{
    APT_ASSERT(pHead == NULL);
    pHead = NULL;
}
