// (c) 2005 Electronic Arts Inc.

#ifndef _Apt__Apt_h
#define _Apt__Apt_h

#include <string.h>
#include <stdio.h>
#include <stdarg.h>
#include <stdlib.h>
#include <ctype.h>
#include <math.h>
#include <time.h>

#include "Apt.h"
#include "AptDefine.h"
#include "_AptInternalDefines.h"
#include "_AptValue.h"
#include "_AptSet.h"
#include "_AptValuePtrStack.h"
#include "_AptBasePtrStack.h"
#include "_AptActions.h"
#include "AptXmlInterfaces.h"
#include "string/StringPool.h"
#include "_AptFile.h"
#include "_AptLoad.h"

#define CLIP_EVENT_ARRAY_SIZE   17

template < class T >
static inline T* AptResolve( T* ptr, void * pBase )
{
    if ( ptr != 0)
    {
        return (T*) ( (uintptr_t)ptr + (uintptr_t)pBase );
    }
    return ptr;
}

template < class T >
static inline T* AptUnResolve( T* ptr, void * pBase )
{
    if ( ptr != 0)
    {
        return (T*) ( (uintptr_t)ptr - (uintptr_t)pBase );
    }
    return ptr;
}

#define APT_RESOLVE(_)      { _ = AptResolve(_, pBase); }
#define APT_UNRESOLVE(_)    { _ = AptUnResolve(_, pBase); }

struct AptCharacter;
class AptCharacterInst;
class AptNativeHash;
class AptAnimationTarget;
struct AptLoader;
struct AptLinker;
class AptTarget;

enum AptPlaceObjectFlags
{
    AptPlaceObjectFlag_None          = 0x00,
    AptPlaceObjectFlag_Move          = 0x01, // this place moves an existing object
    AptPlaceObjectFlag_Character     = 0x02, // there is a character tag (if no tag, must be a move)
    AptPlaceObjectFlag_Matrix        = 0x04, // there is a matrix (matrix)
    AptPlaceObjectFlag_CXForm        = 0x08, // there is a color transform (cxform with alpha)
    AptPlaceObjectFlag_Ratio         = 0x10, // there is a blend ratio (word)
    AptPlaceObjectFlag_Name          = 0x20, // there is an object name (string)
    AptPlaceObjectFlag_DefineClip    = 0x40, // this shape should open or close a clipping bracket (character != 0 to open, character == 0 to close)
    AptPlaceObjectFlag_Actions       = 0x80, // has actions associated with it
};

// These values match what is output by swfc
enum AptControlType
{
    AptControlType_DoAction = 1,
    AptControlType_FrameLabel = 2,
    AptControlType_PlaceObject2 = 3,
    AptControlType_RemoveObject2 = 4,
    AptControlType_BackgroundColour = 5,
    AptControlType_StartSound = 6,
    AptControlType_StartSoundStream = 7,
    AptControlType_DoInitAction = 8,
};

struct AptControlDoAction
{
    AptActionBlock actions;
};

struct AptControlDoInitAction
{
    int nSpriteID;
    AptActionBlock actions;
};

struct AptControlFrameLabel
{
    char *szLabel;
};

struct AptFloatArrayCXForm
{
    float scale[4];
    float translate[4];
};

struct AptUint32CXForm
{
    uint32_t nScale;
    uint32_t nBias;
};

struct AptControlPlaceObject2
{
    AptPlaceObjectFlags eFlags;     // could be char
    int nDepth;                     // could be short
    int nCharacterID;               // could be short
    AptMatrix matrix;
    AptUint32CXForm ncxform;
    float fRatio;                   // for morphs, could be short
    char *szName;                   // ptr
    int nClipDepth;                 // could be short
    AptEventActionSet *pActions;    // ptr
};

struct AptControlRemoveObject2
{
    int nDepth;
};

struct AptControlBackgroundColour
{
    unsigned int nColour;
};

struct AptControlSound
{
    int nID;
};

struct AptControl
{
    AptControlType eType;
    union
    {
        AptControlDoAction action;
        AptControlDoInitAction initAction;
        AptControlFrameLabel frameLabel;
        AptControlPlaceObject2 placeObject2;
        AptControlRemoveObject2 removeObject2;
        AptControlBackgroundColour backgroundColour;
        AptControlSound startSound;
        AptControlSound startSoundStream;
    };
};

struct AptFrame
{
    int nControls;
    AptControl **apControls;
};

struct AptCharacterButtonRecord
{
    AptCharacterButtonRecordState eStates;
    AptCharacter *pCharacter;
    int nLayer;
    AptMatrix matrix;
    AptFloatArrayCXForm cxform;
};

struct AptCharacterButtonSound
{
    AptCharacter *pOverUpToIdle;
    AptCharacter *pIdleToOverUp;
    AptCharacter *pOverUpToOverDown;
    AptCharacter *pOverDownToOverUp;
};

struct AptCharacterGlyphEntry
{
    short nIndex;
    short nAdvance;
};

struct AptCharacterStaticTextRecords
{
    int nFontID;
    AptFloatArrayCXForm cxform;
    float fXOffset;
    float fYOffset;
    float fScale;
    int nGlyphs;
    AptCharacterGlyphEntry *aGlyphs;
};

struct AptImport
{
    char *szFile;
    char *szName;
    int nID;
    AptFilePtr file;
};

struct AptExport
{
    char *szName;
    int nID;
};

struct SavedInputPlayback
{
    unsigned char *pSavedInputs;
    unsigned char *pCurSavedInput;
    int nInputFileSize;
    int nLoadedAnims;
    unsigned int nCurTick;
};

struct ClipEventType
{
    int         nFlag;
    StringCode  eName;
};

class AptNone : public AptValueNoGC
{
public:
    APT_VALUE_NEW_DELETE_OPERATORS

    AptNone() : AptValueNoGC(AptVFT_None)
    {
        setIsDefined(0);
        setRefCount(MAX_REFCOUNT);
    }

    // This Optimizes global objects by doing nothing on Add/Release
    virtual void    AddRef()  { }   // Do nothing...
    virtual void    Release() { }   // Do nothing...

protected:
    APT_INLINE
        virtual ~AptNone()
    {
        //  Do nothing...
    }
};

class AptExtern : public AptValueNoGC
{
public:
    APT_VALUE_NEW_DELETE_OPERATORS

    AptExtern() : AptValueNoGC(AptVFT_Extern)
    {
        setGCRoot(1);
        setRefCount(MAX_REFCOUNT);
    }

    virtual bool        objectMemberSet(AptValue * const pContext, const AptNativeString * const pName, AptValue * const pValue);

    // This Optimizes global objects by doing nothing on Add/Release
    virtual void    AddRef()  { }   // Do nothing...
    virtual void    Release() { }   // Do nothing...

    APT_INLINE
        virtual ~AptExtern()
    {
        //  Do nothing...
    }
};

struct AptRenderingContext;
extern AptRenderingContext *gpRenderingContext;
extern SavedInputPlayback       gSIPlayback;
extern int                      gbSavedInputsEnabled;
extern unsigned int             gnCurTick;
extern AptExtern *              gpExternValue;
extern AptNativeHash *          gpObjRegistrationHash;
extern AptNativeFunction *      gpObjRegistrationFunc;
extern bool                     gbGarbageCollectThisFrame;
extern AptNativeString          gstrTempString;
extern bool                     gbBackgroundColorSet;   // Background color can only be set once.
extern IAptXmlImpl *            gpAptXmlImpl;
extern AptGlobal *              gpGlobalGlobalObject;

extern AptValueVector *         gpZombieVector;
extern AptInitParmsT            gAptInitParms;

extern ClipEventType            _aClipEvents[];

#define APT_VALUESIZES_ARRAYSIZE    40
extern const uint8_t AptValueSizesByVType[APT_VALUESIZES_ARRAYSIZE];

extern AptTarget *gpTarget;

APT_INLINE AptTarget *GetTarget()
{
    return gpTarget;
}

float       Apt_atoff(const char* _s);
uint32_t    AptRand(void);

bool        _AptGetMousePosition(int32_t *pX, int32_t *pY);
AptCIH *    _AptGetAnimationAtLevel(int32_t nLevel);
void        AptUpdateZombieVector(bool bClean = false);

uint32_t    AptGetSizeOfAptValue(const AptValue * pValue);

extern int32_t  AptGetSwfVersion();
extern void     AptSetSwfVersion(int32_t p_version);
extern void     AptRegisterGlobalReferences();
#endif
