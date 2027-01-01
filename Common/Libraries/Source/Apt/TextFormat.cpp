// (c) 2004 Electronic Arts Inc.

#include "_Apt.h"
#include "TextFormat.h"
#include "MainInline.h"

TextFormat::TextFormat(AptValue *pFName, float fFonstSize, unsigned int nFontColor, int isBold, int isItalic, int isUnderline, int nUrl, int nTarget,
                       AptValue *pStringAlignment, int nLMargin, int nRMargin, int nIndentation, int nLeadingArgument)
{
    fSize = fFonstSize;
    nColor = nFontColor;

    nFontStyle = AptFontStyle_None;

    if (isBold == 0)
    {
        nFontStyle |= AptFontStyle_isBoldSet;
    }
    if (isBold == 1)
    {
        nFontStyle |= (AptFontStyle_Bold | AptFontStyle_isBoldSet);
    }

    if (isItalic == 0)
    {
        nFontStyle |= AptFontStyle_isItalicSet;
    }
    if (isItalic == 1)
    {
        nFontStyle |= (AptFontStyle_Italic | AptFontStyle_isItalicSet);
    }

    if (isUnderline == 0)
    {
        nFontStyle |= AptFontStyle_isUnderlineSet;
    }
    if (isUnderline == 1)
    {
        nFontStyle |= (AptFontStyle_Underline | AptFontStyle_isUnderlineSet);
    }

    nIndent      = nIndentation;
    nLeftMargin  = nLMargin;
    nRightMargin = nRMargin;
    nLeading     = nLeadingArgument;

    if(!pFName->isUndefined())
    {
        pFName->toString(pFontName);
    }

    if(!pStringAlignment->isUndefined())
    {
        AptNativeString szBuf;
        pStringAlignment->toString(szBuf);
        if(szBuf == "left" || szBuf == "true")
        {
            eAlignment = AptStringAlignment_Left;
        }
        else if(szBuf == "center")
        {
            eAlignment = AptStringAlignment_Center;
        }
        else if(szBuf == "right")
        {
            eAlignment = AptStringAlignment_Right;
        }
        else
        {
            eAlignment = AptStringAlignment_None;
        }
    }
    else
    {
        eAlignment = AptStringAlignment_None;
    }
}

TextFormat::TextFormat(const TextFormat *pNewTextObj) :
            pFontName(""),
            fSize(-1.0f),
            nColor(-1),
            eAlignment(AptStringAlignment_None),
            nFontStyle(AptFontStyle_None),
            nIndent(-1),
            nLeftMargin(-1),
            nRightMargin(-1),
            nLeading(UNDEFINED_LEADING_VALUE)
{
    copyTextFormatObj(pNewTextObj);
}

void TextFormat::copyTextFormatObj(const TextFormat *pNewTextObj)
{
    if(pNewTextObj->eAlignment != AptStringAlignment_None)
    {
        eAlignment = pNewTextObj->eAlignment;
    }

    if(pNewTextObj->nColor != -1)
    {
        nColor = pNewTextObj->nColor;
    }

    if(pNewTextObj->pFontName != "")
    {
        pFontName = pNewTextObj->pFontName;
    }

    if(pNewTextObj->fSize != -1)
    {
        fSize= pNewTextObj->fSize;
    }

    if(pNewTextObj->nFontStyle != AptFontStyle_None)
    {
        nFontStyle = pNewTextObj->nFontStyle;
    }

    if(pNewTextObj->nIndent != -1)
    {
        nIndent = pNewTextObj->nIndent;
    }

    if(pNewTextObj->nLeftMargin != -1)
    {
        nLeftMargin = pNewTextObj->nLeftMargin;
    }

    if(pNewTextObj->nRightMargin != -1)
    {
        nRightMargin = pNewTextObj->nRightMargin;
    }

    if (pNewTextObj->nLeading != UNDEFINED_LEADING_VALUE)
    {
        nLeading = pNewTextObj->nLeading;
    }
}
