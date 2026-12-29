#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Definition { class Building; }
namespace GameCore::Definition { class Civic; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"

namespace GameCore::Definition {

class BuildingPrereqCivicReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::BuildingPrereqCivicReferencePropertyBuilder> {
public:
    // XP2 declaration 0x22857e0
    static const char * GetPropertySql();
    // XP2 declaration 0x22857f0
    static void AssignProperty(GameCore::Definition::Building * building, const GameCore::Definition::Civic * prereqCivicReference);
};

} // namespace GameCore::Definition
