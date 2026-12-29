#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Definition { class Civilization; }
namespace GameCore::Definition { class StartBiasRiver; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"

namespace GameCore::Definition {

class CivilizationStartBiasRiverCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::CivilizationStartBiasRiverCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartBiasRiver> > {
public:
    // XP2 declaration 0x228a880
    static const char * GetPropertySql();
    // XP2 declaration 0x228a910
    static void AssignProperty(GameCore::Definition::Civilization * civilization, GameCore::Definition::StartBiasRiverReferenceCollection && startBiasRiverCollection);
};

} // namespace GameCore::Definition
