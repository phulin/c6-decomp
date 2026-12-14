#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Unit/Operations/BaseHandler.hpp"

namespace xp2::GameCore::Unit::Operations {

class HarvestResource : public GameCore::Unit::Operations::BaseHandler {
public:
    // XP2 declaration 0x2d9f0a0
    static GameCore::UnitOperationTypes GetOperationType();
    // XP2 declaration 0x2d9fb40
    static GameCore::Unit::Operations::Request MakeRequest();
    // XP2 declaration 0x2d9fb80
    virtual ~HarvestResource();
};

} // namespace xp2::GameCore::Unit::Operations
