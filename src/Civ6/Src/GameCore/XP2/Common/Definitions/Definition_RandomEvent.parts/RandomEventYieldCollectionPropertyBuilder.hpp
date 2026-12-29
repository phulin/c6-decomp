#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Definition { class RandomEvent; }
namespace GameCore::Definition { class RandomEvent_Yield; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"

namespace GameCore::Definition {

class RandomEventYieldCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::RandomEventYieldCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::RandomEvent_Yield> > {
public:
    // XP2 declaration 0x229d620
    static const char * GetPropertySql();
    // XP2 declaration 0x229d6b0
    static void AssignProperty(GameCore::Definition::RandomEvent * randomEvent, GameCore::Definition::RandomEvent_YieldReferenceCollection && yieldCollection);
};

} // namespace GameCore::Definition
