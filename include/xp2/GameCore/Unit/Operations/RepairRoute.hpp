#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Unit/Operations/BaseHandler.hpp"

namespace xp2::GameCore::Unit::Operations {

class RepairRoute : public GameCore::Unit::Operations::BaseHandler {
public:
    // XP2 declaration 0x2daa8d0
    static GameCore::UnitOperationTypes GetOperationType();
    // XP2 declaration 0x2daaa60
    virtual ~RepairRoute();
};

} // namespace xp2::GameCore::Unit::Operations
