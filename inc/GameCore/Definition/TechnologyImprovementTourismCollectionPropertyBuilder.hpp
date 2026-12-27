#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class Improvement_Tourism; }
namespace GameCore::Definition { class Technology; }

#include "GameCore/Definition/CollectionPropertyBuilder.hpp"
#include "GameCore/Definition/DefinitionReferenceCollection.hpp"
#include "GameCore/Definition/Improvement_TourismReferenceCollection.hpp"

namespace GameCore::Definition {

class TechnologyImprovementTourismCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::TechnologyImprovementTourismCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_Tourism> > {
public:
    // XP2 declaration 0x23222e0
    static const char * GetPropertySql();
    // XP2 declaration 0x23222f0
    static void AssignProperty(GameCore::Definition::Technology * technology, GameCore::Definition::Improvement_TourismReferenceCollection && improvementTourismCollection);
};

} // namespace GameCore::Definition
