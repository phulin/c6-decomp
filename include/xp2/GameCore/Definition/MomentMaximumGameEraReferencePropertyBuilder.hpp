#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

class MomentMaximumGameEraReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<xp2::Type<"GameCore::Definition::MomentMaximumGameEraReferencePropertyBuilder">> {
public:
    // XP2 declaration 0x2299d60
    static const char * GetPropertySql();
    // XP2 declaration 0x2299d70
    static void AssignProperty(GameCore::Definition::Moment * moment, const GameCore::Definition::Era * maximumGameEraReference);
};

} // namespace xp2::GameCore::Definition
