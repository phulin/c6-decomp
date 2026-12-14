#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

class BoostBoostingCivicReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<xp2::Type<"GameCore::Definition::BoostBoostingCivicReferencePropertyBuilder">> {
public:
    // XP2 declaration 0x2284230
    static const char * GetPropertySql();
    // XP2 declaration 0x2284270
    static void AssignProperty(GameCore::Definition::Boost * boost, const GameCore::Definition::Civic * boostingCivicReference);
};

} // namespace xp2::GameCore::Definition
