#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class HeroClassDiscoveryMinEraReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<xp2::Type<"GameCore::Definition::HeroClassDiscoveryMinEraReferencePropertyBuilder">> {
public:
    // XP2 declaration 0x2296a40
    static const char * GetPropertySql();
    // XP2 declaration 0x2296a80
    static void AssignProperty(GameCore::Definition::HeroClass * heroClass, const GameCore::Definition::Era * discoveryMinEraReference);
};

} // namespace GameCore::Definition
