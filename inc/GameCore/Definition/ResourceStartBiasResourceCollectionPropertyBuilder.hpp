#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class Resource; }
namespace GameCore::Definition { class StartBiasResource; }

#include "GameCore/Definition/CollectionPropertyBuilder.hpp"
#include "GameCore/Definition/DefinitionReferenceCollection.hpp"
#include "GameCore/Definition/StartBiasResourceReferenceCollection.hpp"

namespace GameCore::Definition {

class ResourceStartBiasResourceCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::ResourceStartBiasResourceCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartBiasResource> > {
public:
    // XP2 declaration 0x231fce0
    static const char * GetPropertySql();
    // XP2 declaration 0x231fcf0
    static void AssignProperty(GameCore::Definition::Resource * resource, GameCore::Definition::StartBiasResourceReferenceCollection && startBiasResourceCollection);
};

} // namespace GameCore::Definition
