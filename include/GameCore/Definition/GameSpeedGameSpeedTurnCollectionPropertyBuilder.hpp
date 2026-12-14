#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace GameCore::Definition {

class GameSpeedGameSpeedTurnCollectionPropertyBuilder : public CollectionPropertyBuilder<GameSpeedGameSpeedTurnCollectionPropertyBuilder, GameSpeed_TurnReferenceCollection> {
public:
    // XP2 declaration 0x2293e00
    static const char * GetPropertySql();
    // XP2 declaration 0x2293e90
    static void AssignProperty(GameCore::Definition::GameSpeed * gameSpeed, GameCore::Definition::GameSpeed_TurnReferenceCollection && gameSpeedTurnCollection);
};

} // namespace GameCore::Definition
