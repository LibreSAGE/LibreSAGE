// (c) 2005 Electronic Arts Inc.

#ifndef __BASE_APT_VALUE_H__
#define __BASE_APT_VALUE_H__

const unsigned int APT_SCARY_MAX_NATIVE_STRING_LENGTH = 256;
const unsigned int APT_REFCOUNT_INF = 100;

#include "AptGC.h"
#include "AptValue/AptValue.h"

enum AptProceduralProperty
{
    AptProceduralProperty_X,
    AptProceduralProperty_Y,
    AptProceduralProperty_XScale,
    AptProceduralProperty_YScale,
    AptProceduralProperty_Width,
    AptProceduralProperty_Height,
    AptProceduralProperty_Rotation,
    AptProceduralProperty_Alpha,
    AptProceduralProperty_TR,
    AptProceduralProperty_TG,
    AptProceduralProperty_TB,
    AptProceduralProperty_Visible,
    AptProceduralProperty_NUMBER
};

enum AptCharacterButtonRecordState
{
    AptCharacterButtonRecordState_None = 0,
    AptCharacterButtonRecordState_Up = 1,
    AptCharacterButtonRecordState_Over = 2,
    AptCharacterButtonRecordState_Down = 4,
    AptCharacterButtonRecordState_HitTest = 8,
};

typedef unsigned int AptInput;
extern AptInput gNullInput;

#define UNDEF_OK true
#include "AptCIH.h"

#include "AptValue/AptString.h"
#include "AptValue/AptInteger.h"
#include "AptValue/AptBoolean.h"
#include "AptValue/AptFloat.h"

#include "AptValue/AptRegister.h"
#include "AptValue/AptLookup.h"

#include "AptObject/AptObject.h"
#include "AptValue/AptArray.h"
#include "AptNativeHash.h"
#include "AptObject/AptNativeFunction.h"

struct AptAction_DefineFunction;
struct AptCharacter;
class AptGlobal;
class AptError;

#include "AptObject/AptScriptFunction.h"

class AptCharacterInst;

extern AptMatrix            gIdentityMatrix;
extern AptCXForm            gIdentityCXForm;
extern AptNativeFunction *  gpCBsetInterval;
extern AptNativeFunction *  gpCBclearInterval;
extern AptNativeFunction *  gpCBisNaN ;
extern AptNativeFunction *  gpCBunescape ;
extern AptNativeFunction *  gpCBescape ;
extern AptNativeFunction *  gpCBboolean ;
extern AptNativeFunction *  gpASSetPropFlags;
extern AptMathObj *         gpGlobalMathObject;
extern AptKey *             gpGlobalKeyObject;
extern AptMouse *           gpGlobalMouseObject;
extern AptNone *            gpUndefinedValue;
extern AptCIHNone *         gpUndefinedCIH;             // global Undefined AptCIH for reference replacement
extern AptPrototype *       gpObjectPrototype;
extern AptPrototype *       gpFunctionPrototype;
extern AptValue *           gpGlobalObjectPrototype;
extern AptValue *           gpGlobalMovieclipPrototype;
extern AptStage *           gpGlobalStageObject;
extern AptError *           gpGlobalErrorObject;

void AptValueInitialize(void);
void AptValueShutdown(int bQuiet = 0);
void AptValueShutdownRemaining() ;

#endif
