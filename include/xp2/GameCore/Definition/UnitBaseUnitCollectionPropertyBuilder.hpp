#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

class UnitBaseUnitCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<xp2::Type<"GameCore::Definition::UnitBaseUnitCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::UnitUpgrade>">> {
public:
    // XP2 declaration 0x2323be0
    static const char * GetPropertySql();
    // XP2 declaration 0x2323c70
    static void AssignProperty(GameCore::Definition::Unit * unit, GameCore::Definition::UnitUpgradeReferenceCollection && baseUnitCollection);
};

} // namespace xp2::GameCore::Definition
