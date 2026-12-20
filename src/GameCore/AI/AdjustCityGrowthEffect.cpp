#include "GameCore/City/Transfer.hpp"
#include "Simulation/CityTransfer/Player.hpp"
#include "Simulation/CityTransfer/Roster.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/City/Founding.hpp"
#include "GameCore/AI/AdjustCityGrowthEffect.hpp"
#include "GameCore/Game/StartingGrants.hpp"

#include "GameCore/AI/CityBuild.hpp"
#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/Definition/Collections.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameEffects/ArgumentProcessor.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x20c10a0
GameEffectAnalysis::AnalysisData* AdjustCityGrowthEffect::InitializeData(const GameEffects::ArgumentList& arguments) const {
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = FixedPoint::FromRaw(processor.GetNumericValue("Amount", 0)).AsInt();
    if (!amount) return nullptr;
    auto* data = new CityGrowthData;
    data->m_multiplier = float(amount) * 0.01f;
    return data;
}

// Linux XP2 RVA 0x20c11e0
bool AdjustCityGrowthEffect::Analyze(GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    if (!baseData) return false;
    const auto multiplier = static_cast<const CityGrowthData*>(baseData)->m_multiplier;
    FixedPoint surplus{2};
    if (const auto* city = analysis.City) {
        if (!city->m_pCityBuildAI) return false;
        analysis.Yield = YieldTypes{-1};
        const auto& ai = city->GetCityBuildAI();
        const auto& growth = city->GetGrowth();
        const auto& economic = ai.manager().roster().player.world.cities.grants.economic;
        const auto* rates = ai.yields;
        if (!rates && city->yields) rates = &*city->yields;
        const int yield = rates ? rates->GetYield(rates->rules.defs.types.food)
                                : city->city.GetFoodYield(growth.sources, city->GetCitizens());
        surplus = FixedPoint::FromRaw(growth.GetFoodSurplus(city->city, yield, economic));
    }
    const auto food = YieldTypes(Definitions::GetYieldDefinitions().FindIndex("YIELD_FOOD"));
    const auto income = ValueManager::NormalizeYields(surplus * multiplier, food, nullptr);
    const auto value = ValueManager::DiscountTimedIncomeStream(income, FixedPoint{analysis.DiscountRate},
                                                              analysis.StartTurn, analysis.TimeHorizon);
    analysis.ExpectedBonusValue = int(unsigned(analysis.ExpectedBonusValue) + unsigned(value.AsInt()));
    return true;
}

// Linux XP2 RVA 0x20ddd10
AdjustCityGrowthEffect::CityGrowthData::CityGrowthData() = default;

// Linux XP2 RVA 0x20e0fd0
AdjustCityGrowthEffect::CityGrowthData::~CityGrowthData() = default;

} // namespace GameCore::AI
