#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class Strategy; }
namespace GameCore::Definition { class Victory; }

#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class StrategyVictoryReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::StrategyVictoryReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2321a30
    static const char * GetPropertySql();
    // XP2 declaration 0x2321a90
    static void AssignProperty(GameCore::Definition::Strategy * strategy, const GameCore::Definition::Victory * victoryReference);
};

} // namespace GameCore::Definition
