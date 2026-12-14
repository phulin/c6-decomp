#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace GameCore::Definition {

class UnitUpgradeUnitCollectionPropertyBuilder : public CollectionPropertyBuilder<UnitUpgradeUnitCollectionPropertyBuilder, UnitUpgradeReferenceCollection> {
public:
    // XP2 declaration 0x2324930
    static const char * GetPropertySql();
    // XP2 declaration 0x2324940
    static void AssignProperty(GameCore::Definition::Unit * unit, GameCore::Definition::UnitUpgradeReferenceCollection && upgradeUnitCollection);
};

} // namespace GameCore::Definition
