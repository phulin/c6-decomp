#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

class GreatPersonClassPseudoYieldReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<xp2::Type<"GameCore::Definition::GreatPersonClassPseudoYieldReferencePropertyBuilder">> {
public:
    // XP2 declaration 0x2295f00
    static const char * GetPropertySql();
    // XP2 declaration 0x2295f10
    static void AssignProperty(GameCore::Definition::GreatPersonClass * greatPersonClass, const GameCore::Definition::PseudoYield * pseudoYieldReference);
};

} // namespace xp2::GameCore::Definition
