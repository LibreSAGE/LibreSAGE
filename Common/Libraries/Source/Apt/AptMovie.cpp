// (c) 2005 Electronic Arts Inc.

#include "_Apt.h"
#include "AptTarget.h"
#include "AptAnimationTarget.h"

#include "MainInline.h"
#include "Display/AptDisplayListState.h"

void AptMovie::resolve(unsigned char *pBase, AptConstFile *aConstantFile, intptr_t *pnCurrentConstantIndex)
{
    APT_ASSERT(!phLabels);
    phLabels = new AptNativeHash(APTMOVIE_LABELHASHSIZE);

    APT_RESOLVE(aFrames);
    for (int i = 0; i < (int)nFrames; i++)
    {
        APT_RESOLVE(aFrames[i].apControls);
        for (int j = 0; j < aFrames[i].nControls; j++)
        {
            APT_RESOLVE(aFrames[i].apControls[j]);
            switch (aFrames[i].apControls[j]->eType)
            {
                case (AptControlType_DoAction):
                {
                    APT_RESOLVE(aFrames[i].apControls[j]->action.actions.aActionStream);
                    AptActionInterpreter::resolveStream(aFrames[i].apControls[j]->action.actions.aActionStream, pBase, aConstantFile, pnCurrentConstantIndex);
                }

                break;
                case AptControlType_DoInitAction:
                {
                    APT_RESOLVE(aFrames[i].apControls[j]->initAction.actions.aActionStream);
                    AptActionInterpreter::resolveStream(aFrames[i].apControls[j]->initAction.actions.aActionStream, pBase, aConstantFile, pnCurrentConstantIndex);
                }

                break;
                case AptControlType_PlaceObject2:
                {
                    APT_RESOLVE(aFrames[i].apControls[j]->placeObject2.szName);
                    APT_RESOLVE(aFrames[i].apControls[j]->placeObject2.pActions);
                    AptEventActionSet *pActions = aFrames[i].apControls[j]->placeObject2.pActions;
                    if (pActions)
                    {
                        APT_RESOLVE(pActions->aEventActions);
                        for (int k = 0; k < pActions->nEventActions; k++)
                        {
                            APT_RESOLVE(pActions->aEventActions[k].actions.aActionStream);
                            AptActionInterpreter::resolveStream(pActions->aEventActions[k].actions.aActionStream, pBase, aConstantFile, pnCurrentConstantIndex);
                        }
                    }
                }
                break;
                case AptControlType_FrameLabel:

                {
                    APT_RESOLVE(aFrames[i].apControls[j]->frameLabel.szLabel);
                    // Add this label to the hash of frame labels
                    AptNativeString     strLabel(aFrames[i].apControls[j]->frameLabel.szLabel);
                    phLabels->Set(&strLabel, AptInteger::Create(i));
                }

                break;
                default:
                {
                }
            }
        }
    }
}

void AptMovie::unresolve(unsigned char *pBase, intptr_t *pnCurrentConstantIndex)
{
    for (int i = 0; i < (int)nFrames; i++)
    {
        for (int j = 0; j < aFrames[i].nControls; j++)
        {
            switch (aFrames[i].apControls[j]->eType)
            {
                case (AptControlType_DoAction):
                {
                    AptActionInterpreter::unresolveStream(aFrames[i].apControls[j]->action.actions.aActionStream, pBase, pnCurrentConstantIndex);
                    APT_UNRESOLVE(aFrames[i].apControls[j]->action.actions.aActionStream);
                }

                break;
                case AptControlType_DoInitAction:
                {
                    AptActionInterpreter::unresolveStream(aFrames[i].apControls[j]->initAction.actions.aActionStream, pBase, pnCurrentConstantIndex);
                    APT_UNRESOLVE(aFrames[i].apControls[j]->initAction.actions.aActionStream);
                    // instead of making this as -1 we had made it -ve so here at the time of unresolving the file we can just again negate it and
                    // get the original value back so we will not fail on verifyunresolve_apt in testsuite.
                    if(aFrames[i].apControls[j]->initAction.nSpriteID < 0)
                    {
                        aFrames[i].apControls[j]->initAction.nSpriteID = -aFrames[i].apControls[j]->initAction.nSpriteID ;
                    }
                }

                break;
                case AptControlType_PlaceObject2:
                {
                    AptEventActionSet *pActions = aFrames[i].apControls[j]->placeObject2.pActions;
                    if (pActions)
                    {
                        for (int k = 0; k < pActions->nEventActions; k++)
                        {
                            AptActionInterpreter::unresolveStream(pActions->aEventActions[k].actions.aActionStream, pBase, pnCurrentConstantIndex);
                            APT_UNRESOLVE(pActions->aEventActions[k].actions.aActionStream);
                        }
                        APT_UNRESOLVE(pActions->aEventActions);
                    }
                    APT_UNRESOLVE(aFrames[i].apControls[j]->placeObject2.szName);
                    APT_UNRESOLVE(aFrames[i].apControls[j]->placeObject2.pActions);
                }
                break;
                case AptControlType_FrameLabel:

                {
                    APT_UNRESOLVE(aFrames[i].apControls[j]->frameLabel.szLabel);
                }

                break;
                default:
                {
                }
            }
            APT_UNRESOLVE(aFrames[i].apControls[j]);
        }
        APT_UNRESOLVE(aFrames[i].apControls);
    }

    APT_UNRESOLVE(aFrames);

    if (phLabels != NULL)
    {
        phLabels->DestroyGCPointers();
        delete phLabels;
        phLabels = NULL;
    }
}

// Run through the display list and create a temporary list
//
// This function replaces the need to create an actual display list for a merge.  This function creates a pseudo list of the new state for the main
// display list to take.  It is later used to create, remove, and update the main display list reducing the amount of work the old algorithm use to take.
void AptMovie::DoTemporaryFrameControls(AptPseudoDisplayList *pPseudoDisplayList, int nFrame) const
{
    APT_ASSERT(nFrame >= 0 && nFrame < (int)nFrames);
    if(nFrame < 0)
        return;

    AptCIH *pSprInst = pPseudoDisplayList->GetParentSprite();

    for (int i = 0; i < aFrames[nFrame].nControls; i++)
    {
        AptControl *pControl = aFrames[nFrame].apControls[i];
        APT_ASSERT(nFrame == pSprInst->GetSpriteInstBase()->mnFrame);
        switch (pControl->eType)
        {
            case AptControlType_PlaceObject2:
            {
                AptCharacter *pCharacter = NULL;
                AptPseudoCIHT *pPrev, *pItem;
                AptControlPlaceObject2 *pPlaceObject2 = &pControl->placeObject2;
                const int nDepth = pPlaceObject2->nDepth;
                const int nCharacterID = pPlaceObject2->nCharacterID;

                pPseudoDisplayList->FindInst(nDepth, &pPrev, &pItem);
                if(nCharacterID != -1)
                {
                    pCharacter = pSprInst->GetCharacterInst()->GetCharacterConst()->pParentAnim->animation.apCharacters[nCharacterID];
                }

                if(pItem != NULL && nCharacterID == -1)
                {
                    // If there nCharacterID is -1 and one of the four flags are true, we only update the desired information in pItem.
                    APT_ASSERT(pItem->pControlInfo2 != NULL);

                    pItem->pControlInfo2->matrix = pPlaceObject2->eFlags & AptPlaceObjectFlag_Matrix ? &pPlaceObject2->matrix : pItem->pControlInfo2->matrix;
                    pItem->pControlInfo2->ncxform = pPlaceObject2->eFlags & AptPlaceObjectFlag_CXForm ? &pPlaceObject2->ncxform : pItem->pControlInfo2->ncxform;
                    pItem->pControlInfo2->pActions = pPlaceObject2->eFlags & AptPlaceObjectFlag_Actions ? pPlaceObject2->pActions : pItem->pControlInfo2->pActions;
                    pItem->pControlInfo2->fRatio = pPlaceObject2->eFlags & AptPlaceObjectFlag_Ratio ? pPlaceObject2->fRatio : pItem->pControlInfo2->fRatio;
                    pItem->pControlInfo2->eFlags = (AptPlaceObjectFlags)(pItem->pControlInfo2->eFlags | pPlaceObject2->eFlags);
                }
                else
                {
                    pPseudoDisplayList->Insert(new AptPseudoCIHT(pControl, nFrame, nDepth, pCharacter));// , pPrev, pItem);
                }
                break;
            }
            case AptControlType_RemoveObject2:
            {
                pPseudoDisplayList->Insert(new AptPseudoCIHT(pControl, nFrame, pControl->removeObject2.nDepth, NULL));
                break;
            }

            case AptControlType_StartSound:
                {
                    if(pSprInst != NULL && nFrame == 0)
                    {
                        gAptFuncs.pfnStartSound(pSprInst->GetCharacterInst()->GetCharacterConst()->pParentAnim->animation.apCharacters[pControl->startSound.nID]->sound.zID, NULL);
                    }
                break;
                }
            case AptControlType_BackgroundColour:
            case AptControlType_DoAction:
            case AptControlType_DoInitAction:
            case AptControlType_FrameLabel:
            case AptControlType_StartSoundStream:
                break;
            default:
            {
                APT_ASSERT(NOT_REACHED);
            }
        }
    }
}
// Executes the frame controls for the given sprite
//
// Flash uses frame controls to execute the flow of a movie.  The frame controls indicates the state of a sprite for any given frame.
void AptMovie::doFrameControls(AptDisplayList *pDisplayList, AptCIH *pInst, int nFrame) const
{
    APT_ASSERT(nFrame >= 0 && nFrame < (int)nFrames);

    // This has been moved from the normal for loop to a separate for loop as
    // we need to do all the initclip first and then go ahead and execute all other tags.
    // BUG fix -550 #initclip not running soon enough
    for (int i = 0; i < aFrames[nFrame].nControls; i++)
    {
        AptControl *pControl = aFrames[nFrame].apControls[i];
        if (pControl->eType == AptControlType_DoInitAction)
        {
            if(pControl->initAction.nSpriteID >= 0)
            {
                // This is done so DoInitActions will only happen once.  nSpriteID was never used, so rather than adding a new value to the structre,
                //  this variable was used to ensure initclip actions only happen once.

                APT_DEFINE_ACTION_SETUP(pInst, NULL, "AptDoFrameControls", AptActionType_Initclip);
                void * pSavedValue   = gAptActionInterpreter.PrepareForExecution(&oActionSetup);

                AptCharacterInst * pCharacterInst = pInst ? pInst->GetRootAnimation()->GetAnimationInst() : NULL ;

                gAptActionInterpreter.runStream(pControl->initAction.actions.aActionStream, pInst, -1, pCharacterInst);

                // instead of making this as -1 we will make it -ve so at the time of unresolving the file we can just again negate it and
                // get the original value back so we will not fail on verifyunresolve_apt in testsuite.
                // we are checking for nSpriteID >=0 above in if condition so this will still work.
                pControl->initAction.nSpriteID = -pControl->initAction.nSpriteID;

                gAptActionInterpreter.CleanupAfterExecution(pSavedValue, &oActionSetup);  // oActionSetup is defined by the macro
            }
        }
    }

    for (int i = 0; i < aFrames[nFrame].nControls; i++)
    {
        AptControl *pControl = aFrames[nFrame].apControls[i];
        switch (pControl->eType)
        {
            // APT_CASE(AptControlType_BackgroundColour)
            case AptControlType_BackgroundColour:
            {
                if(gbBackgroundColorSet == false)
                {
                    gAptFuncs.pfnSetBackgroundColour(pControl->backgroundColour.nColour);
                    gbBackgroundColorSet = true;
                }
            }

            break;
            case AptControlType_PlaceObject2:
            {
                AptCharacterAnimation *pTmpAnim = &pInst->GetCharacterInst()->GetCharacterConst()->pParentAnim->animation;

                pTmpAnim->ExecuteInitActions(pInst, pControl->placeObject2.nCharacterID);

                // It has to be called even if nCharacterID is < 0. This is triggering an issue sometimes, but it has to be treated inside placeObject
                pDisplayList->placeObject(&pControl->placeObject2, pInst);
            }

            break;
            case AptControlType_DoAction:

            {
            }

            break;
            case AptControlType_DoInitAction:

            {
                // no need to do this any more in here as it is already done in a separate loop above.
            }

            break;
            case AptControlType_RemoveObject2:

            {
                pDisplayList->removeObject(&pControl->removeObject2);
            }

            break;
            case AptControlType_FrameLabel:

            {
            }

            break;
            case AptControlType_StartSound:

            {
                APT_ASSERT(pInst);
                gAptFuncs.pfnStartSound(pInst->GetCharacterInst()->GetCharacterConst()->pParentAnim->animation.apCharacters[pControl->startSound.nID]->sound.zID, NULL);
            }

            break;
            case AptControlType_StartSoundStream:

            {
                APT_DEBUGPRINT(APT_DEBUG_MSG_WARNING_LVL, "warning: soundstream level is always 0\n");
            }

            break;
            default:
            {
                APT_ASSERT(NOT_REACHED);
            }
        }
    }
}

void AptMovie::runFrameActions(AptCIH *pInst, int nFrame) const
{
    for (int i = 0; i < aFrames[nFrame].nControls; i++)
    {
        AptControl *pControl = aFrames[nFrame].apControls[i];
        if (pControl->eType == AptControlType_DoAction)
        {
            APT_DEFINE_ACTION_SETUP(pInst, NULL, "AptFrameActions", AptActionType_FrameActions);
            void * pSavedValue   = gAptActionInterpreter.PrepareForExecution(&oActionSetup);
            AptCharacterInst * pCharacterInst = pInst ? pInst->GetRootAnimation()->GetAnimationInst() : NULL ;
            gAptActionInterpreter.runStream(pControl->action.actions.aActionStream, pInst, -1, pCharacterInst);
            gAptActionInterpreter.CleanupAfterExecution(pSavedValue, &oActionSetup);  // oActionSetup is defined by the macro
        }
    }
}

void AptMovie::queueFrameActions(AptCIH *pInst, int nFrame) const
{
    for (int i = 0; i < aFrames[nFrame].nControls; i++)
    {
        AptControl *pControl = aFrames[nFrame].apControls[i];
        if (pControl->eType == AptControlType_DoAction)
        {
            GetTarget()->GetAnimationTarget()->AddActionBack(&pControl->action.actions, pInst, gNullInput
                );
        }
    }
}

int AptMovie::labelToFrame(const AptNativeString * pLabel) const
{
    if ( !pLabel )
    {
        APT_DEBUGPRINT(APT_DEBUG_MSG_WARNING_LVL, "WARNING: AptMovie::labelToFrame: movie not yet loaded\n" );
        return -1;
    }
    APT_ASSERT(phLabels);
    AptValue *pFrame = phLabels->Lookup(pLabel);
    if (pFrame)
        return pFrame->toInteger();
    else
        return -1;
}
