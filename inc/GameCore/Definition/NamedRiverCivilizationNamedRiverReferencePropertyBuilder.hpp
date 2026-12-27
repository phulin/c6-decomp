#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class NamedRiver; }
namespace GameCore::Definition { class NamedRiverCivilization; }

#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class NamedRiverCivilizationNamedRiverReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::NamedRiverCivilizationNamedRiverReferencePropertyBuilder> {
public:
    // XP2 declaration 0x229a390
    static const char * GetPropertySql();
    // XP2 declaration 0x229a420
    static void AssignProperty(GameCore::Definition::NamedRiverCivilization * namedRiverCivilization, const GameCore::Definition::NamedRiver * namedRiverReference);
};

} // namespace GameCore::Definition
