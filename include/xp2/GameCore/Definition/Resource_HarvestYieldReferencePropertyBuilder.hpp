#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

class Resource_HarvestYieldReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<xp2::Type<"GameCore::Definition::Resource_HarvestYieldReferencePropertyBuilder">> {
public:
    // XP2 declaration 0x2320550
    static const char * GetPropertySql();
    // XP2 declaration 0x2320560
    static void AssignProperty(GameCore::Definition::Resource_Harvest * resource_Harvest, const GameCore::Definition::Yield * yieldReference);
};

} // namespace xp2::GameCore::Definition
