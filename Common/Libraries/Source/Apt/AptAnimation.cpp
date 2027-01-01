// (c) 2005 Electronic Arts Inc.

#include "_Apt.h"
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include "Display/AptDisplayListState.h"
#include "AptTarget.h"

#include "MainInline.h"

#define CHECK_DEQUE_BOUNDS( pCur ) APT_ASSERT( pCur >= &aActionPool[0] ); \
                                   APT_ASSERT( pCur < &aActionPool[ m_iActionPoolSize ] );

#define APT_SAVEINPUTS_RECORD_SIZE       8

// Memory maps the .apt file to the AptCharacterAnimation structure
void AptCharacterAnimation::Fixup(void *pAptData, AptConstFile *pConstFile, void *pUserData)
{
    int i;
    unsigned char *pBase = (unsigned char *)pAptData;

    APT_RESOLVE(apCharacters);

    // resolve exports first to pass down export names to pfnLoadSound
    APT_RESOLVE(aExports);
    for (i = 0; i < nExports; i++)
    {
        APT_RESOLVE(aExports[i].szName);
    }

    for (i = 0; i < nCharacters; i++)
    {
        APT_RESOLVE(apCharacters[i]);
        if (apCharacters[i])
        {
            APT_ASSERT((uintptr_t)apCharacters[i]->pParentAnim == 0x09876543);
            apCharacters[i]->pParentAnim = apCharacters[0];
            switch (apCharacters[i]->eType)
            {
                case AptCharacterType_Shape:
                    {
                        APT_ASSERT((intptr_t)apCharacters[i]->shape.pRenderUnit == i);
                        apCharacters[i]->shape.pRenderUnit = gAptFuncs.pfnLoadRenderingUnit(pUserData, i);
                    }

                    break;
                    case AptCharacterType_Text:

                    {
                        APT_RESOLVE(apCharacters[i]->text.szInitialText);
                        APT_RESOLVE(apCharacters[i]->text.szVariable);
                    }

                    break;
                    case AptCharacterType_Font:

                    {
                        APT_RESOLVE(apCharacters[i]->font.szName);
                        APT_RESOLVE(apCharacters[i]->font.apGlyphs);
                    }

                    break;
                    case AptCharacterType_Button:

                    {
                        int j;

                        APT_RESOLVE(apCharacters[i]->button.mHitTestVertexTable);
                        APT_RESOLVE(apCharacters[i]->button.mHitTestIndexTable);

                        APT_RESOLVE(apCharacters[i]->button.aButtonRecords);
                        APT_RESOLVE(apCharacters[i]->button.aActionConditions);
                        for (j = 0; j < apCharacters[i]->button.nActionConditions; j++)
                        {
                            APT_RESOLVE(apCharacters[i]->button.aActionConditions[j].actions.aActionStream);
                            AptActionInterpreter::resolveStream(apCharacters[i]->button.aActionConditions[j].actions.aActionStream, pBase, pConstFile, &nCurrentConstantIndex);
                        }
                        APT_RESOLVE(apCharacters[i]->button.pButtonSound);
                    }

                    break;
                    case AptCharacterType_Sprite:

                    {
                        apCharacters[i]->sprite.movie.resolve(pBase, pConstFile, &nCurrentConstantIndex);
                    }

                    break;
                    case AptCharacterType_Sound:

                    {
                        char * szLinkageName = NULL;

                        APT_ASSERT((intptr_t)apCharacters[i]->sound.zID == i);

                        for (int iExport = 0; iExport < nExports; iExport++)
                        {
                            if (aExports[iExport].nID == i)
                            {
                                szLinkageName = aExports[iExport].szName;
                            }
                        }
                        // The name is NULL for sounds that are not exported, which is valid in Flash.
                        apCharacters[i]->sound.zID = gAptFuncs.pfnLoadSound(pUserData, i, szLinkageName);
                    }

                    break;
                    case AptCharacterType_Bitmap:

                    {
                        APT_ASSERT((intptr_t)apCharacters[i]->bitmap.zID == i);
                        apCharacters[i]->bitmap.zID = gAptFuncs.pfnLoadTexture(pUserData, i);
                    }

                    break;
                    case AptCharacterType_Morph:

                    {
                    }

                    break;
                    case AptCharacterType_Animation:

                    {
                        apCharacters[i]->animation.movie.resolve(pBase, pConstFile, &nCurrentConstantIndex);
                        APT_ASSERT(i == 0);
                    }

                    break;
                    case AptCharacterType_StaticText:

                    {
                        int j;

                        APT_RESOLVE(apCharacters[i]->statictext.aRecords);
                        for (j = 0; j < apCharacters[i]->statictext.nFontRecords; j++)
                        {
                            APT_RESOLVE(apCharacters[i]->statictext.aRecords[j].aGlyphs);
                        }
                    }
                    break;
                    case AptCharacterType_Video:
                    {
                    }
                    break;
                    case AptCharacterType_None: // might be a packed texture
                    {
                    }
                    break;
                    default:
                    {
                        APT_ASSERT(NOT_REACHED);
                    }
            }
        }
    }

    APT_RESOLVE(aImports);
    for (i = 0; i < nImports; i++)
    {
        APT_RESOLVE(aImports[i].szFile);
        APT_RESOLVE(aImports[i].szName);
        aImports[i].file = GetTarget()->GetLoader()->Load(AptNativeString(aImports[i].szFile));
    }
}

// Calls the Fixup function to resolve the apt data from the newly loaded file
void AptCharacterAnimation::Resolve(void *pAptData, AptConstFile *pConstFile, void *pUserData)
{
    unsigned char *pBase = (unsigned char *)pConstFile;

    APT_RESOLVE(pConstFile->aConstants);

    nCurrentConstantIndex = 0;
    Fixup(pAptData, pConstFile, pUserData);

    APT_UNRESOLVE(pConstFile->aConstants);
}

intptr_t AptCharacterAnimation::UnmapCharacter(AptCharacter *mpCharacter)
{
    for (int i = 0; i < nCharacters; i++)
    {
        if (apCharacters[i] == mpCharacter) return i;
    }
    APT_ASSERT(NOT_REACHED);
    return (intptr_t)mpCharacter;
}

// This function will run through the animation and see if the passed in character id is imported.
//
// see above
int32_t AptCharacterAnimation::IsImport(int nID)
{
    for (int i = 0; i < nImports; i++)
    {
        if (aImports[i].nID == nID)
        {
            return i;
        }
    }
    return -1;
}

// This function will unresolve a animation
//
// This function will run through the character animation information and unresolve the memory allocated for it when it was loaded.
//
// - Added code to take affect for the change done in the isImport function above.
void AptCharacterAnimation::Unresolve(void *pAptData)
{
    intptr_t i;
    unsigned char *pBase = (unsigned char *)pAptData;

    nCurrentConstantIndex = 0;

    for (i = 0; i < nCharacters; i++)
    {
        if(apCharacters[i] == NULL)
        {
            continue;
        }
        if (apCharacters[i] && IsImport(i) == -1)
        {
            switch (apCharacters[i]->eType)
            {
                case AptCharacterType_Morph:
                {
                    apCharacters[i]->morph.pStartCharacter = (AptCharacter *)UnmapCharacter(apCharacters[i]->morph.pStartCharacter);
                    apCharacters[i]->morph.pEndCharacter = (AptCharacter *)UnmapCharacter(apCharacters[i]->morph.pEndCharacter);
                }
                break;
                case AptCharacterType_Button:
                {
                    AptCharacterButtonSound *pBS = apCharacters[i]->button.pButtonSound;
                    if (pBS)
                    {
                        if (pBS->pIdleToOverUp) pBS->pIdleToOverUp = (AptCharacter *)UnmapCharacter(pBS->pIdleToOverUp);
                        if (pBS->pOverDownToOverUp) pBS->pOverDownToOverUp = (AptCharacter *)UnmapCharacter(pBS->pOverDownToOverUp);
                        if (pBS->pOverUpToIdle) pBS->pOverUpToIdle = (AptCharacter *)UnmapCharacter(pBS->pOverUpToIdle);
                        if (pBS->pOverUpToOverDown) pBS->pOverUpToOverDown = (AptCharacter *)UnmapCharacter(pBS->pOverUpToOverDown);
                    }
                    APT_UNRESOLVE(apCharacters[i]->button.pButtonSound);
                }
                break;
                default:
                {
                }
            }
        }
    }

    for (i = 0; i < nCharacters; i++)
    {
        if (apCharacters[i] && IsImport(i) == -1)
        {
            switch (apCharacters[i]->eType)
            {
                case AptCharacterType_Sprite:
                {
                    apCharacters[i]->sprite.movie.unresolve(pBase, &nCurrentConstantIndex);
                }

                break;
                case AptCharacterType_Shape:

                {
                    if (apCharacters[i]->shape.pRenderUnit)
                    {
                        gAptFuncs.pfnFreeRenderingUnit(apCharacters[i]->shape.pRenderUnit);
                    }
                    apCharacters[i]->shape.pRenderUnit = (AptAssetRenderingUnit)i;
                }

                break;
                case AptCharacterType_Button:

                {
                    int j;

                    APT_UNRESOLVE(apCharacters[i]->button.mHitTestVertexTable);
                    APT_UNRESOLVE(apCharacters[i]->button.mHitTestIndexTable);

                    for (j = 0; j < apCharacters[i]->button.nButtonRecords; j++)
                    {
                        apCharacters[i]->button.aButtonRecords[j].pCharacter = (AptCharacter *)UnmapCharacter(apCharacters[i]->button.aButtonRecords[j].pCharacter);
                    }
                    APT_UNRESOLVE(apCharacters[i]->button.aButtonRecords);

                    for (j = 0; j < apCharacters[i]->button.nActionConditions; j++)
                    {
                        AptActionInterpreter::unresolveStream(apCharacters[i]->button.aActionConditions[j].actions.aActionStream, pBase, &nCurrentConstantIndex);
                        APT_UNRESOLVE(apCharacters[i]->button.aActionConditions[j].actions.aActionStream);
                    }
                    APT_UNRESOLVE(apCharacters[i]->button.aActionConditions);
                }

                break;
                case AptCharacterType_Font:

                {
                    APT_UNRESOLVE(apCharacters[i]->font.szName);

                    for (int j = 0; j < apCharacters[i]->font.nGlyphs; j++)
                    {
                        apCharacters[i]->font.apGlyphs[j] = (AptCharacter *)UnmapCharacter(apCharacters[i]->font.apGlyphs[j]);
                    }
                    APT_UNRESOLVE(apCharacters[i]->font.apGlyphs);
                }

                break;
                case AptCharacterType_Sound:

                {
                    gAptFuncs.pfnFreeSound(apCharacters[i]->sound.zID);
                    apCharacters[i]->sound.zID = (AptAssetSound)i;
                }

                break;
                case AptCharacterType_Text:

                {
                    int nFontID = apCharacters[i]->text.nFontID;
                    if ( nFontID < 0 )
                    {
                        apCharacters[i]->text.nFontID = -nFontID;
                    }
                    APT_UNRESOLVE(apCharacters[i]->text.szInitialText);
                    APT_UNRESOLVE(apCharacters[i]->text.szVariable);
                }

                break;
                case AptCharacterType_Bitmap:

                {
                    gAptFuncs.pfnFreeTexture(apCharacters[i]->bitmap.zID);
                    apCharacters[i]->bitmap.zID = (AptAssetTexture)i;
                }

                break;
                case AptCharacterType_Animation:

                {
                    apCharacters[i]->animation.movie.unresolve(pBase, &nCurrentConstantIndex);
                    APT_ASSERT(i == 0);
                }

                break;
                case AptCharacterType_StaticText:

                {
                    int j;

                    for (j = 0; j < apCharacters[i]->statictext.nFontRecords; j++)
                    {
                        APT_UNRESOLVE(apCharacters[i]->statictext.aRecords[j].aGlyphs);
                    }
                    APT_UNRESOLVE(apCharacters[i]->statictext.aRecords);
                }

                break;
                default:
                {
                }
            }
        }
    }

    for (i = 0; i < nImports; i++)
    {
        aImports[i].file = AptFilePtr(0);
        apCharacters[aImports[i].nID] = 0;
    }

    for (i = 0; i < nCharacters; i++)
    {
        if (apCharacters[i])
        {
            apCharacters[i]->pParentAnim = (AptCharacter *)0x09876543;
            APT_UNRESOLVE(apCharacters[i]);
        }
    }

    APT_UNRESOLVE(apCharacters);

    for (i = 0; i < nImports; i++)
    {
        APT_UNRESOLVE(aImports[i].szFile);
        APT_UNRESOLVE(aImports[i].szName);
    }

    for (i = 0; i < nExports; i++)
    {
        APT_UNRESOLVE(aExports[i].szName);
        if(aExports[i].nID < 0)
        {
            aExports[i].nID = -aExports[i].nID ;
        }
    }

    APT_UNRESOLVE(aImports);
    APT_UNRESOLVE(aExports);

    nCurrentConstantIndex = 0;
}

AptCharacterAnimationInst::AptCharacterAnimationInst(AptCharacter *pCharacter, AptFilePtr file) :
    AptCharacterSpriteInstBase(pCharacter)
{
    mnLeftoverTime = 0;
    mpFile = file; // this must be stored to keep a reference to it
}

AptCharacterAnimationInst::~AptCharacterAnimationInst()
{
    if(GetCharacterWritable() != NULL)
    {
        GetCharacterWritable()->animation.ResetInitIndicators();
    }
}

// Get SWF file version identifier from Apt data
//
// Function is dependant on the Apt file tag generated in the pipeline by swfc.pl
// Its format is: "Apt Data:1:X" where X is the Flash SWF version.
int32_t AptCharacterAnimationInst::GetSwfVersion()
{
    int     nRetVal;
    char*   sAptTag = (char*) mpFile->GetAptData();

    // expect "Apt Data:1:X", where X is the SWF version

    if(sAptTag[10]==':')
    {
        // convert from single digit to numeric value
        nRetVal = sAptTag[11] - '0';
    }
    else
    {
        // Assume SWF 6.
        nRetVal = 6;
    }
    return nRetVal;
}

// PreDestroy the object, mainly to keep compatibility with old __dec behavior.
void    AptCharacterAnimationInst::PreDestroy()
{
    mDisplayList.clear();                        // Added for nasty unload event bug, where file would unresolve before displaylist d-ctor
}

void AptCharacterAnimation::Link(AptCharacter *pParentAnim, void *pUserData)
{
    int i;

    for (i = 0; i < nImports; i++)
    {
        APT_ASSERT(apCharacters[aImports[i].nID] == NULL);
        apCharacters[aImports[i].nID] = aImports[i].file->FindExport(aImports[i].szName);
    }

    for (i = 0; i < nCharacters; i++)
    {
        if (apCharacters[i])
        {
            // The references between characters are indexes in the file. Those of imported characters were
            // replaced when their own animation was linked. An imported texture belongs to the other animation,
            // but the shapes of this one use it too.
            if (IsImport(i) != -1 && apCharacters[i]->eType != AptCharacterType_Bitmap)
            {
                continue;
            }

            switch (apCharacters[i]->eType)
            {
                case AptCharacterType_Morph:

                {
                    apCharacters[i]->morph.pStartCharacter = apCharacters[(uintptr_t)apCharacters[i]->morph.pStartCharacter];
                    apCharacters[i]->morph.pEndCharacter = apCharacters[(uintptr_t)apCharacters[i]->morph.pEndCharacter];
                }

                break;
                case AptCharacterType_Button:

                {
                    // This has to be done here and not in Fixup, because the characters can be imported.
                    for (int j = 0; j < apCharacters[i]->button.nButtonRecords; j++)
                    {
                        apCharacters[i]->button.aButtonRecords[j].pCharacter = apCharacters[(uintptr_t)apCharacters[i]->button.aButtonRecords[j].pCharacter];
                    }

                    AptCharacterButtonSound *pBS = apCharacters[i]->button.pButtonSound;
                    if (pBS)
                    {
                        if (pBS->pIdleToOverUp) pBS->pIdleToOverUp = apCharacters[(uintptr_t)pBS->pIdleToOverUp];
                        if (pBS->pOverDownToOverUp) pBS->pOverDownToOverUp = apCharacters[(uintptr_t)pBS->pOverDownToOverUp];
                        if (pBS->pOverUpToIdle) pBS->pOverUpToIdle = apCharacters[(uintptr_t)pBS->pOverUpToIdle];
                        if (pBS->pOverUpToOverDown) pBS->pOverUpToOverDown = apCharacters[(uintptr_t)pBS->pOverUpToOverDown];
                    }
                }

                break;
                case AptCharacterType_Font:

                {
                    int j;
                    for (j = 0; j < apCharacters[i]->font.nGlyphs; j++)
                    {
                        apCharacters[i]->font.apGlyphs[j] = apCharacters[(uintptr_t)apCharacters[i]->font.apGlyphs[j]];
                    }
                }

                break;
                case AptCharacterType_Bitmap:
                {
                    gAptFuncs.pfnBindTexture(pUserData, i, apCharacters[i]->bitmap.zID);
                }

                break;
                default:
                {
                }
            }
        }
    }
}

// This function will return the character ID of an imported item from the imported items character animation.
// This ID is different from the ID in the importing character animation.
int32_t AptCharacterAnimation::GetIDFromImportFile(int32_t nID)
{
    AptCharacter *pImportChar = aImports[nID].file->GetMainCharacter();
    for(int32_t i = 0; i < pImportChar[0].animation.nExports; i++)
    {
        if(strcmp(aImports[nID].szName, pImportChar[0].animation.aExports[i].szName) == 0)
        {
            return pImportChar[0].animation.aExports[i].nID;
        }
    }
    return -1;
}

// This will execute any init actions for items that are being placed in the DisplayList.
//
// If the item being placed is imported, we have to search for its initAction as well as any items on the first frame
// of the imported item.
void AptCharacterAnimation::ExecuteInitActions(AptCIH *pInst, int32_t nID)
{
    AptCharacterAnimation *pTmpAnim = this;
    const AptMovie *pMov = &pInst->GetCharacterInst()->GetCharacterConst()->sprite.movie;
    int32_t nImportIndex = pTmpAnim->IsImport(nID);

    // If this object is imported, update the pMov and the pTmpAnim pointers
    if(nImportIndex != -1)                                          // Here we have a place object for an imported item.
    {
        nID = pTmpAnim->GetIDFromImportFile(nImportIndex);          // Get the ID from the imported character's animation;  this is different from the id found in the importing character's animation
        if(nID != -1)
        {
            pTmpAnim = &(pTmpAnim->aImports[nImportIndex].file->GetMainCharacter()->animation);   // Update the animation pointer to point to the imported character's animation
            pMov = &(pTmpAnim->apCharacters[nID]->sprite.movie);    // Set the pMov pointer equal to the sprite from the new pTmpAnim
        }
    }

    if(pMov->nFrames > 0)                               // If this movie has any place objects on the first frame, we need to execute their #initclip blocks first
    {
        for(int32_t i = 0; i < pMov->aFrames[0].nControls; i++)
        {
            const AptControl* pControl = pMov->aFrames[0].apControls[i];
            // Do we have an imported item?  If so, we need to run the #initclip (if it has one)
            if(pControl->eType == AptControlType_PlaceObject2 && pControl->placeObject2.nCharacterID != -1)
            {
                pTmpAnim->ExecuteInitAction(pInst, pControl->placeObject2.nCharacterID);
            }
        }
    }
    if(nID != -1)
    {
        pTmpAnim->ExecuteInitAction(pInst, nID);       // Now, finally, we go execute the initActionfor this instance if it has one.
    }
}

// Executes the initAction clip code block for movie clips if found
void AptCharacterAnimation::ExecuteInitAction(AptCIH *pInst, int32_t nID)
{
    for(int32_t i = 0; i < movie.aFrames->nControls; i++)
    {
        AptControl *pInitTagControl = movie.aFrames->apControls[i];
        if(pInitTagControl->eType == AptControlType_DoInitAction && pInitTagControl->initAction.nSpriteID == nID)   // Check if is DoInitAction tag and if the IDs are the same
        {
            ExportClassDefinitionAssets(pInst);
            APT_DEFINE_ACTION_SETUP(pInst, NULL, "AptImported_Init_Actions", AptActionType_Initclip);
            void * pSavedValue   = gAptActionInterpreter.PrepareForExecution(&oActionSetup);
            AptCharacterInst * pCharacterInst = pInst ? pInst->GetRootAnimation()->GetAnimationInst() : NULL ;
            gAptActionInterpreter.runStream(movie.aFrames->apControls[i]->initAction.actions.aActionStream, pInst, -1, pCharacterInst); // Yes, execute the initAction for the item
            gAptActionInterpreter.CleanupAfterExecution(pSavedValue, &oActionSetup); // oActionSetup is defined by the macro
            pInitTagControl->initAction.nSpriteID = -pInitTagControl->initAction.nSpriteID;                         // Negate the ID so it only happens once.
            return;
        }
    }
}

// Reset initialization indicator so that the clip will not be presumed init'ed.
void AptCharacterAnimation::ResetInitIndicators()
{
    AptCharacter            *pChar;
    AptCharacterSprite      *pSpriteChar;
    AptFrame                *aFrames;
    AptControl              *pControl,
                            **apControls;
    AptControlDoInitAction  *initAction;
    for (int i = 0, sz = nCharacters; i < sz; i++)
    {
        if ((pChar = apCharacters[i]) != NULL)
        {
            switch (pChar->eType)
            {
            case AptCharacterType_Animation:
                pSpriteChar = &pChar->animation;
                break;
            case AptCharacterType_Sprite:
                pSpriteChar = &pChar->sprite;
                break;
            default:
                pSpriteChar = NULL;
                break;
            }
            if (pSpriteChar &&
                (aFrames = pSpriteChar->movie.aFrames) != NULL &&
                (apControls = aFrames->apControls)     != NULL)
            {
                for (int32_t i = 0, sz = aFrames->nControls; i < sz; i++)
                {
                    pControl = apControls[i];
                    if (pControl && pControl->eType == AptControlType_DoInitAction &&
                        (initAction = &(pControl->initAction))->nSpriteID < 0)// Check if is DoInitAction tag
                    {
                        initAction->nSpriteID = -initAction->nSpriteID;   // Un-negate the ID so that it can be re-init'ed.
                        break;
                    }
                }
            }
        }
    }
    AptExport *pExport;
    for (int i = 0, sz = nExports; i < sz; i++)
    {
        if ((pExport = &(aExports[i])) != NULL)
        {
            if (pExport->nID < 0)
            {
                pExport->nID = -pExport->nID;   // Un-negate the ID so that it can be re-init'ed.
            }
        }
    }
}

void AptCharacterAnimation::ExportClassDefinitionAssets(AptCIH *pInst)
{
    for(int32_t j = 0; j < nExports; j++)
    {
        if(aExports[j].nID < 0)
        {
            return;
        }
        if(strstr(aExports[j].szName, "__Packages.") != NULL)
        {
            int32_t nID = aExports[j].nID;
            for(int32_t k = 0; k < movie.aFrames->nControls; k++)
            {
                AptControl *pInitTC = movie.aFrames->apControls[k];
                if(pInitTC->eType == AptControlType_DoInitAction && pInitTC->initAction.nSpriteID == nID)
                {
                    APT_DEFINE_ACTION_SETUP(pInst, NULL, "AptImported_Init_Actions", AptActionType_Initclip);
                    void * pSavedValue   = gAptActionInterpreter.PrepareForExecution(&oActionSetup);
                    AptCharacterInst * pCharacterInst = pInst ? pInst->GetRootAnimation()->GetAnimationInst() : NULL ;
                    gAptActionInterpreter.runStream(movie.aFrames->apControls[k]->initAction.actions.aActionStream, pInst, -1, pCharacterInst); // Yes, execute the initAction for the item
                    gAptActionInterpreter.CleanupAfterExecution(pSavedValue, &oActionSetup);  // oActionSetup is defined by the macro
                    break;
                }
            }
            aExports[j].nID = -aExports[j].nID;
        }
    }
}
