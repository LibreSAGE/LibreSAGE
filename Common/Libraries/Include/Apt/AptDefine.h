// (c) 2005 Electronic Arts Inc.

// Macros that are used inside Apt and also by the code that implements its callbacks.

#ifndef __APTDEFINE_H__
#define __APTDEFINE_H__

#include <stddef.h>
#include <stdint.h>

// Message levels of APT_DEBUGPRINT
#define APT_DEBUG_MSG_NONE_LVL      0
#define APT_DEBUG_MSG_ASSERT_LVL    1
#define APT_DEBUG_MSG_DEFAULT_LVL   2
#define APT_DEBUG_MSG_NORMAL_LVL    APT_DEBUG_MSG_DEFAULT_LVL
#define APT_DEBUG_MSG_WARNING_LVL   3
#define APT_DEBUG_MSG_DEBUG_LVL     4

// Reports a failed assertion through AptUserFunctions::pfnAssertFail.
void AptAssert(const char *statement, const char *file, int line);

#if defined(_DEBUG) || defined(_INTERNAL)
#define APT_DEBUG_CHECKS
#define APT_ASSERT(_Statement)          ((_Statement) ? (void)0 : AptAssert(#_Statement, __FILE__, __LINE__))
#define APT_ASSERTM(_Statement, _Msg)   ((_Statement) ? (void)0 : AptAssert(_Msg, __FILE__, __LINE__))
#define APT_FAIL(_Msg)                  AptAssert(_Msg, __FILE__, __LINE__)
#else
#define APT_ASSERT(_Statement)          ((void)0)
#define APT_ASSERTM(_Statement, _Msg)   ((void)0)
#define APT_FAIL(_Msg)                  ((void)0)
#endif

#define APT_INLINE inline
#if defined(_MSC_VER)
#define APT_FORCE_INLINE __forceinline
#else
#define APT_FORCE_INLINE inline
#endif

class DOGMA_PoolManager;
class AptValueGC_PoolManager;

extern DOGMA_PoolManager *      gpNonGCPoolManager;
extern AptValueGC_PoolManager * gpGCPoolManager;

inline AptValueGC_PoolManager *GetGCPoolManager()   { return gpGCPoolManager; }
inline DOGMA_PoolManager *GetNonGCPoolManager()     { return gpNonGCPoolManager; }

// These are used by the array allocators.
void *AptNonGCAllocSaveSize(size_t nSize);
void AptNonGCFreeSavedSize(void *p);

#define APT_NONGC_NEW(bytes)            (GetNonGCPoolManager()->Allocate(bytes))
#define APT_NONGC_DELETE(ptr, bytes)    (GetNonGCPoolManager()->Deallocate((void *)(ptr), bytes))
#define APT_GC_NEW(bytes)               (GetGCPoolManager()->AllocateAptValueGC(bytes))
#define APT_GC_DELETE(ptr, bytes)       (GetGCPoolManager()->DeallocateAptValueGC((AptValueGC *)(ptr), bytes))

#include "DogmaAllocator.h"

// Custom new and delete operators for Apt classes
#define APT_NEW_DELETE_OPERATORS                                                                \
    public:                                                                                     \
        static void *operator new(size_t size)              { return APT_NONGC_NEW(size); }     \
        static void operator delete(void *p, size_t size)   { APT_NONGC_DELETE(p, size); }      \
        static void *operator new[](size_t size)            { return AptNonGCAllocSaveSize(size); } \
        static void operator delete[](void *p)              { AptNonGCFreeSavedSize(p); }       \
        static void *operator new(size_t, void *p)          { return p; }                       \
        static void operator delete(void *, void *)         { }

#define APT_VALUE_NEW_DELETE_OPERATORS                                                          \
        static void *operator new(size_t size)              { return APT_NONGC_NEW(size); }     \
        static void operator delete(void *p, size_t size)   { APT_NONGC_DELETE(p, size); }      \
        static void *operator new[](size_t size)            { return AptNonGCAllocSaveSize(size); } \
        static void operator delete[](void *p)              { AptValueNoGC::VerifyAptValueNoGC(); AptNonGCFreeSavedSize(p); }

// Garbage collected objects are never created in arrays.
#define APT_VALUE_GC_NEW_DELETE_OPERATORS                                                       \
        static void *operator new(size_t size)              { return APT_GC_NEW(size); }        \
        static void operator delete(void *p, size_t size)   { APT_GC_DELETE(p, size); }         \
        static void *operator new[](size_t) = delete;                                           \
        static void operator delete[](void *)               { AptValueGC::VerifyAptValueGC(); }

#define NATIVE_MEMBER_FUNCTION_DECL(_name_) \
    static AptValue *sMethod_##_name_(AptValue *pThis, int nParams); \
    static AptNativeFunction *psMethod_##_name_;

#define NATIVE_MEMBER_FUNCTION(_class_,_name_) \
    AptNativeFunction *_class_::psMethod_##_name_ = 0; \
    AptValue *_class_::sMethod_##_name_(AptValue *pThis, int nParams)

// The reference counts of Apt's values
#define APT_DEC(_)          (_)->Release();
#define APT_DECSAFE(_)      if (_) { (_)->Release(); }
#define APT_INC(_)          (_)->AddRef();
#define APT_INCSAFE(_)      if (_) { (_)->AddRef(); }

#endif
