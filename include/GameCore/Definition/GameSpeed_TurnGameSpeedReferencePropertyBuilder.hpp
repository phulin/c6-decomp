#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class GameSpeed_TurnGameSpeedReferencePropertyBuilder : public ScalerPropertyBuilder<GameSpeed_TurnGameSpeedReferencePropertyBuilder> {
public:
    static const char * GetPropertySql();
    static void AssignProperty(GameCore::Definition::GameSpeed_Turn * gameSpeed_Turn, const GameCore::Definition::GameSpeed * gameSpeedReference);
};

} // namespace GameCore::Definition
