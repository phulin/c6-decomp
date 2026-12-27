#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class Civic; }
namespace GameCore::Definition { class Improvement_Tourism; }

#include "GameCore/Definition/CollectionPropertyBuilder.hpp"
#include "GameCore/Definition/DefinitionReferenceCollection.hpp"
#include "GameCore/Definition/Improvement_TourismReferenceCollection.hpp"

namespace GameCore::Definition {

class CivicImprovementTourismCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::CivicImprovementTourismCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_Tourism> > {
public:
    // XP2 declaration 0x22887c0
    static const char * GetPropertySql();
    // XP2 declaration 0x2288850
    static void AssignProperty(GameCore::Definition::Civic * civic, GameCore::Definition::Improvement_TourismReferenceCollection && improvementTourismCollection);
};

} // namespace GameCore::Definition
