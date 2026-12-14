#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace GameCore::Definition {

class GovernmentTierGovernmentsOfTierPropertyBuilder : public CollectionPropertyBuilder<GovernmentTierGovernmentsOfTierPropertyBuilder, GovernmentReferenceCollection> {
public:
    // XP2 declaration 0x2294dd0
    static const char * GetPropertySql();
    // XP2 declaration 0x2294e00
    static void AssignProperty(GameCore::Definition::GovernmentTier * governmentTier, GameCore::Definition::GovernmentReferenceCollection && governmentsOfTier);
};

} // namespace GameCore::Definition
