#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Rules::Districts::Shared {

class Instance {
public:
    // XP2 declaration 0x26ad550
    Instance();
    // XP2 declaration 0x26ad670
    bool DistrictsMatch(const GameCore::District::Instance * district1, const GameCore::District::Instance * district2, bool bExactMatch);
};

} // namespace xp2::GameCore::Rules::Districts::Shared
