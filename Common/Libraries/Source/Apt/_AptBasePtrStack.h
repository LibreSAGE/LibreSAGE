// (c) 2004 Electronic Arts Inc.

// The data stack of the action interpreter. It holds a reference to each of its
// elements, which are AptValue or types derived from it.

#ifndef __AptBasePtrStack_h
#define __AptBasePtrStack_h

#include <vector>

template <class T>
class AptBasePtrStack
{
public:
    AptBasePtrStack() : m_nCapacity(0)
    {
    }

    ~AptBasePtrStack()
    {
        Shutdown();
    }

    void    Init(const int32_t nCapacity)
    {
        APT_ASSERT(m_aElements.empty());
        m_aElements.reserve(nCapacity);
        m_nCapacity = nCapacity;
    }

    void    Shutdown()
    {
        APT_ASSERT(m_aElements.empty());
        m_aElements.clear();
    }

    // The size passed to Init. The stack can grow beyond it, but should not.
    int32_t GetCapacity() const
    {
        return m_nCapacity;
    }

    int32_t GetSize() const
    {
        return  (int32_t)m_aElements.size();
    }

    void    Push(T* element)
    {
        m_aElements.push_back(element);
        APT_INC(element);
    }

    void    PushNoInc(T* element)
    {
        m_aElements.push_back(element);
    }

    void    Pop()
    {
        Pop(1);
    }

    void    Pop(int32_t nItems)
    {
        APT_ASSERT(nItems >= 0);
        APT_ASSERTM(GetSize() >= nItems, "[APT] Error, Popping more elements than the stack contains.");
        if (GetSize() < nItems)
        {
            return;
        }

        for (; nItems > 0; nItems--)
        {
            APT_DEC(m_aElements.back());
            m_aElements.pop_back();
        }
    }

    void    PopNoDec()
    {
        GetPop();
    }

    void    PopAndPush(const int32_t nItems, T* element )
    {
        // Popping can release the last other reference to the element.
        APT_INC(element);
        Pop(nItems);
        PushNoInc(element);
    }

    void    SafePop(const int32_t nItems)
    {
        if (nItems > 0)
        {
            Pop(nItems);
        }
    }

    T*       Top()
    {
        return  At(0);
    }

    T*      At(const int32_t nPos) const
    {
        APT_ASSERT(GetSize() > nPos);
        return  m_aElements[m_aElements.size() - nPos - 1];
    }

    T*       GetPop()
    {
        T* pValue = At(0);
        m_aElements.pop_back();
        return  pValue;
    }

private:
    std::vector<T*> m_aElements;
    int32_t m_nCapacity;
};

#endif
