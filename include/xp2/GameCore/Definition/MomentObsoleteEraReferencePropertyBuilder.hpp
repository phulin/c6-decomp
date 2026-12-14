#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

class MomentObsoleteEraReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<xp2::Type<"GameCore::Definition::MomentObsoleteEraReferencePropertyBuilder">> {
public:
    // XP2 declaration 0x2299dc0
    static const char * GetPropertySql();
    // XP2 declaration 0x2299dd0
    static void AssignProperty(GameCore::Definition::Moment * moment, const GameCore::Definition::Era * obsoleteEraReference);
};

} // namespace xp2::GameCore::Definition
