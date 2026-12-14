#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace GameCore::Definition {

class ScoringCategoryScoringLineItemCollectionPropertyBuilder : public CollectionPropertyBuilder<ScoringCategoryScoringLineItemCollectionPropertyBuilder, ScoringLineItemReferenceCollection> {
public:
    static const char * GetPropertySql();
    static void AssignProperty(GameCore::Definition::ScoringCategory * scoringCategory, GameCore::Definition::ScoringLineItemReferenceCollection && scoringLineItemCollection);
};

} // namespace GameCore::Definition
