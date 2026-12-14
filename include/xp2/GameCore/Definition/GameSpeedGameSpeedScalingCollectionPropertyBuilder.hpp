#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

class GameSpeedGameSpeedScalingCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<xp2::Type<"GameCore::Definition::GameSpeedGameSpeedScalingCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::GameSpeed_Scaling>">> {
public:
    // XP2 declaration 0x2293a50
    static const char * GetPropertySql();
    // XP2 declaration 0x2293b10
    static void AssignProperty(GameCore::Definition::GameSpeed * gameSpeed, GameCore::Definition::GameSpeed_ScalingReferenceCollection && gameSpeedScalingCollection);
};

} // namespace xp2::GameCore::Definition
