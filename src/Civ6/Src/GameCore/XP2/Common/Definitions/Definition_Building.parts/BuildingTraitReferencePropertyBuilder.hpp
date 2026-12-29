#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Definition { class Building; }
namespace GameCore::Definition { class Trait; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"

namespace GameCore::Definition {

class BuildingTraitReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::BuildingTraitReferencePropertyBuilder> {
public:
    // XP2 declaration 0x22862f0
    static const char * GetPropertySql();
    // XP2 declaration 0x2286300
    static void AssignProperty(GameCore::Definition::Building * building, const GameCore::Definition::Trait * traitReference);
};

} // namespace GameCore::Definition
