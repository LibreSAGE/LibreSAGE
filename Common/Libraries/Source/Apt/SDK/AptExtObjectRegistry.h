// (c) Electronic Arts Inc.

// Encapsulates methods for registering and unregistering
// Apt Extension Objects.
//
// (c) 2008 Electronic Arts Inc.

#ifndef __AptExtObjectRegistry_h
#define __AptExtObjectRegistry_h

#include "AptExtObject.h"

// This class is a singleton, never instantiated, used internally only by Apt.cpp in the
// AptRegisterExtension and AptUnRegisterExtension API functions.
class AptExtObjectRegistry
{
public:

    // Registers an Apt C++ extension object
    //
    // Works with instantiable AptExtObjects. Class name can include a namespace.
    static void Register( class AptExtObject *pExtObject );

    // UnRegisters an Apt C++ extension object
    static void UnRegister( const char* szName );

private:

    typedef AptObject* (*ScopeFuncPtr)(const AptNativeString&, AptObject*);

    static int32_t    _ForEachScope( const AptNativeString& sObjName, AptObject** ppScope, ScopeFuncPtr pActionFunction );
    static AptObject* _CreateScope( const AptNativeString& sName, AptObject* pScope );
    static AptObject* _GetNextScope( const AptNativeString& sName, AptObject* pScope );
    static bool       _UnsetEmptyChild( AptObject* pScope, const AptNativeString& sFullName, int32_t i, int32_t j );

private:
    AptExtObjectRegistry();
    AptExtObjectRegistry( const AptExtObjectRegistry& );
    AptExtObjectRegistry& operator=( const AptExtObjectRegistry& );
};

#endif
