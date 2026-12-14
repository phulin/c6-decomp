#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

class BoostBoostReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<xp2::Type<"GameCore::Definition::BoostBoostReferencePropertyBuilder">> {
public:
    // XP2 declaration 0x22842c0
    static const char * GetPropertySql();
    // XP2 declaration 0x2284320
    static void AssignProperty(GameCore::Definition::Boost * boost, const GameCore::Definition::BoostName * boostReference);
};

} // namespace xp2::GameCore::Definition
