#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

class UnitUpgradeUnitCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<xp2::Type<"GameCore::Definition::UnitUpgradeUnitCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::UnitUpgrade>">> {
public:
    // XP2 declaration 0x2324930
    static const char * GetPropertySql();
    // XP2 declaration 0x2324940
    static void AssignProperty(GameCore::Definition::Unit * unit, GameCore::Definition::UnitUpgradeReferenceCollection && upgradeUnitCollection);
};

} // namespace xp2::GameCore::Definition
