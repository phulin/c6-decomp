#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Unit/Operations/TeleportToCity.hpp"

namespace xp2::GameCore::Unit::Operations::XP1 {

class TeleportToCity : public GameCore::Unit::Operations::TeleportToCity {
public:
    // XP2 declaration 0x2dc2000
    virtual ~TeleportToCity();
};

} // namespace xp2::GameCore::Unit::Operations::XP1
