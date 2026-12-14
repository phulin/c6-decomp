#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

class ScoringCategoryScoringLineItemCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<xp2::Type<"GameCore::Definition::ScoringCategoryScoringLineItemCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::ScoringLineItem>">> {
public:
    // XP2 declaration 0x2320b30
    static const char * GetPropertySql();
    // XP2 declaration 0x2320bd0
    static void AssignProperty(GameCore::Definition::ScoringCategory * scoringCategory, GameCore::Definition::ScoringLineItemReferenceCollection && scoringLineItemCollection);
};

} // namespace xp2::GameCore::Definition
