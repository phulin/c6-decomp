#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

class BoostImprovementReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<xp2::Type<"GameCore::Definition::BoostImprovementReferencePropertyBuilder">> {
public:
    // XP2 declaration 0x2284470
    static const char * GetPropertySql();
    // XP2 declaration 0x2284480
    static void AssignProperty(GameCore::Definition::Boost * boost, const GameCore::Definition::Improvement * improvementReference);
};

} // namespace xp2::GameCore::Definition
