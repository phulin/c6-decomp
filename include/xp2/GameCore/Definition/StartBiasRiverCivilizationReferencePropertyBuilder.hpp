#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

class StartBiasRiverCivilizationReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<xp2::Type<"GameCore::Definition::StartBiasRiverCivilizationReferencePropertyBuilder">> {
public:
    // XP2 declaration 0x2321030
    static const char * GetPropertySql();
    // XP2 declaration 0x2321040
    static void AssignProperty(GameCore::Definition::StartBiasRiver * startBiasRiver, const GameCore::Definition::Civilization * civilizationReference);
};

} // namespace xp2::GameCore::Definition
