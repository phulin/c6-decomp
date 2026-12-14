#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace GameCore::Definition {

class TechnologyImprovementCollectionPropertyBuilder : public CollectionPropertyBuilder<TechnologyImprovementCollectionPropertyBuilder, ImprovementReferenceCollection> {
public:
    // XP2 declaration 0x2321fc0
    static const char * GetPropertySql();
    // XP2 declaration 0x2322000
    static void AssignProperty(GameCore::Definition::Technology * technology, GameCore::Definition::ImprovementReferenceCollection && improvementCollection);
};

} // namespace GameCore::Definition
