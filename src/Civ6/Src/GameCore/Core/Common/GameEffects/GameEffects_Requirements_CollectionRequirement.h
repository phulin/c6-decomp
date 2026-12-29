#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameEffects { class IModifierObject; }
namespace GameEffects { class IRequirementSet; }
namespace GameEffects { class Instance; }
namespace GameEffects { struct RequirementParameters; }

#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Memory.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Requirements_SimpleRequirement.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"

namespace GameEffects::Requirements {

class CollectionRequirement : public GameEffects::Requirements::SimpleRequirement {
    using Item = std::tuple<std::shared_ptr<GameEffects::IModifierObject>, std::shared_ptr<GameEffects::IRequirementSet>, GameCore::Message::Handle>;
    using ItemList = std::vector<std::tuple<std::shared_ptr<GameEffects::IModifierObject>, std::shared_ptr<GameEffects::IRequirementSet>, GameCore::Message::Handle>, GameEffects::Memory::Allocator<std::tuple<std::shared_ptr<GameEffects::IModifierObject>, std::shared_ptr<GameEffects::IRequirementSet>, GameCore::Message::Handle> > >;
    GameCore::Message::Handle m_OnCollectionUpdatedEventHandle;
    GameCore::Message::Handle m_OnCollectionItemsAddedOrRemovedHandle;
    GameEffects::Instance * m_GameEffects;
    GameEffects::CollectionTypeId m_CollectionId;
    GameEffects::RequirementSetId m_RequirementSetId;
    GameEffects::ModifierCollectionReference m_Collection;
    GameEffects::Requirements::CollectionRequirement::ItemList m_CollectionItemRequirements;
public:
    // XP2 declaration 0x2339540
    // XP2 declaration 0x23f8980
    virtual ~CollectionRequirement();
    // XP2 declaration 0x2339550
    virtual GameEffects::RequirementSetReferenceList GetInnerRequirementSets() const;
    // XP2 declaration 0x2339660
    virtual bool References(const GameEffects::ModifierObjectReference & object) const;
protected:
    // XP2 declaration 0x2338e40
    const GameEffects::Requirements::CollectionRequirement::ItemList & GetRequirements() const;
    // XP2 declaration 0x23397d0
    virtual bool CollectionRequirement_OnInitialize(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x23397e0
    virtual bool OnInitialize(const GameEffects::RequirementParameters & parameters);
private:
    // XP2 declaration 0x233a270
    void OnCollectionUpdated();
    // XP2 declaration 0x233a2a0
    void OnRequirementStateChanged();
    // XP2 declaration 0x2339bc0
    void UpdateRequirements();
};

} // namespace GameEffects::Requirements
