#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::GameSummary {

class InternedString {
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
private:
    const char * m_szString;  // 0x0
};

} // namespace xp2::GameCore::GameSummary
