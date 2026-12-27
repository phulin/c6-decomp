#pragma once

#include "Libraries.hpp"

namespace GameCore::GameSummary {

class InternedString {
    const char * m_szString;
public:
    // XP2 declaration 0x2d35560
    InternedString();
    // XP2 declaration 0x2d35570
    InternedString(const char * szString);
    // XP2 declaration 0x2d35590
    const char * c_str() const;
    // XP2 declaration 0x2d355a0
    bool empty() const;
    // XP2 declaration 0x2d355b0
    bool matches(const char * szOther) const;
};

} // namespace GameCore::GameSummary
