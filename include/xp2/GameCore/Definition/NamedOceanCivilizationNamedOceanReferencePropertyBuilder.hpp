#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

class NamedOceanCivilizationNamedOceanReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<xp2::Type<"GameCore::Definition::NamedOceanCivilizationNamedOceanReferencePropertyBuilder">> {
public:
    // XP2 declaration 0x229a280
    static const char * GetPropertySql();
    // XP2 declaration 0x229a310
    static void AssignProperty(GameCore::Definition::NamedOceanCivilization * namedOceanCivilization, const GameCore::Definition::NamedOcean * namedOceanReference);
};

} // namespace xp2::GameCore::Definition
