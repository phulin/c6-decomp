#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Unit/Operations/Repair.hpp"

namespace xp2::GameCore::Unit::Operations::XP2 {

class Repair : public GameCore::Unit::Operations::Repair {
public:
    // XP2 declaration 0x2dc7c00
    static GameCore::UnitOperationTypes GetOperationType();
    // XP2 declaration 0x2dc7ee0
    virtual ~Repair();
};

} // namespace xp2::GameCore::Unit::Operations::XP2
