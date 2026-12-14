#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Requirements/SimpleRequirement.hpp"

namespace xp2::GameEffects::Requirements {

class CollectionRequirement : public GameEffects::Requirements::SimpleRequirement {
public:
    // XP2 declaration 0x2339540
    // XP2 declaration 0x23f8980
    virtual ~CollectionRequirement();
private:
    xp2::Type<"GameCore::Message::Handle"> m_OnCollectionUpdatedEventHandle;  // 0x88
    xp2::Type<"GameCore::Message::Handle"> m_OnCollectionItemsAddedOrRemovedHandle;  // 0x98
    GameEffects::Instance * m_GameEffects;  // 0xa8
    GameEffects::CollectionTypeId m_CollectionId;  // 0xb0
    GameEffects::RequirementSetId m_RequirementSetId;  // 0xb8
    GameEffects::ModifierCollectionReference m_Collection;  // 0xd0
    xp2::Type<"GameEffects::Requirements::CollectionRequirement::ItemList"> m_CollectionItemRequirements;  // 0xe0
};

} // namespace xp2::GameEffects::Requirements
