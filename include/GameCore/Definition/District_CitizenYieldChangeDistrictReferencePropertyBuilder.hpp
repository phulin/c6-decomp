#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class District_CitizenYieldChangeDistrictReferencePropertyBuilder : public ScalerPropertyBuilder<District_CitizenYieldChangeDistrictReferencePropertyBuilder> {
public:
    static const char * GetPropertySql();
    static void AssignProperty(GameCore::Definition::District_CitizenYieldChange * district_CitizenYieldChange, const GameCore::Definition::District * districtReference);
};

} // namespace GameCore::Definition
