#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Definition { class RandomEvent; }
namespace GameCore::Definition { class RandomEvent_Damage; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"

namespace GameCore::Definition {

class RandomEventDamageCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::RandomEventDamageCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::RandomEvent_Damage> > {
public:
    // XP2 declaration 0x229c7c0
    static const char * GetPropertySql();
    // XP2 declaration 0x229c880
    static void AssignProperty(GameCore::Definition::RandomEvent * randomEvent, GameCore::Definition::RandomEvent_DamageReferenceCollection && damageCollection);
};

} // namespace GameCore::Definition
