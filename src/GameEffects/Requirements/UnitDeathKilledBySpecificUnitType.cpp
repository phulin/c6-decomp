#include "GameEffects/Requirements/UnitDeathKilledBySpecificUnitType.hpp"
#include "GameEffects/Objects/UnitDeath.hpp"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x23962c0
const char* UnitDeathKilledBySpecificUnitType::GetTypeName() { return "REQUIREMENT_UNITDEATH_KILLED_BY_SPECIFIC_UNIT_TYPE"; }

// Linux XP2 RVA 0x23962d0
void UnitDeathKilledBySpecificUnitType::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x2556480
UnitDeathKilledBySpecificUnitType::UnitDeathKilledBySpecificUnitType(Simulation::Modifiers::Events::PlotEvents& data)
    : data_(data) {}

// Linux XP2 RVA 0x24355d0
UnitDeathKilledBySpecificUnitType::~UnitDeathKilledBySpecificUnitType() = default;

// Linux XP2 RVA 0x23962e0
bool UnitDeathKilledBySpecificUnitType::OnInitialize(const Simulation::Requirements::Parameters& parameters) {
    const auto args = data_.Arguments(parameters);
    const auto type = data_.UnitType(args);
    const auto subject = data_.Resolve(GetSubject());
    auto* death = subject ? subject->TryQueryInterface<GameEffects::IUnitDeathInterface>() : nullptr;
    if (!death) return false;
    SetState(type != -1 && death->GetKillerUnitType() == GameCore::UnitTypes(type)
        ? GameEffects::RequirementState::AlwaysMet : GameEffects::RequirementState::NeverMet);
    return true;
}

} // namespace GameEffects::Requirements
