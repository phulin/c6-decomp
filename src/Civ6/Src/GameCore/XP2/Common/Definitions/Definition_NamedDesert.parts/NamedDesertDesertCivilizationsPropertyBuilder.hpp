#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Definition { class Civilization; }
namespace GameCore::Definition { class NamedDesert; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"

namespace GameCore::Definition {

class NamedDesertDesertCivilizationsPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::NamedDesertDesertCivilizationsPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Civilization> > {
public:
    // XP2 declaration 0x2299ef0
    static const char * GetPropertySql();
    // XP2 declaration 0x2299f30
    static void AssignProperty(GameCore::Definition::NamedDesert * namedDesert, GameCore::Definition::CivilizationReferenceCollection && desertCivilizations);
};

} // namespace GameCore::Definition
