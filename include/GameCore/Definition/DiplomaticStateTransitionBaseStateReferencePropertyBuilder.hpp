#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class DiplomaticStateTransitionBaseStateReferencePropertyBuilder : public ScalerPropertyBuilder<DiplomaticStateTransitionBaseStateReferencePropertyBuilder> {
public:
    static const char * GetPropertySql();
    static void AssignProperty(GameCore::Definition::DiplomaticStateTransition * diplomaticStateTransition, const GameCore::Definition::DiplomaticState * baseStateReference);
};

} // namespace GameCore::Definition
