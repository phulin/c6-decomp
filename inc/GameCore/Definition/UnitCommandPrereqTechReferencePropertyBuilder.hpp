#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class Technology; }
namespace GameCore::Definition { class UnitCommand; }

#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class UnitCommandPrereqTechReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::UnitCommandPrereqTechReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2324e10
    static const char * GetPropertySql();
    // XP2 declaration 0x2324e20
    static void AssignProperty(GameCore::Definition::UnitCommand * unitCommand, const GameCore::Definition::Technology * prereqTechReference);
};

} // namespace GameCore::Definition
