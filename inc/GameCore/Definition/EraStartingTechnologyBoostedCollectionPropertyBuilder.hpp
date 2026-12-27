#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class Era; }
namespace GameCore::Definition { class StartingBoostedTechnology; }

#include "GameCore/Definition/CollectionPropertyBuilder.hpp"
#include "GameCore/Definition/DefinitionReferenceCollection.hpp"
#include "GameCore/Definition/StartingBoostedTechnologyReferenceCollection.hpp"

namespace GameCore::Definition {

class EraStartingTechnologyBoostedCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::EraStartingTechnologyBoostedCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartingBoostedTechnology> > {
public:
    // XP2 declaration 0x2292150
    static const char * GetPropertySql();
    // XP2 declaration 0x22921e0
    static void AssignProperty(GameCore::Definition::Era * era, GameCore::Definition::StartingBoostedTechnologyReferenceCollection && startingTechnologyBoostedCollection);
};

} // namespace GameCore::Definition
