#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Definition { class Building; }
namespace GameCore::Definition { class District; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"

namespace GameCore::Definition {

class BuildingPrereqDistrictReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::BuildingPrereqDistrictReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2285810
    static const char * GetPropertySql();
    // XP2 declaration 0x2285820
    static void AssignProperty(GameCore::Definition::Building * building, const GameCore::Definition::District * prereqDistrictReference);
};

} // namespace GameCore::Definition
