#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

class ResourceImprovementCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<xp2::Type<"GameCore::Definition::ResourceImprovementCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_ValidResource>">> {
public:
    // XP2 declaration 0x231fc20
    static const char * GetPropertySql();
    // XP2 declaration 0x231fc30
    static void AssignProperty(GameCore::Definition::Resource * resource, GameCore::Definition::Improvement_ValidResourceReferenceCollection && improvementCollection);
};

} // namespace xp2::GameCore::Definition
