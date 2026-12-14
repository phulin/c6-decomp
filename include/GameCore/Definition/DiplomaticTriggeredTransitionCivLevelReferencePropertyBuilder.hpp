#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class DiplomaticTriggeredTransitionCivLevelReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<xp2::Type<"GameCore::Definition::DiplomaticTriggeredTransitionCivLevelReferencePropertyBuilder">> {
public:
    // XP2 declaration 0x228caa0
    static const char * GetPropertySql();
    // XP2 declaration 0x228cae0
    static void AssignProperty(GameCore::Definition::DiplomaticTriggeredTransition * diplomaticTriggeredTransition, const GameCore::Definition::CivilizationLevel * civLevelReference);
};

} // namespace GameCore::Definition
