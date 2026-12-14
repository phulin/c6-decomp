#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

class TechnologyImprovementTourismCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<xp2::Type<"GameCore::Definition::TechnologyImprovementTourismCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_Tourism>">> {
public:
    // XP2 declaration 0x23222e0
    static const char * GetPropertySql();
    // XP2 declaration 0x23222f0
    static void AssignProperty(GameCore::Definition::Technology * technology, GameCore::Definition::Improvement_TourismReferenceCollection && improvementTourismCollection);
};

} // namespace xp2::GameCore::Definition
