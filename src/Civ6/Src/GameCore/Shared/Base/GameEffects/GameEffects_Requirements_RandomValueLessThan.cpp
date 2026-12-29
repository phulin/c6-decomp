#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Requirements_RandomValueLessThan.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordOperations.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.h"
#include "Civ6/Src/GameCore/Core/Common/City_CManager.h"
#include "Reconstruction/inc/GameCore/Rules/Economic/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Economic.h"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "au/GameEffects/Requirements/RandomValueLessThan.cpp.h"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x2390e80
const char * RandomValueLessThan::GetTypeName() { return "REQUIREMENT_RANDOM_VALUE_LESS_THAN_OR_EQUAL_TO"; }

// Linux XP2 RVA 0x2390e90
void RandomValueLessThan::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x2390ea0
bool RandomValueLessThan::OnInitialize(const GameEffects::RequirementParameters & parameters) {
    GameEffects::ArgumentProcessor arguments(parameters);
    using Q8 = FixedPointT<8>;
    auto chance = arguments.GetNumericValue("Chance", Q8(0));
    const auto index = arguments.GetNumericValue("Index", Q8(0)).AsInt();
    const auto scaling = arguments.GetStringValue("Scaling", "");
    const bool populationScaling = arguments.GetBooleanValue("PopulationScaling", false);

    const auto & subject = GetSubject();
    auto * random = subject->QueryInterface<GameEffects::IRandomInterface>();
    auto state = GameEffects::RequirementState::NeverMet;
    if (populationScaling) {
        auto * plotInterface = subject->QueryInterface<GameEffects::IPlotInterface>();
        if (plotInterface && plotInterface->GetPlot() && plotInterface->GetPlotLocation().IsValid()) {
            auto * plot = plotInterface->GetPlot();
            const auto * city = GameCore::City::CManager::GetCity(
                plot->GetCityAttributes().GetOwningCity());
            if (city) chance *= Q8(city->GetPopulation());
        }
    }
    if (random) {
        const auto roll = random->GetRandomValue(index);
        if (scaling != "") {
            const int scalingHash = GameCore::Utilities::MakeHash(scaling.c_str());
            const int speed = GameCore::Rules::Economic::Get().AdjustForGameSpeed(
                100, static_cast<GameCore::GameSpeed_ScalingTypes>(scalingHash));
            chance = chance * Q8(100.0f) / Q8(speed);
        }
        if (roll <= chance.AsInt()) {
            state = GameEffects::RequirementState::AlwaysMet;
        }
    }
    SetState(state);
    return true;
}

} // namespace GameEffects::Requirements

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_SimpleRequirementFactory.parts/RequirementFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::RandomValueLessThan>> autoregRandomValueLessThan;
}
