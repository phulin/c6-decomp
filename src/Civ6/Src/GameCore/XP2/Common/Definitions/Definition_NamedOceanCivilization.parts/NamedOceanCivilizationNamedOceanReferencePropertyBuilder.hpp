#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Definition { class NamedOcean; }
namespace GameCore::Definition { class NamedOceanCivilization; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"

namespace GameCore::Definition {

class NamedOceanCivilizationNamedOceanReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::NamedOceanCivilizationNamedOceanReferencePropertyBuilder> {
public:
    // XP2 declaration 0x229a280
    static const char * GetPropertySql();
    // XP2 declaration 0x229a310
    static void AssignProperty(GameCore::Definition::NamedOceanCivilization * namedOceanCivilization, const GameCore::Definition::NamedOcean * namedOceanReference);
};

} // namespace GameCore::Definition
