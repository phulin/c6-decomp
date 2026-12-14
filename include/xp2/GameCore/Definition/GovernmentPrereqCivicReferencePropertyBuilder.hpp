#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

class GovernmentPrereqCivicReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<xp2::Type<"GameCore::Definition::GovernmentPrereqCivicReferencePropertyBuilder">> {
public:
    // XP2 declaration 0x2294d70
    static const char * GetPropertySql();
    // XP2 declaration 0x2294d80
    static void AssignProperty(GameCore::Definition::Government * government, const GameCore::Definition::Civic * prereqCivicReference);
};

} // namespace xp2::GameCore::Definition
