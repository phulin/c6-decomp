#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

class District_CitizenYieldChangeYieldReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<xp2::Type<"GameCore::Definition::District_CitizenYieldChangeYieldReferencePropertyBuilder">> {
public:
    // XP2 declaration 0x228fb80
    static const char * GetPropertySql();
    // XP2 declaration 0x228fb90
    static void AssignProperty(GameCore::Definition::District_CitizenYieldChange * district_CitizenYieldChange, const GameCore::Definition::Yield * yieldReference);
};

} // namespace xp2::GameCore::Definition
