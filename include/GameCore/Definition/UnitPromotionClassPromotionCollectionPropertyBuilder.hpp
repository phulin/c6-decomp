#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace GameCore::Definition {

class UnitPromotionClassPromotionCollectionPropertyBuilder : public CollectionPropertyBuilder<UnitPromotionClassPromotionCollectionPropertyBuilder, UnitPromotionReferenceCollection> {
public:
    // XP2 declaration 0x23252a0
    static const char * GetPropertySql();
    // XP2 declaration 0x2325330
    static void AssignProperty(GameCore::Definition::UnitPromotionClass * unitPromotionClass, GameCore::Definition::UnitPromotionReferenceCollection && promotionCollection);
};

} // namespace GameCore::Definition
