#include "GameEffects/Collections/AllianceCombats.hpp"
#include "GameCore/Message/Signal.inl"
#include "GameEffects/CollectionParameters.hpp"
#include "GameEffects/CombatProposals.hpp"
#include "GameEffects/IAllianceInterface.hpp"
#include "GameEffects/IModifierObject.hpp"
#include "GameEffects/IProposedCombatInterface.hpp"
#include "GameEffects/Instance.hpp"
#include "GameEffects/Memory/Allocator.inl"
#include "GameEffects/ProposedCombat.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "au/GameEffects/Collections/AllianceCombats.cpp.h"

namespace GameEffects::Collections {

// Linux XP2 RVA 0x23997b0
void AllianceCombats::GetTypeInfo(TypeInfo&) {}

// Linux XP2 RVA 0x23997a0
const char* AllianceCombats::GetTypeName() { return "COLLECTION_ALLIANCE_COMBATS"; }

// Linux XP2 RVA 0x2399710
// Linux XP2 RVA 0x2399780
AllianceCombats::~AllianceCombats() {
    m_CombatProposalAdded.Unsubscribe();
    m_CombatProposalRemoved.Unsubscribe();
}

// Linux XP2 RVA 0x23998c0
bool AllianceCombats::GetItems(ModifierObjectReferenceList& items) {
    if (!m_CombatProposals) return true;
    const auto& collection = m_CombatProposals->GetCollection();
    for (const auto& object : collection)
        if (object && ObjectRelevant(object)) items.push_back(object);
    return true;
}

// Linux XP2 RVA 0x23997c0
bool AllianceCombats::OnInitialize(const CollectionParameters& parameters) {
    m_CombatProposals = nullptr;
    auto* owner = GetOwner()->QueryInterface<IAllianceInterface>();
    if (!owner) return false;
    const auto alliance = owner->GetAlliance();
    m_PlayerA = std::get<0>(alliance);
    m_PlayerB = std::get<1>(alliance);
    m_CombatProposals = &parameters.GameEffects.GetCombatProposals();
    m_CombatProposalAdded = m_CombatProposals->GetCombatProposedEvent().Subscribe(
        // Linux XP2 RVA 0x240b220
        [this](const ModifierObjectReference& object) { OnCombatProposed(object); });
    return true;
}

// Linux XP2 RVA 0x2399950
bool AllianceCombats::ObjectRelevant(const ModifierObjectReference& object) const {
    auto* proposal = object->QueryInterface<IProposedCombatInterface>();
    if (!proposal) return false;
    const auto* combat = proposal->GetCombat();
    if (m_PlayerA != GameCore::PlayerTypes::NO_PLAYER && combat->HasPlayer(m_PlayerA)) return true;
    if (m_PlayerB != GameCore::PlayerTypes::NO_PLAYER && combat->HasPlayer(m_PlayerB)) return true;
    return false;
}

// Linux XP2 RVA 0x23999b0
void AllianceCombats::OnCombatProposed(const ModifierObjectReference& object) {
    if (ObjectRelevant(object)) SimpleCollection::AddItem(object);
}

} // namespace GameEffects::Collections

#include "GameEffects/IModifierCollectionFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/CollectionFactory.inl"
#include "GameEffects/Collections/AllianceCombats.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierCollectionFactory, GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllianceCombats>> autoregAllianceCombats;
}
