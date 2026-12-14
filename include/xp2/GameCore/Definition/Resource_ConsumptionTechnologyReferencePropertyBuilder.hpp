#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

class Resource_ConsumptionTechnologyReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<xp2::Type<"GameCore::Definition::Resource_ConsumptionTechnologyReferencePropertyBuilder">> {
public:
    // XP2 declaration 0x23204f0
    static const char * GetPropertySql();
    // XP2 declaration 0x2320500
    static void AssignProperty(GameCore::Definition::Resource_Consumption * resource_Consumption, const GameCore::Definition::Technology * technologyReference);
};

} // namespace xp2::GameCore::Definition
