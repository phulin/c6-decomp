#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class DiplomaticStartStateOpponentCivLevelReferencePropertyBuilder : public ScalerPropertyBuilder<DiplomaticStartStateOpponentCivLevelReferencePropertyBuilder> {
public:
    static const char * GetPropertySql();
    static void AssignProperty(GameCore::Definition::DiplomaticStartState * diplomaticStartState, const GameCore::Definition::CivilizationLevel * opponentCivLevelReference);
};

} // namespace GameCore::Definition
