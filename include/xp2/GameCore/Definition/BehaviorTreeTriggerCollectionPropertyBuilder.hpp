#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

class BehaviorTreeTriggerCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<xp2::Type<"GameCore::Definition::BehaviorTreeTriggerCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::TriggeredBehaviorTree>">> {
public:
    // XP2 declaration 0x2283d00
    static const char * GetPropertySql();
    // XP2 declaration 0x2283d70
    static void AssignProperty(GameCore::Definition::BehaviorTree * behaviorTree, GameCore::Definition::TriggeredBehaviorTreeReferenceCollection && triggerCollection);
};

} // namespace xp2::GameCore::Definition
