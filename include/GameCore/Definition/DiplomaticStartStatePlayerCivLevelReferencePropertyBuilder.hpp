#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class DiplomaticStartStatePlayerCivLevelReferencePropertyBuilder : public ScalerPropertyBuilder<DiplomaticStartStatePlayerCivLevelReferencePropertyBuilder> {
public:
    // XP2 declaration 0x228c1c0
    static const char * GetPropertySql();
    // XP2 declaration 0x228c1d0
    static void AssignProperty(GameCore::Definition::DiplomaticStartState * diplomaticStartState, const GameCore::Definition::CivilizationLevel * playerCivLevelReference);
};

} // namespace GameCore::Definition
