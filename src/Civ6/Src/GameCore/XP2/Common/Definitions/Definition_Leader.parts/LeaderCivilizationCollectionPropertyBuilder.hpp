#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Definition { class Civilization; }
namespace GameCore::Definition { class Leader; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"

namespace GameCore::Definition {

class LeaderCivilizationCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::LeaderCivilizationCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Civilization> > {
public:
    // XP2 declaration 0x2299040
    static const char * GetPropertySql();
    // XP2 declaration 0x22990f0
    static void AssignProperty(GameCore::Definition::Leader * leader, GameCore::Definition::CivilizationReferenceCollection && civilizationCollection);
};

} // namespace GameCore::Definition
