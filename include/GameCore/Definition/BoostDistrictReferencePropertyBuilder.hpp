#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class BoostDistrictReferencePropertyBuilder : public ScalerPropertyBuilder<BoostDistrictReferencePropertyBuilder> {
public:
    // XP2 declaration 0x22843b0
    static const char * GetPropertySql();
    // XP2 declaration 0x22843c0
    static void AssignProperty(GameCore::Definition::Boost * boost, const GameCore::Definition::District * districtReference);
};

} // namespace GameCore::Definition
