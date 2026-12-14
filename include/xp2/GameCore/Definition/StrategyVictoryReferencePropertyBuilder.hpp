#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

class StrategyVictoryReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<xp2::Type<"GameCore::Definition::StrategyVictoryReferencePropertyBuilder">> {
public:
    // XP2 declaration 0x2321a30
    static const char * GetPropertySql();
    // XP2 declaration 0x2321a90
    static void AssignProperty(GameCore::Definition::Strategy * strategy, const GameCore::Definition::Victory * victoryReference);
};

} // namespace xp2::GameCore::Definition
