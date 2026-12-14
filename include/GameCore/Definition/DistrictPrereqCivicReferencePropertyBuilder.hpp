#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class DistrictPrereqCivicReferencePropertyBuilder : public ScalerPropertyBuilder<DistrictPrereqCivicReferencePropertyBuilder> {
public:
    static const char * GetPropertySql();
    static void AssignProperty(GameCore::Definition::District * district, const GameCore::Definition::Civic * prereqCivicReference);
};

} // namespace GameCore::Definition
