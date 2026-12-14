#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

class Feature_RemoveYieldReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<xp2::Type<"GameCore::Definition::Feature_RemoveYieldReferencePropertyBuilder">> {
public:
    // XP2 declaration 0x22939d0
    static const char * GetPropertySql();
    // XP2 declaration 0x22939e0
    static void AssignProperty(GameCore::Definition::Feature_Remove * feature_Remove, const GameCore::Definition::Yield * yieldReference);
};

} // namespace xp2::GameCore::Definition
