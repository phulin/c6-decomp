#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

class District_GreatPersonPointDistrictReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<xp2::Type<"GameCore::Definition::District_GreatPersonPointDistrictReferencePropertyBuilder">> {
public:
    // XP2 declaration 0x228fbb0
    static const char * GetPropertySql();
    // XP2 declaration 0x228fbe0
    static void AssignProperty(GameCore::Definition::District_GreatPersonPoint * district_GreatPersonPoint, const GameCore::Definition::District * districtReference);
};

} // namespace xp2::GameCore::Definition
