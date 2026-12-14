#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace GameCore::Definition {

class GovernorPromotionGovernorCollectionPropertyBuilder : public CollectionPropertyBuilder<GovernorPromotionGovernorCollectionPropertyBuilder, GovernorReferenceCollection> {
public:
    // XP2 declaration 0x2295630
    static const char * GetPropertySql();
    // XP2 declaration 0x22956e0
    static void AssignProperty(GameCore::Definition::GovernorPromotion * governorPromotion, GameCore::Definition::GovernorReferenceCollection && governorCollection);
};

} // namespace GameCore::Definition
