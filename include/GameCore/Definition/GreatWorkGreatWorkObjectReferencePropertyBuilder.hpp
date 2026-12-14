#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class GreatWorkGreatWorkObjectReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<xp2::Type<"GameCore::Definition::GreatWorkGreatWorkObjectReferencePropertyBuilder">> {
public:
    // XP2 declaration 0x22964d0
    static const char * GetPropertySql();
    // XP2 declaration 0x22964e0
    static void AssignProperty(GameCore::Definition::GreatWork * greatWork, const GameCore::Definition::GreatWorkObjectType * greatWorkObjectReference);
};

} // namespace GameCore::Definition
