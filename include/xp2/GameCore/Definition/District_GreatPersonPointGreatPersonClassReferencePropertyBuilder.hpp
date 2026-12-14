#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

class District_GreatPersonPointGreatPersonClassReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<xp2::Type<"GameCore::Definition::District_GreatPersonPointGreatPersonClassReferencePropertyBuilder">> {
public:
    // XP2 declaration 0x228fc00
    static const char * GetPropertySql();
    // XP2 declaration 0x228fc10
    static void AssignProperty(GameCore::Definition::District_GreatPersonPoint * district_GreatPersonPoint, const GameCore::Definition::GreatPersonClass * greatPersonClassReference);
};

} // namespace xp2::GameCore::Definition
