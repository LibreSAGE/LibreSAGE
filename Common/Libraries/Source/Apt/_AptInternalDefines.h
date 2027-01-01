// (c) 2008 Electronic Arts Inc.

// Defines internal Apt macros that affect how Apt gets built.

#ifndef _Apt__AptInternalDefines_h
#define _Apt__AptInternalDefines_h

#include "AptDefine.h"

#define APT_MAX_FILES_LOADED 128

// Prints through AptUserFunctions::pfnDebugPrint.
void AptDebuggerPrint(int32_t nMsgLvl, const char *szFormat, ...);

#if defined(APT_DEBUG_CHECKS)
#define APT_DEBUGPRINT AptDebuggerPrint
#else
#define APT_DEBUGPRINT true ? (void)0 : AptDebuggerPrint
#endif

#define APT_UNREF(_) ((void)_)

// For assertions in code that must not be executed
#define NOT_REACHED 0

#define NATIVE_MEMBER_FUNCTION_DISPATCH(_name_) \
    if (!psMethod_##_name_) { \
    psMethod_##_name_ = new AptNativeFunction(sMethod_##_name_); \
    psMethod_##_name_->setGCRoot(1); \
    APT_INC(psMethod_##_name_); \
    } \
    return psMethod_##_name_;

#define NATIVE_MEMBER_FUNCTION_DESTROY(_name_) \
    if (psMethod_##_name_) { APT_DEC(psMethod_##_name_); \
    psMethod_##_name_ = 0; }

// Added Macros to make reference registration easier to modify in the future.
// These flags are used by the callbacks to indecate which base type the pointer pVar is
#define APT_REFREG_IS_APTVALUE      0x00000000
#define APT_REFREG_IS_APTCIH        0x00000001
#define APT_REFREG_IS_DISPLAYLIST   0x00000002

#define APT_REGISTER_REFERENCE_SAFE(pVar, sName, nFlageroo)    \
if(pVar)                                            \
{                                                   \
    AptValue::sReferenceRegistrationCb(this, (AptValue *&)pVar, sName, nFlageroo);\
}

#define APT_REGISTER_REFERENCE(pVar, sName, nFlageroo)         \
{                                                   \
    AptValue::sReferenceRegistrationCb(this, (AptValue *&)pVar, sName, nFlageroo);\
}

#define APT_REGISTER_REFERENCE_ANONYMOUS(pVar, sName, nFlageroo)     \
{                                                         \
    AptValue::sReferenceRegistrationCb(NULL, (AptValue *&)pVar, sName, nFlageroo);\
}

#define APT_REGISTER_REFERENCE_ANONYMOUS_SAFE(pVar, sName, nFlageroo)\
if(pVar)                                                  \
{                                                         \
    AptValue::sReferenceRegistrationCb(NULL, (AptValue *&)pVar, sName, nFlageroo);\
}

#define APT_REGISTER_REFERENCE_FROM(pFrom, pVar, sName, nFlageroo)     \
{                                                           \
    AptValue::sReferenceRegistrationCb(pFrom, (AptValue *&)pVar, sName, nFlageroo); \
}

#define APT_REGISTER_REFERENCE_FROM_SAFE(pFrom, pVar, sName, nFlageroo)\
if(pVar)                                                    \
{                                                           \
    AptValue::sReferenceRegistrationCb(pFrom, (AptValue *&)pVar, sName, nFlageroo); \
}

// Used for floating-point comparison in AptMath methods
#define APT_EPSILON (0.001f)

// Wrappers for the allocator of everything that is not garbage collected
#define APT_MALLOC_ARRAY(type, count)       ((type *)gpNonGCPoolManager->Allocate(sizeof(type) * (count)))
#define APT_FREE_ARRAY(ptr, type, count)    (gpNonGCPoolManager->Deallocate((void *)(ptr), sizeof(type) * (count)))
#define APT_MALLOC_BLOCK(bytes)             (gpNonGCPoolManager->Allocate(bytes))
#define APT_FREE_BLOCK(ptr, bytes)          (gpNonGCPoolManager->Deallocate((void *)(ptr), bytes))

#define APT_ARRAYSIZE(_) ((int)(sizeof(_) / sizeof(_[0])))

#define APT_RU(_item_) if (bUnresolve) APT_UNRESOLVE(_item_) else APT_RESOLVE(_item_)

// For use with floating point operations
#define EPSILON                 0.0001f
#define FLOAT_EQUALS(a,b)       (fabsf(a - b) < EPSILON)
#define FLOAT_NOT_EQUALS(a,b)   (fabsf(a - b) >= EPSILON)

#endif
