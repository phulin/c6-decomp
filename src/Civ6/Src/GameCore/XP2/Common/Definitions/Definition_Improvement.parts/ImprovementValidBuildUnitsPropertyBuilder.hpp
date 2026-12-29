#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Definition { class Improvement; }
namespace GameCore::Definition { class Improvement_ValidBuildUnit; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"

namespace GameCore::Definition {

class ImprovementValidBuildUnitsPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::ImprovementValidBuildUnitsPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_ValidBuildUnit> > {
public:
    // XP2 declaration 0x2297ed0
    static const char * GetPropertySql();
    // XP2 declaration 0x2297f60
    static void AssignProperty(GameCore::Definition::Improvement * improvement, GameCore::Definition::Improvement_ValidBuildUnitReferenceCollection && validBuildUnits);
};

} // namespace GameCore::Definition
