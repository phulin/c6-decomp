#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Unit/Operations/Pillage.hpp"

namespace xp2::GameCore::Unit::Operations::XP2 {

class Pillage : public GameCore::Unit::Operations::Pillage {
public:
    // XP2 declaration 0x2dc6d70
    static GameCore::UnitOperationTypes GetOperationType();
    // XP2 declaration 0x2dc7290
    virtual ~Pillage();
};

} // namespace xp2::GameCore::Unit::Operations::XP2
