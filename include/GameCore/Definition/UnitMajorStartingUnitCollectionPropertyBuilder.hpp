#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace GameCore::Definition {

class UnitMajorStartingUnitCollectionPropertyBuilder : public CollectionPropertyBuilder<UnitMajorStartingUnitCollectionPropertyBuilder, MajorStartingUnitReferenceCollection> {
public:
    static const char * GetPropertySql();
    static void AssignProperty(GameCore::Definition::Unit * unit, GameCore::Definition::MajorStartingUnitReferenceCollection && majorStartingUnitCollection);
};

} // namespace GameCore::Definition
