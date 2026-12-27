#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class Unit; }
namespace GameCore::Definition { class UnitUpgrade; }

#include "GameCore/Definition/CollectionPropertyBuilder.hpp"
#include "GameCore/Definition/DefinitionReferenceCollection.hpp"
#include "GameCore/Definition/UnitUpgradeReferenceCollection.hpp"

namespace GameCore::Definition {

class UnitUpgradeUnitCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::UnitUpgradeUnitCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::UnitUpgrade> > {
public:
    // XP2 declaration 0x2324930
    static const char * GetPropertySql();
    // XP2 declaration 0x2324940
    static void AssignProperty(GameCore::Definition::Unit * unit, GameCore::Definition::UnitUpgradeReferenceCollection && upgradeUnitCollection);
};

} // namespace GameCore::Definition
