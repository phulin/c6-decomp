#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace GameCore::Definition {

class CivicImprovementTourismCollectionPropertyBuilder : public CollectionPropertyBuilder<CivicImprovementTourismCollectionPropertyBuilder, Improvement_TourismReferenceCollection> {
public:
    static const char * GetPropertySql();
    static void AssignProperty(GameCore::Definition::Civic * civic, GameCore::Definition::Improvement_TourismReferenceCollection && improvementTourismCollection);
};

} // namespace GameCore::Definition
