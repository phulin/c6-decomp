#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class UnitPromotion; }
namespace GameCore::Definition { class UnitPromotionClass; }

#include "GameCore/Definition/CollectionPropertyBuilder.hpp"
#include "GameCore/Definition/DefinitionReferenceCollection.hpp"
#include "GameCore/Definition/UnitPromotionReferenceCollection.hpp"

namespace GameCore::Definition {

class UnitPromotionClassPromotionCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::UnitPromotionClassPromotionCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::UnitPromotion> > {
public:
    // XP2 declaration 0x23252a0
    static const char * GetPropertySql();
    // XP2 declaration 0x2325330
    static void AssignProperty(GameCore::Definition::UnitPromotionClass * unitPromotionClass, GameCore::Definition::UnitPromotionReferenceCollection && promotionCollection);
};

} // namespace GameCore::Definition
