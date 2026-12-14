#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace GameCore::Definition {

class TechnologyImprovementCollectionPropertyBuilder : public CollectionPropertyBuilder<TechnologyImprovementCollectionPropertyBuilder, ImprovementReferenceCollection> {
public:
    static const char * GetPropertySql();
    static void AssignProperty(GameCore::Definition::Technology * technology, GameCore::Definition::ImprovementReferenceCollection && improvementCollection);
};

} // namespace GameCore::Definition
