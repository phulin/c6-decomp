#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class BarbarianTribe_MapConditionMapConditionSetTypeReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<xp2::Type<"GameCore::Definition::BarbarianTribe_MapConditionMapConditionSetTypeReferencePropertyBuilder">> {
public:
    // XP2 declaration 0x2283bf0
    static const char * GetPropertySql();
    // XP2 declaration 0x2283c80
    static void AssignProperty(GameCore::Definition::BarbarianTribe_MapCondition * barbarianTribe_MapCondition, const GameCore::Definition::BarbarianTribe_MapConditionSet * mapConditionSetTypeReference);
};

} // namespace GameCore::Definition
