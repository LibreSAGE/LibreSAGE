// (c) 2004 Electronic Arts Inc.

// Defines color transformation structs.

#ifndef __APTCXFORM_H__
#define __APTCXFORM_H__

#include "AptDefine.h"

// forward declarations
struct AptFloatArrayCXForm;
struct AptUint32CXForm;

//
// AptColorHelper is an abstract base class.  This holds the data for
// an ARGB color.
//
struct AptColorHelper
{
    enum AptColorValue
    {
        Alpha   = 0,
        Red     = 1,
        Green   = 2,
        Blue    = 3,
        InvalidColor
    };

    // Constructor
    explicit AptColorHelper();
    virtual ~AptColorHelper() {}

    // Copies the float array color
    void CopyFromFloatArray(const float *paCXForm);

    int32_t GetValue(AptColorValue eColor) const;
    float GetValuef(AptColorValue eColor) const;
    void CopyToFloatArray4(float *fColorArray) const;
protected:

    uint32_t mnVal;         // Values range from 0 - 255
};

//
// AptColorHelperTemplate defines some useful operations for working with colors.
// The primary methods are SetValuef() and GetValuef().  The other methods
// are included for compatibility with older Aux layers and should be avoided
// whenever possible.
//
template< int scale_factor >
struct AptColorHelperTemplate : public AptColorHelper
{
    // The scale factor defines the limits of the color component values.
    enum
    {
        SCALE_FACTOR = scale_factor
    };

    virtual ~AptColorHelperTemplate() {}

    // Set an ARGB color component value, 0 <= fVal <= 255.
    void SetValuef(AptColorValue eColor, float fVal)
    {
        SetValue(eColor, (int32_t)fVal);
    }

    // Returns a ARGB color component value from 0 to 255.
    float GetValuef(AptColorValue eColor) const
    {
        return (float)GetValue(eColor);
    }

    // Copy function
    void Copy(const AptColorHelperTemplate<scale_factor> *pNewColor)
    {
        mnVal = pNewColor->mnVal;
    }

    // Returns a ARGB value from 0-255 where A = 0, R = 1, G = 2, B = 3
    //
    // eColor << 3 = fast multiply by 8 to convert bytes into bits, we use this to select the nth byte into mnVal.
    int32_t GetValue(AptColorValue eColor) const
    {
        return (mnVal & (0xff000000u >> ((int32_t)eColor << 3))) >> ((3 - (int32_t)eColor) << 3);
    }

    // Sets the color to the passed 32 bit ARGB int
    void SetValue(uint32_t nVal)
    {
        mnVal = nVal;
    }

    // Set the ARGB value where A = 0, R = 1, G = 2, B = 3 to the passed in color.  Assumptions are that nVal is 0 to 255.
    //
    // eColor << 3 = fast multiply by 8 to convert bytes into bits, we use this to select the nth byte into mnVal.
    // We do ~(0xff000000u >> (eColor << 3))) to shift the masking buts to the right color location
    void SetValue(AptColorValue eColor, int32_t nVal)
    {
        nVal = nVal < 0 ? 0 : nVal;
        nVal = nVal > 255 ? 255 : nVal;
        mnVal = (mnVal & (~(0xff000000u >> (eColor << 3)))) | (nVal << ((3 - eColor) << 3));
    }

    // Copies the 32bit color to another 32bit color
    void CopyToUint32ARGB(uint32_t *nColor) const
    {
        *nColor = mnVal;
    }

    // Copies the 32bit color to another 32bit color
    void CopyToUint32RGBA(uint32_t *nColor) const
    {
        *nColor = ((mnVal & 0x00ffffff) << 8) | (mnVal & 0xff000000) >> 24;
    }

    // Copies the 32bit color to another 32bit color in ARGB form
    void CopyFromUint32ARGB(const uint32_t *nColor)
    {
        mnVal = *nColor;
    }

    // Getters for the ARGB values of the AptColorHelper object
    int32_t GetA() const
    {
        return (int32_t)((mnVal & 0xff000000) >> 24);
    }

    int32_t GetR() const
    {
        return (int32_t)((mnVal & 0x00ff0000) >> 16);
    }

    int32_t GetG() const
    {
        return (int32_t)((mnVal & 0x0000ff00) >> 8);
    }

    int32_t GetB() const
    {
        return (int32_t)((mnVal & 0x000000ff));
    }

    // returns the 32bit color member for VMX optimizations
    uint32_t *GetUint32ARGBMember()
    {
        return &mnVal;
    }

    // returns the 32bit color
    uint32_t GetUint32RGBA() const
    {
        return mnVal;
    }

    // returns the 32bit color
    uint32_t GetUint32ARGB() const
    {
        return mnVal;
    }

    // these are here to keep backward compatibility.
    float GetAf() const
    {
        return (float)((mnVal & 0xff000000) >> 24) / 255.f;
    }

    float GetRf() const
    {
        return (float)((mnVal & 0x00ff0000) >> 16) / 255.f;
    }

    float GetGf() const
    {
        return (float)((mnVal & 0x0000ff00) >> 8) / 255.f;
    }

    float GetBf() const
    {
        return (float)((mnVal & 0x000000ff)) / 255.f;
    }
};

//
// AptColorHelperScale represents a color "scale" value that
// is multiplied by another color during a transform operation.
//
struct AptColorHelperScale
    : public AptColorHelperTemplate<255>
{
};

//
// AptColorHelperTranslate represents a color "translate" value that
// is added to another color during a transform operation.
//
struct AptColorHelperTranslate : public AptColorHelperTemplate<255>
{
};

//
// AptCXForm encapsulates the scale and translate values for a color transformation.
//
struct AptCXForm
{
    // Constructors
    AptCXForm() {} // Do Nothing
    AptCXForm(AptCXForm *pCXForm);
    AptCXForm(AptFloatArrayCXForm * pFloatCXForm);
    AptCXForm(AptUint32CXForm * pUintCXForm);

    // Copy functions
    void AptCXFormCopy(const AptCXForm *pCXForm);
    void AptFloatArrayCXFormCopy(const AptFloatArrayCXForm *pCXForm);
    void AptUint32CXFormCopy(const AptUint32CXForm *pCXForm);

    AptColorHelperScale     scale;
    AptColorHelperTranslate translate;

    APT_NEW_DELETE_OPERATORS
};

#endif
