#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Definition { class BehaviorTree; }
namespace GameCore::Definition { class TriggeredBehaviorTree; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"

namespace GameCore::Definition {

class TriggeredBehaviorTreeTreeReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::TriggeredBehaviorTreeTreeReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2323710
    static const char * GetPropertySql();
    // XP2 declaration 0x2323770
    static void AssignProperty(GameCore::Definition::TriggeredBehaviorTree * triggeredBehaviorTree, const GameCore::Definition::BehaviorTree * treeReference);
};

} // namespace GameCore::Definition
