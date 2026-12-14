#include "GameEffects/Requirements/UnitDeathKilledBySpecificUnitType.hpp"
#include "c6/modifiers/events/objects/unit_death.hpp"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x23962c0
const char* UnitDeathKilledBySpecificUnitType::GetTypeName() { return "REQUIREMENT_UNITDEATH_KILLED_BY_SPECIFIC_UNIT_TYPE"; }

// Linux XP2 RVA 0x23962d0
void UnitDeathKilledBySpecificUnitType::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x2556480
UnitDeathKilledBySpecificUnitType::UnitDeathKilledBySpecificUnitType(c6::modifiers::events::PlotEvents& data)
    : data_(data) {}

// Linux XP2 RVA 0x24355d0
UnitDeathKilledBySpecificUnitType::~UnitDeathKilledBySpecificUnitType() = default;

// Linux XP2 RVA 0x23962e0
bool UnitDeathKilledBySpecificUnitType::OnInitialize(const c6::requirements::Parameters& parameters) {
    const auto args = data_.Arguments(parameters);
    const auto type = data_.UnitType(args);
    auto* death = dynamic_cast<c6::modifiers::events::UnitDeathInterface*>(data_.Resolve(GetSubject()).get());
    if (!death) return false;
    SetState(type != -1 && death->GetKillerUnitType() == type
        ? c6::requirements::AlwaysMet : c6::requirements::NeverMet);
    return true;
}

} // namespace GameEffects::Requirements
