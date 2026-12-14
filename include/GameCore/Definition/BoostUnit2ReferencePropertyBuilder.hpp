#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class BoostUnit2ReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<xp2::Type<"GameCore::Definition::BoostUnit2ReferencePropertyBuilder">> {
public:
    // XP2 declaration 0x2284530
    static const char * GetPropertySql();
    // XP2 declaration 0x2284540
    static void AssignProperty(GameCore::Definition::Boost * boost, const GameCore::Definition::Unit * unit2Reference);
};

} // namespace GameCore::Definition
