#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

class GreatPersonClassDistrictReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<xp2::Type<"GameCore::Definition::GreatPersonClassDistrictReferencePropertyBuilder">> {
public:
    // XP2 declaration 0x2295b40
    static const char * GetPropertySql();
    // XP2 declaration 0x2295b70
    static void AssignProperty(GameCore::Definition::GreatPersonClass * greatPersonClass, const GameCore::Definition::District * districtReference);
};

} // namespace xp2::GameCore::Definition
