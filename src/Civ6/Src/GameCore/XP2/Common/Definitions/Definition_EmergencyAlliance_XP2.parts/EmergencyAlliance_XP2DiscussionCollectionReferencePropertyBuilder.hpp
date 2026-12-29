#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Definition { class Discussion; }
namespace GameCore::Definition { class EmergencyAlliance_XP2; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"

namespace GameCore::Definition {

class EmergencyAlliance_XP2DiscussionCollectionReferencePropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::EmergencyAlliance_XP2DiscussionCollectionReferencePropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Discussion> > {
public:
    // XP2 declaration 0x22904f0
    static const char * GetPropertySql();
    // XP2 declaration 0x2290560
    static void AssignProperty(GameCore::Definition::EmergencyAlliance_XP2 * emergencyAlliance_XP2, GameCore::Definition::DiscussionReferenceCollection && discussionCollectionReference);
};

} // namespace GameCore::Definition
