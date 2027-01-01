// (c) 2004 Electronic Arts Inc.

// A simple shared-pointer implementation. Although the class is generic
// it is only intended to be used with AptFile and AptLinkerThingy data types.

#ifndef __APTSHAREDPTR_H__
#define __APTSHAREDPTR_H__

#include <stddef.h>
#include "AptDefine.h"

struct AptFile;
void AptSharedPtrIncRef(AptFile *p);
void AptSharedPtrDispose(AptFile *p);

struct AptLinkerThingy;
void AptSharedPtrIncRef(AptLinkerThingy *p);
void AptSharedPtrDispose(AptLinkerThingy *p);

template<class T>
class AptSharedPtr
{
    public:

        explicit AptSharedPtr(T* p = 0) : pData(p)
        {
            if (pData)
                AptSharedPtrIncRef(pData);
        }

        AptSharedPtr(const AptSharedPtr &copy) : pData(copy.pData)
        {
            if (pData)
                AptSharedPtrIncRef(pData);
        }

        ~AptSharedPtr()
        {
            T * tempData = pData;
            pData = NULL;
            AptSharedPtrDispose(tempData);
        }
        AptSharedPtr& operator=(const AptSharedPtr& r)
        {
            if (&r == this)
                return *this;

            T * tempData = pData;

            pData = r.pData;
            if (pData) AptSharedPtrIncRef(pData);

            AptSharedPtrDispose(tempData);
            return *this;
        }

        void Reset()
        {
            T * tempData = pData;
            pData = 0;
            AptSharedPtrDispose(tempData);
        }

        T& operator*() const { return *pData; }
        T* operator->() const { return pData; }
        T* Get() const { return pData; }

        operator bool() const { return pData != 0; }
        bool operator! () const { return pData == 0; }

        T *pData;

    APT_NEW_DELETE_OPERATORS
};

template<typename T, typename U>
inline bool operator ==(const AptSharedPtr<T>& a, const AptSharedPtr<U>& b) { return a.Get() == b.Get(); }

template<typename T, typename U>
inline bool operator !=(const AptSharedPtr<T>& a, const AptSharedPtr<U>& b) { return a.Get() != b.Get(); }

#endif
