#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class DiplomaticStartStateOpponentCivLevelReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<xp2::Type<"GameCore::Definition::DiplomaticStartStateOpponentCivLevelReferencePropertyBuilder">> {
public:
    // XP2 declaration 0x228c140
    static const char * GetPropertySql();
    // XP2 declaration 0x228c1a0
    static void AssignProperty(GameCore::Definition::DiplomaticStartState * diplomaticStartState, const GameCore::Definition::CivilizationLevel * opponentCivLevelReference);
};

} // namespace GameCore::Definition
