#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

class Unit_XP2ResourceReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<xp2::Type<"GameCore::Definition::Unit_XP2ResourceReferencePropertyBuilder">> {
public:
    // XP2 declaration 0x23257d0
    static const char * GetPropertySql();
    // XP2 declaration 0x23257f0
    static void AssignProperty(GameCore::Definition::Unit_XP2 * unit_XP2, const GameCore::Definition::Resource * resourceReference);
};

} // namespace xp2::GameCore::Definition
