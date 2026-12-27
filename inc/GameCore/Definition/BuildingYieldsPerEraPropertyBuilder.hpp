#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class Building; }
namespace GameCore::Definition { class Building_YieldPerEra; }

#include "GameCore/Definition/Building_YieldPerEraReferenceCollection.hpp"
#include "GameCore/Definition/CollectionPropertyBuilder.hpp"
#include "GameCore/Definition/DefinitionReferenceCollection.hpp"

namespace GameCore::Definition {

class BuildingYieldsPerEraPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::BuildingYieldsPerEraPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Building_YieldPerEra> > {
public:
    // XP2 declaration 0x2287090
    static const char * GetPropertySql();
    // XP2 declaration 0x2287120
    static void AssignProperty(GameCore::Definition::Building * building, GameCore::Definition::Building_YieldPerEraReferenceCollection && yieldsPerEra);
};

} // namespace GameCore::Definition
