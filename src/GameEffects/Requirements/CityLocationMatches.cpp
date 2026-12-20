#include "GameEffects/Requirements/CityLocationMatches.hpp"
#include "GameCore/City/Instance.hpp"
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

namespace scenario_events = Simulation::Modifiers::Events;

// Linux XP2 RVA 0x25049a0
CityLocationMatches::CityLocationMatches(Simulation::Requirements::Scenario& data) : data_(data) {}

// Linux XP2 RVA 0x2434fc0
CityLocationMatches::~CityLocationMatches() = default;

// Linux XP2 RVA 0x2377770
bool CityLocationMatches::OnInitialize(const Simulation::Requirements::Parameters& parameters) {
    const auto args = data_.Arguments(parameters);
    const Simulation::PlotCoord target{FixedPointT<8>::AsInt(args.GetNumericValue("X", -256)),
                               FixedPointT<8>::AsInt(args.GetNumericValue("Y", -256))};
    auto* view = data_.Query<scenario_events::CityInterface>(GetSubject());
    if (!view || !target.IsValid()) return false;
    const auto* city = view->GetCity();
    SetState(city && city->GetLocation() == target ? GameEffects::RequirementState::AlwaysMet : GameEffects::RequirementState::NeverMet);
    return true;
}

} // namespace GameEffects::Requirements
