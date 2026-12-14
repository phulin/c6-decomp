#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class DiplomaticStartStatePlayerCivLevelReferencePropertyBuilder : public ScalerPropertyBuilder<DiplomaticStartStatePlayerCivLevelReferencePropertyBuilder> {
public:
    static const char * GetPropertySql();
    static void AssignProperty(GameCore::Definition::DiplomaticStartState * diplomaticStartState, const GameCore::Definition::CivilizationLevel * playerCivLevelReference);
};

} // namespace GameCore::Definition
