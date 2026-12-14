#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace GameCore::Definition {

class GovernorPromotionGovernorCollectionPropertyBuilder : public CollectionPropertyBuilder<GovernorPromotionGovernorCollectionPropertyBuilder, GovernorReferenceCollection> {
public:
    static const char * GetPropertySql();
    static void AssignProperty(GameCore::Definition::GovernorPromotion * governorPromotion, GameCore::Definition::GovernorReferenceCollection && governorCollection);
};

} // namespace GameCore::Definition
