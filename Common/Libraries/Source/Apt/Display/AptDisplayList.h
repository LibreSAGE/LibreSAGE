// (c) 2004 Electronic Arts Inc.

// Defines data structures and methods for operating on the display list

#ifndef __APTDISPLAYLIST_H__
#define __APTDISPLAYLIST_H__

#include "Apt.h"
#include "Display/AptDisplayListState.h"

struct AptRenderingContext;
struct AptControlPlaceObject2;
struct AptControlRemoveObject2;
struct AptCharacter;
struct AptEventActionSet;
struct AptRect;

class AptValue;
class AptNativeHash;
class AptCIH;

struct AptDisplayList
{
    const static int BASE_MOVIE_DEPTH = 16384;
public:
    explicit AptDisplayList();
    ~AptDisplayList();
    // Displays pCur and all behind it. eAnimLevels selects the animation levels, which only works for the list of the levels.
    // The mask depth is a parameter to enable nested masks.
    static void render(const AptCIH *pCur, AptRenderingContext *pRenderingContext, AptMaskRenderOperation eMaskOperation, int nMaskDepth, AptAnimLevelE eAnimLevels = AptAnimLevel_ALL, bool bUseDepthCompare = false);
    void DeallocAssetStringRecursive();
    void GetBoundingRect(AptRenderingContext *pRenderingContext, const AptMatrix * pCurrentTransform, AptRect *pRect) const;

    AptCIH *placeObject(AptCIH *pItem,
        int nTargetDepth,
        AptCharacter *pCharacter,
        const AptNativeString * szName,
        AptCIH *pParent = NULL,
        int bForceNewInstance = 0,
        int nClipDepth = -1,
        AptCXForm *pCXForm = NULL,
        AptMatrix *pMatrix = NULL,
        AptEventActionSet *pActions = NULL,
        float fRatio = 0.f,
        AptValue * pInitObject = NULL
        );
    AptCIH *placeObjectNCXForm(AptCIH *pItem,
        int nTargetDepth,
        AptCharacter *pCharacter,
        const AptNativeString * szName,
        AptCIH *pParent = NULL,
        int bForceNewInstance = 0,
        int nClipDepth = -1,
        AptUint32CXForm *pnCXForm = NULL,
        AptMatrix *pMatrix = NULL,
        AptEventActionSet *pActions = NULL,
        float fRatio = 0.f
        );
    AptCIH *placeObject(AptControlPlaceObject2 *pPlaceObject2, AptCIH *pParent);
    AptCIH *placeObject(AptPseudoCIHT *pNewItem, AptCIH *pParentSprite);
    void removeObject(AptCIH *pItem);
    void removeObject(int nRemovalDepth);
    void removeObject(AptControlRemoveObject2 *pRemoveObject2);
    void removeClonedObject(AptCIH *pCIH);
    void clear(bool bClean = false);
    uint32_t tick(AptAnimLevelE eAnimLevels = AptAnimLevel_ALL, bool bUseDepthCompare = false);
    // so before deleting gpPool we call gpPool->preDestroy which will call this function
    // to clear the display list inside gpPool.
    // This should pnly be called from gpPool->PreDestroy.
    void PreDestroy() ;       // This is not virtual because it is not designed to be overridden.

    static uint32_t GeneralisedProcess(AptDisplayList * pDL, void * pVoid, AptAnimLevelE eAnimLevels = AptAnimLevel_ALL, bool bUseDepthCompare = false) ;

    // Returns a pointer to the AptDisplayListState structure used to hold the state of this display list.
    // Note that items referenced by this pointer are still referenced-tracked through the global pools.
    inline AptDisplayListState *getState() const { return pState; }
    void useState(AptDisplayListState *pNewState);
    void mergeState(AptPseudoDisplayList *pNewState, AptNativeHash *pOrigObject, bool bJumpAhead);
    void validate(AptCIH *pParent);
    AptDisplayListState *pState;

    static void _addToSetCaches(AptCIH *pItem, int bQueueClipEvents = 1);

private:
    // don't copy
    AptDisplayList(const AptDisplayList&);
    AptDisplayList& operator=(const AptDisplayList&);

    void instantiateCharacter(
        int nTargetDepth,
        AptCharacter *pCharacter,
        const AptNativeString * pName,
        AptCIH *pParent,
        int bForceNewInstance,
        int nClipDepth,
        AptCIH **pItem, int *pbNeedNewInst);
    AptCIH * AddToDisplayList(AptNativeHash *pHash, AptPseudoCIHT *pNewControl, AptCIH *pParentCIH);
    void RemoveFromDisplayList(AptNativeHash *pHash, AptCIH *pTmp);
    void ReplaceDisplyListItem(AptNativeHash *pHash, AptCIH *pOriginalItem, AptPseudoCIHT *pNewItem, AptCIH *pParent);
};

#endif
