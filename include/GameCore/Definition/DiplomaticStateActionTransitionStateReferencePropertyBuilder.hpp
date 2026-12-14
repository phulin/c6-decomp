#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class DiplomaticStateActionTransitionStateReferencePropertyBuilder : public ScalerPropertyBuilder<DiplomaticStateActionTransitionStateReferencePropertyBuilder> {
public:
    static const char * GetPropertySql();
    static void AssignProperty(GameCore::Definition::DiplomaticStateAction * diplomaticStateAction, const GameCore::Definition::DiplomaticState * transitionStateReference);
};

} // namespace GameCore::Definition
