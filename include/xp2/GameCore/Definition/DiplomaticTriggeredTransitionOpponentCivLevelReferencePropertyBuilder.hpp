#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

class DiplomaticTriggeredTransitionOpponentCivLevelReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<xp2::Type<"GameCore::Definition::DiplomaticTriggeredTransitionOpponentCivLevelReferencePropertyBuilder">> {
public:
    // XP2 declaration 0x228cb00
    static const char * GetPropertySql();
    // XP2 declaration 0x228cb10
    static void AssignProperty(GameCore::Definition::DiplomaticTriggeredTransition * diplomaticTriggeredTransition, const GameCore::Definition::CivilizationLevel * opponentCivLevelReference);
};

} // namespace xp2::GameCore::Definition
