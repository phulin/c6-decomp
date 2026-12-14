#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

class BoostTechnologyReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<xp2::Type<"GameCore::Definition::BoostTechnologyReferencePropertyBuilder">> {
public:
    // XP2 declaration 0x22844d0
    static const char * GetPropertySql();
    // XP2 declaration 0x22844e0
    static void AssignProperty(GameCore::Definition::Boost * boost, const GameCore::Definition::Technology * technologyReference);
};

} // namespace xp2::GameCore::Definition
