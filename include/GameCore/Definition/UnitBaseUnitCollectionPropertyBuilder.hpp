#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace GameCore::Definition {

class UnitBaseUnitCollectionPropertyBuilder : public CollectionPropertyBuilder<UnitBaseUnitCollectionPropertyBuilder, UnitUpgradeReferenceCollection> {
public:
    static const char * GetPropertySql();
    static void AssignProperty(GameCore::Definition::Unit * unit, GameCore::Definition::UnitUpgradeReferenceCollection && baseUnitCollection);
};

} // namespace GameCore::Definition
