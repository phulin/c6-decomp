#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Definition { class GameSpeed_Duration; }
namespace GameCore::Definition { class GameSpeed_Scaling; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"

namespace GameCore::Definition {

class GameSpeed_ScalingGameSpeedDurationCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::GameSpeed_ScalingGameSpeedDurationCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::GameSpeed_Duration> > {
public:
    // XP2 declaration 0x2294180
    static const char * GetPropertySql();
    // XP2 declaration 0x2294230
    static void AssignProperty(GameCore::Definition::GameSpeed_Scaling * gameSpeed_Scaling, GameCore::Definition::GameSpeed_DurationReferenceCollection && gameSpeedDurationCollection);
};

} // namespace GameCore::Definition
