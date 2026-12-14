#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class NamedSeaCivilizationNamedSeaReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<xp2::Type<"GameCore::Definition::NamedSeaCivilizationNamedSeaReferencePropertyBuilder">> {
public:
    // XP2 declaration 0x229a4a0
    static const char * GetPropertySql();
    // XP2 declaration 0x229a530
    static void AssignProperty(GameCore::Definition::NamedSeaCivilization * namedSeaCivilization, const GameCore::Definition::NamedSea * namedSeaReference);
};

} // namespace GameCore::Definition
