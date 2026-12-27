#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class Era; }
namespace GameCore::Definition { class StartingBoostedCivic; }

#include "GameCore/Definition/CollectionPropertyBuilder.hpp"
#include "GameCore/Definition/DefinitionReferenceCollection.hpp"
#include "GameCore/Definition/StartingBoostedCivicReferenceCollection.hpp"

namespace GameCore::Definition {

class EraStartingCivicBoostedCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::EraStartingCivicBoostedCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartingBoostedCivic> > {
public:
    // XP2 declaration 0x22916a0
    static const char * GetPropertySql();
    // XP2 declaration 0x2291730
    static void AssignProperty(GameCore::Definition::Era * era, GameCore::Definition::StartingBoostedCivicReferenceCollection && startingCivicBoostedCollection);
};

} // namespace GameCore::Definition
