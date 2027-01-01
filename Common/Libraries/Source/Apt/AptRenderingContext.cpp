// (c) 2005 Electronic Arts Inc.

// AptRenderingContext class implementation.

#include "_Apt.h"
#include "Display/AptRenderingContext.h"
#include "MainInline.h"

AptRenderingContext::AptRenderingContext()
{
    reset();
}

void AptRenderingContext::reset(void)
{
    curCXForm.AptCXFormCopy(&gIdentityCXForm);
    curVertexMatrix.AptMatrixCopy(&gIdentityMatrix);
    pVertexMatrixInterator = aVertexMatrixStack;
    pCXFormInterator = aCXFormStack;
}

void AptRenderingContext::apply(void) const
{
    gAptFuncs.pfnSetColourTransform(&curCXForm);
    gAptFuncs.pfnSetVertexMatrix(&curVertexMatrix);
}

// Pushes a new color transform onto the color transform stack
void AptRenderingContext::pushColourTransform(void)
{
    APT_ASSERT(pCXFormInterator < aCXFormStack + STACK_SIZE);
    *(pCXFormInterator++) = curCXForm;
}

// Pops the top of the color transform stack
void AptRenderingContext::popColourTransform(void)
{
    APT_ASSERT(pCXFormInterator > aCXFormStack);
    curCXForm = *(--pCXFormInterator);
}

// Multiplies out a color matrix and sends it to the aux layer for rendering with
void AptRenderingContext::appendColourTransform(const AptCXForm *pCXForm)
{
    if(pCXForm != &gIdentityCXForm)     // Do not do this if pCXForm is the idenity CXForm
    {
        curCXForm.scale.SetValuef(AptColorHelper::Alpha, (curCXForm.scale.GetValuef(AptColorHelper::Alpha) * pCXForm->scale.GetValuef(AptColorHelper::Alpha)) / AptColorHelperScale::SCALE_FACTOR);
        curCXForm.scale.SetValuef(AptColorHelper::Red,   (curCXForm.scale.GetValuef(AptColorHelper::Red) * pCXForm->scale.GetValuef(AptColorHelper::Red)) / AptColorHelperScale::SCALE_FACTOR);
        curCXForm.scale.SetValuef(AptColorHelper::Green, (curCXForm.scale.GetValuef(AptColorHelper::Green) * pCXForm->scale.GetValuef(AptColorHelper::Green)) / AptColorHelperScale::SCALE_FACTOR);
        curCXForm.scale.SetValuef(AptColorHelper::Blue,  (curCXForm.scale.GetValuef(AptColorHelper::Blue) * pCXForm->scale.GetValuef(AptColorHelper::Blue)) / AptColorHelperScale::SCALE_FACTOR);
        curCXForm.translate.SetValuef(AptColorHelper::Alpha, curCXForm.translate.GetValuef(AptColorHelper::Alpha) + pCXForm->translate.GetValuef(AptColorHelper::Alpha));
        curCXForm.translate.SetValuef(AptColorHelper::Red,   curCXForm.translate.GetValuef(AptColorHelper::Red) + pCXForm->translate.GetValuef(AptColorHelper::Red));
        curCXForm.translate.SetValuef(AptColorHelper::Green, curCXForm.translate.GetValuef(AptColorHelper::Green) + pCXForm->translate.GetValuef(AptColorHelper::Green));
        curCXForm.translate.SetValuef(AptColorHelper::Blue,  curCXForm.translate.GetValuef(AptColorHelper::Blue) + pCXForm->translate.GetValuef(AptColorHelper::Blue));
    }
}

// Returns the top item of the matrix rendering stack
void AptRenderingContext::getVertexMatrix(AptMatrix *pMatrix) const
{
    APT_ASSERT(pMatrix);
    *pMatrix = curVertexMatrix;
}

// Adds a new item to the top of the matrix stack for rendering
void AptRenderingContext::pushVertexMatrix(void)
{
    APT_ASSERT(pVertexMatrixInterator < aVertexMatrixStack + STACK_SIZE);
    *(pVertexMatrixInterator++) = curVertexMatrix;
}

// Sets the top rendering matrix
void AptRenderingContext::setVertexMatrix(const AptMatrix * pSetMatrix)
{
    curVertexMatrix = *pSetMatrix;
}

// Pops the top matrix off the stack
void AptRenderingContext::popVertexMatrix(void)
{
    APT_ASSERT(pVertexMatrixInterator > aVertexMatrixStack);
    curVertexMatrix = *(--pVertexMatrixInterator);
}

// Multiplies a matrix and returns in as pOut
//
void AptRenderingContext::multMatrix(const AptMatrix *pA, const AptMatrix *pB, AptMatrix *pOut)
{
    if(pA != &gIdentityMatrix && pB != &gIdentityMatrix)            // If pA and pB are not identity, we have to do work
    {
        AptMatrix temp = *pA;
        AptMatrix temp2 = *pB;

        pOut->a  = temp2.a  * temp.a + temp2.b  * temp.c;
        pOut->b  = temp2.a  * temp.b + temp2.b  * temp.d;
        pOut->c  = temp2.c  * temp.a + temp2.d  * temp.c;
        pOut->d  = temp2.c  * temp.b + temp2.d  * temp.d;
        pOut->tx = temp2.tx * temp.a + temp2.ty * temp.c + temp.tx;
        pOut->ty = temp2.tx * temp.b + temp2.ty * temp.d + temp.ty;
    }
    else                                                            // Here we are multiplying against a idenity matrix, so simply return the other matrix
    {
        memcpy(pOut, pA == &gIdentityMatrix ? pB : pA, sizeof(AptMatrix));
    }
}

// Multiplies the top rendering matrix with the passed in matrix
//
// An optimization was added to check for the identity matrix
void AptRenderingContext::appendVertexMatrix(const AptMatrix *pMatrix)
{
    if(pMatrix != &gIdentityMatrix)
        multMatrix(&curVertexMatrix, pMatrix, &curVertexMatrix);
}

// Find the bounding box by expanding pNewRect by the passed in AptMatrix
void AptRenderingContext::expandBoundingRect(const AptRect *pNewRect, const AptMatrix * pCurrentTransform, AptRect *pBoundingRect)
{
    float x[4], y[4];
    float xfX[4], xfY[4];
    int i;

    xfX[0] = x[0] = pNewRect->fLeft;
    xfY[0] = y[0] = pNewRect->fTop;
    xfX[1] = x[1] = pNewRect->fRight;
    xfY[1] = y[1] = pNewRect->fTop;
    xfX[2] = x[2] = pNewRect->fRight;
    xfY[2] = y[2] = pNewRect->fBottom;
    xfX[3] = x[3] = pNewRect->fLeft;
    xfY[3] = y[3] = pNewRect->fBottom;

    if(pCurrentTransform != NULL)
    {
        if(pCurrentTransform == &gIdentityMatrix)        // We have an identity matrix
        {
            for (i = 0; i < 4; i++)     // xform new rect by current matrix
            {
                xfX[i] = x[i] + pCurrentTransform->tx;
                xfY[i] = y[i] + pCurrentTransform->ty;
            }
        }
        else
        {
            for (i = 0; i < 4; i++)     // xform new rect by current matrix
            {
                xfX[i] = pCurrentTransform->a * x[i] + pCurrentTransform->c * y[i] + pCurrentTransform->tx;
                xfY[i] = pCurrentTransform->b * x[i] + pCurrentTransform->d * y[i] + pCurrentTransform->ty;
            }
        }
    }

    for (i = 0; i < 4; i++)             // find bounding rect of xformed points and orig brect
    {
        if (xfX[i] < pBoundingRect->fLeft)
            pBoundingRect->fLeft = xfX[i];
        if (xfX[i] > pBoundingRect->fRight)
            pBoundingRect->fRight = xfX[i];
        if (xfY[i] < pBoundingRect->fTop)
            pBoundingRect->fTop = xfY[i];
        if (xfY[i] > pBoundingRect->fBottom)
            pBoundingRect->fBottom = xfY[i];
    }
}
