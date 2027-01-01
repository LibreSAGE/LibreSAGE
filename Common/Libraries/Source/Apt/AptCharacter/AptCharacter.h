// (c) 2004 Electronic Arts Inc.

#ifndef __APTCHARACTER_H__
#define __APTCHARACTER_H__

#include "Apt.h"
#include "AptStd/AptRect.h"
#include "AptMovie.h"

struct AptConstFile;
struct AptCharacter;

class AptCIH;

struct AptCharacterShape
{
    AptRect rBounds;
    AptAssetRenderingUnit pRenderUnit;
};

struct AptCharacterMorph
{
    AptCharacter *pStartCharacter;
    AptCharacter *pEndCharacter;
};

struct AptCharacterText
{
    AptRect rBounds;
    int nFontID;
    AptStringAlignment eAlignment;
    unsigned int nColour;
    float fFontHeight;
    int bReadOnly;
    int bMultiLine;
    int bWordWrap;
    char *szInitialText;
    char *szVariable;
};

struct AptCharacterFont
{
    char *szName;
    int nGlyphs;
    AptCharacter **apGlyphs;
};

struct AptCharacterButtonRecord;
struct AptActionConditionBlock;
struct AptCharacterButtonSound;

struct AptCharacterButton
{
    int bIsMenu;

    // this section of variable (mHitTestXXXX) are used for hit test of button whose hit test region
    // are shapes

    AptRect mHitTestBoundingRect;   // bounding rectangle for fast rejection
    int     mHitTestTriangles;      // the triangles(which constructed the hit test region) count
    int     mHitTestVertexCount;    // vertex count for the vertex table
    float*  mHitTestVertexTable;
    short*  mHitTestIndexTable;

    int nButtonRecords;
    AptCharacterButtonRecord *aButtonRecords;
    int nActionConditions;
    AptActionConditionBlock *aActionConditions;
    AptCharacterButtonSound *pButtonSound;
};

struct AptCharacterSprite
{
    AptMovie movie;
};

struct AptCharacterSound
{
    AptAssetSound zID;
};

struct AptCharacterBitmap
{
    AptAssetTexture zID;
};

struct AptImport;
struct AptExport;

struct AptCharacterAnimation : public AptCharacterSprite
{
    // all characters defined in the animation
    int nCharacters;
    AptCharacter **apCharacters;

    unsigned int nWidth;
    unsigned int nHeight;

    unsigned int nMillisecondsPerFrame;

    int nImports;
    AptImport *aImports;

    int nExports;
    AptExport *aExports;

    intptr_t nCurrentConstantIndex;

    void Resolve(void *pAptData, AptConstFile *pConstFile, void *pUserData);

    void Link(AptCharacter *pMainCharacter, void *pUserData);
    void Unresolve(void *pAptData);
    void ExecuteInitActions(AptCIH *pInst, int32_t nID);
    void ExecuteInitAction(AptCIH *pInst, int32_t nID);         // Executes the DoInitActions for a single item
    void ResetInitIndicators();                                 // Resets movieclip so that it can be reinitialized
    int32_t IsImport(int nID);
    int32_t GetIDFromImportFile(int32_t nID);

private:

    void Fixup(void *pAptData, AptConstFile *pConstFile, void *pUserData);

    intptr_t UnmapCharacter(AptCharacter *pCharacter);
    void ExportClassDefinitionAssets(AptCIH *pInst);
};

struct AptCharacterStaticTextRecords;

struct AptCharacterStaticText
{
    AptRect rBounds;
    AptMatrix matrix;
    int nFontRecords;
    AptCharacterStaticTextRecords *aRecords;
};

enum AptCharacterType
{
    AptCharacterType_Shape = 1,
    AptCharacterType_Text = 2,
    AptCharacterType_Font = 3,
    AptCharacterType_Button = 4,
    AptCharacterType_Sprite = 5,
    AptCharacterType_Sound = 6,
    AptCharacterType_Bitmap = 7,
    AptCharacterType_Morph = 8,
    AptCharacterType_Animation = 9,
    AptCharacterType_StaticText = 10,
    AptCharacterType_None = 11,
    AptCharacterType_Video = 12,        // for now we just ignore the definvideostream, add this it to avoid crash the pipe/runtime
    AptCharacterType_Level = 15,         // Apt-specific type for Apt level instances.
    AptCharacterType_CustomControl = 16, // Apt-specific type for Custom controls.
    AptCharacterType_Max
};

// !! this structure lies inside the .apt file, as a direct memory image
struct AptCharacter
{
    AptCharacterType eType;
    AptCharacter *pParentAnim;

    union
    {
        AptCharacterShape shape;
        AptCharacterMorph morph;
        AptCharacterText text;
        AptCharacterFont font;
        AptCharacterButton button;
        AptCharacterSprite sprite;
        AptCharacterSound sound;
        AptCharacterBitmap bitmap;
        AptCharacterAnimation animation;
        AptCharacterStaticText statictext;
    };

public:
    void render(AptRenderingContext *pRenderingContext, AptMaskRenderOperation eMaskOperation, int nMaskDepth) const;
    void GetBoundingRect(AptRenderingContext *pRenderingContext, const AptMatrix *pCurrentTransform, AptRect *pRect) const;
};
#endif
