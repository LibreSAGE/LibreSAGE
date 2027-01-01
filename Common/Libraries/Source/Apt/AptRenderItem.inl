// (c) 2005 Electronic Arts Inc.

// This is a placeholder file to implement functions for the AptRenderITem Class as needed.

const AptCXForm * AptRenderItem::GetColorMatrixConst()    const
{
    if(mpColorMatrix == NULL)
    {
        return &gIdentityCXForm;
    }
    return mpColorMatrix;
}

const AptMatrix * AptRenderItem::GetPositionMatrixConst() const
{
    if(mpPositionMatrix == NULL)
    {
        return &gIdentityMatrix;
    }
    return mpPositionMatrix;
}
