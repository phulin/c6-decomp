#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Definition { class CongressAiChange; }
namespace GameCore::Definition { class Discussion; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"

namespace GameCore::Definition {

class DiscussionAiChangeCollectionReferencePropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::DiscussionAiChangeCollectionReferencePropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::CongressAiChange> > {
public:
    // XP2 declaration 0x228cdc0
    static const char * GetPropertySql();
    // XP2 declaration 0x228ce70
    static void AssignProperty(GameCore::Definition::Discussion * discussion, GameCore::Definition::CongressAiChangeReferenceCollection && aiChangeCollectionReference);
};

} // namespace GameCore::Definition
