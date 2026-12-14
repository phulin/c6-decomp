#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class District_CitizenGreatPersonPointGreatPersonClassReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<xp2::Type<"GameCore::Definition::District_CitizenGreatPersonPointGreatPersonClassReferencePropertyBuilder">> {
public:
    // XP2 declaration 0x228fb00
    static const char * GetPropertySql();
    // XP2 declaration 0x228fb10
    static void AssignProperty(GameCore::Definition::District_CitizenGreatPersonPoint * district_CitizenGreatPersonPoint, const GameCore::Definition::GreatPersonClass * greatPersonClassReference);
};

} // namespace GameCore::Definition
