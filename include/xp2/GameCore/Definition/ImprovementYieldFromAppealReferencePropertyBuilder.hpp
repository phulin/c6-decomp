#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

class ImprovementYieldFromAppealReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<xp2::Type<"GameCore::Definition::ImprovementYieldFromAppealReferencePropertyBuilder">> {
public:
    // XP2 declaration 0x22989b0
    static const char * GetPropertySql();
    // XP2 declaration 0x22989c0
    static void AssignProperty(GameCore::Definition::Improvement * improvement, const GameCore::Definition::Yield * yieldFromAppealReference);
};

} // namespace xp2::GameCore::Definition
