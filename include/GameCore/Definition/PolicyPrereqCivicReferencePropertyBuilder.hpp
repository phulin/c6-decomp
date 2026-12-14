#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class PolicyPrereqCivicReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<xp2::Type<"GameCore::Definition::PolicyPrereqCivicReferencePropertyBuilder">> {
public:
    // XP2 declaration 0x229aac0
    static const char * GetPropertySql();
    // XP2 declaration 0x229aad0
    static void AssignProperty(GameCore::Definition::Policy * policy, const GameCore::Definition::Civic * prereqCivicReference);
};

} // namespace GameCore::Definition
