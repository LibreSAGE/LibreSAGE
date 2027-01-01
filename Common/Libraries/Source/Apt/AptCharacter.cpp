// (c) 2005 Electronic Arts Inc.

#include "_Apt.h"
#include "Display/AptRenderingContext.h"
#include "Display/AptDisplayListState.h"

#include "MainInline.h"

// Draws a shape, either on its own or as a glyph of a font
void AptCharacter::render(AptRenderingContext *pRenderingContext, AptMaskRenderOperation eMaskOperation, int nMaskDepth) const
{
    switch (eType)
    {
        case AptCharacterType_Shape:
        {
            pRenderingContext->apply();
            gAptFuncs.pfnDrawRenderingUnit(shape.pRenderUnit, eMaskOperation, nMaskDepth);
            break;
        }

        case AptCharacterType_None:
        {
            // ignore
            break;
        }

        default:
        {
            APT_ASSERT(NOT_REACHED);
            break;
        }
    }
}

// returns the boundary box of shapes and static text in pRect
void AptCharacter::GetBoundingRect(AptRenderingContext *pRenderingContext, const AptMatrix *pMatrix, AptRect *pRect) const
{
    switch (eType)
    {
        case AptCharacterType_Shape:
        {
            pRenderingContext->expandBoundingRect( &shape.rBounds, pMatrix, pRect);
            break;
        }

        case AptCharacterType_None:
        {
            // ignore
            break;
        }

        case AptCharacterType_StaticText:
        {
            pRenderingContext->expandBoundingRect(&statictext.rBounds, pMatrix, pRect );
            break;
        }

        default:
        {
            APT_ASSERT(NOT_REACHED);
            break;
        }
    }
}
