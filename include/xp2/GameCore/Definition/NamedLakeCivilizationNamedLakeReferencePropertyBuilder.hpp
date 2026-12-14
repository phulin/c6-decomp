#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

class NamedLakeCivilizationNamedLakeReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<xp2::Type<"GameCore::Definition::NamedLakeCivilizationNamedLakeReferencePropertyBuilder">> {
public:
    // XP2 declaration 0x229a060
    static const char * GetPropertySql();
    // XP2 declaration 0x229a0f0
    static void AssignProperty(GameCore::Definition::NamedLakeCivilization * namedLakeCivilization, const GameCore::Definition::NamedLake * namedLakeReference);
};

} // namespace xp2::GameCore::Definition
