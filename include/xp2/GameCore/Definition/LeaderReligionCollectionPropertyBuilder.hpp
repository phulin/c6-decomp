#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

class LeaderReligionCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<xp2::Type<"GameCore::Definition::LeaderReligionCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Religion>">> {
public:
    // XP2 declaration 0x2299770
    static const char * GetPropertySql();
    // XP2 declaration 0x2299780
    static void AssignProperty(GameCore::Definition::Leader * leader, GameCore::Definition::ReligionReferenceCollection && religionCollection);
};

} // namespace xp2::GameCore::Definition
