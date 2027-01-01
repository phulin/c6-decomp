#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Collections_EmergencyCombats.h"

#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"

#include "Civ6/Src/GameCore/XP2/Common/Emergency_Manager.h"

#include "Civ6/Src/GameCore/Shared/Signals.h"

#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"

#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_CombatProposals.h"

#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Memory.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_CollectionFactory.h"

namespace GameEffects::Collections {

// Linux XP2 RVA 0x239c240
// Linux XP2 RVA 0x239c2b0
EmergencyCombats::~EmergencyCombats() {
    m_CombatProposalAdded.Unsubscribe();
    m_CombatProposalRemoved.Unsubscribe();
}

// Linux XP2 RVA 0x239c2d0
const char* EmergencyCombats::GetTypeName() { return "COLLECTION_EMERGENCY_COMBATS"; }

// Linux XP2 RVA 0x239c2e0
void EmergencyCombats::GetTypeInfo(TypeInfo&) {}

// Linux XP2 RVA 0x239c2f0
bool EmergencyCombats::OnInitialize(const CollectionParameters& parameters) {
    m_CombatProposals = nullptr;
    auto* owner = GetOwner()->QueryInterface<IEmergencyInterface>();
    if (!owner) return false;
    m_CombatProposals = &parameters.GameEffects.GetCombatProposals();
#ifdef _MSC_VER
    if (m_CombatProposals)
#endif
    m_CombatProposalAdded = m_CombatProposals->GetCombatProposedEvent().Subscribe(
        // Linux XP2 RVA 0x240c870
        [this](const ModifierObjectReference& object) { OnCombatProposed(object); });
    return true;
}

// Linux XP2 RVA 0x239c3d0
bool EmergencyCombats::GetItems(ModifierObjectReferenceList& items) {
    if (m_CombatProposals) {
        const auto& collection = m_CombatProposals->GetCollection();
        for (const auto& object : collection)
            if (object && ObjectRelevant(object)) items.push_back(object);
    }
    return true;
}

// Linux XP2 RVA 0x239c460
bool EmergencyCombats::ObjectRelevant(const ModifierObjectReference& object) const {
    auto* emergencyInterface = GetOwner()->QueryInterface<IEmergencyInterface>();
    if (emergencyInterface) {
        auto& emergencyManager = GameCore::Emergency::Manager::Edit();
        const auto& emergencyRef = emergencyInterface->GetEmergency();
        auto* pInstance = emergencyManager.EditEmergency(emergencyRef);
        if (pInstance) {
            auto* combatInterface = object->QueryInterface<IProposedCombatInterface>();
            if (combatInterface) {
                const auto* combat = combatInterface->GetCombat();
                if ((combat->AttackingUnit && pInstance->ContainsPlayerID(combat->AttackingUnit->GetOwner())) ||
                    (combat->AttackingDistrict && pInstance->ContainsPlayerID(combat->AttackingDistrict->GetOwner())) ||
                    (combat->DefendingUnit && pInstance->ContainsPlayerID(combat->DefendingUnit->GetOwner())) ||
                    (combat->DefendingDistrict && pInstance->ContainsPlayerID(combat->DefendingDistrict->GetOwner()))) {
                    return true;
                }
            }
        }
    }
    return false;
}

// Linux XP2 RVA 0x239c540
void EmergencyCombats::OnCombatProposed(const ModifierObjectReference& object) {
    if (ObjectRelevant(object)) SimpleCollection::AddItem(object);
}

} // namespace GameEffects::Collections

namespace {

GameEffects::AutoRegister<GameEffects::IModifierCollectionFactory, GameEffects::Factories::CollectionFactory<GameEffects::Collections::EmergencyCombats>> autoregEmergencyCombats;

} // namespace
