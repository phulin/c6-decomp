#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Definition { class Civilization; }
namespace GameCore::Definition { class NamedSea; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"

namespace GameCore::Definition {

class NamedSeaSeaCivilizationsPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::NamedSeaSeaCivilizationsPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Civilization> > {
public:
    // XP2 declaration 0x229a440
    static const char * GetPropertySql();
    // XP2 declaration 0x229a480
    static void AssignProperty(GameCore::Definition::NamedSea * namedSea, GameCore::Definition::CivilizationReferenceCollection && seaCivilizations);
};

} // namespace GameCore::Definition
