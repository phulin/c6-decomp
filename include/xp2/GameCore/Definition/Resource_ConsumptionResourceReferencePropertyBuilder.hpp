#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

class Resource_ConsumptionResourceReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<xp2::Type<"GameCore::Definition::Resource_ConsumptionResourceReferencePropertyBuilder">> {
public:
    // XP2 declaration 0x23204b0
    static const char * GetPropertySql();
    // XP2 declaration 0x23204d0
    static void AssignProperty(GameCore::Definition::Resource_Consumption * resource_Consumption, const GameCore::Definition::Resource * resourceReference);
};

} // namespace xp2::GameCore::Definition
