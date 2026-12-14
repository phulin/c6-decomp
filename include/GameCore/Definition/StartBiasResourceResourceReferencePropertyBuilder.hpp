#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class StartBiasResourceResourceReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<xp2::Type<"GameCore::Definition::StartBiasResourceResourceReferencePropertyBuilder">> {
public:
    // XP2 declaration 0x2321000
    static const char * GetPropertySql();
    // XP2 declaration 0x2321010
    static void AssignProperty(GameCore::Definition::StartBiasResource * startBiasResource, const GameCore::Definition::Resource * resourceReference);
};

} // namespace GameCore::Definition
