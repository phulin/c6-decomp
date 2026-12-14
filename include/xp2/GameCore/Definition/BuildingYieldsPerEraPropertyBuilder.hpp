#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

class BuildingYieldsPerEraPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<xp2::Type<"GameCore::Definition::BuildingYieldsPerEraPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Building_YieldPerEra>">> {
public:
    // XP2 declaration 0x2287090
    static const char * GetPropertySql();
    // XP2 declaration 0x2287120
    static void AssignProperty(GameCore::Definition::Building * building, GameCore::Definition::Building_YieldPerEraReferenceCollection && yieldsPerEra);
};

} // namespace xp2::GameCore::Definition
