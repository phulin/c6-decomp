#include "Civ6/Src/GameCore/Shared/GameSummary_NewRepository.h"
#include "au/GameCore/GameSummary/InternedString.cpp.h"

namespace Platform {
int strcmp(const char * szLeft, const char * szRight);
}

namespace GameCore::GameSummary {

// Linux XP2 RVA 0x2d35590
const char * InternedString::c_str() const { return m_szString; }

// Linux XP2 RVA 0x2d355a0
bool InternedString::empty() const { return !m_szString; }

// Linux XP2 RVA 0x2d355b0
bool InternedString::matches(const char * szOther) const {
    if (szOther) {
        const bool otherIsEmpty = *szOther == '\0';
        const bool thisIsEmpty = !m_szString;
        if (otherIsEmpty) return thisIsEmpty;
        if (thisIsEmpty) return false;
        return Platform::strcmp(m_szString, szOther) == 0;
    }
    return !m_szString;
}

} // namespace GameCore::GameSummary
