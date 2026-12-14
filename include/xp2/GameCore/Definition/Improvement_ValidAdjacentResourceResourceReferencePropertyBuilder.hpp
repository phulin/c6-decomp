#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

class Improvement_ValidAdjacentResourceResourceReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<xp2::Type<"GameCore::Definition::Improvement_ValidAdjacentResourceResourceReferencePropertyBuilder">> {
public:
    // XP2 declaration 0x2298c90
    static const char * GetPropertySql();
    // XP2 declaration 0x2298ca0
    static void AssignProperty(GameCore::Definition::Improvement_ValidAdjacentResource * improvement_ValidAdjacentResource, const GameCore::Definition::Resource * resourceReference);
};

} // namespace xp2::GameCore::Definition
