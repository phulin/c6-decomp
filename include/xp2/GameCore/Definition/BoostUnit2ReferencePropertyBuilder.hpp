#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

class BoostUnit2ReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<xp2::Type<"GameCore::Definition::BoostUnit2ReferencePropertyBuilder">> {
public:
    // XP2 declaration 0x2284530
    static const char * GetPropertySql();
    // XP2 declaration 0x2284540
    static void AssignProperty(GameCore::Definition::Boost * boost, const GameCore::Definition::Unit * unit2Reference);
};

} // namespace xp2::GameCore::Definition
