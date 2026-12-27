#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class District; }
namespace GameCore::Definition { class District_GreatPersonPoint; }

#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class District_GreatPersonPointDistrictReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::District_GreatPersonPointDistrictReferencePropertyBuilder> {
public:
    // XP2 declaration 0x228fbb0
    static const char * GetPropertySql();
    // XP2 declaration 0x228fbe0
    static void AssignProperty(GameCore::Definition::District_GreatPersonPoint * district_GreatPersonPoint, const GameCore::Definition::District * districtReference);
};

} // namespace GameCore::Definition
