#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Definition { class CommemorationModifiers; }
namespace GameCore::Definition { class CommemorationType; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"

namespace GameCore::Definition {

class CommemorationTypeCommemorationCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::CommemorationTypeCommemorationCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::CommemorationModifiers> > {
public:
    // XP2 declaration 0x228b360
    static const char * GetPropertySql();
    // XP2 declaration 0x228b410
    static void AssignProperty(GameCore::Definition::CommemorationType * commemorationType, GameCore::Definition::CommemorationModifiersReferenceCollection && commemorationCollection);
};

} // namespace GameCore::Definition
