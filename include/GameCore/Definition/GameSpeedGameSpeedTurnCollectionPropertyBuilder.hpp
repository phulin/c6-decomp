#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace GameCore::Definition {

class GameSpeedGameSpeedTurnCollectionPropertyBuilder : public CollectionPropertyBuilder<GameSpeedGameSpeedTurnCollectionPropertyBuilder, GameSpeed_TurnReferenceCollection> {
public:
    static const char * GetPropertySql();
    static void AssignProperty(GameCore::Definition::GameSpeed * gameSpeed, GameCore::Definition::GameSpeed_TurnReferenceCollection && gameSpeedTurnCollection);
};

} // namespace GameCore::Definition
