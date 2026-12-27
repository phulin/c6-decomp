#include "GameEffects/Collections/CombatResults.hpp"
#include "GameCore/Combat/Results.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Message/Signal.inl"
#include "GameEffects/CollectionParameters.hpp"
#include "GameEffects/Functions.hpp"
#include "GameEffects/ICombatResultsInterface.hpp"
#include "GameEffects/IGameInterface.hpp"
#include "GameEffects/Instance.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "au/GameEffects/Collections/CombatResults.cpp.h"

namespace GameEffects::Collections {

// Linux XP2 RVA 0x233fb10
bool CombatResults::IsStreamingCollection() const {
    return true;
}

// Linux XP2 RVA 0x233fad0
const char* CombatResults::GetTypeName() { return "COLLECTION_COMBAT_RESULTS"; }

// Linux XP2 RVA 0x233fae0
void CombatResults::GetTypeInfo(TypeInfo& info) {
    info.CommonName("CombatResults");
    info.Description("A collection of all combat results.");
    info.ContextInterface<GameEffects::IGameInterface>();
    info.SubjectInterface<GameEffects::ICombatResultsInterface>();
}

// Linux XP2 RVA 0x233fa50
// Linux XP2 RVA 0x233fab0
CombatResults::~CombatResults() {
    m_OnCombatOccurredEventHandle.Unsubscribe();
}

// Linux XP2 RVA 0x233fb20
bool CombatResults::OnInitialize(const CollectionParameters& parameters) {
    auto& signals = parameters.GameEffects.GetSignals();
    m_OnCombatOccurredEventHandle = signals.OnCombatOccurred.Subscribe(
        // Linux XP2 RVA 0x23fac30
        [this](const GameCore::Combat::Results& results) {
            OnCombatOccurred(results);
        });
    return true;
}

// Linux XP2 RVA 0x233fbd0
bool CombatResults::GetItems(ModifierObjectReferenceList& items) {
    return false;
}

// Linux XP2 RVA 0x233fbe0
void CombatResults::OnCombatOccurred(const GameCore::Combat::Results& results) {
    SimpleCollection::AddItem(MakeObject(&results));
}

} // namespace GameEffects::Collections

#include "GameEffects/IModifierCollectionFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/CollectionFactory.inl"
#include "GameEffects/Collections/CombatResults.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierCollectionFactory, GameEffects::Factories::CollectionFactory<GameEffects::Collections::CombatResults>> autoregCombatResults;
}
