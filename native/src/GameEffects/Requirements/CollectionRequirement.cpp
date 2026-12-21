#include "GameEffects/Requirements/CollectionRequirement.hpp"
#include "FixedPointT.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/IModifierObject.hpp"
#include "GameEffects/IRequirementSet.hpp"
#include "GameEffects/Instance.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "GameEffects/Memory/Allocator.inl"
#include "GameEffects/IModifierCollection.hpp"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x23397d0
bool CollectionRequirement::CollectionRequirement_OnInitialize(const GameEffects::RequirementParameters &) { return true; }

// Linux XP2 RVA 0x233a270
void CollectionRequirement::OnCollectionUpdated() {
    UpdateRequirements();
    Invalidate();
}

// Linux XP2 RVA 0x233a2a0
void CollectionRequirement::OnRequirementStateChanged() { Invalidate(); }

// Linux XP2 RVA 0x2339540
// Linux XP2 RVA 0x23f8980
CollectionRequirement::~CollectionRequirement() {
    for (auto& item : m_CollectionItemRequirements) {
        const auto& set = std::get<1>(item);
        if (set) set->GetOnStateChanged().Unsubscribe(std::get<2>(item));
    }
    if (m_Collection) {
        m_Collection->GetOnChanged().Unsubscribe(m_OnCollectionUpdatedEventHandle);
        m_Collection->GetOnItemsAddedOrRemoved().Unsubscribe(m_OnCollectionItemsAddedOrRemovedHandle);
    }
}

// Linux XP2 RVA 0x2338e40
const CollectionRequirement::ItemList& CollectionRequirement::GetRequirements() const {
    return m_CollectionItemRequirements;
}

// Linux XP2 RVA 0x2339550
RequirementSetReferenceList CollectionRequirement::GetInnerRequirementSets() const {
    RequirementSetReferenceList sets;
    sets.reserve(m_CollectionItemRequirements.size());
    for (const auto& item : m_CollectionItemRequirements) {
        auto set = std::get<1>(item);
        if (set) sets.emplace_back(set);
    }
    return sets;
}

// Linux XP2 RVA 0x2339660
bool CollectionRequirement::References(const ModifierObjectReference& object) const {
    if (SimpleRequirement::References(object)) return true;
    for (const auto& item : m_CollectionItemRequirements) {
        const auto& member = std::get<0>(item);
        if (member && member->GetInstanceId() == object->GetInstanceId()) return true;
        const auto& set = std::get<1>(item);
        if (set && set->References(object)) return true;
    }
    return false;
}

} // namespace GameEffects::Requirements
