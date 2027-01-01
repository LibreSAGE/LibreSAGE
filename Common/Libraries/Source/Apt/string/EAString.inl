// (c) 2004 Electronic Arts Inc.

#ifndef _EAString_inl_
#define _EAString_inl_

#include <string.h>
#include "Apt.h"
#include "AptDefine.h"
#include "string/EAString_platform.h"

void    EAStringC::SetInternalSize(uint32_t uSize)
{
    APT_ASSERT(uSize <= GetInternalMaxSize());
    if ( uSize > GetInternalMaxSize() )
    {
        uSize = GetInternalMaxSize();
        APT_ASSERT(uSize <= 0xffff);
    }

    m_pData->m_uSize = static_cast<uint16_t>(uSize);
}

uint32_t    EAStringC::GetInternalMaxSize() const
{
    return  (m_pData->m_uMaxSize);
}

void    EAStringC::SetInternalMaxSize(uint32_t uMaxSize)
{
    APT_ASSERT(uMaxSize <= 0xffff);
    m_pData->m_uMaxSize = static_cast<uint16_t>(uMaxSize);
}

uint32_t    EAStringC::GetInternalRefCount() const
{
    return  (m_pData->m_uRefCount);
}

void    EAStringC::SetInternalRefCount(const uint32_t uRefCount)
{
    APT_ASSERT(uRefCount <= 0xffff);
    m_pData->m_uRefCount = static_cast<uint16_t>(uRefCount);
}

bool    EAStringC::IsEmpty() const
{
    return  (m_pData == (DebugDataC *)&s_EmptyInternalData);
}

uint16_t    EAStringC::GetHashValue() const
{
    APT_ASSERT(m_pData->m_uHash != 0);
    return  (m_pData->m_uHash);
}

uint32_t    EAStringC::operator[](const int32_t index) const
{
    return  (*(GetBuffer() + index));
}

bool    EAStringC::operator!=(const EAStringC & strText) const
{
    return  (operator==(strText) == false);
}

bool    EAStringC::operator>(const EAStringC & strText) const
{
    return  (operator<=(strText) == false);
}

bool    EAStringC::operator>=(const EAStringC & strText) const
{
    return  (operator<(strText) == false);
}

bool    EAStringC::operator==(const char * const pStrText) const
{
    return  (strcmp(GetBuffer(), pStrText) == 0);
}

bool    EAStringC::operator!=(const char * const pStrText) const
{
    return  (operator==(pStrText) == false);
}

bool    EAStringC::operator<(const char * const pStrText) const
{
    return  (strcmp(GetBuffer(), pStrText) < 0);
}

bool    EAStringC::operator<=(const char * const pStrText) const
{
    return  (strcmp(GetBuffer(), pStrText) <= 0);
}

bool    EAStringC::operator>(const char * const pStrText) const
{
    return  (operator<=(pStrText) == false);
}

bool    EAStringC::operator>=(const char * const pStrText) const
{
    return  (operator<(pStrText) == false);
}

void    EAStringC::Clear()
{
    DecreaseInternalRefCount(m_pData);
    m_pData = (DebugDataC *)&s_EmptyInternalData;
    IncreaseInternalRefCount();
}

void    EAStringC::ClearConstantValue()
{
    APT_ASSERT(m_pData->m_uSize > m_pData->m_uMaxSize && "TRYING TO USE INCORRECT CLEAR A NON STATIC STRING IN THE STRING POOL");
    m_pData = (DebugDataC *)&s_EmptyInternalData;
    return;
}

bool    EAStringC::Equal(const char * const pStrText) const
{
    APT_ASSERT(pStrText != NULL);
    return  (strcmp(GetBuffer(), pStrText) == 0);
}

bool    EAStringC::Equal(const EAStringC & strText) const
{
    return  (*this == strText);
}

bool    EAStringC::EqualNoCase(const char * const pStrText) const
{
    APT_ASSERT(pStrText != NULL);
    return  (APT_STRING_NOCASE_COMPARE(GetBuffer(), pStrText) == 0);
}

int32_t    EAStringC::Compare(const char * const pStrText) const
{
    APT_ASSERT(pStrText != NULL);
    return  (strcmp(GetBuffer(), pStrText));
}

int32_t    EAStringC::Compare(const EAStringC & strText) const
{
    if  (m_pData == strText.m_pData)
    {
        //  Same string
        return  (0);
    }

    return  (strcmp(GetBuffer(), strText.GetBuffer()));
}

int32_t    EAStringC::CompareNoCase(const char * const pStrText) const
{
    APT_ASSERT(pStrText != NULL);
    return  (APT_STRING_NOCASE_COMPARE(GetBuffer(), pStrText));
}

int32_t    EAStringC::CompareNoCase(const EAStringC & strText) const
{
    if  (m_pData == strText.m_pData)
    {
        //  Same string
        return  (0);
    }

    return  (APT_STRING_NOCASE_COMPARE(GetBuffer(), strText.GetBuffer()));
}

int    EAStringC::Size() const
{
    return  (GetLength());
}

void    EAStringC::Reserve(int32_t nSize)
{
    ReserveSize(nSize);
}

void    EAStringC::Invalidate()
{
    APT_ASSERT(IsValid());
    DecreaseInternalRefCount(m_pData);
    m_pData = NULL;
}

void    EAStringC::Validate()
{
    APT_ASSERT(IsValid() == false);
    m_pData = (DebugDataC *)&s_EmptyInternalData;
    IncreaseInternalRefCount();
}

void    EAStringC::Validate(const EAStringC & strText)
{
    APT_ASSERT(IsValid() == false);
    m_pData = strText.m_pData;
    IncreaseInternalRefCount();
}

bool    EAStringC::IsValid() const
{
    return  (m_pData != NULL);
}

void    EAStringC::CalculateHashValue() const
{
    m_pData->m_uHash = CalculateHashValue(GetInternalBuffer());
}

uint16_t    EAStringC::UpdateHashValue() const
{
    if (m_pData->m_uHash == 0)
    {
        CalculateHashValue();
        APT_ASSERT(m_pData->m_uHash != 0);
    }
    return  (m_pData->m_uHash);
}

void    EAStringC::InvalidateHashValue() const
{
    m_pData->m_uHash = 0;
}

#endif
