#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class ScoringLineItemCategoryReferencePropertyBuilder : public ScalerPropertyBuilder<ScoringLineItemCategoryReferencePropertyBuilder> {
public:
    static const char * GetPropertySql();
    static void AssignProperty(GameCore::Definition::ScoringLineItem * scoringLineItem, const GameCore::Definition::ScoringCategory * categoryReference);
};

} // namespace GameCore::Definition
