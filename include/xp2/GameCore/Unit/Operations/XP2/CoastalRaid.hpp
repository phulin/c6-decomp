#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Unit/Operations/CoastalRaid.hpp"

namespace xp2::GameCore::Unit::Operations::XP2 {

class CoastalRaid : public GameCore::Unit::Operations::CoastalRaid {
public:
    // XP2 declaration 0x2dc5e60
    static GameCore::UnitOperationTypes GetOperationType();
    // XP2 declaration 0x2dc68e0
    virtual ~CoastalRaid();
};

} // namespace xp2::GameCore::Unit::Operations::XP2
