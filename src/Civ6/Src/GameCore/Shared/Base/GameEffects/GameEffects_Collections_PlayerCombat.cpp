#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Collections_PlayerCombat.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_CombatProposals.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Memory.parts/Allocator.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "au/GameEffects/Collections/PlayerCombat.cpp.h"

namespace GameEffects::Collections {

// Linux XP2 RVA 0x23413c0
void PlayerCombat::GetTypeInfo(TypeInfo&) {}

// Linux XP2 RVA 0x23413b0
const char* PlayerCombat::GetTypeName() { return "COLLECTION_PLAYER_COMBAT"; }

// Linux XP2 RVA 0x2341330
// Linux XP2 RVA 0x2341390
PlayerCombat::~PlayerCombat() {
    m_CombatProposalAdded.Unsubscribe();
}

// Linux XP2 RVA 0x23413d0
bool PlayerCombat::GetItems(ModifierObjectReferenceList& items) {
    if (!m_CombatProposals) return true;
    const auto& collection = m_CombatProposals->GetCollection();
    items.reserve(collection.size());
    for (const auto& object : collection)
        if (object && ObjectRelevant(object)) items.push_back(object);
    return true;
}

// Linux XP2 RVA 0x23414d0
bool PlayerCombat::OnInitialize(const CollectionParameters& parameters) {
    m_CombatProposals = nullptr;
    auto* owner = GetOwner()->QueryInterface<IPlayerInterface>();
    if (!owner) return false;
    const auto id = owner->GetPlayerId();
    if (id != GameCore::PlayerTypes::NO_PLAYER) {
        m_PlayerId = id;
        m_CombatProposals = &parameters.GameEffects.GetCombatProposals();
        m_CombatProposalAdded = m_CombatProposals->WhenPlayerCombatProposed(id,
            // Linux XP2 RVA 0x23fb8d0
            [this](const ModifierObjectReference& object) { OnCombatProposed(object); });
        return true;
    }
    return false;
}

// Linux XP2 RVA 0x2341490
bool PlayerCombat::ObjectRelevant(const ModifierObjectReference& object) const {
    auto* combatInterface = object->QueryInterface<IProposedCombatInterface>();
    if (combatInterface) {
        const auto* combat = combatInterface->GetCombat();
        if (combat->HasPlayer(m_PlayerId)) return true;
    }
    return false;
}

// Linux XP2 RVA 0x2341740
void PlayerCombat::OnCombatProposed(const ModifierObjectReference& object) {
    SimpleCollection::AddItem(object);
}

} // namespace GameEffects::Collections

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_CollectionFactory.parts/CollectionFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierCollectionFactory, GameEffects::Factories::CollectionFactory<GameEffects::Collections::PlayerCombat>> autoregPlayerCombat;
}
