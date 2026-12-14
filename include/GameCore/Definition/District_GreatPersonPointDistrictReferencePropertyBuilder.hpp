#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class District_GreatPersonPointDistrictReferencePropertyBuilder : public ScalerPropertyBuilder<District_GreatPersonPointDistrictReferencePropertyBuilder> {
public:
    static const char * GetPropertySql();
    static void AssignProperty(GameCore::Definition::District_GreatPersonPoint * district_GreatPersonPoint, const GameCore::Definition::District * districtReference);
};

} // namespace GameCore::Definition
