#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class TriggeredBehaviorTreeEventReferencePropertyBuilder : public ScalerPropertyBuilder<TriggeredBehaviorTreeEventReferencePropertyBuilder> {
public:
    static const char * GetPropertySql();
    static void AssignProperty(GameCore::Definition::TriggeredBehaviorTree * triggeredBehaviorTree, const GameCore::Definition::AiEvent * eventReference);
};

} // namespace GameCore::Definition
