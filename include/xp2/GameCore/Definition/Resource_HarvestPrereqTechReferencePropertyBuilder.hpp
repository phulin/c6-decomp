#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

class Resource_HarvestPrereqTechReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<xp2::Type<"GameCore::Definition::Resource_HarvestPrereqTechReferencePropertyBuilder">> {
public:
    // XP2 declaration 0x2320520
    static const char * GetPropertySql();
    // XP2 declaration 0x2320530
    static void AssignProperty(GameCore::Definition::Resource_Harvest * resource_Harvest, const GameCore::Definition::Technology * prereqTechReference);
};

} // namespace xp2::GameCore::Definition
