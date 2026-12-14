#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class DiplomaticStateTransitionTransitionStateReferencePropertyBuilder : public ScalerPropertyBuilder<DiplomaticStateTransitionTransitionStateReferencePropertyBuilder> {
public:
    static const char * GetPropertySql();
    static void AssignProperty(GameCore::Definition::DiplomaticStateTransition * diplomaticStateTransition, const GameCore::Definition::DiplomaticState * transitionStateReference);
};

} // namespace GameCore::Definition
