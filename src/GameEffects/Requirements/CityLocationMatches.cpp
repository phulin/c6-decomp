#include "GameEffects/Requirements/CityLocationMatches.hpp"
#include "GameEffects/ICityInterface.hpp"
#include "GameEffects/IModifierObject.hpp"
#include "FixedPointT.inl"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Requirements/CityLocationMatches.cpp.h"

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
    GameEffects::ArgumentProcessor args(parameters);
    GameCore::PlotCoord location;
    location.x = args.GetNumericValue("X", -1).AsInt();
    location.y = args.GetNumericValue("Y", -1).AsInt();

    auto state = RequirementState::NeverMet;
    auto * cityInterface = GetSubject()->QueryInterface<GameEffects::ICityInterface>();
    if (location.IsValid() && cityInterface) {
        const auto * pCity = cityInterface->GetCity();
        if (pCity && pCity->GetLocation() == location) {
            state = RequirementState::AlwaysMet;
        }
        SetState(state);
        return true;
    }
    return false;
}

} // namespace GameEffects::Requirements

#include "GameEffects/IRequirementFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/RequirementFactory.inl"
#include "GameEffects/Requirements/CityLocationMatches.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::CityLocationMatches>> autoregCityLocationMatches;
}
