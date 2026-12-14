#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class NamedOceanCivilizationNamedOceanReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<xp2::Type<"GameCore::Definition::NamedOceanCivilizationNamedOceanReferencePropertyBuilder">> {
public:
    // XP2 declaration 0x229a280
    static const char * GetPropertySql();
    // XP2 declaration 0x229a310
    static void AssignProperty(GameCore::Definition::NamedOceanCivilization * namedOceanCivilization, const GameCore::Definition::NamedOcean * namedOceanReference);
};

} // namespace GameCore::Definition
