#include "GameEffects/Requirements/UnitDeathKilledByUnit.hpp"
#include "GameEffects/Objects/UnitDeath.hpp"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x23963a0
const char* UnitDeathKilledByUnit::GetTypeName() { return "REQUIREMENT_UNITDEATH_KILLED_BY_UNIT"; }

// Linux XP2 RVA 0x23963b0
void UnitDeathKilledByUnit::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x2556c80
UnitDeathKilledByUnit::UnitDeathKilledByUnit(Simulation::Modifiers::Events::PlotEvents& data)
    : data_(data) {}

// Linux XP2 RVA 0x24355f0
UnitDeathKilledByUnit::~UnitDeathKilledByUnit() = default;

// Linux XP2 RVA 0x23963c0
bool UnitDeathKilledByUnit::OnInitialize(const Simulation::Requirements::Parameters&) {
    const auto subject = data_.Resolve(GetSubject());
    auto* death = subject ? subject->TryQueryInterface<GameEffects::IUnitDeathInterface>() : nullptr;
    if (!death) return false;
    SetState(death->GetKillerUnitType() != GameCore::UnitTypes(-1)
        ? GameEffects::RequirementState::AlwaysMet : GameEffects::RequirementState::NeverMet);
    return true;
}

} // namespace GameEffects::Requirements
