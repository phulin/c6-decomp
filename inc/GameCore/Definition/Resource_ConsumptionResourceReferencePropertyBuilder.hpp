#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class Resource; }
namespace GameCore::Definition { class Resource_Consumption; }

#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class Resource_ConsumptionResourceReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Resource_ConsumptionResourceReferencePropertyBuilder> {
public:
    // XP2 declaration 0x23204b0
    static const char * GetPropertySql();
    // XP2 declaration 0x23204d0
    static void AssignProperty(GameCore::Definition::Resource_Consumption * resource_Consumption, const GameCore::Definition::Resource * resourceReference);
};

} // namespace GameCore::Definition
