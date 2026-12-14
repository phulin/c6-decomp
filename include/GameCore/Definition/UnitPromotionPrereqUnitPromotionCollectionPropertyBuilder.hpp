#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace GameCore::Definition {

class UnitPromotionPrereqUnitPromotionCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<xp2::Type<"GameCore::Definition::UnitPromotionPrereqUnitPromotionCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::UnitPromotionPrereq>">> {
public:
    // XP2 declaration 0x2324ee0
    static const char * GetPropertySql();
    // XP2 declaration 0x2324f80
    static void AssignProperty(GameCore::Definition::UnitPromotion * unitPromotion, GameCore::Definition::UnitPromotionPrereqReferenceCollection && prereqUnitPromotionCollection);
};

} // namespace GameCore::Definition
