// (c) 2004 Electronic Arts Inc.

// Implements Flash color transform functionality. Unlike in Flash, the parts of a transform go from
// 0 to 255.

#include "_Apt.h"
#include "AptStd/AptCXForm.h"
#include "MainInline.h"

// Constructor
AptColorHelper::AptColorHelper()
{
    mnVal = 0x00000000;
}

void AptColorHelper::CopyFromFloatArray(const float *paCXForm)
{
    uint32_t nTmp = (uint32_t)(paCXForm[0] * 255.f);
    mnVal = (mnVal & 0x00ffffff) | (nTmp << 24);
    nTmp = (uint32_t)(paCXForm[1] * 255.f);
    mnVal = (mnVal & 0xff00ffff) | (nTmp << 16);
    nTmp = (uint32_t)(paCXForm[2] * 255.f);
    mnVal = (mnVal & 0xffff00ff) | (nTmp << 8);
    nTmp = (uint32_t)(paCXForm[3] * 255.f);
    mnVal = (mnVal & 0xffffff00) | (nTmp << 0);
}

// Copies the 32bit color to a array of four floats.  Assumptions are that fColorArray is an array of four floats
void AptColorHelper::CopyToFloatArray4(float *fColorArray) const
{
    fColorArray[0] = GetValuef(Alpha);
    fColorArray[1] = GetValuef(Red);
    fColorArray[2] = GetValuef(Green);
    fColorArray[3] = GetValuef(Blue);
}

// Returns a ARGB value from 0.0-1.0 where A = 0, R = 1, G = 2, B = 3
float AptColorHelper::GetValuef(AptColorValue eColor) const
{
    return GetValue(eColor) / 255.f;
}

// Returns a ARGB value from 0-255 where A = 0, R = 1, G = 2, B = 3
//
// eColor << 3 = fast multiply by 8 to convert bytes into bits, we use this to select the nth byte into mnVal.
int32_t AptColorHelper::GetValue(AptColorValue eColor) const
{
    return (mnVal & (0xff000000u >> ((int32_t)eColor << 3))) >> ((3 - (int32_t)eColor) << 3);
}

//
// AptCXFrom
// Copy Constructor
AptCXForm::AptCXForm(AptCXForm *pCXForm)
{
    AptCXFormCopy(pCXForm);
}

// Copy Constructor for AptFloatArrayCXForm
AptCXForm::AptCXForm(AptFloatArrayCXForm * pFloatCXForm)
{
    AptFloatArrayCXFormCopy(pFloatCXForm);
}

// Copy Constructor for AptUint32CXForm
AptCXForm::AptCXForm(AptUint32CXForm * pUintCXForm)
{
    AptUint32CXFormCopy(pUintCXForm);
}

// Copies color data from a AptCXFormCopy object
void AptCXForm::AptCXFormCopy(const AptCXForm *pCXForm)
{
    if(pCXForm != NULL)
    {
        *this = *pCXForm;
    }
}

// Copies color data from a AptFloatArrayCXForm object
void AptCXForm::AptFloatArrayCXFormCopy(const AptFloatArrayCXForm *pCXForm)
{
    if(pCXForm != NULL)
    {
        scale.CopyFromFloatArray(pCXForm->scale);
        translate.CopyFromFloatArray(pCXForm->translate);
    }
}

// Copies color data from a AptUint32CXForm object

void AptCXForm::AptUint32CXFormCopy(const AptUint32CXForm *pCXForm)
{
    if(pCXForm != NULL)
    {
        scale.CopyFromUint32ARGB(&pCXForm->nScale);
        translate.CopyFromUint32ARGB(&pCXForm->nBias);
    }
}
