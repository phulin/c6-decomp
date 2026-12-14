#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

class Improvement_YieldChangeImprovementReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<xp2::Type<"GameCore::Definition::Improvement_YieldChangeImprovementReferencePropertyBuilder">> {
public:
    // XP2 declaration 0x2298fc0
    static const char * GetPropertySql();
    // XP2 declaration 0x2298ff0
    static void AssignProperty(GameCore::Definition::Improvement_YieldChange * improvement_YieldChange, const GameCore::Definition::Improvement * improvementReference);
};

} // namespace xp2::GameCore::Definition
