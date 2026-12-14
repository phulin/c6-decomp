#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class BuildingPrereqCivicReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<xp2::Type<"GameCore::Definition::BuildingPrereqCivicReferencePropertyBuilder">> {
public:
    // XP2 declaration 0x22857e0
    static const char * GetPropertySql();
    // XP2 declaration 0x22857f0
    static void AssignProperty(GameCore::Definition::Building * building, const GameCore::Definition::Civic * prereqCivicReference);
};

} // namespace GameCore::Definition
