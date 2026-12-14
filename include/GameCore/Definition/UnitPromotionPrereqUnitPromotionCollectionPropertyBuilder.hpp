#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace GameCore::Definition {

class UnitPromotionPrereqUnitPromotionCollectionPropertyBuilder : public CollectionPropertyBuilder<UnitPromotionPrereqUnitPromotionCollectionPropertyBuilder, UnitPromotionPrereqReferenceCollection> {
public:
    static const char * GetPropertySql();
    static void AssignProperty(GameCore::Definition::UnitPromotion * unitPromotion, GameCore::Definition::UnitPromotionPrereqReferenceCollection && prereqUnitPromotionCollection);
};

} // namespace GameCore::Definition
