#include "GameEffects/Requirements/CombatResultsDefenderIsDistrict.hpp"
#include "GameEffects/Objects/CombatResults.hpp"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x2377fd0
const char* CombatResultsDefenderIsDistrict::GetTypeName() { return "REQUIREMENT_COMBAT_RESULTS_DEFENDER_IS_DISTRICT"; }

// Linux XP2 RVA 0x2377fe0
void CombatResultsDefenderIsDistrict::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x25078e0
CombatResultsDefenderIsDistrict::CombatResultsDefenderIsDistrict(Simulation::Modifiers::Events::PlotEvents& data)
    : data_(data) {}

// Linux XP2 RVA 0x2435060
CombatResultsDefenderIsDistrict::~CombatResultsDefenderIsDistrict() = default;

// Linux XP2 RVA 0x2377ff0
bool CombatResultsDefenderIsDistrict::OnInitialize(const Simulation::Requirements::Parameters&) {
    const auto subject = data_.Resolve(GetSubject());
    auto* view = subject ? subject->QueryInterface<GameEffects::ICombatResultsInterface>() : nullptr;
    const auto* results = view ? view->GetCombatResults() : nullptr;
    SetState(results && results->GetDistrict(Simulation::RangedOperations::Slot::defender)
        ? GameEffects::RequirementState::AlwaysMet : GameEffects::RequirementState::NeverMet);
    return true;
}

} // namespace GameEffects::Requirements
