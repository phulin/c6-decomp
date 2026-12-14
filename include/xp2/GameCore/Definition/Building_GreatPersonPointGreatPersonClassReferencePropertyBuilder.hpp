#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

class Building_GreatPersonPointGreatPersonClassReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<xp2::Type<"GameCore::Definition::Building_GreatPersonPointGreatPersonClassReferencePropertyBuilder">> {
public:
    // XP2 declaration 0x2287620
    static const char * GetPropertySql();
    // XP2 declaration 0x2287680
    static void AssignProperty(GameCore::Definition::Building_GreatPersonPoint * building_GreatPersonPoint, const GameCore::Definition::GreatPersonClass * greatPersonClassReference);
};

} // namespace xp2::GameCore::Definition
