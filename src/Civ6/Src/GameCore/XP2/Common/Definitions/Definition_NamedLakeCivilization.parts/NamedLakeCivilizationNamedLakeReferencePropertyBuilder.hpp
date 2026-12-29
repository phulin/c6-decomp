#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Definition { class NamedLake; }
namespace GameCore::Definition { class NamedLakeCivilization; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"

namespace GameCore::Definition {

class NamedLakeCivilizationNamedLakeReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::NamedLakeCivilizationNamedLakeReferencePropertyBuilder> {
public:
    // XP2 declaration 0x229a060
    static const char * GetPropertySql();
    // XP2 declaration 0x229a0f0
    static void AssignProperty(GameCore::Definition::NamedLakeCivilization * namedLakeCivilization, const GameCore::Definition::NamedLake * namedLakeReference);
};

} // namespace GameCore::Definition
