#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class RandomEvent; }
namespace GameCore::Definition { class RandomEvent_Damage; }

#include "GameCore/Definition/CollectionPropertyBuilder.hpp"
#include "GameCore/Definition/DefinitionReferenceCollection.hpp"
#include "GameCore/Definition/RandomEvent_DamageReferenceCollection.hpp"

namespace GameCore::Definition {

class RandomEventDamageCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::RandomEventDamageCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::RandomEvent_Damage> > {
public:
    // XP2 declaration 0x229c7c0
    static const char * GetPropertySql();
    // XP2 declaration 0x229c880
    static void AssignProperty(GameCore::Definition::RandomEvent * randomEvent, GameCore::Definition::RandomEvent_DamageReferenceCollection && damageCollection);
};

} // namespace GameCore::Definition
