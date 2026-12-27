#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class BehaviorTree; }
namespace GameCore::Definition { class TriggeredBehaviorTree; }

#include "GameCore/Definition/CollectionPropertyBuilder.hpp"
#include "GameCore/Definition/DefinitionReferenceCollection.hpp"
#include "GameCore/Definition/TriggeredBehaviorTreeReferenceCollection.hpp"

namespace GameCore::Definition {

class BehaviorTreeTriggerCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::BehaviorTreeTriggerCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::TriggeredBehaviorTree> > {
public:
    // XP2 declaration 0x2283d00
    static const char * GetPropertySql();
    // XP2 declaration 0x2283d70
    static void AssignProperty(GameCore::Definition::BehaviorTree * behaviorTree, GameCore::Definition::TriggeredBehaviorTreeReferenceCollection && triggerCollection);
};

} // namespace GameCore::Definition
