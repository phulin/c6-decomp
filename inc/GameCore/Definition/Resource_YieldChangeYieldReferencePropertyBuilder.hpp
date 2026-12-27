#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class Resource_YieldChange; }
namespace GameCore::Definition { class Yield; }

#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class Resource_YieldChangeYieldReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Resource_YieldChangeYieldReferencePropertyBuilder> {
public:
    // XP2 declaration 0x23205b0
    static const char * GetPropertySql();
    // XP2 declaration 0x23205c0
    static void AssignProperty(GameCore::Definition::Resource_YieldChange * resource_YieldChange, const GameCore::Definition::Yield * yieldReference);
};

} // namespace GameCore::Definition
