#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace GameCore::Definition {

class UnitPromotionClassPromotionCollectionPropertyBuilder : public CollectionPropertyBuilder<UnitPromotionClassPromotionCollectionPropertyBuilder, UnitPromotionReferenceCollection> {
public:
    static const char * GetPropertySql();
    static void AssignProperty(GameCore::Definition::UnitPromotionClass * unitPromotionClass, GameCore::Definition::UnitPromotionReferenceCollection && promotionCollection);
};

} // namespace GameCore::Definition
