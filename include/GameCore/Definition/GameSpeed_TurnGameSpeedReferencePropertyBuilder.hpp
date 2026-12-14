#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class GameSpeed_TurnGameSpeedReferencePropertyBuilder : public ScalerPropertyBuilder<GameSpeed_TurnGameSpeedReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2294520
    static const char * GetPropertySql();
    // XP2 declaration 0x22945a0
    static void AssignProperty(GameCore::Definition::GameSpeed_Turn * gameSpeed_Turn, const GameCore::Definition::GameSpeed * gameSpeedReference);
};

} // namespace GameCore::Definition
