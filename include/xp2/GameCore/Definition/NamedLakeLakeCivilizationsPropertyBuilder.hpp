#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

class NamedLakeLakeCivilizationsPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<xp2::Type<"GameCore::Definition::NamedLakeLakeCivilizationsPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Civilization>">> {
public:
    // XP2 declaration 0x229a000
    static const char * GetPropertySql();
    // XP2 declaration 0x229a040
    static void AssignProperty(GameCore::Definition::NamedLake * namedLake, GameCore::Definition::CivilizationReferenceCollection && lakeCivilizations);
};

} // namespace xp2::GameCore::Definition
