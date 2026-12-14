#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

class CivilizationTraitCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<xp2::Type<"GameCore::Definition::CivilizationTraitCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Trait>">> {
public:
    // XP2 declaration 0x228af80
    static const char * GetPropertySql();
    // XP2 declaration 0x228af90
    static void AssignProperty(GameCore::Definition::Civilization * civilization, GameCore::Definition::TraitReferenceCollection && traitCollection);
};

} // namespace xp2::GameCore::Definition
