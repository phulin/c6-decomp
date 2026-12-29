#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Definition { class Boost; }
namespace GameCore::Definition { class Technology; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"

namespace GameCore::Definition {

class TechnologyBoostCollectionReferencePropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::TechnologyBoostCollectionReferencePropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Boost> > {
public:
    // XP2 declaration 0x2321ed0
    static const char * GetPropertySql();
    // XP2 declaration 0x2321ee0
    static void AssignProperty(GameCore::Definition::Technology * technology, GameCore::Definition::BoostReferenceCollection && boostCollectionReference);
};

} // namespace GameCore::Definition
