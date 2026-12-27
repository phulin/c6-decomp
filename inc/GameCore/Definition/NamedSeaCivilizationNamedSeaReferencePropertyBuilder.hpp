#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class NamedSea; }
namespace GameCore::Definition { class NamedSeaCivilization; }

#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class NamedSeaCivilizationNamedSeaReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::NamedSeaCivilizationNamedSeaReferencePropertyBuilder> {
public:
    // XP2 declaration 0x229a4a0
    static const char * GetPropertySql();
    // XP2 declaration 0x229a530
    static void AssignProperty(GameCore::Definition::NamedSeaCivilization * namedSeaCivilization, const GameCore::Definition::NamedSea * namedSeaReference);
};

} // namespace GameCore::Definition
