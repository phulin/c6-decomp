#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Definition { class Policy; }
namespace GameCore::Definition { class Technology; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"

namespace GameCore::Definition {

class TechnologyPolicyCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::TechnologyPolicyCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Policy> > {
public:
    // XP2 declaration 0x2322370
    static const char * GetPropertySql();
    // XP2 declaration 0x2322380
    static void AssignProperty(GameCore::Definition::Technology * technology, GameCore::Definition::PolicyReferenceCollection && policyCollection);
};

} // namespace GameCore::Definition
