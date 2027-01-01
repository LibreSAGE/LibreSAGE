// (c) Electronic Arts Inc.

// Copyright 2012 Electronic Arts Inc.
//
// Function class, extendable outside of Apt

#include "AptObject/AptExternalFunction.h"

#include "_AptValue.h"
#include "MainInline.h"

// Constructor
AptExternalFunction::AptExternalFunction(uint32_t classSize)
    : AptObject(AptVFT_ExternalFunction)
    , mClassSize(classSize)
{
    // I'm guessing this should be the same as AptNativeFunction.
    SetAllowDelayedDeletion(false);
}

// Destructor
AptExternalFunction::~AptExternalFunction()
{
    // Don't mess with mClassSize - believe it or not, we need to access that
    // value AFTER the destructor is called (super sigh)
}

// Return the size of this class
uint32_t AptExternalFunction::GetClassSize() const
{
    return mClassSize;
}
