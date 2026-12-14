#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

class TechnologyImprovementCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<xp2::Type<"GameCore::Definition::TechnologyImprovementCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement>">> {
public:
    // XP2 declaration 0x2321fc0
    static const char * GetPropertySql();
    // XP2 declaration 0x2322000
    static void AssignProperty(GameCore::Definition::Technology * technology, GameCore::Definition::ImprovementReferenceCollection && improvementCollection);
};

} // namespace xp2::GameCore::Definition
