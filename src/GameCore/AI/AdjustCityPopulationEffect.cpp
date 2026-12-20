#include "GameCore/City/Transfer.hpp"
#include "Simulation/CityTransfer/Player.hpp"
#include "Simulation/CityTransfer/Roster.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/City/Founding.hpp"
#include "GameCore/AI/AdjustCityPopulationEffect.hpp"
#include "GameCore/Game/StartingGrants.hpp"

#include "GameCore/AI/CityBuild.hpp"
#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/Definition/Collections.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameEffects/ArgumentProcessor.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x20c1860
GameEffectAnalysis::AnalysisData* AdjustCityPopulationEffect::InitializeData(const GameEffects::ArgumentList& arguments) const {
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = FixedPoint::FromRaw(processor.GetNumericValue("Amount", 0)).AsInt();
    if (!amount) return nullptr;
    auto* data = new CityPopData;
    data->m_amount = amount;
    return data;
}

// Linux XP2 RVA 0x20c1950
bool AdjustCityPopulationEffect::Analyze(GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    if (!baseData) return false;
    if (!analysis.City) return true;
    const int amount = static_cast<const CityPopData*>(baseData)->m_amount;
    unsigned total = 0;
    if (amount > 0) {
        if (!analysis.City->m_pCityBuildAI) return false;
        const auto& ai = analysis.City->GetCityBuildAI();
        const auto& economic = ai.manager().roster().player.world.cities.grants.economic;
        const unsigned population = analysis.City->city.GetPopulation();
        for (int i = 0; i < amount; ++i)
            total += economic.GetGrowthThreshold(int(population + i));
    }
    const auto food = YieldTypes(Definitions::GetYieldDefinitions().FindIndex("YIELD_FOOD"));
    const auto cost = ValueManager::NormalizeYields(FixedPoint{int(total)}, food, nullptr);
    const auto value = ValueManager::DiscountFixedAmount(cost, FixedPoint{analysis.DiscountRate}, analysis.StartTurn);
    analysis.ExpectedBonusValue = int(unsigned(analysis.ExpectedBonusValue) + unsigned(value.AsInt()));
    return true;
}

// Linux XP2 RVA 0x20dddd0
AdjustCityPopulationEffect::CityPopData::CityPopData() = default;

// Linux XP2 RVA 0x20e1090
AdjustCityPopulationEffect::CityPopData::~CityPopData() = default;

} // namespace GameCore::AI
