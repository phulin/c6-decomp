#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

class ResourceStartBiasResourceCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<xp2::Type<"GameCore::Definition::ResourceStartBiasResourceCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartBiasResource>">> {
public:
    // XP2 declaration 0x231fce0
    static const char * GetPropertySql();
    // XP2 declaration 0x231fcf0
    static void AssignProperty(GameCore::Definition::Resource * resource, GameCore::Definition::StartBiasResourceReferenceCollection && startBiasResourceCollection);
};

} // namespace xp2::GameCore::Definition
