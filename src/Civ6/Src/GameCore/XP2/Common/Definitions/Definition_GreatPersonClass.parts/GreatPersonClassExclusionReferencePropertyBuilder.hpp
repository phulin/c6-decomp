#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Definition { class ExcludedGreatPersonClass; }
namespace GameCore::Definition { class GreatPersonClass; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"

namespace GameCore::Definition {

class GreatPersonClassExclusionReferencePropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::GreatPersonClassExclusionReferencePropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::ExcludedGreatPersonClass> > {
public:
    // XP2 declaration 0x2295b90
    static const char * GetPropertySql();
    // XP2 declaration 0x2295c20
    static void AssignProperty(GameCore::Definition::GreatPersonClass * greatPersonClass, GameCore::Definition::ExcludedGreatPersonClassReferenceCollection && exclusionReference);
};

} // namespace GameCore::Definition
