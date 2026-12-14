#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class BarbarianTribeRequiredResourceReferencePropertyBuilder : public ScalerPropertyBuilder<BarbarianTribeRequiredResourceReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2283710
    static const char * GetPropertySql();
    // XP2 declaration 0x2283770
    static void AssignProperty(GameCore::Definition::BarbarianTribe * barbarianTribe, const GameCore::Definition::Resource * requiredResourceReference);
};

} // namespace GameCore::Definition
