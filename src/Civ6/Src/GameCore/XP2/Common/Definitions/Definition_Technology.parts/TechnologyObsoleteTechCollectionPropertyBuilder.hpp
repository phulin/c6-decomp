#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Definition { class Technology; }
namespace GameCore::Definition { class Unit; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"

namespace GameCore::Definition {

class TechnologyObsoleteTechCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::TechnologyObsoleteTechCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Unit> > {
public:
    // XP2 declaration 0x2322340
    static const char * GetPropertySql();
    // XP2 declaration 0x2322350
    static void AssignProperty(GameCore::Definition::Technology * technology, GameCore::Definition::UnitReferenceCollection && obsoleteTechCollection);
};

} // namespace GameCore::Definition
