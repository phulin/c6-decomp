#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Definition { class BarbarianTribe_MapCondition; }
namespace GameCore::Definition { class BarbarianTribe_MapConditionSet; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"

namespace GameCore::Definition {

class BarbarianTribe_MapConditionMapConditionSetTypeReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::BarbarianTribe_MapConditionMapConditionSetTypeReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2283bf0
    static const char * GetPropertySql();
    // XP2 declaration 0x2283c80
    static void AssignProperty(GameCore::Definition::BarbarianTribe_MapCondition * barbarianTribe_MapCondition, const GameCore::Definition::BarbarianTribe_MapConditionSet * mapConditionSetTypeReference);
};

} // namespace GameCore::Definition
