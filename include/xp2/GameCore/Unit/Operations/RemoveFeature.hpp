#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Unit/Operations/BaseHandler.hpp"

namespace xp2::GameCore::Unit::Operations {

class RemoveFeature : public GameCore::Unit::Operations::BaseHandler {
public:
    // XP2 declaration 0x2da8ad0
    static void Register();
    // XP2 declaration 0x2da8b00
    static GameCore::Unit::Operations::RemoveFeature * Create();
    // XP2 declaration 0x2da8b40
    static GameCore::UnitOperationTypes GetOperationType();
    // XP2 declaration 0x2da8b70
    RemoveFeature();
    // XP2 declaration 0x2da8c30
    virtual void Start(GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Operations::Node & kNode, GameCore::Unit::Operations::StartData & kCallerData);
    // XP2 declaration 0x2da9030
    static GameCore::Unit::Operations::Request MakeRequest();
    // XP2 declaration 0x2da9730
    virtual ~RemoveFeature();
};

} // namespace xp2::GameCore::Unit::Operations
