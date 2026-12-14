#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

class MomentMinimumGameEraReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<xp2::Type<"GameCore::Definition::MomentMinimumGameEraReferencePropertyBuilder">> {
public:
    // XP2 declaration 0x2299d90
    static const char * GetPropertySql();
    // XP2 declaration 0x2299da0
    static void AssignProperty(GameCore::Definition::Moment * moment, const GameCore::Definition::Era * minimumGameEraReference);
};

} // namespace xp2::GameCore::Definition
