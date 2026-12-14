#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

class Improvement_ValidAdjacentResourceImprovementReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<xp2::Type<"GameCore::Definition::Improvement_ValidAdjacentResourceImprovementReferencePropertyBuilder">> {
public:
    // XP2 declaration 0x2298c40
    static const char * GetPropertySql();
    // XP2 declaration 0x2298c70
    static void AssignProperty(GameCore::Definition::Improvement_ValidAdjacentResource * improvement_ValidAdjacentResource, const GameCore::Definition::Improvement * improvementReference);
};

} // namespace xp2::GameCore::Definition
