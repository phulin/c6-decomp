#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Definition { class NamedMountain; }
namespace GameCore::Definition { class NamedMountainCivilization; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"

namespace GameCore::Definition {

class NamedMountainCivilizationNamedMountainReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::NamedMountainCivilizationNamedMountainReferencePropertyBuilder> {
public:
    // XP2 declaration 0x229a170
    static const char * GetPropertySql();
    // XP2 declaration 0x229a200
    static void AssignProperty(GameCore::Definition::NamedMountainCivilization * namedMountainCivilization, const GameCore::Definition::NamedMountain * namedMountainReference);
};

} // namespace GameCore::Definition
