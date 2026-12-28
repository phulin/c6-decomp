#pragma once
#include "GameCore/WorldBuilder/ValueEntry.hpp"
#include "GameCore/WorldBuilder/ValueEntry.inl"
namespace GameCore::WorldBuilder {
inline ValueEntry::ValueEntry(ValueEntry&& rhs) : m_bIsValid(rhs.m_bIsValid) {
    m_szName = std::move(rhs.m_szName);
    m_kValue = std::move(rhs.m_kValue);
    rhs.m_bIsValid = false;
}
}
namespace GameCore::WorldBuilder {
inline ValueEntry& ValueEntry::operator=(ValueEntry&& rhs) {
    m_bIsValid = rhs.m_bIsValid;
    m_szName = std::move(rhs.m_szName);
    m_kValue = std::move(rhs.m_kValue);
    rhs.m_bIsValid = false;
    return *this;
}
}
