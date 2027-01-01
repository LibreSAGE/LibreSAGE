// (c) Electronic Arts Inc.

// Copyright 2012 Electronic Arts Inc.
//
// Function class, extendable outside of Apt

#ifndef _APTEXTERNALFUNCTION_H
#define _APTEXTERNALFUNCTION_H

#include "AptObject/AptObject.h"

class AptExternalFunction : public AptObject
{
public:
    APT_VALUE_GC_NEW_DELETE_OPERATORS

    AptExternalFunction(uint32_t classSize);
    uint32_t GetClassSize() const;

    virtual AptValue* Call(int stackParams) = 0;

protected:
    virtual ~AptExternalFunction();

private:
    uint32_t mClassSize;
};

#endif
