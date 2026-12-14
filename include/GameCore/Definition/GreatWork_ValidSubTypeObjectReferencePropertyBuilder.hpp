#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class GreatWork_ValidSubTypeObjectReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<xp2::Type<"GameCore::Definition::GreatWork_ValidSubTypeObjectReferencePropertyBuilder">> {
public:
    // XP2 declaration 0x2296900
    static const char * GetPropertySql();
    // XP2 declaration 0x2296940
    static void AssignProperty(GameCore::Definition::GreatWork_ValidSubType * greatWork_ValidSubType, const GameCore::Definition::GreatWorkObjectType * objectReference);
};

} // namespace GameCore::Definition
