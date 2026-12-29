#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Definition { class GameSpeed; }
namespace GameCore::Definition { class GameSpeed_Turn; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"

namespace GameCore::Definition {

class GameSpeed_TurnGameSpeedReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::GameSpeed_TurnGameSpeedReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2294520
    static const char * GetPropertySql();
    // XP2 declaration 0x22945a0
    static void AssignProperty(GameCore::Definition::GameSpeed_Turn * gameSpeed_Turn, const GameCore::Definition::GameSpeed * gameSpeedReference);
};

} // namespace GameCore::Definition
