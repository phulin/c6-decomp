#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Definition { class District; }
namespace GameCore::Definition { class MutuallyExclusiveDistrict; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"

namespace GameCore::Definition {

class MutuallyExclusiveDistrictDistrictReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::MutuallyExclusiveDistrictDistrictReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2299e70
    static const char * GetPropertySql();
    // XP2 declaration 0x2299ea0
    static void AssignProperty(GameCore::Definition::MutuallyExclusiveDistrict * mutuallyExclusiveDistrict, const GameCore::Definition::District * districtReference);
};

} // namespace GameCore::Definition
