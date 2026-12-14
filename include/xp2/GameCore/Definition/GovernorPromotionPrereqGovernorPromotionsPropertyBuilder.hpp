#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

class GovernorPromotionPrereqGovernorPromotionsPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<xp2::Type<"GameCore::Definition::GovernorPromotionPrereqGovernorPromotionsPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::GovernorPromotion>">> {
public:
    // XP2 declaration 0x22959c0
    static const char * GetPropertySql();
    // XP2 declaration 0x22959d0
    static void AssignProperty(GameCore::Definition::GovernorPromotion * governorPromotion, GameCore::Definition::GovernorPromotionReferenceCollection && prereqGovernorPromotions);
};

} // namespace xp2::GameCore::Definition
