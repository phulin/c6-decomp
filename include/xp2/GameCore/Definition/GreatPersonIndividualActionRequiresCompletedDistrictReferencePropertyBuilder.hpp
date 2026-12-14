#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

class GreatPersonIndividualActionRequiresCompletedDistrictReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<xp2::Type<"GameCore::Definition::GreatPersonIndividualActionRequiresCompletedDistrictReferencePropertyBuilder">> {
public:
    // XP2 declaration 0x2295fb0
    static const char * GetPropertySql();
    // XP2 declaration 0x2295fc0
    static void AssignProperty(GameCore::Definition::GreatPersonIndividual * greatPersonIndividual, const GameCore::Definition::District * actionRequiresCompletedDistrictReference);
};

} // namespace xp2::GameCore::Definition
