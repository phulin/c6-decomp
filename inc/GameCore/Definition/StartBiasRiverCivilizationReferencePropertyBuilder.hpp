#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class Civilization; }
namespace GameCore::Definition { class StartBiasRiver; }

#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class StartBiasRiverCivilizationReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::StartBiasRiverCivilizationReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2321030
    static const char * GetPropertySql();
    // XP2 declaration 0x2321040
    static void AssignProperty(GameCore::Definition::StartBiasRiver * startBiasRiver, const GameCore::Definition::Civilization * civilizationReference);
};

} // namespace GameCore::Definition
