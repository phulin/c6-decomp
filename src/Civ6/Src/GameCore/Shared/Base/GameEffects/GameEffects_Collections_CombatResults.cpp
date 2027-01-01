#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Collections_CombatResults.h"

#include "Civ6/Src/GameCore/XP2/Common/Combat_Results.h"

#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"

#include "Civ6/Src/GameCore/Shared/Signals.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"

#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_ExternalTypes.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Utilities.h"

#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_CollectionFactory.h"

namespace GameEffects::Collections {

// Linux XP2 RVA 0x233fa50
// Linux XP2 RVA 0x233fab0
CombatResults::~CombatResults() {
    m_OnCombatOccurredEventHandle.Unsubscribe();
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

// Linux XP2 RVA 0x233fb10
bool CombatResults::IsStreamingCollection() const {
    return true;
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

namespace {

GameEffects::AutoRegister<GameEffects::IModifierCollectionFactory, GameEffects::Factories::CollectionFactory<GameEffects::Collections::CombatResults>> autoregCombatResults;

} // namespace
