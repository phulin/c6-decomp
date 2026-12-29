#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Definition { class Technology; }
namespace GameCore::Definition { class UnitOperation; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"

namespace GameCore::Definition {

class UnitOperationPrereqTechReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::UnitOperationPrereqTechReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2324e80
    static const char * GetPropertySql();
    // XP2 declaration 0x2324e90
    static void AssignProperty(GameCore::Definition::UnitOperation * unitOperation, const GameCore::Definition::Technology * prereqTechReference);
};

} // namespace GameCore::Definition
