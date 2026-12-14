#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

class GameSpeed_TurnGameSpeedReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<xp2::Type<"GameCore::Definition::GameSpeed_TurnGameSpeedReferencePropertyBuilder">> {
public:
    // XP2 declaration 0x2294520
    static const char * GetPropertySql();
    // XP2 declaration 0x22945a0
    static void AssignProperty(GameCore::Definition::GameSpeed_Turn * gameSpeed_Turn, const GameCore::Definition::GameSpeed * gameSpeedReference);
};

} // namespace xp2::GameCore::Definition
