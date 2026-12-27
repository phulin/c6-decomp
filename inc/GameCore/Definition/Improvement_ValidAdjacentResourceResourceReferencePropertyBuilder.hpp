#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class Improvement_ValidAdjacentResource; }
namespace GameCore::Definition { class Resource; }

#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class Improvement_ValidAdjacentResourceResourceReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Improvement_ValidAdjacentResourceResourceReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2298c90
    static const char * GetPropertySql();
    // XP2 declaration 0x2298ca0
    static void AssignProperty(GameCore::Definition::Improvement_ValidAdjacentResource * improvement_ValidAdjacentResource, const GameCore::Definition::Resource * resourceReference);
};

} // namespace GameCore::Definition
