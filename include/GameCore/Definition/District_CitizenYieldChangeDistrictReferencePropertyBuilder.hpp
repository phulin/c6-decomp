#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class District_CitizenYieldChangeDistrictReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<xp2::Type<"GameCore::Definition::District_CitizenYieldChangeDistrictReferencePropertyBuilder">> {
public:
    // XP2 declaration 0x228fb30
    static const char * GetPropertySql();
    // XP2 declaration 0x228fb60
    static void AssignProperty(GameCore::Definition::District_CitizenYieldChange * district_CitizenYieldChange, const GameCore::Definition::District * districtReference);
};

} // namespace GameCore::Definition
