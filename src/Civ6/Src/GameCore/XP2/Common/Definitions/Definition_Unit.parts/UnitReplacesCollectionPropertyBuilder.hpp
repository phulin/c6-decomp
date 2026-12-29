#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Definition { class Unit; }
namespace GameCore::Definition { class UnitReplace; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"

namespace GameCore::Definition {

class UnitReplacesCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::UnitReplacesCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::UnitReplace> > {
public:
    // XP2 declaration 0x23248a0
    static const char * GetPropertySql();
    // XP2 declaration 0x23248b0
    static void AssignProperty(GameCore::Definition::Unit * unit, GameCore::Definition::UnitReplaceReferenceCollection && replacesCollection);
};

} // namespace GameCore::Definition
