#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace GameCore::Definition {

class BehaviorTreeTriggerCollectionPropertyBuilder : public CollectionPropertyBuilder<BehaviorTreeTriggerCollectionPropertyBuilder, TriggeredBehaviorTreeReferenceCollection> {
public:
    // XP2 declaration 0x2283d00
    static const char * GetPropertySql();
    // XP2 declaration 0x2283d70
    static void AssignProperty(GameCore::Definition::BehaviorTree * behaviorTree, GameCore::Definition::TriggeredBehaviorTreeReferenceCollection && triggerCollection);
};

} // namespace GameCore::Definition
