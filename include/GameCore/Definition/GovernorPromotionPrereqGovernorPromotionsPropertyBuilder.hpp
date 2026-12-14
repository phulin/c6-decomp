#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace GameCore::Definition {

class GovernorPromotionPrereqGovernorPromotionsPropertyBuilder : public CollectionPropertyBuilder<GovernorPromotionPrereqGovernorPromotionsPropertyBuilder, GovernorPromotionReferenceCollection> {
public:
    static const char * GetPropertySql();
    static void AssignProperty(GameCore::Definition::GovernorPromotion * governorPromotion, GameCore::Definition::GovernorPromotionReferenceCollection && prereqGovernorPromotions);
};

} // namespace GameCore::Definition
