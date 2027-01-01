// (c) 2004 Electronic Arts Inc.

#ifndef _AptTextFormat_h
#define _AptTextFormat_h

struct TextFormat
{
    static const int UNDEFINED_LEADING_VALUE = 0x7fffff;
    APT_NEW_DELETE_OPERATORS

    AptNativeString    pFontName;
    float              fSize;
    int                nColor;
    AptStringAlignment eAlignment;
    unsigned int       nFontStyle;    int                nIndent;
    int                nLeftMargin;
    int                nRightMargin;
    int                nLeading;

    TextFormat(AptValue *pFName, float fFonstSize, unsigned int nFontColor, int isBold, int isItalic, int isUnderline, int nUrl, int nTarget,
               AptValue *pStringAlignment, int nLMargin, int nRMargin, int nIndentation, int nLeadingArgument);
    TextFormat(const TextFormat *pNewTextObj);

    void copyTextFormatObj(const TextFormat *pNewTextObj);
};

#endif
