#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class BarbarianTribeRequiredResourceReferencePropertyBuilder : public ScalerPropertyBuilder<BarbarianTribeRequiredResourceReferencePropertyBuilder> {
public:
    static const char * GetPropertySql();
    static void AssignProperty(GameCore::Definition::BarbarianTribe * barbarianTribe, const GameCore::Definition::Resource * requiredResourceReference);
};

} // namespace GameCore::Definition
