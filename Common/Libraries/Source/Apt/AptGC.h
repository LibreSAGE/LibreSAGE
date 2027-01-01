// (c) 2004 Electronic Arts Inc.

// This header contains the definition of the Garbage Collector.

#ifndef __APTGC_H__
#define __APTGC_H__

#include "AptValue/AptValue.h"

class AptValue;

class AptGC
{
public:

    //  Prototypes for GC AptValue
    //  Prototypes for other traceable objects
    typedef int         (*GetObjectNumGCPointersCallback)(void * const pObject);
    typedef AptValue *  (*GetObjectGCPointerCallback)(void * const pObject, const int nIndex);

    static void Initialize();

    static bool         IsValueGarbageCollected(const AptValue * const pValue);

    static void         CleanUnreachable();
    static void         CleanAll();

    struct GCLinkedList
    {
        AptValue *  mPrev;
        AptValue *  mNext;
    };

    static void ReplaceReferences(AptValue *pValue, AptValue * pNewObj);

private:
    struct RegisteredTraceObject;

    AptGC();
    explicit AptGC(const AptGC & Other);
    ~AptGC();
    AptGC & operator=(const AptGC & Other);

    static void sReferenceRegistrationCb(const AptValue * pFromRef, AptValue * &pToRef, const char * pReferenceName, int32_t bFlag);
};

#endif
