#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class StartEraEraReferencePropertyBuilder : public ScalerPropertyBuilder<StartEraEraReferencePropertyBuilder> {
public:
    // XP2 declaration 0x23210c0
    static const char * GetPropertySql();
    // XP2 declaration 0x23210d0
    static void AssignProperty(GameCore::Definition::StartEra * startEra, const GameCore::Definition::Era * eraReference);
};

} // namespace GameCore::Definition
