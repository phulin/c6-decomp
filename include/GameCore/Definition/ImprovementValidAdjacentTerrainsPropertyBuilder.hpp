#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace GameCore::Definition {

class ImprovementValidAdjacentTerrainsPropertyBuilder : public CollectionPropertyBuilder<ImprovementValidAdjacentTerrainsPropertyBuilder, Improvement_ValidAdjacentTerrainReferenceCollection> {
public:
    // XP2 declaration 0x2297b50
    static const char * GetPropertySql();
    // XP2 declaration 0x2297be0
    static void AssignProperty(GameCore::Definition::Improvement * improvement, GameCore::Definition::Improvement_ValidAdjacentTerrainReferenceCollection && validAdjacentTerrains);
};

} // namespace GameCore::Definition
