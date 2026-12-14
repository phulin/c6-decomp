#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

class Policy_XP1MinimumGameEraReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<xp2::Type<"GameCore::Definition::Policy_XP1MinimumGameEraReferencePropertyBuilder">> {
public:
    // XP2 declaration 0x229abb0
    static const char * GetPropertySql();
    // XP2 declaration 0x229abc0
    static void AssignProperty(GameCore::Definition::Policy_XP1 * policy_XP1, const GameCore::Definition::Era * minimumGameEraReference);
};

} // namespace xp2::GameCore::Definition
