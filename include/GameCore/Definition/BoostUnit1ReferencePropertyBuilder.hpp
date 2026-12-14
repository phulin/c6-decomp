#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class BoostUnit1ReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<xp2::Type<"GameCore::Definition::BoostUnit1ReferencePropertyBuilder">> {
public:
    // XP2 declaration 0x2284500
    static const char * GetPropertySql();
    // XP2 declaration 0x2284510
    static void AssignProperty(GameCore::Definition::Boost * boost, const GameCore::Definition::Unit * unit1Reference);
};

} // namespace GameCore::Definition
