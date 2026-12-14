#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

class DiplomaticStartStateOpponentCivLevelReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<xp2::Type<"GameCore::Definition::DiplomaticStartStateOpponentCivLevelReferencePropertyBuilder">> {
public:
    // XP2 declaration 0x228c140
    static const char * GetPropertySql();
    // XP2 declaration 0x228c1a0
    static void AssignProperty(GameCore::Definition::DiplomaticStartState * diplomaticStartState, const GameCore::Definition::CivilizationLevel * opponentCivLevelReference);
};

} // namespace xp2::GameCore::Definition
