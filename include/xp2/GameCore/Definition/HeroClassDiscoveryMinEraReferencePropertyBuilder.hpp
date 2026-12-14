#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

class HeroClassDiscoveryMinEraReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<xp2::Type<"GameCore::Definition::HeroClassDiscoveryMinEraReferencePropertyBuilder">> {
public:
    // XP2 declaration 0x2296a40
    static const char * GetPropertySql();
    // XP2 declaration 0x2296a80
    static void AssignProperty(GameCore::Definition::HeroClass * heroClass, const GameCore::Definition::Era * discoveryMinEraReference);
};

} // namespace xp2::GameCore::Definition
