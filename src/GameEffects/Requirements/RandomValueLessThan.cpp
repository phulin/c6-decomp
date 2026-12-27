#include "GameEffects/Requirements/RandomValueLessThan.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "FixedPointT.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/PlotCoordOperations.inl"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "GameEffects/IModifierObject.hpp"
#include "GameEffects/IRandomInterface.hpp"
#include "GameEffects/IPlotInterface.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Map/Plot/CityAttributes.hpp"
#include "GameCore/City/CManager.hpp"
#include "GameCore/Rules/Economic/Functions.hpp"
#include "GameCore/Rules/Economic/Instance.hpp"
#include "GameCore/Utilities/Functions.hpp"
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

#include "GameEffects/IRequirementFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/RequirementFactory.inl"
#include "GameEffects/Requirements/RandomValueLessThan.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::RandomValueLessThan>> autoregRandomValueLessThan;
}
