#include "GameEffects/Collections/CombatResults.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameEffects/Objects/CombatResults.hpp"

namespace GameEffects::Collections {

// Linux XP2 RVA 0x233fad0
const char* CombatResults::GetTypeName() { return "COLLECTION_COMBAT_RESULTS"; }

// Linux XP2 RVA 0x233fae0
void CombatResults::GetTypeInfo(GameEffects::TypeInfo& info) {
    info.CommonName("CombatResults");
    info.Description("A collection of all combat results.");
    info.ContextInterface<GameEffects::IGameInterface>();
    info.SubjectInterface<GameEffects::ICombatResultsInterface>();
}

// Linux XP2 RVA 0x233fb10
bool CombatResults::IsStreamingCollection() const {
    return true;
}

// Linux XP2 RVA 0x233fbd0
bool CombatResults::GetItems(Simulation::Modifiers::Objects&) {
    return false;
}

// Linux XP2 RVA 0x245cd00
CombatResults::CombatResults(Simulation::Modifiers::Events::PlotEvents& data)
    : data_(data) {}

// Linux XP2 RVA 0x233fa50
// Linux XP2 RVA 0x233fab0
CombatResults::~CombatResults() {
    if (m_OnCombatOccurredEventHandle) m_OnCombatOccurredEventHandle();
}

// Linux XP2 RVA 0x233fbe0
void CombatResults::OnCombatOccurred(const GameCore::Combat::Results& results) {
    AddItem(Simulation::Modifiers::Events::MakeObject(data_.objects, &results));
}

// Linux XP2 RVA 0x233fb20
bool CombatResults::OnInitialize() {
    if (m_OnCombatOccurredEventHandle) m_OnCombatOccurredEventHandle();
    m_OnCombatOccurredEventHandle = data_.Grants().game.GetSignals().combat_occurred.Subscribe(
        // Linux XP2 RVA 0x23fac30
        [this](const GameCore::Combat::Results& results) { OnCombatOccurred(results); });
    return true;
}

} // namespace GameEffects::Collections
