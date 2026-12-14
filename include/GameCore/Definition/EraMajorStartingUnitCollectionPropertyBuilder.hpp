#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace GameCore::Definition {

class EraMajorStartingUnitCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<xp2::Type<"GameCore::Definition::EraMajorStartingUnitCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::MajorStartingUnit>">> {
public:
    // XP2 declaration 0x22912f0
    static const char * GetPropertySql();
    // XP2 declaration 0x2291380
    static void AssignProperty(GameCore::Definition::Era * era, GameCore::Definition::MajorStartingUnitReferenceCollection && majorStartingUnitCollection);
};

} // namespace GameCore::Definition
