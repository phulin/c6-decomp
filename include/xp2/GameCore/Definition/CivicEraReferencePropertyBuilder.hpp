#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

class CivicEraReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<xp2::Type<"GameCore::Definition::CivicEraReferencePropertyBuilder">> {
public:
    // XP2 declaration 0x2288410
    static const char * GetPropertySql();
    // XP2 declaration 0x2288420
    static void AssignProperty(GameCore::Definition::Civic * civic, const GameCore::Definition::Era * eraReference);
};

} // namespace xp2::GameCore::Definition
