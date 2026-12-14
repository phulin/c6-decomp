#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

class BuildingCitizenYieldChangesReferencePropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<xp2::Type<"GameCore::Definition::BuildingCitizenYieldChangesReferencePropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Building_CitizenYieldChange>">> {
public:
    // XP2 declaration 0x2284660
    static const char * GetPropertySql();
    // XP2 declaration 0x22846f0
    static void AssignProperty(GameCore::Definition::Building * building, GameCore::Definition::Building_CitizenYieldChangeReferenceCollection && citizenYieldChangesReference);
};

} // namespace xp2::GameCore::Definition
