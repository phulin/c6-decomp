#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

class EraMajorStartingUnitCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<xp2::Type<"GameCore::Definition::EraMajorStartingUnitCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::MajorStartingUnit>">> {
public:
    // XP2 declaration 0x22912f0
    static const char * GetPropertySql();
    // XP2 declaration 0x2291380
    static void AssignProperty(GameCore::Definition::Era * era, GameCore::Definition::MajorStartingUnitReferenceCollection && majorStartingUnitCollection);
};

} // namespace xp2::GameCore::Definition
