#include "GameCore/Player/ComponentID.inl"
#include "GameEffects/Collections/UnitCombat.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameEffects/CollectionParameters.hpp"
#include "GameEffects/CombatProposals.hpp"
#include "GameEffects/IModifierObject.hpp"
#include "GameEffects/IProposedCombatInterface.hpp"
#include "GameEffects/IUnitInterface.hpp"
#include "GameEffects/Instance.hpp"
#include "GameEffects/Memory/Allocator.inl"
#include "GameEffects/ProposedCombat.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "au/GameEffects/Collections/UnitCombat.cpp.h"

namespace GameEffects::Collections {

// Linux XP2 RVA 0x23433d0
void UnitCombat::GetTypeInfo(TypeInfo&) {}

// Linux XP2 RVA 0x23433c0
const char* UnitCombat::GetTypeName() { return "COLLECTION_UNIT_COMBAT"; }

// Linux XP2 RVA 0x2343340
// Linux XP2 RVA 0x23433a0
UnitCombat::~UnitCombat() {
    m_CombatProposalAdded.Unsubscribe();
}

// Linux XP2 RVA 0x23433e0
bool UnitCombat::GetItems(ModifierObjectReferenceList& items) {
    if (!m_CombatProposals) return true;
    const auto& collection = m_CombatProposals->GetCollection();
    items.reserve(collection.size());
    for (const auto& object : collection)
        if (object && ObjectRelevant(object)) items.push_back(object);
    return true;
}

// Linux XP2 RVA 0x23434f0
bool UnitCombat::OnInitialize(const CollectionParameters& parameters) {
    m_CombatProposals = nullptr;
    auto* owner = GetOwner()->QueryInterface<IUnitInterface>();
    if (!owner) return false;
    const auto* unit = owner->GetUnit();
    if (unit) {
        m_UnitId = unit->GetComponentID();
        parameters.GameEffects.GetSignals();
        m_CombatProposals = &parameters.GameEffects.GetCombatProposals();
        m_CombatProposalAdded = m_CombatProposals->WhenUnitCombatProposed(m_UnitId,
            // Linux XP2 RVA 0x23fca90
            [this](const ModifierObjectReference& object) { OnCombatProposed(object); });
        return true;
    }
    return false;
}

// Linux XP2 RVA 0x2343490
bool UnitCombat::ObjectRelevant(const ModifierObjectReference& object) const {
    auto* combatInterface = object->QueryInterface<IProposedCombatInterface>();
    if (combatInterface) {
        const auto* combat = combatInterface->GetCombat();
        if (combat->HasUnit(m_UnitId)) return true;
    }
    return false;
}

// Linux XP2 RVA 0x2343790
void UnitCombat::OnCombatProposed(const ModifierObjectReference& object) {
    SimpleCollection::AddItem(object);
}

} // namespace GameEffects::Collections

#include "GameEffects/IModifierCollectionFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/CollectionFactory.inl"
#include "GameEffects/Collections/UnitCombat.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierCollectionFactory, GameEffects::Factories::CollectionFactory<GameEffects::Collections::UnitCombat>> autoregUnitCombat;
}
