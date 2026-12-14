#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class GreatPersonClassDistrictReferencePropertyBuilder : public ScalerPropertyBuilder<GreatPersonClassDistrictReferencePropertyBuilder> {
public:
    static const char * GetPropertySql();
    static void AssignProperty(GameCore::Definition::GreatPersonClass * greatPersonClass, const GameCore::Definition::District * districtReference);
};

} // namespace GameCore::Definition
