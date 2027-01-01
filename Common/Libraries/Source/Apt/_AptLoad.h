// (c) 2004 Electronic Arts Inc.

// The loader, which brings files through their states, and the linker, which
// attaches loaded files to the movie clips that asked for them.

#ifndef ___APTLOAD_H__
#define ___APTLOAD_H__

#include <list>
#include <vector>

#include "Apt.h"
#include "AptCharacter/AptCharacter.h"
#include "_AptFileConvert.h"

typedef std::vector<AptFilePtr> FilePtrVector;
typedef std::list<AptFile *> RawFileList;

struct AptLoader
{
private:
    RawFileList mFiles; // The files remove themselves from this list when their last reference goes away.

    AptLoader(const AptLoader&);
    AptLoader& operator=(const AptLoader&);
    void notify(AptFilePtr f);

public:
    AptLoader() {};
    ~AptLoader();

    void Invalidate(AptFile *pFile);

    AptFilePtr findFile(const AptNativeString &sFilename);

    AptFilePtr IsLoaded(const AptNativeString &sFilename);
    AptFilePtr Load(const AptNativeString &sFilename);

    bool AllImportsAvailable(AptFilePtr f);

    // move all files in the list as far as possible through their states
    void Update();

    void CompleteAnimationLoad(AptFilePtr f, void *pData, void *pConstTable, void *pUser);

    void GetFileVector(AptFilePtr *aFilePtrs, int nMaxSize);

    void CancelPreloadedAnimation(const AptNativeString &sFilename);
    APT_NEW_DELETE_OPERATORS
};

struct AptSharedPtrRefCount
{
    int mRefCount;
    AptSharedPtrRefCount() : mRefCount(0) {}

    APT_NEW_DELETE_OPERATORS
};

// A loaded movie
struct AptFile : public AptSharedPtrRefCount
{
    APT_NEW_DELETE_OPERATORS

    AptFile(const AptNativeString &name) :
        mName(name),
        mState(Queued),
        mPrevState(Queued),
        mAptData(NULL),
        mCharacter(NULL),
        mUserData(NULL)
        {}

    ~AptFile();

    enum State
    {
        Invalid,
        Queued,
        WaitingForData,
        WaitingForImports,
        Resolved,
        Zombie,
        Unloaded
    };

    const AptNativeString &GetName() const { return mName; }
    State GetState() const { return mState; }
    State GetPrevState() const { return mPrevState; }

    void setState(State s) {
        mPrevState = mState;
        mState = s;
    }

    AptCharacter *FindExport(const char *szName);

    bool isFileImported(AptFilePtr pFile);

    AptCharacter *GetMainCharacter() const { return mCharacter; }
    void *GetUserData() const { return mUserData; }
    void *GetAptData() const { return mAptData; }

    friend struct AptLoader;

private:
    AptFile(const AptFile&);
    AptFile& operator=(const AptFile&);

    void setDataPointers(void *aptData, AptCharacter *mainCharacter, void *userData)
    {
        mAptData = aptData;
        mCharacter = mainCharacter;
        mUserData = userData;
    }

    AptNativeString mName;
    State mState;
    State mPrevState;
    void *mAptData;
    AptFileImage mConvertedData;    // mAptData points here in 64-bit programs
    AptCharacter *mCharacter;
    void *mUserData;
};

struct AptLinkerThingy : AptSharedPtrRefCount
{
    APT_NEW_DELETE_OPERATORS

    AptFilePtr mFile;
    AptCIH *pTarget;
    bool mAttachedToMovie;

    AptFilePtr GetFile() const { return mFile; }
    AptCIH *GetTarget() const { return pTarget; }

    bool IsAttachedToMovie() const { return mAttachedToMovie; }
    void SetAttachedToMovie(bool attached) { mAttachedToMovie = attached; }

    AptLinkerThingy(AptFilePtr file, AptCIH *target) : mFile(file), pTarget(target), mAttachedToMovie(false) {}
};

struct AptLinker
{
    APT_NEW_DELETE_OPERATORS

    typedef AptSharedPtr< AptLinkerThingy > LinkerDataPtr;
    typedef std::list< LinkerDataPtr > LinkerDataList;
    LinkerDataList mLinkerDataList;

    FilePtrVector mLoadedFilesWaitingForLink;

private:
    LinkerDataList::iterator findLinkerData(AptCIH *pCIH);
    void UnloadTargets();
    void AttachToTarget(AptFilePtr f, LinkerDataPtr pLinkerData);

public:

    AptCIH *ConvertToZombie(AptCIH *pCIH);

    void SwapOut(AptFilePtr f1, AptFilePtr f2);
    LinkerDataList::iterator findLinkerData(AptFilePtr pFile);
    bool isFileImported(AptFilePtr pFile);

    AptLinker() {}

    void Update();
    void Notify(AptFilePtr f);
    void Load(const AptNativeString &sFilename, const AptNativeString& sTarget);
    void CancelLoad(AptCIH *pCIH);
};

struct AptFileSavedInputState
{
    enum State
    {
        Invalid,
        ExpectedBySavedInputButUnavailable,
        LoadedButNotAtCheckpoint,
        ReadyToBeLinked,
        Linked,
    };

    State GetState() const { return mState; }
    void SetState(State state) { mState = state; }
    const AptNativeString &GetName() const { return mName; }

    AptFileSavedInputState(const AptNativeString &name, State state = Invalid) : mName(name), mState(state) {}
    AptFileSavedInputState() : mState(Invalid) {}

private:
    AptNativeString mName;
    State mState;
};

typedef std::vector<AptFileSavedInputState> FileSavedInputStateVector;
struct AptSavedInputCheckpoints
{
    APT_NEW_DELETE_OPERATORS
private:
    FileSavedInputStateVector mPending;

    void updateState(const AptNativeString &name, AptFileSavedInputState::State lookFor, AptFileSavedInputState::State setTo, AptFileSavedInputState::State ifNotFound);
    bool allStatesAre(AptFileSavedInputState::State state0, AptFileSavedInputState::State state1);
public:
    void Checkpoint(const AptNativeString &s);
    void FileLoaded(const AptNativeString &s);
    void AllLinked();
    bool CanLinkPendingFiles();
    bool CanContinueSavedInputs();
};
extern AptSavedInputCheckpoints *gpSavedInputCheckpoints;

#endif
