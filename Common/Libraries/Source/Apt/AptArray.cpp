// (c) 2005 Electronic Arts Inc.

// Implements AptArray functions

#include "_Apt.h"
#include "AptValue/AptArrayMembers.h"

#include "MainInline.h"

static const int AptArray_length = 1;
static const int AptArray_concat = 2;
static const int AptArray_join = 3;
static const int AptArray_pop = 4;
static const int AptArray_push = 5;
static const int AptArray_shift = 6;
static const int AptArray_unshift = 7;
static const int AptArray_reverse = 8;
static const int AptArray_sort = 9;
static const int AptArray_splice = 10;
static const int AptArray_slice = 11;
static const int AptArray_sortOn = 12;
static const int AptArray_toString = 13;

#define APTARRAY_START_SIZE 8

// class-specific operator new
void *AptArray::operator new(size_t size)
{
    return APT_GC_NEW(size);
}

// Placement new operator
void * AptArray::operator new(size_t t, void * p)
{
    return p;
}

// class-specific operator delete
void AptArray::operator delete(void *p, size_t size)
{
    AptValueGC::VerifyAptValueGC();
    APT_GC_DELETE(p, size);
}

AptArray::AptArray(int nElements, AptValue ** pAptValue)
:
AptObject(AptVFT_Array, nElements)
{
    mnCapacity = 0;
    mpValues = NULL;
    mnLength = nElements;

    _reserve(nElements);

    for (int i = 0; i < mnLength; i++)
    {
        SetAt(i, pAptValue[i]);
    }
}

AptArray::AptArray()
:
AptObject(AptVFT_Array)
{
    mnCapacity = 0;
    mpValues = NULL;
    mnLength = 0;
}

// Warning, NEVER DEcrement GC'd objects in the destructor, That is for the DestroyGCPointers call
AptArray::~AptArray()
{
    APT_ASSERT(mpValues   == NULL && "DestroyGCPointers Was not called on this object before deletion!");
    APT_ASSERT(mnLength   == 0    && "DestroyGCPointers Was not called on this object before deletion!");
    APT_ASSERT(mnCapacity == 0    && "DestroyGCPointers Was not called on this object before deletion!");
}

// Releases the AptNativeScript functions.
//
// This function needs to be called at least during AptShutdown.
void    AptArray::CleanNativeFunctions()
{
    NATIVE_MEMBER_FUNCTION_DESTROY(concat);
    NATIVE_MEMBER_FUNCTION_DESTROY(join);
    NATIVE_MEMBER_FUNCTION_DESTROY(pop);
    NATIVE_MEMBER_FUNCTION_DESTROY(push);
    NATIVE_MEMBER_FUNCTION_DESTROY(shift);
    NATIVE_MEMBER_FUNCTION_DESTROY(unshift);
    NATIVE_MEMBER_FUNCTION_DESTROY(reverse);
    NATIVE_MEMBER_FUNCTION_DESTROY(sort);
    NATIVE_MEMBER_FUNCTION_DESTROY(splice);
    NATIVE_MEMBER_FUNCTION_DESTROY(slice);
    NATIVE_MEMBER_FUNCTION_DESTROY(sortOn);
}

// Release all the contained GC pointers.
//
// This function is called when the object needs to be released and just before the destruction.
// There is a separation between GC objects and non-GC objects because the Garbage Collector
// will take care of the GC objects. We don't want to destruct them also in the destructor of this class.
void    AptArray::DestroyGCPointers()
{
    AptObject::DestroyGCPointers();
    APT_ASSERT(mpValues != NULL || mnLength == 0 );
    APT_ASSERT(mnLength <= mnCapacity);

    for (int i = 0; i < mnLength; i++)
    {
        APT_ASSERT(mpValues != NULL);
        AptValue * pValue = mpValues[i];
        if(pValue)
        {
            APT_DEC(pValue);
            mpValues[i] = NULL;
        }
    }

    if(mpValues)
        APT_FREE_ARRAY(mpValues, AptValue*, mnCapacity);

    mpValues   = NULL;
    mnLength   = 0;
    mnCapacity = 0;
    return;
}

// Returns the value at a specified index
AptValue * AptArray::GetAt(const int32_t nIndex) const
{
    APT_ASSERT(nIndex < mnLength);
    if(nIndex>= mnLength)
        return gpUndefinedValue;

    APT_ASSERT(mpValues != NULL);
    return  mpValues[nIndex];
}

// Sets the value at a specified index.
void AptArray::SetAt(const int32_t nIndex, AptValue * const pNewValue)
{
    APT_ASSERT(pNewValue != NULL);
    APT_ASSERT(nIndex < mnLength);
    APT_ASSERT(mpValues != NULL);

    AptValue *  pOldValue = mpValues[nIndex];

    APT_INC(    pNewValue);
    APT_DECSAFE(pOldValue);

    mpValues[nIndex] = pNewValue;
}

// This calls APT_REGISTER_REFERENCE_SAFE on all our references
void AptArray::RegisterReferences()
{

    AptObject::RegisterReferences();

    // Do our own thing.
    for( int i = 0; i < mnLength; i++)
    {
        APT_ASSERT(mpValues);
        APT_REGISTER_REFERENCE_SAFE( mpValues[i], "Element", APT_REFREG_IS_APTVALUE);
    }

    return;
}

// USed to provide the anticipated number of items in the Array.
void AptArray::_reserve(int nSize)
{
    int nCapSize = 0;

    if (mnCapacity >= nSize)
        return;

    nSize--;
    while (nSize)
    {
        nCapSize++;
        nSize >>= 1;
    }
    nCapSize = 1 << (nCapSize);
    nCapSize = nCapSize < APTARRAY_START_SIZE ? APTARRAY_START_SIZE : nCapSize;

    AptValue **_aArray = APT_MALLOC_ARRAY(AptValue*, nCapSize);

    if (mpValues && _aArray != NULL)
    {
        memcpy(_aArray, mpValues, sizeof(AptValue *) * mnCapacity);
        APT_FREE_ARRAY(mpValues, AptValue*, mnCapacity);
    }

    for (int32_t i = mnCapacity; i < nCapSize && _aArray != NULL; i++ )
    {
        _aArray[i] = gpUndefinedValue ;
    } // end of fix

    mpValues = _aArray;
    mnCapacity = nCapSize;
}

// Sets the given item into the given index
void AptArray::set(int nIndex, AptValue *pValue)
{
    if (nIndex < 0)
    {
        return;
    }

    _reserve(nIndex + 1);
    APT_ASSERT(nIndex < mnCapacity);

    mnLength = (nIndex + 1) > mnLength ? (nIndex + 1) : mnLength;

    SetAt(nIndex, pValue);
}

// returns the item at the given index
AptValue *AptArray::get(int nIndex)
{
    if (nIndex < 0 || nIndex >= mnLength)
    {
        return gpUndefinedValue;
    }

    AptValue *  pValue = GetAt(nIndex);
    if (pValue == NULL)
    {
        pValue = gpUndefinedValue;
    }
    return  (pValue);
}

// Concatenates the array contents into a single string using the given separator
//
// WARNING! Buffer overflow much? These strings can be huge...  Buyer beware!
// I Highly recommend using the version that takes a NativeString instead.
void AptArray::toString(char *szBuf, const char *szSeparator)
{
    APT_ASSERT(szSeparator);
    AptNativeString sBuf;
    toString(sBuf, szSeparator);
    strcpy(szBuf, sBuf.ConstRawPtr());
}

// Concatenates the array contents into a single string using the given separator
void AptArray::toString(AptNativeString &sBuf, const char *szSeparator)
{
    APT_ASSERT(szSeparator);
    sBuf = "";

    // optimization: calculate total length and reserve() it before appending to sBuf

    for (int i=0; i<mnLength; i++)
    {
        AptValue *  pValue = GetAt( i );
        if (pValue != NULL)
        {
            TO_STRING(pValue, psVal);
            sBuf += *psVal;
        }
        if (i < mnLength - 1)
        {
            sBuf += szSeparator;
        }
    }
}

// Returns the AptValue for the context and the member name.
AptValue *    AptArray::objectMemberLookup(AptValue * const pContext, const AptNativeString * const pName) const
{
    ArrayMembers *pProp = pContext ? ArrayMembersIndex::in_word_set(pName->c_str(), pName->Size()) : NULL;
    if (pProp)
    {
        switch(pProp->nIndex)
        {
            case(AptArray_length):
            {
                return AptInteger::Create(mnLength);
            }
            break;
            case AptArray_concat:

            {
                NATIVE_MEMBER_FUNCTION_DISPATCH(concat);
            }
            break;
            case AptArray_join:

            {
                NATIVE_MEMBER_FUNCTION_DISPATCH(join);
            }
            break;
            case AptArray_toString:

            {
                NATIVE_MEMBER_FUNCTION_DISPATCH(join);
            }
            break;
            case AptArray_pop:

            {
                NATIVE_MEMBER_FUNCTION_DISPATCH(pop);
            }
            break;
            case AptArray_push:

            {
                NATIVE_MEMBER_FUNCTION_DISPATCH(push);
            }
            break;
            case AptArray_shift:

            {
                NATIVE_MEMBER_FUNCTION_DISPATCH(shift);
            }
            break;
            case AptArray_unshift:

            {
                NATIVE_MEMBER_FUNCTION_DISPATCH(unshift);
            }
            break;
            case AptArray_reverse:

            {
                NATIVE_MEMBER_FUNCTION_DISPATCH(reverse);
            }
            break;
            case AptArray_sort:

            {
                NATIVE_MEMBER_FUNCTION_DISPATCH(sort);
            }
            break;
            case AptArray_splice:

            {
                NATIVE_MEMBER_FUNCTION_DISPATCH(splice);
            }
            break;
            case AptArray_slice:

            {
                NATIVE_MEMBER_FUNCTION_DISPATCH(slice);
            }
            break;
            case AptArray_sortOn:

            {
                NATIVE_MEMBER_FUNCTION_DISPATCH(sortOn);
            }
        }
    }

    char *pEnd = 0;
    int nRet = strtol(pName->c_str(), &pEnd, 10);
    int nLen = pName->Size();
    if (pContext && nLen > 0 && (pEnd == pName->c_str() + nLen)) // if it ended at the null termination, and was non-empty, it was a number as a string
    {
        return pContext->c_array()->get(nRet);
    }

    return Lookup(pName);
}

static int _isIndex(const char *szName)
{
    int nNum = atoi(szName);
    if (nNum == 0)
    {
        if (szName[0] == '0') return 1;
        return 0;
    }
    return 1;
}

// Sets the AptValue for the context and the member name.
//
// For an AptArray, the member should be only an index.
bool    AptArray::objectMemberSet(AptValue * const pContext, const AptNativeString * const pName, AptValue * const pValue)
{
    APT_ASSERT(pContext->isArray());

    if (_isIndex(pName->c_str()))
    {
        int nNum = atoi(pName->c_str());
        pContext->c_array()->set(nNum, pValue == 0 ? gpUndefinedValue : pValue);
        return  (true);
    }
    return  (false);
}

NATIVE_MEMBER_FUNCTION(AptArray, concat)
{
    if (pThis->isArray())
    {
        AptArray *pArray = pThis->c_array();
        AptArray *pNewArray = new AptArray();
        int i;

        // copy original array
        for (i=0; i<pArray->mnLength; i++)
        {
            pNewArray->set(pNewArray->mnLength, pArray->GetAt(i));
        }
        // flatten concat parameters
        for (i=0; i<nParams; i++)
        {
            AptValue *pValue = gAptActionInterpreter.stackAt(i);

            if (pValue->isArray())
            {
                AptArray *pArray2 = pValue->c_array();
                for (int j=0; j<pArray2->mnLength; j++)
                {
                    pNewArray->set(pNewArray->mnLength, pArray2->GetAt(j));
                }
            }
            else
            {
                pNewArray->set(pNewArray->mnLength, pValue);
            }
        }

        return pNewArray;
    }

    return gpUndefinedValue;
}

NATIVE_MEMBER_FUNCTION(AptArray, join)
{
    if (pThis->isArray())
    {
        AptArray *pArray = pThis->c_array();
        AptNativeString sBuf;
        AptNativeString sSeparator;

        if (nParams > 0)
        {
            gAptActionInterpreter.stackAt(0)->toString(sSeparator);
            pArray->toString(sBuf, sSeparator.ConstRawPtr());
        }
        else
        {
            pArray->toString(sBuf);
        }

        AptString *pString = AptString::Create();
        pString->str = sBuf;
        return pString;
    }

    return gpUndefinedValue;
}

NATIVE_MEMBER_FUNCTION(AptArray, pop)
{
    AptValue *pRet = gpUndefinedValue;

    if (pThis->isArray())
    {
        AptArray *pArray = pThis->c_array();

        if (pArray->mnLength > 0)
        {
            pRet = pArray->get(pArray->mnLength - 1);
            pArray->mnLength--;
            pArray->mpValues[pArray->mnLength] = NULL;
        }
    }

    return pRet;
}

NATIVE_MEMBER_FUNCTION(AptArray, push)
{
    if (pThis->isArray())
    {
        AptArray *pArray = pThis->c_array();
        for (int i=0; i<nParams; i++)
        {
            pArray->set(pArray->mnLength, gAptActionInterpreter.stackAt(i));
        }

        return AptInteger::Create(pArray->mnLength);
    }

    return gpUndefinedValue;
}

NATIVE_MEMBER_FUNCTION(AptArray, shift)
{
    AptValue *pRet = gpUndefinedValue;

    if (pThis->isArray())
    {
        AptArray *pArray = pThis->c_array();

        if (pArray->mnLength > 0)
        {
            pRet = pArray->get(0);
            pArray->mnLength--;
            if (pArray->mnLength)
            {
                memmove(&pArray->mpValues[0], &pArray->mpValues[1], sizeof(AptValue *) * pArray->mnLength);
            }
            pArray->mpValues[pArray->mnLength] = NULL;
        }
    }
    return pRet;
}

NATIVE_MEMBER_FUNCTION(AptArray, unshift)
{
    if (pThis->isArray())
    {
        AptArray *pArray = pThis->c_array();
        pArray->_reserve(pArray->mnLength + nParams);
        if (nParams)
        {
            memmove(&pArray->mpValues[nParams], &pArray->mpValues[0], sizeof(AptValue *) * pArray->mnLength);
            pArray->mnLength += nParams;
            for (int i=0; i<nParams; i++)
            {
                pArray->mpValues[i] = NULL;
                pArray->set(i, gAptActionInterpreter.stackAt(i));
            }
        }

        return AptInteger::Create(pArray->mnLength);
    }
    return gpUndefinedValue;
}

int AptArray::defaultSortCompareFunc(const void *a, const void *b)
{
    AptValue *pA = *(AptValue **)a;
    AptValue *pB = *(AptValue **)b;

    TO_STRING(pA, psA);
    TO_STRING(pB, psB);
    return strcmp(*psA, *psB);
}

AptNativeString strFieldName;       // this field name is used in SortOn compare function.

static AptValue *gpfnScriptSortFunctionFunction = 0;
static AptCIH *gpfnScriptSortFunctionContext = 0;

int AptArray::scriptFunctionSortFunc(const void *a, const void *b)
{
    if (!gpfnScriptSortFunctionFunction) return 0;

    AptValue *pA = *(AptValue **)a;
    AptValue *pB = *(AptValue **)b;

    APT_DEFINE_ACTION_SETUP(gpfnScriptSortFunctionContext, gpfnScriptSortFunctionFunction,
        "AptArraySortScriptFunction", AptActionType_ArraySortFunction);
    void * pSavedValue   = gAptActionInterpreter.PrepareForExecution(&oActionSetup);

    gAptActionInterpreter.stackPush(pB);
    gAptActionInterpreter.stackPush(pA);
    gAptActionInterpreter.callFunction(gpfnScriptSortFunctionContext, gpfnScriptSortFunctionFunction, 2);

    int nResult = gAptActionInterpreter.stackAt(0)->toInteger();
    gAptActionInterpreter.stackPop();

    gAptActionInterpreter.CleanupAfterExecution(pSavedValue, &oActionSetup);  // oActionSetup is defined by the macro

    return  (nResult);
}

NATIVE_MEMBER_FUNCTION(AptArray, sort)
{
    if (pThis->isArray())
    {
        AptArray *pArray = pThis->c_array();
        if (nParams == 0)
        {
            qsort(pArray->mpValues, pArray->mnLength, sizeof(AptValue *), defaultSortCompareFunc);
        }
        else
        {
            gpfnScriptSortFunctionFunction = gAptActionInterpreter.stackAt(0);
            gpfnScriptSortFunctionContext = gpfnScriptSortFunctionFunction->c_scriptfunction()->mpCIH;
            qsort(pArray->mpValues, pArray->mnLength, sizeof(AptValue *), scriptFunctionSortFunc);
        }
    }
    return gpUndefinedValue;
}

int AptArray::defaultSortOnCompareFunc(const void *a, const void *b)
{
    AptValue *pA = *(AptValue **)a;
    AptValue *pB = *(AptValue **)b;

    if (pA->isObject() && pB->isObject())
    {
        AptObject *pAObject = pA->c_object();
        AptObject *pBObject = pB->c_object();

        AptValue * pAValue = NULL ;
        AptValue * pBValue = NULL ;

        pAValue = pAObject->Lookup(&strFieldName) ;
        if (pAValue)
        {
            pBValue = pBObject->Lookup(&strFieldName) ;
            if (pBValue)
            {
                return defaultSortCompareFunc(&pAValue, &pBValue);
            }
        }
    }
    else if(pA->isArray() && pB->isArray())
    {
        AptValue * pAValue = NULL ;
        AptValue * pBValue = NULL ;
        pAValue = pA->c_array()->get(atoi(strFieldName));
        pBValue = pB->c_array()->get(atoi(strFieldName));

        return defaultSortCompareFunc(&pAValue, &pBValue);
    }
    else
    {
        // dont at all compare, as array items are not objects and they wont have fieldnames in it.
        // help says that if fieldname is not present then function defualts to array.sort, but we will just
        // return false. - so result is undefined. and also we will assert so get to know the error.
        APT_ASSERT(NOT_REACHED);
        return 0;
    }
    // it comes here if fieldname is not present in object. return 0 (compare equal).
    // so there wont be any sorting.
    return 0 ;
}

NATIVE_MEMBER_FUNCTION(AptArray, sortOn)
{
    if (pThis->isArray())
    {
        AptArray *pArray = pThis->c_array();
        if (nParams >  0)
        {
            // At this time, Apt does not support other parameters like Array.NUMERIC to this function
            APT_ASSERT(nParams == 1);
            gAptActionInterpreter.stackAt(0)->toString(strFieldName);   // get fieldname and store it globally
            qsort(pArray->mpValues, pArray->mnLength, sizeof(AptValue *), defaultSortOnCompareFunc);
            strFieldName.Clear();       // Clear the temporary string afterward
        }
    }
    return gpUndefinedValue;
}

NATIVE_MEMBER_FUNCTION(AptArray, reverse)
{
    if (pThis->isArray())
    {
        AptArray *pArray = pThis->c_array();
        AptValue *pTemp;

        for (int i=0; i<pArray->mnLength / 2; i++)
        {
            pTemp = pArray->mpValues[i];
            pArray->mpValues[i] = pArray->mpValues[pArray->mnLength - i - 1];
            pArray->mpValues[pArray->mnLength - i - 1] = pTemp;
        }
        return pThis;
    }
    return gpUndefinedValue;
}

NATIVE_MEMBER_FUNCTION(AptArray, splice)
{
    if (pThis->isArray())
    {
        AptArray *pArray = pThis->c_array();

        if (nParams > 0)
        {
            AptValue* pStackValue = gAptActionInterpreter.stackAt(0);
            if ( pStackValue->isUndefined() )
            {
                return gpUndefinedValue;
            }

            int nStart = pStackValue->toInteger();
            if (nStart < 0)
            {
                // convert to non-negative index
                nStart = pArray->mnLength + nStart;
                if ( nStart < 0 )
                {
                    nStart = 0;
                }
            }
            APT_ASSERT( nStart >= 0 );

            if ( nStart >= pArray->mnLength )
            {
                nStart = pArray->mnLength;
            }

            // check how many items should be deleted

            APT_ASSERT( nStart <= pArray->mnLength );
            int nNumToDelete = pArray->mnLength - nStart;

            if (nParams > 1)
            {
                AptValue* pStackValue = gAptActionInterpreter.stackAt(1);
                if ( pStackValue->isUndefined() )
                {
                    return gpUndefinedValue;
                }
                else
                {
                    nNumToDelete = pStackValue->toInteger();
                    if(nNumToDelete > (pArray->mnLength - nStart))
                    {
                        nNumToDelete = pArray->mnLength - nStart;
                    }
                }
            }

            APT_ASSERT( nStart >= 0 );
            APT_ASSERT( nStart <= pArray->mnLength );
            APT_ASSERT( nNumToDelete <= (pArray->mnLength - nStart) );

            // if deleteCount param was negative, we return undefined
            if ( nNumToDelete >= 0 )
            {
                int i = 0;
                AptArray *pNewArray = new AptArray();

                if ( nNumToDelete > 0 )
                {
                    APT_ASSERT( nStart < pArray->mnLength );

                    for (i = 0; i < nNumToDelete; i++)
                    {
                        AptValue *  pValue = pArray->GetAt(nStart + i);
                        if(pValue == NULL)
                        {
                            pValue = gpUndefinedValue;
                        }
                        pNewArray->set(pNewArray->mnLength, pValue);

                        APT_DECSAFE(pValue);
                    }

                    // close the gap left by the deleted items
                    memmove(&pArray->mpValues[nStart], &pArray->mpValues[nStart + nNumToDelete], sizeof(AptValue *) * (pArray->mnLength - (nStart + nNumToDelete)));
                    for (i = 0; i < nNumToDelete; i++)
                    {
                        pArray->mpValues[(pArray->mnLength - nNumToDelete) + i] = NULL;
                    }
                    pArray->mnLength -= nNumToDelete;
                }

                if (nParams > 2)
                {
                    // check how many items should be inserted
                    int nNumToAdd = nParams - 2;
                    APT_ASSERT( nNumToAdd >= 1 );

                    pArray->_reserve(pArray->mnLength + nNumToAdd);

                    APT_ASSERT( nStart >= 0 );
                    if ( pArray->mnLength - nStart > 0 )
                    {
                        // everything to the right of (and including) nStart is shifted to the right, to make room for the inserted items
                        memmove(&pArray->mpValues[nStart + nNumToAdd], &pArray->mpValues[nStart], sizeof(AptValue *) * (pArray->mnLength - nStart));
                    }

                    // set the inserted items in the array
                    pArray->mnLength += nNumToAdd;

                    APT_ASSERT( nStart < pArray->mnLength );
                    APT_ASSERT( (nStart + nNumToAdd) <= pArray->mnLength );
                    for (i = 0; i < nNumToAdd; i++)
                    {
                        pArray->mpValues[nStart + i] = NULL;
                        pArray->set(nStart + i, gAptActionInterpreter.stackAt(i + 2));
                    }
                }

                APT_ASSERT( nNumToDelete >= 0 );
                APT_ASSERT( pNewArray->mnLength == nNumToDelete );
                return pNewArray;
            }
        }
    }

    return gpUndefinedValue;
}

NATIVE_MEMBER_FUNCTION(AptArray, slice)
{
    if (pThis->isArray())
    {
        AptArray *pArray = pThis->c_array();
        AptArray *pNewArray = NULL ;

        int i;

        int nStart = 0;             // Default is 0
        int nEnd = pArray->mnLength; // Default is the end of the string.

        if (nParams > 0)
        {
            nStart = gAptActionInterpreter.stackAt(0)->toInteger();
            // Negative offsets go backwards from the end of the array.
            if (nStart < 0)
            {
                nStart = pArray->mnLength + nStart;  // actually subtracts (nStart is negative)
            }
        }
        if (nParams > 1)
        {
            nEnd = gAptActionInterpreter.stackAt(1)->toInteger();
            // Negative offsets go backwards from the end of the array.
            if (nEnd < 0)
            {
                nEnd = pArray->mnLength + nEnd;      // actually subtracts (nEnd is negative)
            }
            else if (nEnd > pArray->mnLength)
            {
                nEnd = pArray->mnLength ;
            }
        }

        // nStart cannot be smaller then nEnd.
        // neither value can be negative (should have already handled that).
        // nStart == nEnd is valid and returns an empty array.
        if (nStart > nEnd || nStart<0 || nEnd<0)
        {
            return gpUndefinedValue;
        }

        // now create a new array.
        pNewArray = new AptArray();

        // copy from original array
        for (i = nStart; i < nEnd; i++)     // do not include last element
        {
            pNewArray->set(pNewArray->mnLength, pArray->GetAt(i));
        }

        return pNewArray;
    }
    return gpUndefinedValue;
}
