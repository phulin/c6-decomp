#include "GameEffects/Requirements/CombatResultsDefenderIsDistrict.hpp"
#include "c6/modifiers/events/objects/combat_results.hpp"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x2377fd0
const char* CombatResultsDefenderIsDistrict::GetTypeName() { return "REQUIREMENT_COMBAT_RESULTS_DEFENDER_IS_DISTRICT"; }

// Linux XP2 RVA 0x2377fe0
void CombatResultsDefenderIsDistrict::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x25078e0
CombatResultsDefenderIsDistrict::CombatResultsDefenderIsDistrict(c6::modifiers::events::PlotEvents& data)
    : data_(data) {}

// Linux XP2 RVA 0x2435060
CombatResultsDefenderIsDistrict::~CombatResultsDefenderIsDistrict() = default;

// Linux XP2 RVA 0x2377ff0
bool CombatResultsDefenderIsDistrict::OnInitialize(const c6::requirements::Parameters&) {
    auto* view = dynamic_cast<c6::modifiers::events::CombatResultsInterface*>(data_.Resolve(GetSubject()).get());
    const auto* results = view ? view->GetCombatResults() : nullptr;
    SetState(results && results->GetDistrict(c6::ranged_operations::Slot::defender)
        ? c6::requirements::AlwaysMet : c6::requirements::NeverMet);
    return true;
}

} // namespace GameEffects::Requirements
