// (c) 2004 Electronic Arts Inc.

#ifndef __APTINTEGER_H__
#define __APTINTEGER_H__

#include "AptValue/AptValue.h"

// class AptInteger : public AptValueNoGC
class AptInteger : public AptValueNoGC
{
protected:
    //  The user can't call new and delete, need to call Create() and Destroy()
    static void *operator new(size_t size);
    static void operator delete(void *p, size_t size);
    static void *operator new[](size_t size);
    static void operator delete[](void *p);

public:

    // Return the value of this object as a float
    APT_INLINE int      GetInt() const
    {
        return  (mnValue);
    }

    // public form of the constructor will use the Float pool if enabled.
    static AptInteger * Create(const int nValue);
public:

    // Clear the pool if enabled.
    static void         ClearPool();

    // Override from AptValue
    virtual void        DeleteThis()
    {
        Destroy();
    }

    // Override from AptValue
    virtual void        ForceDelete()
    {
        Destroy();
    }

    // Either deletes the object or returns it to the pool, depending on how we are configured.
    void                Destroy();

protected:

    // hide the destructor
    virtual ~AptInteger()
    {
        //  Do nothing...
    }

private:

    union
    {
        int             mnValue;
        AptInteger *    mpNextFree;
    };

    AptInteger();

    APT_INLINE explicit AptInteger(const int nValue):
        AptValueNoGC(AptVFT_Integer),
        mnValue(nValue)
    {
        //  Do nothing...
    }

    static AptInteger * spFirstFree;
};

#endif
