// (c) 2004 Electronic Arts Inc.

// Generates various AptValues such as String, Integer, Float, Boolean, Array and Formatted String, which are garbage-collected.
#ifndef _AptValueFactory_h_
#define _AptValueFactory_h_

// Forward Declarations
#include "AptValue/AptValue.h"

// class AptValueFactory
class AptValueFactory
{
public:

     static AptValue * CreateString(const char * szValue);
     static AptValue * CreateInteger(int nValue) ;
     static AptValue * CreateFloat(float fValue) ;
     static AptValue * CreateBoolean(bool bValue) ;
     static AptValue * CreateArray(int nElements, AptValue ** pAptValue) ;
     static AptValue * CreateArray() ;
     static AptValue * CreateObject() ;
     static AptValue * CreateStringFormatted(const char * szFormat, ...) ;
     static AptValue * CreateUndefined() ;
};  // end of AptValueFactory
#endif
