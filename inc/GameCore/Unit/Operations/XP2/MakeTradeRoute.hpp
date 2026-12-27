#pragma once

#include "Libraries.hpp"

namespace GameCore::Unit { class Instance; }
namespace GameCore::Unit::Operations { struct Node; }
namespace GameCore::Unit::Operations { struct StartData; }

#include "GameCore/Unit/Operations/MakeTradeRoute.hpp"
#include "GameCore/Unit/Operations/Types/TypeHash.hpp"
#include "GameCore/UnitOperationTypes.hpp"

namespace GameCore::Unit::Operations::XP2 {

class MakeTradeRoute : public GameCore::Unit::Operations::MakeTradeRoute {
public:
    // XP2 declaration 0x2dc6900
    static void Register();
    // XP2 declaration 0x2dc6930
    static GameCore::Unit::Operations::XP2::MakeTradeRoute * Create();
    // XP2 declaration 0x2dc6c70
    static GameCore::Unit::Operations::Types::TypeHash GetOperationHash();
    // XP2 declaration 0x2dc69a0
    static GameCore::UnitOperationTypes GetOperationType();
    // XP2 declaration 0x2dc69d0
    MakeTradeRoute();
    // XP2 declaration 0x2dc6a00
    virtual void Start(GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Operations::Node & kNode, GameCore::Unit::Operations::StartData & kCallerData);
};

} // namespace GameCore::Unit::Operations::XP2

namespace GameCore::Unit::Operations::XP2 {

// Linux XP2 RVA 0x2dc6c70
inline Types::TypeHash MakeTradeRoute::GetOperationHash() {
    return Types::TypeHash::MAKE_TRADE_ROUTE;
}

} // namespace GameCore::Unit::Operations::XP2
