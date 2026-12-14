#pragma once

#include "xp2/types.hpp"
#include "c6/unit_pillage/unit_pillage.hpp"

namespace GameCore::Unit::Operations::XP2 {

class Repair : public GameCore::Unit::Operations::Repair {
public:
    // XP2 declaration 0x2dc7c00
    static GameCore::UnitOperationTypes GetOperationType();
    // XP2 declaration 0x2dc7ee0
    virtual ~Repair();
};

} // namespace GameCore::Unit::Operations::XP2
