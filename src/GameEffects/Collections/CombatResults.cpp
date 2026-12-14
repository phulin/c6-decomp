#include "GameEffects/Collections/CombatResults.hpp"
#include "GameEffects/type_info.hpp"
#include "c6/initialization/player_events.hpp"
#include "c6/modifiers/events/objects/combat_results.hpp"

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
bool CombatResults::GetItems(c6::modifiers::Objects&) {
    return false;
}

// Linux XP2 RVA 0x245cd00
CombatResults::CombatResults(c6::modifiers::events::PlotEvents& data)
    : data_(data) {}

// Linux XP2 RVA 0x233fa50
// Linux XP2 RVA 0x233fab0
CombatResults::~CombatResults() {
    if (m_OnCombatOccurredEventHandle) m_OnCombatOccurredEventHandle();
}

// Linux XP2 RVA 0x233fbe0
void CombatResults::OnCombatOccurred(const c6::ranged_operations::Results& results) {
    AddItem(c6::modifiers::events::MakeObject(data_.objects, &results));
}

// Linux XP2 RVA 0x233fb20
bool CombatResults::OnInitialize() {
    if (m_OnCombatOccurredEventHandle) m_OnCombatOccurredEventHandle();
    m_OnCombatOccurredEventHandle = data_.Grants().game.GetSignals().combat_occurred.Subscribe(
        // Linux XP2 RVA 0x23fac30
        [this](const c6::ranged_operations::Results& results) { OnCombatOccurred(results); });
    return true;
}

} // namespace GameEffects::Collections
