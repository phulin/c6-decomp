#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Definition { class NamedVolcano; }
namespace GameCore::Definition { class NamedVolcanoCivilization; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"

namespace GameCore::Definition {

class NamedVolcanoCivilizationNamedVolcanoReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::NamedVolcanoCivilizationNamedVolcanoReferencePropertyBuilder> {
public:
    // XP2 declaration 0x229a5b0
    static const char * GetPropertySql();
    // XP2 declaration 0x229a640
    static void AssignProperty(GameCore::Definition::NamedVolcanoCivilization * namedVolcanoCivilization, const GameCore::Definition::NamedVolcano * namedVolcanoReference);
};

} // namespace GameCore::Definition
