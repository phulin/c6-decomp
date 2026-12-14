#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace GameCore::Definition {

class GovernorPromotionCollectionPropertyBuilder : public CollectionPropertyBuilder<GovernorPromotionCollectionPropertyBuilder, GovernorPromotionReferenceCollection> {
public:
    static const char * GetPropertySql();
    static void AssignProperty(GameCore::Definition::Governor * governor, GameCore::Definition::GovernorPromotionReferenceCollection && promotionCollection);
};

} // namespace GameCore::Definition
