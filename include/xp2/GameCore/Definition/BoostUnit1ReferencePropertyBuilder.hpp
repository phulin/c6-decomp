#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

class BoostUnit1ReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<xp2::Type<"GameCore::Definition::BoostUnit1ReferencePropertyBuilder">> {
public:
    // XP2 declaration 0x2284500
    static const char * GetPropertySql();
    // XP2 declaration 0x2284510
    static void AssignProperty(GameCore::Definition::Boost * boost, const GameCore::Definition::Unit * unit1Reference);
};

} // namespace xp2::GameCore::Definition
