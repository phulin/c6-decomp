#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class CongressAiChangeYieldReferencePropertyBuilder : public ScalerPropertyBuilder<CongressAiChangeYieldReferencePropertyBuilder> {
public:
    static const char * GetPropertySql();
    static void AssignProperty(GameCore::Definition::CongressAiChange * congressAiChange, const GameCore::Definition::Yield * yieldReference);
};

} // namespace GameCore::Definition
