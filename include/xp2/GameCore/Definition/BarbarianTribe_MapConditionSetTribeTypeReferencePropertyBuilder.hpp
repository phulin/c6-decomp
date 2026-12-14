#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

class BarbarianTribe_MapConditionSetTribeTypeReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<xp2::Type<"GameCore::Definition::BarbarianTribe_MapConditionSetTribeTypeReferencePropertyBuilder">> {
public:
    // XP2 declaration 0x2283cb0
    static const char * GetPropertySql();
    // XP2 declaration 0x2283ce0
    static void AssignProperty(GameCore::Definition::BarbarianTribe_MapConditionSet * barbarianTribe_MapConditionSet, const GameCore::Definition::BarbarianTribe * tribeTypeReference);
};

} // namespace xp2::GameCore::Definition
