// (c) Electronic Arts Inc.

#ifndef __aptset_h_
#define __aptset_h_

#include <string.h>

// A set of AptValue pointers with a fixed size. Elements keep their place, so
// there can be empty places between them.
template <class T>
class AptValueSet
{
public:
    int mnElements;
    int mnMaxElements;
    T *maElements;

    AptValueSet(int nMaxElements)
    :   mnElements(0),
        mnMaxElements(nMaxElements),
        maElements(NULL),
        mnUsedPlaces(0)
    {
        if(mnMaxElements > 0)
        {
            maElements = APT_MALLOC_ARRAY(T, mnMaxElements);
            clear();
        }
    }

    ~AptValueSet()
    {
        for (int i = 0; i < mnUsedPlaces; i++)
        {
            APT_DECSAFE(maElements[i]);
        }
        if(maElements != NULL)
            APT_FREE_ARRAY(maElements, T, mnMaxElements);
    }

    void clear()
    {
        mnElements = 0;
        mnUsedPlaces = 0;
        memset(maElements, 0, sizeof(T)*mnMaxElements);
    }

    // The elements are in the places below this one.
    int capacity() const { return mnUsedPlaces; }

    void add(T element)
    {
        APT_ASSERTM(mnElements < mnMaxElements, "An AptValueSet is full, increase its size in AptInitParmsT");
        if (mnElements >= mnMaxElements)
        {
            return;
        }

        // Find an empty place
        int i = mnElements;
        while (maElements[i] != NULL)
        {
            i = (i + 1) % mnMaxElements;
        }

        maElements[i] = element;
        APT_INC(element);

        mnElements++;
        if (mnUsedPlaces <= i)
        {
            mnUsedPlaces = i + 1;
        }
    }

    int remove(T element)
    {
        for (int i = 0; i < mnUsedPlaces; i++)
        {
            if (maElements[i] == element)
            {
                mnElements--;
                APT_DEC(maElements[i]);
                maElements[i] = NULL;
                return 1;
            }
        }

        return 0;
    }

    bool has(T element) const
    {
        for (int i = 0; i < mnUsedPlaces; i++)
        {
            if(maElements[i] == element)
                return true;
        }
        return false;
    }

private:
    int mnUsedPlaces;

    AptValueSet(const AptValueSet &);
    AptValueSet &operator=(const AptValueSet &);
};

#endif
