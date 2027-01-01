// (c) 2004 Electronic Arts Inc.

#ifndef __APTRENDERINGCONTEXT_H__
#define __APTRENDERINGCONTEXT_H__

#include "AptStd/AptMatrix.h"
#include "AptStd/AptCXForm.h"

struct AptRect;

struct AptRenderingContext
{
    enum { STACK_SIZE = 128 };

    AptMatrix curVertexMatrix;
    AptMatrix *pVertexMatrixInterator;
    AptMatrix aVertexMatrixStack[STACK_SIZE];

    AptCXForm curCXForm;
    AptCXForm *pCXFormInterator;
    AptCXForm aCXFormStack[STACK_SIZE];

public:
    AptRenderingContext(void);
    void pushColourTransform(void);
    void popColourTransform(void);
    void appendColourTransform(const AptCXForm *pCXForm);

    void pushVertexMatrix(void);
    void popVertexMatrix(void);

    void getVertexMatrix(AptMatrix *pMatrix) const;
    void setVertexMatrix(const AptMatrix * pSetMatrix);
    void appendVertexMatrix(const AptMatrix *pMatrix);

    // Makes everything unscaled again, for the start of a frame.
    void reset(void);

    // Gives the current matrix and colours to the game, for what it draws next.
    void apply(void) const;

    static void multMatrix(const AptMatrix *pA, const AptMatrix *pB, AptMatrix *pOut);

    static void expandBoundingRect(const AptRect *pNewRect, const AptMatrix * pCurrentTransform, AptRect *pBoundingRect);

    APT_NEW_DELETE_OPERATORS
};

#endif
