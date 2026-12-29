#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Definition { class Era; }
namespace GameCore::Definition { class HeroClass; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"

namespace GameCore::Definition {

class HeroClassDiscoveryMinEraReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::HeroClassDiscoveryMinEraReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2296a40
    static const char * GetPropertySql();
    // XP2 declaration 0x2296a80
    static void AssignProperty(GameCore::Definition::HeroClass * heroClass, const GameCore::Definition::Era * discoveryMinEraReference);
};

} // namespace GameCore::Definition
