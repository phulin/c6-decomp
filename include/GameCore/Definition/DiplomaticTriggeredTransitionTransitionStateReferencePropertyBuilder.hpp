#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class DiplomaticTriggeredTransitionTransitionStateReferencePropertyBuilder : public ScalerPropertyBuilder<DiplomaticTriggeredTransitionTransitionStateReferencePropertyBuilder> {
public:
    static const char * GetPropertySql();
    static void AssignProperty(GameCore::Definition::DiplomaticTriggeredTransition * diplomaticTriggeredTransition, const GameCore::Definition::DiplomaticState * transitionStateReference);
};

} // namespace GameCore::Definition
