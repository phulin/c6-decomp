#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

class GameSpeedGameSpeedTurnCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<xp2::Type<"GameCore::Definition::GameSpeedGameSpeedTurnCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::GameSpeed_Turn>">> {
public:
    // XP2 declaration 0x2293e00
    static const char * GetPropertySql();
    // XP2 declaration 0x2293e90
    static void AssignProperty(GameCore::Definition::GameSpeed * gameSpeed, GameCore::Definition::GameSpeed_TurnReferenceCollection && gameSpeedTurnCollection);
};

} // namespace xp2::GameCore::Definition
