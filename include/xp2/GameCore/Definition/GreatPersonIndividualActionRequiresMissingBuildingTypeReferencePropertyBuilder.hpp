#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

class GreatPersonIndividualActionRequiresMissingBuildingTypeReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<xp2::Type<"GameCore::Definition::GreatPersonIndividualActionRequiresMissingBuildingTypeReferencePropertyBuilder">> {
public:
    // XP2 declaration 0x2295fe0
    static const char * GetPropertySql();
    // XP2 declaration 0x2295ff0
    static void AssignProperty(GameCore::Definition::GreatPersonIndividual * greatPersonIndividual, const GameCore::Definition::Building * actionRequiresMissingBuildingTypeReference);
};

} // namespace xp2::GameCore::Definition
