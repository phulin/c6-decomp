#include "GameEffects/Requirements/CityIsOriginalCapital.hpp"

#include "GameEffects/Requirements/Scenario.hpp"
#include "GameCore/City/Transfer.hpp"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x23771c0
const char* CityIsOriginalCapital::GetTypeName() { return "REQUIREMENT_CITY_IS_ORIGINAL_CAPITAL"; }

// Linux XP2 RVA 0x23771d0
void CityIsOriginalCapital::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23771e0
bool CityIsOriginalCapital::OnInitialize(const Simulation::Requirements::Parameters&) {
    using City = Simulation::Modifiers::Events::CityInterface;
    auto* view = data_.Query<City>(GetSubject());
    if (!view) view = data_.Query<City>(GetContext());
    const auto* city = view ? view->GetCity() : nullptr;
    SetState(city && Simulation::CityTransfer::IsOriginalCapital(*city)
                 ? GameEffects::RequirementState::AlwaysMet : GameEffects::RequirementState::NeverMet);
    return true;
}

// Linux XP2 RVA 0x2434fa0
CityIsOriginalCapital::~CityIsOriginalCapital() = default;

// Linux XP2 RVA 0x2503190
CityIsOriginalCapital::CityIsOriginalCapital(Simulation::Requirements::Scenario& data) : data_(data) {}

} // namespace GameEffects::Requirements
