#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class Boost; }
namespace GameCore::Definition { class Civic; }

#include "GameCore/Definition/BoostReferenceCollection.hpp"
#include "GameCore/Definition/CollectionPropertyBuilder.hpp"
#include "GameCore/Definition/DefinitionReferenceCollection.hpp"

namespace GameCore::Definition {

class CivicBoostCollectionRefPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::CivicBoostCollectionRefPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Boost> > {
public:
    // XP2 declaration 0x2287d30
    static const char * GetPropertySql();
    // XP2 declaration 0x2287de0
    static void AssignProperty(GameCore::Definition::Civic * civic, GameCore::Definition::BoostReferenceCollection && boostCollectionRef);
};

} // namespace GameCore::Definition
