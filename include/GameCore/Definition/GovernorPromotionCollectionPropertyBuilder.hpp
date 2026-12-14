#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace GameCore::Definition {

class GovernorPromotionCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<xp2::Type<"GameCore::Definition::GovernorPromotionCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::GovernorPromotion>">> {
public:
    // XP2 declaration 0x2294f00
    static const char * GetPropertySql();
    // XP2 declaration 0x2294fc0
    static void AssignProperty(GameCore::Definition::Governor * governor, GameCore::Definition::GovernorPromotionReferenceCollection && promotionCollection);
};

} // namespace GameCore::Definition
