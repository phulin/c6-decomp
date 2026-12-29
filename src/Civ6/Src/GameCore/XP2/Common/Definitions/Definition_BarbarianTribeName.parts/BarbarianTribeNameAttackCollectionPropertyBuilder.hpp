#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Definition { class BarbarianAttackForce; }
namespace GameCore::Definition { class BarbarianTribeName; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"

namespace GameCore::Definition {

class BarbarianTribeNameAttackCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::BarbarianTribeNameAttackCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::BarbarianAttackForce> > {
public:
    // XP2 declaration 0x2283b20
    static const char * GetPropertySql();
    // XP2 declaration 0x2283b50
    static void AssignProperty(GameCore::Definition::BarbarianTribeName * barbarianTribeName, GameCore::Definition::BarbarianAttackForceReferenceCollection && attackCollection);
};

} // namespace GameCore::Definition
