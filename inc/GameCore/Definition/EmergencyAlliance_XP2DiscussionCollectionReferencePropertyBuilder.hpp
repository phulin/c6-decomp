#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class Discussion; }
namespace GameCore::Definition { class EmergencyAlliance_XP2; }

#include "GameCore/Definition/CollectionPropertyBuilder.hpp"
#include "GameCore/Definition/DefinitionReferenceCollection.hpp"
#include "GameCore/Definition/DiscussionReferenceCollection.hpp"

namespace GameCore::Definition {

class EmergencyAlliance_XP2DiscussionCollectionReferencePropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::EmergencyAlliance_XP2DiscussionCollectionReferencePropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Discussion> > {
public:
    // XP2 declaration 0x22904f0
    static const char * GetPropertySql();
    // XP2 declaration 0x2290560
    static void AssignProperty(GameCore::Definition::EmergencyAlliance_XP2 * emergencyAlliance_XP2, GameCore::Definition::DiscussionReferenceCollection && discussionCollectionReference);
};

} // namespace GameCore::Definition
