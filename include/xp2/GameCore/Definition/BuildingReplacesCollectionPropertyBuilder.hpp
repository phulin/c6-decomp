#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

class BuildingReplacesCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<xp2::Type<"GameCore::Definition::BuildingReplacesCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::BuildingReplace>">> {
public:
    // XP2 declaration 0x2285c20
    static const char * GetPropertySql();
    // XP2 declaration 0x2285c30
    static void AssignProperty(GameCore::Definition::Building * building, GameCore::Definition::BuildingReplaceReferenceCollection && replacesCollection);
};

} // namespace xp2::GameCore::Definition
