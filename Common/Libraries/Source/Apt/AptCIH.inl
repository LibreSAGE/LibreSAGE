// (c) 2004 Electronic Arts Inc.

// OK, Tons of inlined functions provided to give callers type safety. Function comments seem like a waste...

AptCharacterSpriteInst * AptCIH::GetSpriteInst()
{
    APT_ASSERT(mpCharacterInst != NULL);
    return mpCharacterInst->GetSpriteInst();
}

AptCharacterSpriteInstBase * AptCIH::GetSpriteInstBase()
{
    APT_ASSERT(mpCharacterInst != NULL);
    return mpCharacterInst->GetSpriteInstBase();
}

AptCharacterTextInst * AptCIH::GetDynamicTextInst()
{
    APT_ASSERT(mpCharacterInst != NULL);
    return mpCharacterInst->GetDynamicTextInst();
}

AptCharacterStaticTextInst * AptCIH::GetStaticTextInst()
{
    APT_ASSERT(mpCharacterInst != NULL);
    return mpCharacterInst->GetStaticTextInst();
}

AptCharacterMorphInst * AptCIH::GetMorphInst()
{
    APT_ASSERT(mpCharacterInst != NULL);
    return mpCharacterInst->GetMorphInst();
}

AptCharacterButtonInst * AptCIH::GetButtonInst()
{
    APT_ASSERT(mpCharacterInst != NULL);
    return mpCharacterInst->GetButtonInst();  // If there is no button compiled in we will always return false, but why use #defs...  :)
}

AptCharacterAnimationInst * AptCIH::GetAnimationInst()
{
    APT_ASSERT(mpCharacterInst != NULL);
    return mpCharacterInst->GetAnimationInst();
}

AptCharacterShapeInst * AptCIH::GetShapeInst()
{
    APT_ASSERT(mpCharacterInst != NULL);
    return mpCharacterInst->GetShapeInst();
}

AptCharacterInst * AptCIH::GetCharacterInst()
{
    return mpCharacterInst;
}

// Const versions of the above get functions.

const AptCharacterSpriteInst * AptCIH::GetSpriteInst() const
{
    APT_ASSERT(mpCharacterInst != NULL);
    return mpCharacterInst->GetSpriteInst();
}

const AptCharacterSpriteInstBase * AptCIH::GetSpriteInstBase() const
{
    APT_ASSERT(mpCharacterInst != NULL);
    return mpCharacterInst->GetSpriteInstBase();
}

const AptCharacterTextInst * AptCIH::GetDynamicTextInst() const
{
    APT_ASSERT(mpCharacterInst != NULL);
    return mpCharacterInst->GetDynamicTextInst();
}

const AptCharacterStaticTextInst * AptCIH::GetStaticTextInst() const
{
    APT_ASSERT(mpCharacterInst != NULL);
    return mpCharacterInst->GetStaticTextInst();
}

const AptCharacterMorphInst * AptCIH::GetMorphInst() const
{
    APT_ASSERT(mpCharacterInst != NULL);
    return mpCharacterInst->GetMorphInst();
}

const AptCharacterButtonInst * AptCIH::GetButtonInst() const
{
    APT_ASSERT(mpCharacterInst != NULL);
    return mpCharacterInst->GetButtonInst();
}

const AptCharacterAnimationInst * AptCIH::GetAnimationInst() const
{
    APT_ASSERT(mpCharacterInst != NULL);
    return mpCharacterInst->GetAnimationInst();
}

const AptCharacterShapeInst * AptCIH::GetShapeInst() const
{
    APT_ASSERT(mpCharacterInst != NULL);
    return mpCharacterInst->GetShapeInst();
}

const AptCharacterInst * AptCIH::GetCharacterInst() const
{
    APT_ASSERT(mpCharacterInst != NULL);
    return mpCharacterInst->GetCharacterInst();
}

// each function returns true if the character inst is the specified type.

bool                AptCIH::IsSpriteInst()      const
{
    APT_ASSERT(mpCharacterInst != NULL);
    return mpCharacterInst->IsSpriteInst();
}

bool                AptCIH::IsSpriteInstBase()  const
{
    APT_ASSERT(mpCharacterInst != NULL);
    return mpCharacterInst->IsSpriteInstBase();
}

bool                AptCIH::IsButtonInst()      const
{
    APT_ASSERT(mpCharacterInst != NULL);
    return mpCharacterInst->IsButtonInst();
}

bool                AptCIH::IsShapeInst()       const
{
    APT_ASSERT(mpCharacterInst != NULL);
    return mpCharacterInst->IsShapeInst();
}

bool                AptCIH::IsDynamicTextInst() const
{
    APT_ASSERT(mpCharacterInst != NULL);
    return mpCharacterInst->IsDynamicTextInst();
}

bool                AptCIH::IsStaticTextInst()  const
{
    APT_ASSERT(mpCharacterInst != NULL);
    return mpCharacterInst->IsStaticTextInst();
}

bool                AptCIH::IsMorphInst()       const
{
    APT_ASSERT(mpCharacterInst != NULL);
    return mpCharacterInst->IsMorphInst();
}

bool                AptCIH::IsAnimationInst()   const
{
    APT_ASSERT(mpCharacterInst != NULL);
    return mpCharacterInst->IsAnimationInst();
}

bool                AptCIH::IsLevelInst()       const
{
    APT_ASSERT(mpCharacterInst != NULL);
    return mpCharacterInst->IsLevelInst();
}

bool AptCIH::IsNone() const    // added for the new gpUndefinedCIH object
{
    return getVtblIndex() == AptVFT_CIHNone;
}

bool AptCIH::IsCustomControlInst(void) const
{
    APT_ASSERT(mpCharacterInst != NULL);
    return mpCharacterInst->IsCustomControlInst();
}

// Gets the AptNativeHash of this instance.
//
// This method is static. You should call this method instead of the virtual one.
// In fact, you should try to compile with this method, if it doesn't work, use the virtual.
AptNativeHash *    AptCIH::GetNativeHash() const
{
    const AptCharacterInst * pData = mpCharacterInst;

    if (pData)
    {
        return  (pData->GetNativeHash());
    }
    return  (NULL);
}

// Sets the specified bit as being set.
//
// This function actually has no knowledge of what the bits mean :). So it is actually up to
// the caller to decide what they are used for. the CIH just stores the bits :)
//
// Event Handler Caching API. Allows us to cache whether or not certain event handlers are present without searching.
void AptCIH::SetEventHandler(int nEvent)
{
    if(ContainsNativeHashVirtual())
    {
        GetNativeHash()->SetEventHandler(nEvent);
    }
}

// Clears the specified bit as being set.
//
// This function actually has no knowledge of what the bits mean :). So it is actually up to
// the caller to decide what they are used for. the CIH just stores the bits :)
//
// Event Handler Caching API. Allows us to cache whether or not certain event handlers are present without searching.
void AptCIH::RemoveEventHandler(int nEvent)
{
    if(ContainsNativeHashVirtual())
    {
        GetNativeHash()->RemoveEventHandler(nEvent);
    }
}

// looks to see if any mouse events are set and returns true if they are.
//
// Just a convenience function.
int AptCIH::HasMouseEvent()
{
    return (HasEvent(AptEventActionFlag_MouseEvents));
}

// Sets the next Display list item pointed to by this object.
//
// Also notifies the character inst. Might not seem right just yet, but no more time to clean at the
// moment
void                AptCIH::SetDisplayListNext(AptCIH* pNew)
{
    APT_ASSERT(mbInRemList == false);
    mpNext = pNew;
}

// Sets the display list pPrev pointer to the new item.
//
// If this object was moved to the head of a list, we notify that the first child of the parent
// (which is this) has changed.
void                AptCIH::SetDisplayListPrevious(AptCIH* pNew)
{
    APT_ASSERT(mbInRemList == false);
    mpPrev = pNew;
}

// Returns true if CIH is itself a mask.
bool AptCIH::IsMask() const
{
    APT_ASSERT(mpCharacterInst != NULL);
    return mpCharacterInst->GetIsMask();
}

// Returns if CIH has mask.
bool AptCIH::HasMask() const
{
    APT_ASSERT(mpCharacterInst != NULL);
    return mpCharacterInst->GetHasMask();
}

void AptCIH::SetIsMask(bool bNewValue, AptMatrix *pMatrix)
{
    APT_ASSERT(mpCharacterInst != NULL);
    mpCharacterInst->SetIsMask(bNewValue, pMatrix);
}

void AptCIH::SetHasMask(bool bNewValue, AptRenderItem *pMask)
{
    APT_ASSERT(mpCharacterInst != NULL);
    mpCharacterInst->SetHasMask(bNewValue, pMask);
}

// Returns depth of CIH
int32_t AptCIH::GetDepth() const
{
    APT_ASSERT(mpCharacterInst != NULL);
    return mpCharacterInst->GetDepth() ;
}

// Sets the depth of movieclip
void        AptCIH::SetDepth(uint32_t nDepth)
{
    APT_ASSERT(mpCharacterInst != NULL);
    mpCharacterInst->SetDepth(nDepth) ;
}

// Sets the new Display list parent pointer.
void    AptCIH::SetDisplayListParent(AptCIH* pNew)
{
    mpParent = pNew;
}

// Returns a non-const pointer to position matrix.
AptMatrix *AptCIH::GetPositionMatrixWritable()
{
    APT_ASSERT(mpCharacterInst != NULL);
    return mpCharacterInst->GetPositionMatrixWritable();
}

// Returns a const pointer to position matrix
const AptMatrix *AptCIH::GetPositionMatrixConst() const
{
    APT_ASSERT(mpCharacterInst != NULL);
    return mpCharacterInst->GetPositionMatrixConst();
}

// Returns a pointer to color matrix which can be used
// for modifying the color matrix
AptCXForm *AptCIH::GetColorMatrixWritable()
{
    APT_ASSERT(mpCharacterInst != NULL);
    return mpCharacterInst->GetColorMatrixWritable();
}

// Returns a const pointer to color matrix
const AptCXForm *AptCIH::GetColorMatrixConst() const
{
    APT_ASSERT(mpCharacterInst != NULL);
    return mpCharacterInst->GetColorMatrixConst() ;
}

// Returns the playing flag
bool AptCIH::GetIsPlaying() const
{
    return GetSpriteInstBase()->mbIsPlaying == 1;
}

// Returns dirty state
bool AptCIH::GetDirtyState() const
{
    return mbDirty == 1;
}

// Returns the head item of the child display list (or NULL).
const AptCIH * AptCIH::GetFirstChild() const
{
    if(IsSpriteInstBase())
    {
        const AptCharacterSpriteInstBase *base = GetSpriteInstBase();
        if(base->mDisplayList.getState())
        {
            const AptDisplayListState *state = base->mDisplayList.getState();
            return state->GetFirstItem();
        }
    }
    else if (IsButtonInst())
    {
        const AptCharacterButtonInst *pButtonInst = GetButtonInst();
        if (pButtonInst->mDisplayList.getState())
        {
            const AptDisplayListState *state = pButtonInst->mDisplayList.getState();
            return state->GetFirstItem();
        }
    }
    return NULL;
}
