#include "GameEffects/Collections/EmergencyCombats.hpp"
#include "GameCore/District/Instance.hpp"
#include "GameCore/Emergency/Instance.hpp"
#include "GameCore/Emergency/Manager.hpp"
#include "GameCore/Message/Signal.inl"
#include "GameCore/Unit/Instance.hpp"
#include "GameEffects/CollectionParameters.hpp"
#include "GameEffects/CombatProposals.hpp"
#include "GameEffects/IEmergencyInterface.hpp"
#include "GameEffects/IModifierObject.hpp"
#include "GameEffects/IProposedCombatInterface.hpp"
#include "GameEffects/Instance.hpp"
#include "GameEffects/Memory/Allocator.inl"
#include "GameEffects/ProposedCombat.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "au/GameEffects/Collections/EmergencyCombats.cpp.h"

namespace GameEffects::Collections {

// Linux XP2 RVA 0x239c2e0
void EmergencyCombats::GetTypeInfo(TypeInfo&) {}

// Linux XP2 RVA 0x239c2d0
const char* EmergencyCombats::GetTypeName() { return "COLLECTION_EMERGENCY_COMBATS"; }

// Linux XP2 RVA 0x239c240
// Linux XP2 RVA 0x239c2b0
EmergencyCombats::~EmergencyCombats() {
    m_CombatProposalAdded.Unsubscribe();
    m_CombatProposalRemoved.Unsubscribe();
}

// Linux XP2 RVA 0x239c3d0
bool EmergencyCombats::GetItems(ModifierObjectReferenceList& items) {
    if (!m_CombatProposals) return true;
    const auto& collection = m_CombatProposals->GetCollection();
    for (const auto& object : collection)
        if (object && ObjectRelevant(object)) items.push_back(object);
    return true;
}

// Linux XP2 RVA 0x239c2f0
bool EmergencyCombats::OnInitialize(const CollectionParameters& parameters) {
    m_CombatProposals = nullptr;
    auto* owner = GetOwner()->QueryInterface<IEmergencyInterface>();
    if (!owner) return false;
    m_CombatProposals = &parameters.GameEffects.GetCombatProposals();
    m_CombatProposalAdded = m_CombatProposals->GetCombatProposedEvent().Subscribe(
        // Linux XP2 RVA 0x240c870
        [this](const ModifierObjectReference& object) { OnCombatProposed(object); });
    return true;
}

// Linux XP2 RVA 0x239c460
bool EmergencyCombats::ObjectRelevant(const ModifierObjectReference& object) const {
    auto* owner = GetOwner()->QueryInterface<IEmergencyInterface>();
    if (!owner) return false;
    auto* emergency = GameCore::Emergency::Manager::Edit().EditEmergency(owner->GetEmergency());
    if (emergency) {
        auto* proposal = object->QueryInterface<IProposedCombatInterface>();
        if (!proposal) return false;
        const auto* combat = proposal->GetCombat();
        if (combat->AttackingUnit && emergency->ContainsPlayerID(combat->AttackingUnit->GetOwner())) goto relevant;
        if (combat->AttackingDistrict && emergency->ContainsPlayerID(combat->AttackingDistrict->GetOwner())) goto relevant;
        if (combat->DefendingUnit && emergency->ContainsPlayerID(combat->DefendingUnit->GetOwner())) goto relevant;
        if (combat->DefendingDistrict && emergency->ContainsPlayerID(combat->DefendingDistrict->GetOwner())) goto relevant;
        return false;
    relevant:
        return true;
    }
    return false;
}

// Linux XP2 RVA 0x239c540
void EmergencyCombats::OnCombatProposed(const ModifierObjectReference& object) {
    if (ObjectRelevant(object)) SimpleCollection::AddItem(object);
}

} // namespace GameEffects::Collections

#include "GameEffects/IModifierCollectionFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/CollectionFactory.inl"
#include "GameEffects/Collections/EmergencyCombats.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierCollectionFactory, GameEffects::Factories::CollectionFactory<GameEffects::Collections::EmergencyCombats>> autoregEmergencyCombats;
}
