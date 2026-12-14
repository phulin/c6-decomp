#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::District {

class Combat {
public:
    // XP2 declaration 0x2921270
    Combat();
    // XP2 declaration 0x2921280
    ~Combat();
private:
    xp2::Type<"GameCore::ParentPtr<GameCore::District::Instance>"> m_pkDistrict;  // 0x0
};

} // namespace xp2::GameCore::District
