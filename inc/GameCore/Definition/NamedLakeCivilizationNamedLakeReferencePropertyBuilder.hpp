#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class NamedLake; }
namespace GameCore::Definition { class NamedLakeCivilization; }

#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class NamedLakeCivilizationNamedLakeReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::NamedLakeCivilizationNamedLakeReferencePropertyBuilder> {
public:
    // XP2 declaration 0x229a060
    static const char * GetPropertySql();
    // XP2 declaration 0x229a0f0
    static void AssignProperty(GameCore::Definition::NamedLakeCivilization * namedLakeCivilization, const GameCore::Definition::NamedLake * namedLakeReference);
};

} // namespace GameCore::Definition
