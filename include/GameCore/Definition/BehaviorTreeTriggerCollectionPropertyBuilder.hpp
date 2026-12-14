#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace GameCore::Definition {

class BehaviorTreeTriggerCollectionPropertyBuilder : public CollectionPropertyBuilder<BehaviorTreeTriggerCollectionPropertyBuilder, TriggeredBehaviorTreeReferenceCollection> {
public:
    static const char * GetPropertySql();
    static void AssignProperty(GameCore::Definition::BehaviorTree * behaviorTree, GameCore::Definition::TriggeredBehaviorTreeReferenceCollection && triggerCollection);
};

} // namespace GameCore::Definition
