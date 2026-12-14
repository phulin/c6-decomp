#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

class BoostGovernmentTierReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<xp2::Type<"GameCore::Definition::BoostGovernmentTierReferencePropertyBuilder">> {
public:
    // XP2 declaration 0x22843e0
    static const char * GetPropertySql();
    // XP2 declaration 0x2284440
    static void AssignProperty(GameCore::Definition::Boost * boost, const GameCore::Definition::GovernmentTier * governmentTierReference);
};

} // namespace xp2::GameCore::Definition
