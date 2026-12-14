#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

class GameSpeed_ScalingGameSpeedDurationCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<xp2::Type<"GameCore::Definition::GameSpeed_ScalingGameSpeedDurationCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::GameSpeed_Duration>">> {
public:
    // XP2 declaration 0x2294180
    static const char * GetPropertySql();
    // XP2 declaration 0x2294230
    static void AssignProperty(GameCore::Definition::GameSpeed_Scaling * gameSpeed_Scaling, GameCore::Definition::GameSpeed_DurationReferenceCollection && gameSpeedDurationCollection);
};

} // namespace xp2::GameCore::Definition
