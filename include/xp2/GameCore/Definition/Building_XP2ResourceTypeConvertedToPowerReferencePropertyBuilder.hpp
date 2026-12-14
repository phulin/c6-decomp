#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

class Building_XP2ResourceTypeConvertedToPowerReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<xp2::Type<"GameCore::Definition::Building_XP2ResourceTypeConvertedToPowerReferencePropertyBuilder">> {
public:
    // XP2 declaration 0x2287ba0
    static const char * GetPropertySql();
    // XP2 declaration 0x2287bb0
    static void AssignProperty(GameCore::Definition::Building_XP2 * building_XP2, const GameCore::Definition::Resource * resourceTypeConvertedToPowerReference);
};

} // namespace xp2::GameCore::Definition
