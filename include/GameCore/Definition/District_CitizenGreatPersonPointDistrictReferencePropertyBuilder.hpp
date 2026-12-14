#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class District_CitizenGreatPersonPointDistrictReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<xp2::Type<"GameCore::Definition::District_CitizenGreatPersonPointDistrictReferencePropertyBuilder">> {
public:
    // XP2 declaration 0x228fab0
    static const char * GetPropertySql();
    // XP2 declaration 0x228fae0
    static void AssignProperty(GameCore::Definition::District_CitizenGreatPersonPoint * district_CitizenGreatPersonPoint, const GameCore::Definition::District * districtReference);
};

} // namespace GameCore::Definition
