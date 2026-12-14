#include "GameEffects/Requirements/UnitDeathKilledByUnit.hpp"
#include "c6/modifiers/events/objects/unit_death.hpp"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x23963a0
const char* UnitDeathKilledByUnit::GetTypeName() { return "REQUIREMENT_UNITDEATH_KILLED_BY_UNIT"; }

// Linux XP2 RVA 0x23963b0
void UnitDeathKilledByUnit::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x2556c80
UnitDeathKilledByUnit::UnitDeathKilledByUnit(c6::modifiers::events::PlotEvents& data)
    : data_(data) {}

// Linux XP2 RVA 0x24355f0
UnitDeathKilledByUnit::~UnitDeathKilledByUnit() = default;

// Linux XP2 RVA 0x23963c0
bool UnitDeathKilledByUnit::OnInitialize(const c6::requirements::Parameters&) {
    auto* death = dynamic_cast<c6::modifiers::events::UnitDeathInterface*>(data_.Resolve(GetSubject()).get());
    if (!death) return false;
    SetState(death->GetKillerUnitType() != -1
        ? c6::requirements::AlwaysMet : c6::requirements::NeverMet);
    return true;
}

} // namespace GameEffects::Requirements
