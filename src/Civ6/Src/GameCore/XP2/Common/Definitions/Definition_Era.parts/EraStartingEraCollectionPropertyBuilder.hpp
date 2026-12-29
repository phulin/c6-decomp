#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Definition { class Era; }
namespace GameCore::Definition { class StartEra; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"

namespace GameCore::Definition {

class EraStartingEraCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::EraStartingEraCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartEra> > {
public:
    // XP2 declaration 0x2291a50
    static const char * GetPropertySql();
    // XP2 declaration 0x2291ae0
    static void AssignProperty(GameCore::Definition::Era * era, GameCore::Definition::StartEraReferenceCollection && startingEraCollection);
};

} // namespace GameCore::Definition
