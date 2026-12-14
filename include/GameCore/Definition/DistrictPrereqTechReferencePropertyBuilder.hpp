#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class DistrictPrereqTechReferencePropertyBuilder : public ScalerPropertyBuilder<DistrictPrereqTechReferencePropertyBuilder> {
public:
    static const char * GetPropertySql();
    static void AssignProperty(GameCore::Definition::District * district, const GameCore::Definition::Technology * prereqTechReference);
};

} // namespace GameCore::Definition
