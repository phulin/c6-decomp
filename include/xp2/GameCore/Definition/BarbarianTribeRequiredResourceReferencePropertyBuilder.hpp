#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

class BarbarianTribeRequiredResourceReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<xp2::Type<"GameCore::Definition::BarbarianTribeRequiredResourceReferencePropertyBuilder">> {
public:
    // XP2 declaration 0x2283710
    static const char * GetPropertySql();
    // XP2 declaration 0x2283770
    static void AssignProperty(GameCore::Definition::BarbarianTribe * barbarianTribe, const GameCore::Definition::Resource * requiredResourceReference);
};

} // namespace xp2::GameCore::Definition
