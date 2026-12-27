#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class AiEvent; }
namespace GameCore::Definition { class TriggeredBehaviorTree; }

#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class TriggeredBehaviorTreeEventReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::TriggeredBehaviorTreeEventReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2323680
    static const char * GetPropertySql();
    // XP2 declaration 0x23236e0
    static void AssignProperty(GameCore::Definition::TriggeredBehaviorTree * triggeredBehaviorTree, const GameCore::Definition::AiEvent * eventReference);
};

} // namespace GameCore::Definition
