#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Definition { class Civic; }
namespace GameCore::Definition { class CivicPrereq; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"

namespace GameCore::Definition {

class CivicPrereqCivicCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::CivicPrereqCivicCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::CivicPrereq> > {
public:
    // XP2 declaration 0x2288ec0
    static const char * GetPropertySql();
    // XP2 declaration 0x2288f50
    static void AssignProperty(GameCore::Definition::Civic * civic, GameCore::Definition::CivicPrereqReferenceCollection && prereqCivicCollection);
};

} // namespace GameCore::Definition
