#include "GameEffects/Requirements/CityLocationMatches.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/Requirements/Scenario.hpp"
#include "FixedPointT.hpp"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x23776f0
const char* CityLocationMatches::GetTypeName() { return "REQUIREMENT_CITY_LOCATION_MATCHES"; }

// Linux XP2 RVA 0x2377700
void CityLocationMatches::GetTypeInfo(GameEffects::TypeInfo& info) {
    info.Description("Check if a city's center district is at the specified location.");
    info.SubjectInterface<GameEffects::ICityInterface>();
    info.Argument("X")
        .ArgumentType("int")
        .IsRequired();
    info.Argument("Y")
        .ArgumentType("int")
        .IsRequired();
}

namespace scenario_events = c6::modifiers::events;

// Linux XP2 RVA 0x25049a0
CityLocationMatches::CityLocationMatches(c6::requirements::Scenario& data) : data_(data) {}

// Linux XP2 RVA 0x2434fc0
CityLocationMatches::~CityLocationMatches() = default;

// Linux XP2 RVA 0x2377770
bool CityLocationMatches::OnInitialize(const c6::requirements::Parameters& parameters) {
    const auto args = data_.Arguments(parameters);
    const c6::PlotCoord target{c6::FixedPointT<8>::AsInt(args.GetNumericValue("X", -256)),
                               c6::FixedPointT<8>::AsInt(args.GetNumericValue("Y", -256))};
    auto* view = data_.Query<scenario_events::CityInterface>(GetSubject());
    if (!view || !target.IsValid()) return false;
    const auto* city = view->GetCity();
    SetState(city && city->GetLocation() == target ? c6::requirements::AlwaysMet : c6::requirements::NeverMet);
    return true;
}

} // namespace GameEffects::Requirements
