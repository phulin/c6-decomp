#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace GameCore::Definition {

class TechnologyUnitCollectionPropertyBuilder : public CollectionPropertyBuilder<TechnologyUnitCollectionPropertyBuilder, UnitReferenceCollection> {
public:
    static const char * GetPropertySql();
    static void AssignProperty(GameCore::Definition::Technology * technology, GameCore::Definition::UnitReferenceCollection && unitCollection);
};

} // namespace GameCore::Definition
