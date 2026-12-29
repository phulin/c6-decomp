#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Definition { class AiEvent; }
namespace GameCore::Definition { class TriggeredBehaviorTree; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"

namespace GameCore::Definition {

class TriggeredBehaviorTreeEventReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::TriggeredBehaviorTreeEventReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2323680
    static const char * GetPropertySql();
    // XP2 declaration 0x23236e0
    static void AssignProperty(GameCore::Definition::TriggeredBehaviorTree * triggeredBehaviorTree, const GameCore::Definition::AiEvent * eventReference);
};

} // namespace GameCore::Definition
