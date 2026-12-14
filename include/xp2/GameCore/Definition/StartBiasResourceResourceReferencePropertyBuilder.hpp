#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

class StartBiasResourceResourceReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<xp2::Type<"GameCore::Definition::StartBiasResourceResourceReferencePropertyBuilder">> {
public:
    // XP2 declaration 0x2321000
    static const char * GetPropertySql();
    // XP2 declaration 0x2321010
    static void AssignProperty(GameCore::Definition::StartBiasResource * startBiasResource, const GameCore::Definition::Resource * resourceReference);
};

} // namespace xp2::GameCore::Definition
