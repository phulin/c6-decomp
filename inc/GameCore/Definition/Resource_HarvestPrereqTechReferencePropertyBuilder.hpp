#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class Resource_Harvest; }
namespace GameCore::Definition { class Technology; }

#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class Resource_HarvestPrereqTechReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Resource_HarvestPrereqTechReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2320520
    static const char * GetPropertySql();
    // XP2 declaration 0x2320530
    static void AssignProperty(GameCore::Definition::Resource_Harvest * resource_Harvest, const GameCore::Definition::Technology * prereqTechReference);
};

} // namespace GameCore::Definition
