#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class BoostResourceReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<xp2::Type<"GameCore::Definition::BoostResourceReferencePropertyBuilder">> {
public:
    // XP2 declaration 0x22844a0
    static const char * GetPropertySql();
    // XP2 declaration 0x22844b0
    static void AssignProperty(GameCore::Definition::Boost * boost, const GameCore::Definition::Resource * resourceReference);
};

} // namespace GameCore::Definition
