#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Definition { class District; }
namespace GameCore::Definition { class DistrictReplace; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"

namespace GameCore::Definition {

class DistrictReplacedByCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::DistrictReplacedByCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::DistrictReplace> > {
public:
    // XP2 declaration 0x228f1a0
    static const char * GetPropertySql();
    // XP2 declaration 0x228f230
    static void AssignProperty(GameCore::Definition::District * district, GameCore::Definition::DistrictReplaceReferenceCollection && replacedByCollection);
};

} // namespace GameCore::Definition
