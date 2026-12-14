#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class MutuallyExclusiveDistrictMutuallyExclusiveDistrictReferencePropertyBuilder : public ScalerPropertyBuilder<MutuallyExclusiveDistrictMutuallyExclusiveDistrictReferencePropertyBuilder> {
public:
    static const char * GetPropertySql();
    static void AssignProperty(GameCore::Definition::MutuallyExclusiveDistrict * mutuallyExclusiveDistrict, const GameCore::Definition::District * mutuallyExclusiveDistrictReference);
};

} // namespace GameCore::Definition
