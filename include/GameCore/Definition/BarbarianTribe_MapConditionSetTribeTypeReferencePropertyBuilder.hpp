#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class BarbarianTribe_MapConditionSetTribeTypeReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<xp2::Type<"GameCore::Definition::BarbarianTribe_MapConditionSetTribeTypeReferencePropertyBuilder">> {
public:
    // XP2 declaration 0x2283cb0
    static const char * GetPropertySql();
    // XP2 declaration 0x2283ce0
    static void AssignProperty(GameCore::Definition::BarbarianTribe_MapConditionSet * barbarianTribe_MapConditionSet, const GameCore::Definition::BarbarianTribe * tribeTypeReference);
};

} // namespace GameCore::Definition
