#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class Building; }
namespace GameCore::Definition { class GreatPersonIndividual; }

#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class GreatPersonIndividualActionRequiresMissingBuildingTypeReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::GreatPersonIndividualActionRequiresMissingBuildingTypeReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2295fe0
    static const char * GetPropertySql();
    // XP2 declaration 0x2295ff0
    static void AssignProperty(GameCore::Definition::GreatPersonIndividual * greatPersonIndividual, const GameCore::Definition::Building * actionRequiresMissingBuildingTypeReference);
};

} // namespace GameCore::Definition
