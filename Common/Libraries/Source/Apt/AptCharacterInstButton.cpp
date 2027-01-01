// (c) Electronic Arts Inc.

#include "_Apt.h"

#include "MainInline.h"
// PreDestroy the object, mainly to keep compatibility with old __dec behavior.
void    AptCharacterButtonInst::PreDestroy()
{
    mDisplayList.PreDestroy();
}
