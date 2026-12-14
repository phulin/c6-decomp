#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class DiplomaticTriggeredTransitionTriggerReferencePropertyBuilder : public ScalerPropertyBuilder<DiplomaticTriggeredTransitionTriggerReferencePropertyBuilder> {
public:
    static const char * GetPropertySql();
    static void AssignProperty(GameCore::Definition::DiplomaticTriggeredTransition * diplomaticTriggeredTransition, const GameCore::Definition::DiplomaticTrigger * triggerReference);
};

} // namespace GameCore::Definition
