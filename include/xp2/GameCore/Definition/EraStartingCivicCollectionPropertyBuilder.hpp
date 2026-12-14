#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

class EraStartingCivicCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<xp2::Type<"GameCore::Definition::EraStartingCivicCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartingCivic>">> {
public:
    // XP2 declaration 0x2291a20
    static const char * GetPropertySql();
    // XP2 declaration 0x2291a30
    static void AssignProperty(GameCore::Definition::Era * era, GameCore::Definition::StartingCivicReferenceCollection && startingCivicCollection);
};

} // namespace xp2::GameCore::Definition
