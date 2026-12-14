#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace GameCore::Definition {

class CivicImprovementTourismCollectionPropertyBuilder : public CollectionPropertyBuilder<CivicImprovementTourismCollectionPropertyBuilder, Improvement_TourismReferenceCollection> {
public:
    // XP2 declaration 0x22887c0
    static const char * GetPropertySql();
    // XP2 declaration 0x2288850
    static void AssignProperty(GameCore::Definition::Civic * civic, GameCore::Definition::Improvement_TourismReferenceCollection && improvementTourismCollection);
};

} // namespace GameCore::Definition
