#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

class GovernorPromotionCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<xp2::Type<"GameCore::Definition::GovernorPromotionCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::GovernorPromotion>">> {
public:
    // XP2 declaration 0x2294f00
    static const char * GetPropertySql();
    // XP2 declaration 0x2294fc0
    static void AssignProperty(GameCore::Definition::Governor * governor, GameCore::Definition::GovernorPromotionReferenceCollection && promotionCollection);
};

} // namespace xp2::GameCore::Definition
