#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class CongressAiChangeResolutionReferencePropertyBuilder : public ScalerPropertyBuilder<CongressAiChangeResolutionReferencePropertyBuilder> {
public:
    static const char * GetPropertySql();
    static void AssignProperty(GameCore::Definition::CongressAiChange * congressAiChange, const GameCore::Definition::Resolution * resolutionReference);
};

} // namespace GameCore::Definition
