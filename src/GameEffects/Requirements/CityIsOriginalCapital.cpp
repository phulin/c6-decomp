#include "GameEffects/Requirements/CityIsOriginalCapital.hpp"

#include "GameEffects/Requirements/Scenario.hpp"
#include "GameCore/City/Transfer.hpp"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x23771c0
const char* CityIsOriginalCapital::GetTypeName() { return "REQUIREMENT_CITY_IS_ORIGINAL_CAPITAL"; }

// Linux XP2 RVA 0x23771d0
void CityIsOriginalCapital::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23771e0
bool CityIsOriginalCapital::OnInitialize(const c6::requirements::Parameters&) {
    using City = c6::modifiers::events::CityInterface;
    auto* view = data_.Query<City>(GetSubject());
    if (!view) view = data_.Query<City>(GetContext());
    const auto* city = view ? view->GetCity() : nullptr;
    SetState(city && c6::city_transfer::IsOriginalCapital(*city)
                 ? c6::requirements::AlwaysMet : c6::requirements::NeverMet);
    return true;
}

// Linux XP2 RVA 0x2434fa0
CityIsOriginalCapital::~CityIsOriginalCapital() = default;

// Linux XP2 RVA 0x2503190
CityIsOriginalCapital::CityIsOriginalCapital(c6::requirements::Scenario& data) : data_(data) {}

} // namespace GameEffects::Requirements
