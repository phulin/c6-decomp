#include "GameEffects/Requirements/UnitDeathSpecificUnitType.hpp"
#include "GameEffects/Objects/UnitDeath.hpp"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x2396440
const char* UnitDeathSpecificUnitType::GetTypeName() { return "REQUIREMENT_UNITDEATH_SPECIFIC_UNIT_TYPE"; }

// Linux XP2 RVA 0x2396450
void UnitDeathSpecificUnitType::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x2557460
UnitDeathSpecificUnitType::UnitDeathSpecificUnitType(Simulation::Modifiers::Events::PlotEvents& data)
    : data_(data) {}

// Linux XP2 RVA 0x2435610
UnitDeathSpecificUnitType::~UnitDeathSpecificUnitType() = default;

// Linux XP2 RVA 0x2396460
bool UnitDeathSpecificUnitType::OnInitialize(const Simulation::Requirements::Parameters& parameters) {
    const auto args = data_.Arguments(parameters);
    const auto type = data_.UnitType(args);
    const auto subject = data_.Resolve(GetSubject());
    auto* death = subject ? subject->TryQueryInterface<GameEffects::IUnitDeathInterface>() : nullptr;
    if (!death) return false;
    SetState(type != -1 && death->GetVictimUnitType() == GameCore::UnitTypes(type)
        ? GameEffects::RequirementState::AlwaysMet : GameEffects::RequirementState::NeverMet);
    return true;
}

} // namespace GameEffects::Requirements
