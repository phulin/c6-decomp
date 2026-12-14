#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

class ResourceHarvestsPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<xp2::Type<"GameCore::Definition::ResourceHarvestsPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Resource_Harvest>">> {
public:
    // XP2 declaration 0x231f870
    static const char * GetPropertySql();
    // XP2 declaration 0x231f900
    static void AssignProperty(GameCore::Definition::Resource * resource, GameCore::Definition::Resource_HarvestReferenceCollection && harvests);
};

} // namespace xp2::GameCore::Definition
