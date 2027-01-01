// (c) 2004 Electronic Arts Inc.

// A stack that holds a reference to each of its elements, which are AptValue or
// types derived from it.

#ifndef __AptValuePtrStack_h
#define __AptValuePtrStack_h

#include <vector>

template <class T>
class AptValuePtrStack
{
public:
    AptValuePtrStack()
    {
    }

    AptValuePtrStack(int _nSize)
    {
        init(_nSize);
    }

    ~AptValuePtrStack()
    {
        shutdown();
    }

    void init(int _nSize)
    {
        APT_ASSERT(_nSize > 0);
        APT_ASSERT(m_aElements.empty());
        m_aElements.reserve(_nSize);
    }

    void shutdown()
    {
        APT_ASSERT(m_aElements.empty());
        m_aElements.clear();
    }

    int size() const
    {
        return (int32_t)m_aElements.size();
    }

    void push(T * element)
    {
        m_aElements.push_back(element);
        APT_INC(element);
    }

    void pop()
    {
        APT_ASSERT(!m_aElements.empty());
        APT_DEC(m_aElements.back());
        m_aElements.pop_back();
    }

    T * top() const
    {
        return at(0);
    }

    T * at(int nPos) const
    {
        APT_ASSERT(size() > nPos);
        return m_aElements[m_aElements.size() - nPos - 1];
    }

    // Replaces an element without changing the reference counts
    void SetAt(int nPos, T * element)
    {
        APT_ASSERT(size() > nPos);
        m_aElements[m_aElements.size() - nPos - 1] = element;
    }
private:
    std::vector<T*> m_aElements;
};

#endif
