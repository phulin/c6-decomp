#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class DiplomaticState; }
namespace GameCore::Definition { class DiplomaticTrigger; }

#include "GameCore/Definition/CollectionPropertyBuilder.hpp"
#include "GameCore/Definition/DefinitionReferenceCollection.hpp"
#include "GameCore/Definition/DiplomaticStateReferenceCollection.hpp"

namespace GameCore::Definition {

class DiplomaticTriggerRequiredStateCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::DiplomaticTriggerRequiredStateCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::DiplomaticState> > {
public:
    // XP2 declaration 0x228ca40
    static const char * GetPropertySql();
    // XP2 declaration 0x228ca80
    static void AssignProperty(GameCore::Definition::DiplomaticTrigger * diplomaticTrigger, GameCore::Definition::DiplomaticStateReferenceCollection && requiredStateCollection);
};

} // namespace GameCore::Definition
