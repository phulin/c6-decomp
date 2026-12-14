#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

class GoodyHutImprovementReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<xp2::Type<"GameCore::Definition::GoodyHutImprovementReferencePropertyBuilder">> {
public:
    // XP2 declaration 0x22945c0
    static const char * GetPropertySql();
    // XP2 declaration 0x2294600
    static void AssignProperty(GameCore::Definition::GoodyHut * goodyHut, const GameCore::Definition::Improvement * improvementReference);
};

} // namespace xp2::GameCore::Definition
