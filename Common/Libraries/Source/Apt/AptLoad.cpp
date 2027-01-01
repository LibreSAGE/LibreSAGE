// (c) 2005 Electronic Arts Inc.

// This file contains implementations for AptLoader and AptLinker which primarily does functionality
// of maintaining which SWF are loaded and SWF file state machine and attaching them to a target which is
// AptCIH in Apt.

#include "_Apt.h"
#include "_AptFileConvert.h"
#include "AptTarget.h"
#include "AptAnimationTarget.h"
#include "Display/AptDisplayListState.h"

#include "MainInline.h"

void GlobalNotificationFunction(AptFilePtr f);

// Compares file names ignoring case and slash types
bool AptFileNameCompare(const char *str1, const char *str2)
{
    if(str1 == NULL || str2 == NULL)
    {
        return false;
    }

    int nlen1 = (int)strlen(str1);
    if(nlen1 != (int)strlen(str2))
    {
        return false;       // length are not the same, return false.
    }

    for(int i = 0; i< nlen1; i++)
    {
        if(str1[i] == str2[i])      // same char
        {
            continue;
        }
        char cChar1 = str1[i];
        char cChar2 = str2[i];

        if(cChar1 >= 'a' && cChar1 <= 'z')
        {
            cChar1 += 'A' - 'a';
        }
        else if(cChar1 == '\\')
        {
            cChar1 = '/';
        }

        if(cChar1 == cChar2)
        {
            continue;           // chars are equal now
        }

        if(cChar2 >= 'a' && cChar2 <= 'z')
        {
            cChar2 += 'A' - 'a';
        }
        else if(cChar2 == '\\')
        {
            cChar2 = '/';
        }

        if(cChar1 != cChar2)
        {
            return false;
        }
    }
    return true;
}

// Destructor for AptFile
//
// It gets called only when reference count on AptFile reaches to zero.
AptFile::~AptFile()
{
    if (mState == WaitingForData)
    {
        APT_DEBUGPRINT(APT_DEBUG_MSG_DEFAULT_LVL, "TODO: should have cancelled load of '%s'\n", mName.ConstRawPtr());
    }

    if (GetTarget() && GetTarget()->GetLoader())
    {
        GetTarget()->GetLoader()->Invalidate(this);
    }

    if (mState == WaitingForImports || mState == Resolved || mState == Zombie || mState == Unloaded)
    {
        if(mCharacter != NULL)
        {
            mCharacter->animation.Unresolve(mAptData);
            gAptFuncs.pfnFreeAnimation(mUserData);
        }
    }
}

// Finds if the given movieclip is exported from this SWF animation.
AptCharacter *AptFile::FindExport(const char *szName)
{
    for (int i = 0; i < mCharacter->animation.nExports; ++i)
    {
        if (strcmp(szName, mCharacter->animation.aExports[i].szName) == 0)
        {
            APT_ASSERT(mCharacter->animation.aExports[i].nID >= 0 && mCharacter->animation.aExports[i].nID < mCharacter->animation.nCharacters);
            AptCharacter *pRet = mCharacter->animation.apCharacters[mCharacter->animation.aExports[i].nID];
            APT_ASSERT(pRet);
            return pRet;
        }
    }
    APT_DEBUGPRINT(APT_DEBUG_MSG_DEBUG_LVL, "Couldn't find export named '%s' in '%s'\n", szName, mName.ConstRawPtr());
    APT_ASSERT(NOT_REACHED);
    return 0;
}

void AptSavedInputCheckpoints::updateState(const AptNativeString &name, AptFileSavedInputState::State lookFor, AptFileSavedInputState::State setTo, AptFileSavedInputState::State ifNotFound)
{
    for (FileSavedInputStateVector::iterator i = mPending.begin(); i != mPending.end(); ++i)
    {
        if (i->GetName() == name)
        {
            if (i->GetState() == lookFor)
            {
                i->SetState(setTo);
            }
            return;
        }
    }

    mPending.push_back(AptFileSavedInputState(name, ifNotFound));
}

bool AptSavedInputCheckpoints::allStatesAre(AptFileSavedInputState::State state0, AptFileSavedInputState::State state1)
{
    for (FileSavedInputStateVector::iterator i = mPending.begin(); i != mPending.end(); ++i)
    {
        if (i->GetState() != state0 && i->GetState() != state1)
        {
            return false;
        }
    }
    return true;
}

void AptSavedInputCheckpoints::Checkpoint(const AptNativeString &s)
{
    updateState(s, AptFileSavedInputState::LoadedButNotAtCheckpoint,
        AptFileSavedInputState::ReadyToBeLinked,
        GetTarget()->GetLoader()->IsLoaded(s) ? AptFileSavedInputState::ReadyToBeLinked : AptFileSavedInputState::ExpectedBySavedInputButUnavailable);
}

void AptSavedInputCheckpoints::FileLoaded(const AptNativeString &s)
{
    updateState(s, AptFileSavedInputState::ExpectedBySavedInputButUnavailable,
        AptFileSavedInputState::ReadyToBeLinked,
        AptFileSavedInputState::LoadedButNotAtCheckpoint);
}

void AptSavedInputCheckpoints::AllLinked()
{
    mPending.clear();
}

bool AptSavedInputCheckpoints::CanLinkPendingFiles()
{
    return allStatesAre(AptFileSavedInputState::ReadyToBeLinked, AptFileSavedInputState::LoadedButNotAtCheckpoint);
}

bool AptSavedInputCheckpoints::CanContinueSavedInputs()
{
    return allStatesAre(AptFileSavedInputState::Linked, AptFileSavedInputState::LoadedButNotAtCheckpoint);
}

bool AptFile::isFileImported(AptFilePtr pFile)
{
    // The file has no characters until its data is there.
    if (mCharacter == NULL)
    {
        return false;
    }

    for (int j = 0; j < mCharacter->animation.nImports; j++)
    {
        if (AptNativeString(mCharacter->animation.aImports[j].szFile) == pFile->GetName())
        {
            return true;
        }
    }
    return false;
}

void AptLoader::GetFileVector(AptFilePtr *aFilePtrs, int nMaxSize)
{
    APT_ASSERTM((int)mFiles.size() <= nMaxSize, "There are more files loaded than APT_MAX_FILES_LOADED");

    int j = 0;
    for (RawFileList::iterator i = mFiles.begin(); i != mFiles.end() && j < nMaxSize; ++i)
    {
        aFilePtrs[j++] = AptFilePtr(*i);
    }
}

AptFilePtr AptLoader::findFile(const AptNativeString &sFilename)
{
    for (RawFileList::iterator i = mFiles.begin(); i != mFiles.end(); ++i)
    {
        if (AptFileNameCompare((*i)->GetName().c_str(), sFilename.c_str()))
        {
            return AptFilePtr(*i);
        }
    }

    return AptFilePtr(0);
}

AptLoader::~AptLoader()
{
    // Cancel the preloaded animations to ensure everything is freed properly.
    while (!mFiles.empty())
    {
        AptFile *pFile = mFiles.front();
        CancelPreloadedAnimation(AptNativeString(pFile->GetName()));
        if (!mFiles.empty() && mFiles.front() == pFile)
        {
            APT_FAIL("A reference to a swf file remains!");

            mFiles.pop_front();
            delete pFile;
        }
    }
}

// Used by ~AptFile to remove view-only raw pointers from mFiles
void AptLoader::Invalidate(AptFile *pFile)
{
    mFiles.remove(pFile);
}

void AptLoader::notify(AptFilePtr f)
{
    GlobalNotificationFunction(f);
}

// This function checks if the passed in file is already loaded or not.
AptFilePtr AptLoader::IsLoaded(const AptNativeString &sFilename)
{
    AptFilePtr f = findFile(sFilename);
    if (f && (f->GetState() == AptFile::Resolved || f->GetState() == AptFile::Zombie))
    {
        return f;
    }
    return AptFilePtr(0);
}

// Adds the file to a queue of files that are waiting to be loaded.
AptFilePtr AptLoader::Load(const AptNativeString & sFilename)
{
    AptFilePtr f = findFile(sFilename);
    if (!f)
    {
        f = AptFilePtr(new AptFile(sFilename));
        mFiles.push_front(f.Get());
    }
    return f;
}

// Checks if all the SWF files mentioned in imports sections are loaded or not
bool AptLoader::AllImportsAvailable(AptFilePtr f)
{
    const AptCharacterAnimation &animation = f->GetMainCharacter()->animation;
    for (int j = 0; j < animation.nImports; j++)
    {
        if (!IsLoaded(AptNativeString(animation.aImports[j].szFile)))
        {
            return false;
        }
    }

    return true;
}

// Based on the state the file was given, this function will go and update the file to that state.
void AptLoader::Update()
{
    bool bRestart;

    do
    {
        bRestart = false;

        for (RawFileList::iterator i = mFiles.begin(); i != mFiles.end(); ++i)
        {
            AptFilePtr f(*i);

            AptFile::State state = f->GetState();
            if (state == AptFile::Queued)
            {
                f->setState(AptFile::WaitingForData);

                // This may add files to the list or remove them.
                gAptFuncs.pfnLoadAnimation(f->GetName().ConstRawPtr(), f);
                bRestart = true;
                break;
            }
            else if (state == AptFile::WaitingForImports)
            {
                if (AllImportsAvailable(f))
                {
                    f->setState(AptFile::Resolved);
                    f->GetMainCharacter()->animation.Link(f->GetMainCharacter(), f->GetUserData());
                    notify(f);

                    // The files that import this one can go on now.
                    bRestart = true;
                }
            }
        }
    } while (bRestart);
}

// Once a file has fully been loaded by the aux libs, this function will go and resolve the file so apt can start using it.
void AptLoader::CompleteAnimationLoad(AptFilePtr f, void *pData, void *pConstTable, void *pUserData)
{
    // load was canceled, just discard the fileptr
    if (pData == 0) return;

    APT_ASSERT(f->GetState() == AptFile::WaitingForData);

    AptConstFile *pConstFile = (AptConstFile *)pConstTable;
    AptFileImage newConstFile;

    if (pConstFile)
    {
        // The files have pointers of 32 bits. The original data stays with the user until the
        // file is freed.
        if (sizeof(void *) != sizeof(uint32_t))
        {
            if (!AptFileConvert(pData, pConstTable, &f->mConvertedData, &newConstFile))
            {
                APT_FAIL("The movie can not be converted.");
                gAptFuncs.pfnFreeConstantTable(pConstTable);
                return;
            }
            pData = &f->mConvertedData[0];
            pConstFile = (AptConstFile *)&newConstFile[0];
        }

        // resolve the file
        unsigned char *pBase = (unsigned char *)pData;
        APT_RESOLVE(pConstFile->pMainCharacter);
        pConstFile->pMainCharacter->animation.Resolve(pData, pConstFile, pUserData);

        f->setDataPointers(pData, pConstFile->pMainCharacter, pUserData);
        f->setState(AptFile::WaitingForImports);
        APT_UNRESOLVE(pConstFile->pMainCharacter);

        gAptFuncs.pfnFreeConstantTable(pConstTable);
    }
}

// This function will cancel the loading of a file.
void AptLoader::CancelPreloadedAnimation(const AptNativeString &sFilename)
{
    AptFilePtr f = findFile(sFilename);

    if (!f)
    {
        return ;
    }

    AptFile::State state = f->GetState();
    if (state == AptFile::Queued)
    {
        Invalidate(f.pData);
    }
    else if (state == AptFile::WaitingForData)
    {
        // if state is this then pfnLoadAnimation() is called so we need to call freeanimation.
        // but htis is really unknown state as Auxiliary library might have called async load operation and
        // it might not have completed so it has not called AptCompleteAsyncLoad so mUserData inside AptFile
        // might not be yet set. but check value of it and if it is not null then call pree animation on it.
        if (f->GetUserData())
        {
            gAptFuncs.pfnFreeAnimation(f->GetUserData());
        }
        Invalidate(f.pData);
    }
    else if ((state == AptFile::WaitingForImports) || (state == AptFile::Resolved) || (state == AptFile::Zombie) )
    {
        // Also unload the imported animations, unless a movie that is attached somewhere imports them as well.
        // This only looks at the direct imports of the attached movies.
        const AptCharacterAnimation &animation = f->GetMainCharacter()->animation;
        for (int j = 0; j < animation.nImports; j++)
        {
            AptFilePtr fTemp = findFile(AptNativeString(animation.aImports[j].szFile));
            if (fTemp && !GetTarget()->GetLinker()->isFileImported(fTemp))
            {
                CancelPreloadedAnimation(AptNativeString(animation.aImports[j].szFile));
            }
        }
    }
    // delete this AptFile which will remove it from mFiles list and also call
    // animation.unresolve(mAptData); and pfnFreeAnimation. if state is waitingforimports or resolved.
    f.Reset() ;
}

// Swap files in the linker list
//
// In the case that we are trying to re-load a file that was previously loaded, we need to stop the loading of the new
// file and and re-link the previous target with the new file instead.
void AptLinker::SwapOut(AptFilePtr f1, AptFilePtr f2)
{
    Notify(f2);
    LinkerDataPtr pLinkerData = *(findLinkerData(f1));
    AptCIH *pTarget = pLinkerData->GetTarget();

    CancelLoad(pTarget);
    mLinkerDataList.push_front(LinkerDataPtr(new AptLinkerThingy(f2, pTarget)));
}

// Find the spot in our Linker data where the given AptCIH exists
AptLinker::LinkerDataList::iterator AptLinker::findLinkerData(AptCIH * pCIH)
{
    LinkerDataList::iterator i = mLinkerDataList.begin();
    while (i != mLinkerDataList.end() && (*i)->pTarget != pCIH)
    {
        ++i;
    }
    return i;
}

// Find the spot in our Linker data where the given AptFile exists
AptLinker::LinkerDataList::iterator AptLinker::findLinkerData(AptFilePtr pFile)
{
    LinkerDataList::iterator i = mLinkerDataList.begin();
    while (i != mLinkerDataList.end() && (*i)->mFile != pFile)
    {
        ++i;
    }
    return i;
}

// Check whether the given File is marked for import somewhere in our
// linker data list
bool AptLinker::isFileImported(AptFilePtr pFile)
{
    for (LinkerDataList::iterator i = mLinkerDataList.begin(); i != mLinkerDataList.end(); ++i)
    {
        if ((*i)->mFile->isFileImported(pFile))
        {
            return true;
        }
    }
    return false;
}

// Empties the movie clips whose file was unloaded
void AptLinker::UnloadTargets()
{
    LinkerDataList::iterator j = mLinkerDataList.begin();
    while (j != mLinkerDataList.end())
    {
        LinkerDataPtr pLinkerData = *j;
        if (!pLinkerData->GetTarget() || pLinkerData->GetFile()->GetState() != AptFile::Unloaded)
        {
            ++j;
            continue;
        }

        AptCIH *pTarget = pLinkerData->GetTarget();
        int32_t nTmpD = pTarget->GetDepth();
        pTarget->SetCIHState(AptCIH::AptCIHState_Normal);
        pTarget->ClearCIH(false);
        if(pTarget->GetCIHState() == AptCIH::AptCIHState_Zombie)
        {
            pTarget = ConvertToZombie(pTarget);
            pTarget->GetCharacterInst()->SetDepth(nTmpD);
        }
        else
        {
            pTarget->SetCharacterInst(AptCharacterInst::CreateCharacterInst(NULL), true);
            pTarget->GetCharacterInst()->SetDepth(nTmpD);
        }

        // Clearing the clip may have changed the list.
        mLinkerDataList.remove(pLinkerData);
        j = mLinkerDataList.begin();
    }
}

// Sets the sprite of pLinkerData up with the loaded file f
void AptLinker::AttachToTarget(AptFilePtr f, LinkerDataPtr pLinkerData)
{
    AptCIH *pTarget = pLinkerData->GetTarget();

    if(pTarget->GetCharacterInst()->GetNativeHash() != NULL)
    {
        // Clean out the target if there was already a hash for this target
        pTarget->ClearCIH(true);
        pTarget->ForceCleanNativeHash();
    }

    // if this CIH was previously in the zombie state, we need to remove its potential placement in
    // the zombie vector before we change its state back to normal
    if (pTarget->GetCIHState() == AptCIH::AptCIHState_Zombie)
    {
        AptRemoveCIHFromZombieVector(pTarget);
    }

    pTarget->SetCIHState(AptCIH::AptCIHState_Normal);

    AptCharacterAnimationInst *cai = new AptCharacterAnimationInst(f->GetMainCharacter(), f);
    pTarget->SetCharacterInst(cai, true);

    // The first animation that is loaded determines the global SWF version.
    if (AptGetSwfVersion() == 0)
    {
        AptSetSwfVersion(cai->GetSwfVersion());
    }

    pTarget->setIsDefined(1);
    pTarget->GetSpriteInstBase()->mnFrame = -1;
    pTarget->ResetInitActions();

    // onLoad for the animation will also be executed.
    pTarget->GetSpriteInstBase()->mbJustLoaded = 1 ;

    pTarget->SetDirtyState(true, false);         // Set this sprite as dirty to notify its parents to tick it
    pTarget->tick();
    pTarget->SetDirtyState(true, true);         // Set this sprite as dirty to notify its parents to tick it

    if (gbSavedInputsEnabled)
    {
        AptSavedInputRecordCheckpoint inputRecord;
        const AptNativeString &sName = f->GetName();
        int nLength = sName.Size();
        inputRecord.nTick = gnCurTick;
        inputRecord.szBuf[0] = SET_CHECKPOINT_INPUT(1);
        strcpy(&inputRecord.szBuf[1], sName.ConstRawPtr());

        nLength+=(5 + 1);   // 5 = sizeof(unit32_t) + sizeof(char) : 1 = '\0' char in string
        gAptFuncs.pfnDebugAddSavedInput(&inputRecord, nLength);
    }
}

// Once a file is finished being loaded and resolved, we set the pTarget sprite up with the file
//
// This function will iterate through all the files that are waiting to be loaded.  When it finds a file that is finished being
// loaded and its data has been resolved by Apt, it will then set the pTarget AptCIH with the loaded swf so that Apt can then
// start using it.
//
// The imported sprites do not have their #initclip actions executed here. They are only executed when they are placed on the
// stage.
void AptLinker::Update()
{
    GetTarget()->GetLoader()->Update();
    if (gSIPlayback.pSavedInputs && !gpSavedInputCheckpoints->CanLinkPendingFiles()) return;

    bool bFilesWaiting = !mLoadedFilesWaitingForLink.empty();

    UnloadTargets();

    // The first tick of a movie can add to both lists and take items out of the second one.
    for (size_t i = 0; i < mLoadedFilesWaitingForLink.size(); ++i)
    {
        AptFilePtr f = mLoadedFilesWaitingForLink[i];
        LinkerDataList::iterator j = mLinkerDataList.begin();
        while (j != mLinkerDataList.end())
        {
            LinkerDataPtr pLinkerData = *j;
            if (pLinkerData->GetFile() == f && !pLinkerData->IsAttachedToMovie())
            {
                pLinkerData->SetAttachedToMovie(true);
                AttachToTarget(f, pLinkerData);
                j = mLinkerDataList.begin();
            }
            else
            {
                ++j;
            }
        }
    }

    if (gSIPlayback.pSavedInputs) gpSavedInputCheckpoints->AllLinked();
    if (bFilesWaiting)
    {
        mLoadedFilesWaitingForLink.clear();
        GetTarget()->GetAnimationTarget()->RunActions();
    }
}

void AptLinker::Notify(AptFilePtr f)
{
    for (FilePtrVector::iterator i = mLoadedFilesWaitingForLink.begin(); i != mLoadedFilesWaitingForLink.end(); ++i)
    {
        if (*i == f) return;
    }
    mLoadedFilesWaitingForLink.push_back(f);
}

// Converts the passed in AptCIH to a zombie and replaces it with another instance
AptCIH *AptLinker::ConvertToZombie(AptCIH *pCIH)
{
    if(pCIH->GetCIHState() == AptCIH::AptCIHState_Zombie)
    {
        LinkerDataList::iterator j = findLinkerData(pCIH);
        LinkerDataPtr pLinkerData = *j;
        AptFile* pFileTemp = pLinkerData->GetFile().Get();

        // If the file wasn't already a zombie, add it to the gpZombieVector to clean up in AptRelease.
        if(pFileTemp->GetState() != AptFile::Zombie)
        {
            mLinkerDataList.erase(j);                                                                      // We have to erase it here, otherwise mThingy will keep track of the original pCIH pointer
            pFileTemp->setState(AptFile::Zombie);
        }
        AptCIH *pNewItem = new AptCIH( NULL, pCIH->GetDisplayListParent());              // Create a replacement AptCIH

        // Copy some info over to the new guy
        AptCIH *pCIHParent = pCIH->GetDisplayListParent();
        if(pCIHParent)               // this case is for sprites
        {
            pCIHParent->ReplaceZombieChild(pNewItem, pCIH);
            APT_INC(pCIH);
            pCIH->setIsDefined(1);                                                                  // removeObject call sets pCIH to undefined, we need to reset this to true
        }
        else            // else we have an animation loaded into a level
        {
            pNewItem->GetCharacterInst()->CopyRenderDataFrom(pCIH->GetCharacterInst());
            pNewItem->GetCharacterInst()->SetDepth(pCIH->GetDepth());
            // Need to clean out hashes, but not delete! for both!
            AptCIH *pPrev = pCIH->GetDisplayListPrevious();
            GetTarget()->GetAnimationTarget()->GetDisplayList()->removeObject(pCIH);                      // Remove Old AptCIH pointer from displayList
            APT_INC(pCIH);
            pCIH->setIsDefined(1);                                                                  // removeObject call sets pCIH to undefined, we need to reset this to true
            GetTarget()->GetAnimationTarget()->GetDisplayList()->pState->insert(pPrev, pNewItem);
        }

        APT_INC(pNewItem);
        pCIH->setGCRoot(1);

        AptGC::ReplaceReferences(pCIH, pNewItem);
        APT_DEBUGPRINT(APT_DEBUG_MSG_DEBUG_LVL, "####### Swaping zombie[%i : %x] with[%i : %x]\n", pCIH->getRefCount(), pCIH, pNewItem->getRefCount(), pNewItem);
        return pNewItem;
    }
    else
    {
        pCIH->SetCIHState(AptCIH::AptCIHState_Unloaded);
    }
    return pCIH;
}

// This function starts the loading process.  Given a file name and target AptCIH, this function will clean out the old AptCIH and associate
// a file with it for the loading sequence.
void AptLinker::Load(const AptNativeString &filename, const AptNativeString& sTarget)
{
    AptValue *pTarget = gAptActionInterpreter.getVariable(_AptGetAnimationAtLevel(0), NULL, &sTarget);
    if (pTarget == 0 || !pTarget->isCIH())
    {
        APT_DEBUGPRINT(APT_DEBUG_MSG_DEBUG_LVL, "target ('%s') for '%s' is undefined; not loading\n", sTarget.ConstRawPtr(), filename.ConstRawPtr());
        return;
    }

    AptNativeString adjustedFilename = filename;
    adjustedFilename.EndWithRemoveIgnoreCase(".swf");

    AptCIH *pCIH = pTarget->c_cih();

    AptFilePtr f;

    if (!adjustedFilename.IsEmpty())
    {
        f = GetTarget()->GetLoader()->IsLoaded(adjustedFilename);

        if (!f)
        {
            // It doesn't exist or it's partially loaded
            f = GetTarget()->GetLoader()->Load(adjustedFilename);
            if(f->GetState() == AptFile::Unloaded)
            {
                f->setState(f->GetPrevState());
                if(f->GetState() == AptFile::Resolved)
                {
                    Notify(f);
                }
            }
        }
        else
        {
            Notify(f);
        }
    }

    APT_ASSERT(pCIH->GetCIHState() != AptCIH::AptCIHState_Zombie);

    pCIH->setIsDefined(1);
    pCIH->SetCIHState(AptCIH::AptCIHState_Unloaded);
    pCIH->SetDirtyState(false, false);      // Set this sprite to not dirty so it won't waste time ticking it next frame

    CancelLoad(pCIH);

    if (f)
    {
        mLinkerDataList.push_front(LinkerDataPtr(new AptLinkerThingy(f, pCIH)));
    }
    else if (!pCIH->IsLevelInst())
    {
        // Unload the clip: a file in the state Unloaded makes AptLinker::Update process pCIH.
        f = AptFilePtr(new AptFile(adjustedFilename));
        f->setState(AptFile::Unloaded);
        mLinkerDataList.push_front(LinkerDataPtr(new AptLinkerThingy(f, pCIH)));
    }
}

void AptLinker::CancelLoad(AptCIH *pCIH)
{
    LinkerDataList::iterator i = findLinkerData(pCIH);
    if (i != mLinkerDataList.end())
    {
        mLinkerDataList.erase(i);
    }
}

void AptSharedPtrIncRef(AptFile *p)
{
    ++p->mRefCount;
}

void AptSharedPtrDispose(AptFile *p)
{
    if (p && --p->mRefCount == 0)
    {
        delete p;
    }
}

void AptSharedPtrIncRef(AptLinkerThingy *p)
{
    ++p->mRefCount;
}

void AptSharedPtrDispose(AptLinkerThingy *p)
{
    if (p && --p->mRefCount == 0)
    {
        delete p;
    }
}

// Tells the linker and the saved inputs that f was loaded.
void GlobalNotificationFunction(AptFilePtr f)
{
    GetTarget()->GetLinker()->Notify(f);
    if (gSIPlayback.pSavedInputs)
    {
        gpSavedInputCheckpoints->FileLoaded(f->GetName());
    }
}
