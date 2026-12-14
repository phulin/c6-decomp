#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

class DistrictPrereqCivicReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<xp2::Type<"GameCore::Definition::DistrictPrereqCivicReferencePropertyBuilder">> {
public:
    // XP2 declaration 0x228ee20
    static const char * GetPropertySql();
    // XP2 declaration 0x228ee30
    static void AssignProperty(GameCore::Definition::District * district, const GameCore::Definition::Civic * prereqCivicReference);
};

} // namespace xp2::GameCore::Definition
