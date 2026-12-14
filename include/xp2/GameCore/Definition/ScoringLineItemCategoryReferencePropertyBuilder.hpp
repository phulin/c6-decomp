#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

class ScoringLineItemCategoryReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<xp2::Type<"GameCore::Definition::ScoringLineItemCategoryReferencePropertyBuilder">> {
public:
    // XP2 declaration 0x2320ec0
    static const char * GetPropertySql();
    // XP2 declaration 0x2320f20
    static void AssignProperty(GameCore::Definition::ScoringLineItem * scoringLineItem, const GameCore::Definition::ScoringCategory * categoryReference);
};

} // namespace xp2::GameCore::Definition
