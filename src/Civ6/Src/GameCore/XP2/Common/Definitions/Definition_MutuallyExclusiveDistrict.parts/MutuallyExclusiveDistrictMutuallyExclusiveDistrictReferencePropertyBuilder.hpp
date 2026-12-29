#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Definition { class District; }
namespace GameCore::Definition { class MutuallyExclusiveDistrict; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"

namespace GameCore::Definition {

class MutuallyExclusiveDistrictMutuallyExclusiveDistrictReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::MutuallyExclusiveDistrictMutuallyExclusiveDistrictReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2299ec0
    static const char * GetPropertySql();
    // XP2 declaration 0x2299ed0
    static void AssignProperty(GameCore::Definition::MutuallyExclusiveDistrict * mutuallyExclusiveDistrict, const GameCore::Definition::District * mutuallyExclusiveDistrictReference);
};

} // namespace GameCore::Definition
