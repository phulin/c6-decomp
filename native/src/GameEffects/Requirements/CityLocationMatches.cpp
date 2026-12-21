#include "GameEffects/Requirements/CityLocationMatches.hpp"
#include "GameEffects/ICityInterface.hpp"
#include "GameEffects/IModifierObject.hpp"
#include "FixedPointT.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x23776f0
const char * CityLocationMatches::GetTypeName() { return "REQUIREMENT_CITY_LOCATION_MATCHES"; }

} // namespace GameEffects::Requirements

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x2377700
void CityLocationMatches::GetTypeInfo(GameEffects::TypeInfo & info) {
    info.Description("Check if a city's center district is at the specified location.")
        .SubjectInterface<GameEffects::ICityInterface>();
    info.Argument("X")
        .ArgumentType("int")
        .IsRequired();
    info.Argument("Y")
        .ArgumentType("int")
        .IsRequired();
}

// Linux XP2 RVA 0x2377770
bool CityLocationMatches::OnInitialize(const GameEffects::RequirementParameters & parameters) {
    const GameEffects::ArgumentProcessor args(parameters);
    GameCore::PlotCoord location;
    location.x = args.GetNumericValue("X", GameEffects::ArgumentNumeric(-1)).AsInt();
    location.y = args.GetNumericValue("Y", GameEffects::ArgumentNumeric(-1)).AsInt();

    const auto * view = GetSubject()->QueryInterface<GameEffects::ICityInterface>();
    const bool locationValid = location.IsValid();
    bool initialized = false;
    if (view) {
        if (locationValid) {
            const auto * city = view->GetCity();
            SetState(city && city->GetLocation() == location
                ? GameEffects::RequirementState::AlwaysMet
                : GameEffects::RequirementState::NeverMet);
            initialized = true;
        }
    }
    return initialized;
}

} // namespace GameEffects::Requirements
