#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

class TechnologyEraReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<xp2::Type<"GameCore::Definition::TechnologyEraReferencePropertyBuilder">> {
public:
    // XP2 declaration 0x2321f90
    static const char * GetPropertySql();
    // XP2 declaration 0x2321fa0
    static void AssignProperty(GameCore::Definition::Technology * technology, const GameCore::Definition::Era * eraReference);
};

} // namespace xp2::GameCore::Definition
