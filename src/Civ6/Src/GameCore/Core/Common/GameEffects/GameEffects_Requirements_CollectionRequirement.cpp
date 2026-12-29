#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Requirements_CollectionRequirement.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_RequirementSet.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_RequirementSystem.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "Civ6/Src/GameCore/Shared/Signals.h"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Memory.h"
#include <algorithm>
#include <iterator>
#include <memory>
#include <utility>

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x23397d0
bool CollectionRequirement::CollectionRequirement_OnInitialize(const GameEffects::RequirementParameters &) { return true; }

// Linux XP2 RVA 0x23397e0
bool CollectionRequirement::OnInitialize(const GameEffects::RequirementParameters& parameters) {
    m_GameEffects = &parameters.GameEffects;

    GameEffects::ArgumentProcessor arguments(parameters);
    m_CollectionId = GameCore::Utilities::MakeHash(
        arguments.GetStringValue("CollectionType", "").c_str());
    m_RequirementSetId = arguments.GetStringValue("RequirementSetId", "");

    auto& collectionFactories = GameEffects::Registry<GameEffects::IModifierCollectionFactory>::GetTypes();
    auto collectionIt = std::find_if(collectionFactories.begin(), collectionFactories.end(),
        // Linux XP2 RVA 0x23f99b0
        [this](const std::unique_ptr<GameEffects::IModifierCollectionFactory>& candidate) {
            return candidate->GetTypeId() == m_CollectionId;
        });
    if (collectionIt != collectionFactories.end()) {
        GameEffects::CollectionParameters params(parameters.GameEffects, GetSubject());
        m_Collection = (*collectionIt)->Create(params);
    }
    if (!m_Collection) return false;

    m_OnCollectionUpdatedEventHandle = m_Collection->GetOnChanged().Subscribe(
        // Linux XP2 RVA 0x23f9aa0
        [this]() { OnCollectionUpdated(); });
    m_OnCollectionItemsAddedOrRemovedHandle = m_Collection->GetOnItemsAddedOrRemoved().Subscribe(
        // Linux XP2 RVA 0x23f9b80
        [this](std::shared_ptr<GameEffects::IModifierObject>&, bool) { OnCollectionUpdated(); });

    UpdateRequirements();
    return CollectionRequirement_OnInitialize(parameters);
}

// Linux XP2 RVA 0x2339bc0
void CollectionRequirement::UpdateRequirements() {
    if (!m_Collection) return;

    GameEffects::ModifierObjectReferenceList pending;
    if (!m_Collection->Items(pending)) return;

    auto it = m_CollectionItemRequirements.begin();
    const auto itemEnd = m_CollectionItemRequirements.end();
    for (; it != itemEnd; ++it) {
        auto& item = *it;
        const auto found = std::find(pending.begin(), pending.end(), std::get<0>(item));
        if (found != pending.end()) {
            pending.erase(found);
            continue;
        }

        auto& requirementSet = std::get<1>(item);
        if (requirementSet) {
            requirementSet->GetOnStateChanged().Unsubscribe(std::get<2>(item));
        }
        std::get<1>(item) = std::shared_ptr<GameEffects::IRequirementSet>{};
        std::get<0>(item) = std::shared_ptr<GameEffects::IModifierObject>{};
    }

    const auto end = std::remove_if(m_CollectionItemRequirements.begin(), m_CollectionItemRequirements.end(),
        // Linux XP2 RVA 0x23f9b90
        [](const Item& item) { return !std::get<0>(item); });
    m_CollectionItemRequirements.erase(end, m_CollectionItemRequirements.end());

    GameEffects::ModifierObjectReference owner = GetSubject();
    auto& requirementSystem = m_GameEffects->GetRequirementSystem();
    ItemList additions;
    additions.reserve(pending.size());
    std::weak_ptr<CollectionRequirement> weak =
        std::static_pointer_cast<CollectionRequirement>(shared_from_this());

    auto listener =
        // Linux XP2 RVA 0x23f9cf0
        [weak](const GameEffects::IRequirementSet*, GameEffects::RequirementState,
               GameEffects::RequirementState) {
            if (auto self = weak.lock()) self->OnRequirementStateChanged();
        };

    for (auto object : pending) {
        if (m_RequirementSetId.empty()) {
            additions.emplace_back(object, nullptr, GameCore::Message::Handle());
        } else {
            auto requirementSet = requirementSystem.GetRequirementSet(owner, object, m_RequirementSetId);
            if (requirementSet) {
                auto handle = requirementSet->GetOnStateChanged().Subscribe(listener);
                additions.emplace_back(object, requirementSet, std::move(handle));
            }
        }
    }

    m_CollectionItemRequirements.reserve(m_CollectionItemRequirements.size() + additions.size());
    m_CollectionItemRequirements.insert(m_CollectionItemRequirements.end(),
        std::make_move_iterator(additions.begin()), std::make_move_iterator(additions.end()));
}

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

namespace GameEffects::Requirements {

const CollectionRequirement::ItemList& CollectionRequirement::GetRequirements() const {
    return m_CollectionItemRequirements;
}

} // namespace GameEffects::Requirements
