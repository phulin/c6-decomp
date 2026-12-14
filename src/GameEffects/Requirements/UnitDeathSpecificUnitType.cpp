#include "GameEffects/Requirements/UnitDeathSpecificUnitType.hpp"
#include "c6/modifiers/events/objects/unit_death.hpp"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x2396440
const char* UnitDeathSpecificUnitType::GetTypeName() { return "REQUIREMENT_UNITDEATH_SPECIFIC_UNIT_TYPE"; }

// Linux XP2 RVA 0x2396450
void UnitDeathSpecificUnitType::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x2557460
UnitDeathSpecificUnitType::UnitDeathSpecificUnitType(c6::modifiers::events::PlotEvents& data)
    : data_(data) {}

// Linux XP2 RVA 0x2435610
UnitDeathSpecificUnitType::~UnitDeathSpecificUnitType() = default;

// Linux XP2 RVA 0x2396460
bool UnitDeathSpecificUnitType::OnInitialize(const c6::requirements::Parameters& parameters) {
    const auto args = data_.Arguments(parameters);
    const auto type = data_.UnitType(args);
    auto* death = dynamic_cast<c6::modifiers::events::UnitDeathInterface*>(data_.Resolve(GetSubject()).get());
    if (!death) return false;
    SetState(type != -1 && death->GetVictimUnitType() == type
        ? c6::requirements::AlwaysMet : c6::requirements::NeverMet);
    return true;
}

} // namespace GameEffects::Requirements
