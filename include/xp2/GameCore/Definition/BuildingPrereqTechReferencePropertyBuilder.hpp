#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

class BuildingPrereqTechReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<xp2::Type<"GameCore::Definition::BuildingPrereqTechReferencePropertyBuilder">> {
public:
    // XP2 declaration 0x2285840
    static const char * GetPropertySql();
    // XP2 declaration 0x2285850
    static void AssignProperty(GameCore::Definition::Building * building, const GameCore::Definition::Technology * prereqTechReference);
};

} // namespace xp2::GameCore::Definition
