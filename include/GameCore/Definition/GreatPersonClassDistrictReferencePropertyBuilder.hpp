#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class GreatPersonClassDistrictReferencePropertyBuilder : public ScalerPropertyBuilder<GreatPersonClassDistrictReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2295b40
    static const char * GetPropertySql();
    // XP2 declaration 0x2295b70
    static void AssignProperty(GameCore::Definition::GreatPersonClass * greatPersonClass, const GameCore::Definition::District * districtReference);
};

} // namespace GameCore::Definition
