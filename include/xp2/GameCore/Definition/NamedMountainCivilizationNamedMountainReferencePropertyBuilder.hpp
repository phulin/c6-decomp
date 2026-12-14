#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

class NamedMountainCivilizationNamedMountainReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<xp2::Type<"GameCore::Definition::NamedMountainCivilizationNamedMountainReferencePropertyBuilder">> {
public:
    // XP2 declaration 0x229a170
    static const char * GetPropertySql();
    // XP2 declaration 0x229a200
    static void AssignProperty(GameCore::Definition::NamedMountainCivilization * namedMountainCivilization, const GameCore::Definition::NamedMountain * namedMountainReference);
};

} // namespace xp2::GameCore::Definition
