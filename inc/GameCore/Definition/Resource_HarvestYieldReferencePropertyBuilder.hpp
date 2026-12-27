#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class Resource_Harvest; }
namespace GameCore::Definition { class Yield; }

#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class Resource_HarvestYieldReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Resource_HarvestYieldReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2320550
    static const char * GetPropertySql();
    // XP2 declaration 0x2320560
    static void AssignProperty(GameCore::Definition::Resource_Harvest * resource_Harvest, const GameCore::Definition::Yield * yieldReference);
};

} // namespace GameCore::Definition
