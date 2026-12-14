#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace GameCore::Definition {

class TechnologyImprovementTourismCollectionPropertyBuilder : public CollectionPropertyBuilder<TechnologyImprovementTourismCollectionPropertyBuilder, Improvement_TourismReferenceCollection> {
public:
    static const char * GetPropertySql();
    static void AssignProperty(GameCore::Definition::Technology * technology, GameCore::Definition::Improvement_TourismReferenceCollection && improvementTourismCollection);
};

} // namespace GameCore::Definition
