#pragma once
#include "Civ6/Src/GameCore/Shared/GameSummary_NewRepository.h"
namespace GameCore::GameSummary {
inline InternedString::InternedString()
    : m_szString(nullptr) {}
}
namespace GameCore::GameSummary {
inline InternedString::InternedString(const char * szString)
    : m_szString(nullptr) {
    if (szString && *szString) m_szString = szString;
}
}
