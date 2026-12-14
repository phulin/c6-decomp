#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class MutuallyExclusiveDistrictDistrictReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<xp2::Type<"GameCore::Definition::MutuallyExclusiveDistrictDistrictReferencePropertyBuilder">> {
public:
    // XP2 declaration 0x2299e70
    static const char * GetPropertySql();
    // XP2 declaration 0x2299ea0
    static void AssignProperty(GameCore::Definition::MutuallyExclusiveDistrict * mutuallyExclusiveDistrict, const GameCore::Definition::District * districtReference);
};

} // namespace GameCore::Definition
