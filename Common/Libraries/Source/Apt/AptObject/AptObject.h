// (c) 2004 Electronic Arts Inc.

// Implements "Object" from Actionscript and is basis for most classes in Apt that can be
// instantiated as Objects in Flash.
//
// Background on Objects, Prototypes and constructors and __proto__.
//
// Object.prototype - refers to the implementation of the class, i.e. its members and such. These
// are different then the items in the Object hash.
//
// Object.__proto__ - refers to the prototype (implementation) of the super class. These
// are generally read only in flash from the sub class. (although Apt doesn't care.)
// In any case When searching for members we start at the local scope and chain to
// each __proto__ and then its __proto__ to see if any object in the chain has the
// member.
//
// Object.prototype.__constructor__ - This is the pointer to the Super Class Constructor object. i.e.
// the script that is executed when the super object constructor is called (super()).
// This is accessable in Actionscript 2.0+, Flash 7+ only. It cannot be used directly
// in flash 6 and/or Actionscript 1.0.
//
//                     +---------------+               +---------------+
//                     |               |   prototype   |               |
//                     |  Base Object  +-------------->+  Base Object  |
//                     |               |               |   prototype   |
//                     +-------^-------+               +-------^-------+
//                             ^                               ^
//                             |                               |
//                             | __constructor__               |
//                             |                               | __proto__
//                             |                               |
//                             |                               |
//                             |            +------------------+------------------------------------+
//                             |            |                                                       |
//                             |            |                                                       |
//                             |            |                                                       |
//                             |            |                                                       |
//                             +======+==== | =================================================+    |
//                                    |     |                                                  |    |
//                                    |     |                                                  |    |
//                                    |     |                                                  |    |
//                                    |     |                                                  |    |
//                                    |     |                                                  |    |
// +---------------+               +--+-----+------+       +---------------+               +---+----+------+
// |               |   prototype   |               |       |               |   prototype   |               |
// |  Sub Object   +-------------->+   Sub Object  |       |  Sub Object   +-------------->+   Sub Object  |
// |               |               |   prototype   |       |               |               |   prototype   |
// +-------^-------+               +--------^------+       +---------------+               +---------------+
//         ^                                ^
//         |                                |
//         |                                |
//         |                                |
//         | __constructor__                | __proto__
//         +==========================+     |
//                                    |     |
//                                    |     |
//                                    |     |
// +---------------+               +--+-----+------+
// |               |   prototype   |               |
// |  SubSubObject +-------------->+  SubSubObject |
// |               |               |   prototype   |
// +---------------+               +---------------+

#ifndef __APTOBJECT_H__
#define __APTOBJECT_H__

#include "AptValue/AptValue.h"
#include "AptNativeHash.h"

//  Initial size of the hash-table
#define APT_OBJECTHASHSIZE  8

//
// Class AptValueWithHash is a base class for all garbage collected items that
// have a hash, it implements the basic hash functions (which were previously
// duplicated for every object)
#include "AptNativeHash.h"

class AptValueWithHash : public AptValueGC
{
public:

    AptValueWithHash(AptVirtualFunctionTable_Indices eType, int nHashSize) : AptValueGC(eType), mNativeHash(nHashSize)
    {
    };

    virtual AptNativeHash * GetNativeHashVirtual();
    virtual bool            ContainsNativeHashVirtual() const;
    virtual void            RegisterReferences();
    virtual void            DestroyGCPointers();

    APT_INLINE AptValue *              Lookup( const AptNativeString * const pKey) const;
    APT_INLINE void                    Set(const AptNativeString * const pKey, AptValue * const pValue);

protected:

    virtual ~AptValueWithHash() {};
    AptNativeHash           mNativeHash;

    friend                  class AptNativeHash;

public:
    unsigned int GetNumAptValues();
    const AptValue* GetKeyValuePair(unsigned int uKeyIndex, AptNativeString& keyName);
};

//
// Class AptValueWithHash is a base class for all global garbage collected,
// (but non-reference counted) items that  have a hash, it implements the basic
// hash functions (which were previously duplicated for every object).
class AptValueGlobalWithHash : public AptValueWithHash
{
public:

    AptValueGlobalWithHash(AptVirtualFunctionTable_Indices eType, int nHashSize) :
      AptValueWithHash(eType, nHashSize)
      {
      };

      // This Optimizes global objects by doing nothing on Add/Release
      virtual void    AddRef()  { }   // Do nothing...
      virtual void    Release() { }   // Do nothing...
};
// AptPrototype -- This implements classes in Actionscript. They are placed into prototypes.
// and hierarchy chains are built with these object.
class AptPrototype : public AptValueWithHash
{
public:
    static void *operator new(size_t size);
    static void operator delete(void *p, size_t size);

    AptPrototype() :
            AptValueWithHash(AptVFT_Prototype, APT_OBJECTHASHSIZE),
            mp__constructor__(NULL)
    {
        SetAllowDelayedDeletion(false);
    }

    virtual void DestroyGCPointers();
    virtual void RegisterReferences();

    virtual AptValue *  objectMemberLookup(AptValue * const pContext, const AptNativeString * const pName) const;
    virtual bool        objectMemberSet(AptValue * const pContext, const AptNativeString * const pName, AptValue * const pValue);

    APT_INLINE
    AptValue *GetSuperConstructor( ) const
    {
        return mp__constructor__;
    }

    void SetSuperConstructor(AptValue * pNewSuperConstructor );

protected:
    virtual ~AptPrototype()
    {
        //  nothing to do...
    }

private:
    AptValue              *mp__constructor__;

private:
    // Do not call. Garbage collected objects cannot be created as C++ arrays.
    static void *operator new[](size_t size);
    static void operator delete[](void *p);
};

// AptObject -- The basics of a dynamic script object.
class AptObject : public AptValueWithHash
{
public:
    static void *operator new(size_t size);
    static void operator delete(void *p, size_t size);

        AptObject(AptVirtualFunctionTable_Indices eType, int nSize = APT_OBJECTHASHSIZE) :
            AptValueWithHash(eType, nSize),
            // mpaImplementedObjects(0),
            mnImplementedObjects(0),
            mbHasClass(0),
            mbIsInMainInst(0)
    {
    }

    virtual void SetHasClass(int bHasClass)
    {
        mbHasClass = (bHasClass) ? 1u : 0u;
    }

    virtual bool GetHasClass() const
    {
        return mbHasClass != 0u;
    }

    inline void setInMainInst(int bInMainInst)
    {
        mbIsInMainInst = (bInMainInst) ? 1u : 0u;
    }

    inline int  getInMainInst() const
    {
        return static_cast<int>(mbIsInMainInst);
    }

    virtual AptValue *  objectMemberLookup(AptValue * const pContext, const AptNativeString * const pName) const;

    virtual void  RegisterReferences();
    virtual void  DestroyGCPointers();

    APT_INLINE void        Set__Proto__(AptValue * const pValue);
    APT_INLINE void        SetPrototype(AptValue * const pValue);

    void        SetImplementedObjects(AptArray* paImplementedObjects, int nNumObjects);
    AptArray*   GetImplementedObjects(int * nOutNumObjects) const;
    bool        DoesImplementObject  (AptValue  * pObject) const;

    AptObject * Clone(bool bRecursive = false) const;
protected:

    virtual ~AptObject()
    {
    }

    uint32_t        mnImplementedObjects:8; // Max 256 implemented Interfaces
    uint32_t        mbHasClass:1;
    uint32_t        mbIsInMainInst:1;

private:
    // Do not call. Garbage collected objects cannot be created as C++ arrays.
    static void *operator new[](size_t size);
    static void operator delete[](void *p);
};

#endif
