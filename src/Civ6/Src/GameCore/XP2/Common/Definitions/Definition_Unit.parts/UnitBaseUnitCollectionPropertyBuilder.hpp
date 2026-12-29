#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Definition { class Unit; }
namespace GameCore::Definition { class UnitUpgrade; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"

namespace GameCore::Definition {

class UnitBaseUnitCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::UnitBaseUnitCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::UnitUpgrade> > {
public:
    // XP2 declaration 0x2323be0
    static const char * GetPropertySql();
    // XP2 declaration 0x2323c70
    static void AssignProperty(GameCore::Definition::Unit * unit, GameCore::Definition::UnitUpgradeReferenceCollection && baseUnitCollection);
};

} // namespace GameCore::Definition
