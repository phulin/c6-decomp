#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace GameCore::Definition {

class GameSpeedGameSpeedScalingCollectionPropertyBuilder : public CollectionPropertyBuilder<GameSpeedGameSpeedScalingCollectionPropertyBuilder, GameSpeed_ScalingReferenceCollection> {
public:
    static const char * GetPropertySql();
    static void AssignProperty(GameCore::Definition::GameSpeed * gameSpeed, GameCore::Definition::GameSpeed_ScalingReferenceCollection && gameSpeedScalingCollection);
};

} // namespace GameCore::Definition
