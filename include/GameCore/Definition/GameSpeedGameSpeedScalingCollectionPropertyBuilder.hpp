#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace GameCore::Definition {

class GameSpeedGameSpeedScalingCollectionPropertyBuilder : public CollectionPropertyBuilder<GameSpeedGameSpeedScalingCollectionPropertyBuilder, GameSpeed_ScalingReferenceCollection> {
public:
    // XP2 declaration 0x2293a50
    static const char * GetPropertySql();
    // XP2 declaration 0x2293b10
    static void AssignProperty(GameCore::Definition::GameSpeed * gameSpeed, GameCore::Definition::GameSpeed_ScalingReferenceCollection && gameSpeedScalingCollection);
};

} // namespace GameCore::Definition
