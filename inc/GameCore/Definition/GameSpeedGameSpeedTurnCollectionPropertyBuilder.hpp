#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class GameSpeed; }
namespace GameCore::Definition { class GameSpeed_Turn; }

#include "GameCore/Definition/CollectionPropertyBuilder.hpp"
#include "GameCore/Definition/DefinitionReferenceCollection.hpp"
#include "GameCore/Definition/GameSpeed_TurnReferenceCollection.hpp"

namespace GameCore::Definition {

class GameSpeedGameSpeedTurnCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::GameSpeedGameSpeedTurnCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::GameSpeed_Turn> > {
public:
    // XP2 declaration 0x2293e00
    static const char * GetPropertySql();
    // XP2 declaration 0x2293e90
    static void AssignProperty(GameCore::Definition::GameSpeed * gameSpeed, GameCore::Definition::GameSpeed_TurnReferenceCollection && gameSpeedTurnCollection);
};

} // namespace GameCore::Definition
