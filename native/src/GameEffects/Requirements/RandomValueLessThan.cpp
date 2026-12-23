#include "GameEffects/Requirements/RandomValueLessThan.hpp"
#include "FixedPointT.hpp"
#include "GameCore/City/Instance.hpp"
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
        auto * plot = subject->QueryInterface<GameEffects::IPlotInterface>();
        if (plot && plot->GetPlot() && plot->GetPlotLocation().IsValid()) {
            const auto * city = GameCore::City::CManager::GetCity(
                plot->GetPlot()->GetCityAttributes().GetOwningCity());
            if (city) chance *= Q8(city->GetPopulation());
        }
    }
    if (random) {
        const auto roll = random->GetRandomValue(index);
        if (scaling != "") {
            const auto scalingHash = GameCore::Utilities::MakeHash(scaling.c_str());
            auto & economic = GameCore::Rules::Economic::Get();
            const auto speed = economic.AdjustForGameSpeed(
                100, static_cast<GameCore::GameSpeed_ScalingTypes>(scalingHash));
            chance = chance * Q8(100.0f) / Q8(speed);
        }
        state = roll <= chance.AsInt() ? GameEffects::RequirementState::AlwaysMet
                                       : GameEffects::RequirementState::NeverMet;
    }
    SetState(state);
    return true;
}

} // namespace GameEffects::Requirements
