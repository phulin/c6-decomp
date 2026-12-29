#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Requirements_CityLocationMatches.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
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

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_SimpleRequirementFactory.parts/RequirementFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::CityLocationMatches>> autoregCityLocationMatches;
}
