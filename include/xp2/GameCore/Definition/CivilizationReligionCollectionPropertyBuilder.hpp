#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

class CivilizationReligionCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<xp2::Type<"GameCore::Definition::CivilizationReligionCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Religion>">> {
public:
    // XP2 declaration 0x2289e00
    static const char * GetPropertySql();
    // XP2 declaration 0x2289e90
    static void AssignProperty(GameCore::Definition::Civilization * civilization, GameCore::Definition::ReligionReferenceCollection && religionCollection);
};

} // namespace xp2::GameCore::Definition
