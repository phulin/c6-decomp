#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Unit/Operations/BaseHandler.hpp"

namespace xp2::GameCore::Unit::Operations {

class PillageRoute : public GameCore::Unit::Operations::BaseHandler {
public:
    // XP2 declaration 0x2da5ea0
    static GameCore::UnitOperationTypes GetOperationType();
    // XP2 declaration 0x2da6200
    virtual ~PillageRoute();
};

} // namespace xp2::GameCore::Unit::Operations
