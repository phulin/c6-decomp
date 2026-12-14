#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

class BoostBuildingReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<xp2::Type<"GameCore::Definition::BoostBuildingReferencePropertyBuilder">> {
public:
    // XP2 declaration 0x2284350
    static const char * GetPropertySql();
    // XP2 declaration 0x2284360
    static void AssignProperty(GameCore::Definition::Boost * boost, const GameCore::Definition::Building * buildingReference);
};

} // namespace xp2::GameCore::Definition
