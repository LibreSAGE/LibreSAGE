// (c) 2004 Electronic Arts Inc.

// Defines enums for a pool of pre-defined, reserved strings. Avoids hashing.

#ifndef __STRINGPOOL_H__
#define __STRINGPOOL_H__

#include "_AptInternalDefines.h"

enum    StringCode
{
    SC_FIRST,

    SC___proto__ = SC_FIRST,

    SC__alpha,
    SC__currentframe,
    SC__down,
    SC__droptarget,
    SC__focusrect,
    SC__framesloaded,
    SC__global,
    SC__height,
    SC__highquality,
    SC__left,
    SC__name,
    SC__quality,
    SC__right,
    SC__rotation,
    SC__soundbuftime,
    SC__target,
    SC__totalframes,
    SC__type,
    SC__up,
    SC__url,
    SC__visible,
    SC__width,
    SC__x,
    SC__xmouse,
    SC__xscale,
    SC__y,
    SC__ymouse,
    SC__yscale,
    SC_aa,
    SC_ab,
    SC_Array,
    SC_ba,
    SC_bb,
    SC_Boolean,
    SC_center,
    SC_Color,
    SC_controller,        // Only used for analog stick!
    SC_Date,
    SC_Error,
    SC_false,
    SC_Function,
    SC_ga,
    SC_gb,
    SC_getRGB,
    SC_getTransform,
    SC_left,
    SC_LoadVars,
    SC_MovieClip,
    SC_none,
    SC_null,
    SC_Number,
    SC_Object,
    SC_onData,
    SC_onDragOut,
    SC_onDragOver,
    SC_onEnterFrame,
    SC_onKeyDown,
    SC_onKeyUp,
    SC_onLoad,
    SC_onMouseDown,
    SC_onMouseMove,
    SC_onMouseUp,
    SC_onMouseWheel,
    SC_onPress,
    SC_onRelease,
    SC_onReleaseOutside,
    SC_onRollOut,
    SC_onRollOver,
    SC_onUnload,
    SC_prototype,
    SC_ra,
    SC_rb,
    SC_right,
    SC_setRGB,
    SC_setTransform,
    SC_Sound,
    SC_String,
    SC_super,
    SC_TextFormat,
    SC_this,
    SC_true,
    SC_Undefined,
    SC_xMax,
    SC_xMin,
    SC_XML,
    SC_yMax,
    SC_yMin,
    SC___New__,

    SC_LAST
};

#include "_Apt.h"
#include "AptString/EAString.h"

class StringPool
{
public:
    static void                     Initialize(const int32_t iSize);
    static void                     Teardown();

    APT_INLINE static const AptNativeString *  GetString(const StringCode eSC)
    {
        APT_ASSERT(saConstant[eSC].IsEmpty() == false);
        return  (&saConstant[eSC]);
    }

    static AptString *              GetFromPool(const char * const pText);
    static void                     RemoveFromPool(AptString * const pString);

    static void                     ClearTemporaryPool();

private:
    //  We won't create this class
    StringPool();
    explicit StringPool(const StringPool & Other);
    ~StringPool();

    StringPool & operator=(const StringPool & Other);

    static const AptNativeString *  GetString(const char * const pText);

    static bool                     CheckContent();

    static AptNativeString      saConstant[SC_LAST];
    static AptString **         spPool;
    static int32_t              spPoolSize;
    static AptString *          spFirstFree;

    friend class AptString;
};

#endif
