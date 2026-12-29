#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Definition { class Civic; }
namespace GameCore::Definition { class UnitOperation; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"

namespace GameCore::Definition {

class UnitOperationPrereqCivicReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::UnitOperationPrereqCivicReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2324e40
    static const char * GetPropertySql();
    // XP2 declaration 0x2324e60
    static void AssignProperty(GameCore::Definition::UnitOperation * unitOperation, const GameCore::Definition::Civic * prereqCivicReference);
};

} // namespace GameCore::Definition
