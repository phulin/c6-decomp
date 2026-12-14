#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace GameCore::Definition {

class ImprovementTourismCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<xp2::Type<"GameCore::Definition::ImprovementTourismCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_Tourism>">> {
public:
    // XP2 declaration 0x2297770
    static const char * GetPropertySql();
    // XP2 declaration 0x2297780
    static void AssignProperty(GameCore::Definition::Improvement * improvement, GameCore::Definition::Improvement_TourismReferenceCollection && tourismCollection);
};

} // namespace GameCore::Definition
