#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Definition { class District; }
namespace GameCore::Definition { class District_CitizenGreatPersonPoint; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"

namespace GameCore::Definition {

class District_CitizenGreatPersonPointDistrictReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::District_CitizenGreatPersonPointDistrictReferencePropertyBuilder> {
public:
    // XP2 declaration 0x228fab0
    static const char * GetPropertySql();
    // XP2 declaration 0x228fae0
    static void AssignProperty(GameCore::Definition::District_CitizenGreatPersonPoint * district_CitizenGreatPersonPoint, const GameCore::Definition::District * districtReference);
};

} // namespace GameCore::Definition
