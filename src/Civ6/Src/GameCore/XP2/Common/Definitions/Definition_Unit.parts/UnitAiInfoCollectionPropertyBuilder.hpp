#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Definition { class Unit; }
namespace GameCore::Definition { class UnitAiInfo; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"

namespace GameCore::Definition {

class UnitAiInfoCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::UnitAiInfoCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::UnitAiInfo> > {
public:
    // XP2 declaration 0x2323860
    static const char * GetPropertySql();
    // XP2 declaration 0x23238f0
    static void AssignProperty(GameCore::Definition::Unit * unit, GameCore::Definition::UnitAiInfoReferenceCollection && aiInfoCollection);
};

} // namespace GameCore::Definition
