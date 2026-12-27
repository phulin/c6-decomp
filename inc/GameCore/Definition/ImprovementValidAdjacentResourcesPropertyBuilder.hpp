#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class Improvement; }
namespace GameCore::Definition { class Improvement_ValidAdjacentResource; }

#include "GameCore/Definition/CollectionPropertyBuilder.hpp"
#include "GameCore/Definition/DefinitionReferenceCollection.hpp"
#include "GameCore/Definition/Improvement_ValidAdjacentResourceReferenceCollection.hpp"

namespace GameCore::Definition {

class ImprovementValidAdjacentResourcesPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::ImprovementValidAdjacentResourcesPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_ValidAdjacentResource> > {
public:
    // XP2 declaration 0x22977d0
    static const char * GetPropertySql();
    // XP2 declaration 0x2297860
    static void AssignProperty(GameCore::Definition::Improvement * improvement, GameCore::Definition::Improvement_ValidAdjacentResourceReferenceCollection && validAdjacentResources);
};

} // namespace GameCore::Definition
