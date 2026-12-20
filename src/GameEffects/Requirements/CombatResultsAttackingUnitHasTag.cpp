#include "GameCore/Tag/Repository.hpp"
#include "GameCore/Unit/Experience.hpp"
#include "Simulation/Initialization/UnitType.hpp"
#include "GameEffects/Requirements/CombatResultsAttackingUnitHasTag.hpp"
#include "GameEffects/Objects/CombatResults.hpp"
#include "GameCore/Combat/Ranged.hpp"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x2377eb0
const char* CombatResultsAttackingUnitHasTag::GetTypeName() { return "REQUIREMENT_COMBAT_RESULTS_ATTACKING_UNIT_HAS_TAG"; }

// Linux XP2 RVA 0x2377ec0
void CombatResultsAttackingUnitHasTag::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x2507100
CombatResultsAttackingUnitHasTag::CombatResultsAttackingUnitHasTag(Simulation::Modifiers::Events::PlotEvents& data)
    : data_(data) {}

// Linux XP2 RVA 0x2435040
CombatResultsAttackingUnitHasTag::~CombatResultsAttackingUnitHasTag() = default;

// Linux XP2 RVA 0x2377ed0
bool CombatResultsAttackingUnitHasTag::OnInitialize(const Simulation::Requirements::Parameters& parameters) {
    const auto args = data_.Arguments(parameters);
    const auto subject = data_.Resolve(GetSubject());
    auto* view = subject ? subject->QueryInterface<GameEffects::ICombatResultsInterface>() : nullptr;
    const auto* results = view ? view->GetCombatResults() : nullptr;
    const auto* unit = results ? results->GetUnit(Simulation::RangedOperations::Slot::attacker) : nullptr;
    const auto* def = unit ? unit->xp.state.unit.GetDefinition(data_.Grants()) : nullptr;
    SetState(def && data_.tags.HasTag(def->hash, args.GetStringValue("Tag", "").c_str())
        ? GameEffects::RequirementState::AlwaysMet : GameEffects::RequirementState::NeverMet);
    return true;
}

} // namespace GameEffects::Requirements
