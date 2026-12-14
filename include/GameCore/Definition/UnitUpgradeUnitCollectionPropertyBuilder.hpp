#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace GameCore::Definition {

class UnitUpgradeUnitCollectionPropertyBuilder : public CollectionPropertyBuilder<UnitUpgradeUnitCollectionPropertyBuilder, UnitUpgradeReferenceCollection> {
public:
    static const char * GetPropertySql();
    static void AssignProperty(GameCore::Definition::Unit * unit, GameCore::Definition::UnitUpgradeReferenceCollection && upgradeUnitCollection);
};

} // namespace GameCore::Definition
