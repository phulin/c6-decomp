#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Definition { class GameSpeed; }
namespace GameCore::Definition { class GameSpeed_Scaling; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"

namespace GameCore::Definition {

class GameSpeedGameSpeedScalingCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::GameSpeedGameSpeedScalingCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::GameSpeed_Scaling> > {
public:
    // XP2 declaration 0x2293a50
    static const char * GetPropertySql();
    // XP2 declaration 0x2293b10
    static void AssignProperty(GameCore::Definition::GameSpeed * gameSpeed, GameCore::Definition::GameSpeed_ScalingReferenceCollection && gameSpeedScalingCollection);
};

} // namespace GameCore::Definition
