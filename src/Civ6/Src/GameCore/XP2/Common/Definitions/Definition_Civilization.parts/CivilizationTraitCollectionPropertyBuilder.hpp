#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Definition { class Civilization; }
namespace GameCore::Definition { class Trait; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"

namespace GameCore::Definition {

class CivilizationTraitCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::CivilizationTraitCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Trait> > {
public:
    // XP2 declaration 0x228af80
    static const char * GetPropertySql();
    // XP2 declaration 0x228af90
    static void AssignProperty(GameCore::Definition::Civilization * civilization, GameCore::Definition::TraitReferenceCollection && traitCollection);
};

} // namespace GameCore::Definition
