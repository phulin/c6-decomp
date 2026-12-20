#include "GameCore/AI/AdjustProjectProductionEffect.hpp"
#include "Simulation/YieldAnalysis.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/City/Founding.hpp"
#include "GameCore/AI/CityBuild.hpp"
#include "GameCore/Definition/Project.hpp"
#include "GameCore/Game/Initialization.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x20cb460
GameEffectAnalysis::AnalysisData* AdjustProjectProductionEffect::InitializeData(
    const GameEffects::ArgumentList& arguments) const {
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = FixedPoint::FromRaw(processor.GetNumericValue("Amount", 0)).AsInt();
    const auto project = processor.GetDefinitionIndex("ProjectType", Definitions::GetProjectDefinitions(), UINT32_MAX);
    if (!amount) return nullptr;
    auto data = std::make_unique<ProjectProductionData>();
    data->m_amount = float(amount) * 0.01f;
    data->m_project = ProjectTypes(project);
    return data.release();
}

// Linux XP2 RVA 0x20cb5d0
bool AdjustProjectProductionEffect::Analyze(
    GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    if (!baseData || !analysis.Player) return false;
    const auto& data = *static_cast<const ProjectProductionData*>(baseData);
    const auto project = data.m_project == ProjectTypes{-1} ? analysis.Project : data.m_project;
    if (project == ProjectTypes{-1}) return true;
    const auto production = YieldTypes(Definitions::GetYieldDefinitions().FindIndex("YIELD_PRODUCTION"));
    FixedPoint best{};
    const auto consider = [&](const City::Instance& city) {
        if (!city.queue.CanAdvance(int(project))) return;
        const auto* rates = city.yields ? &*city.yields : city.m_pCityBuildAI ? city.m_pCityBuildAI->yields : nullptr;
        if (!rates) throw std::logic_error("project analysis needs city production");
        const auto yield = FixedPoint::FromRaw(rates->GetYield(int(production)));
        if (yield > best) best = yield;
    };
    if (data.m_amount > FixedPoint{}) {
        if (analysis.City) consider(*analysis.City);
    } else {
        const int count = analysis.Player->GetCities()->Size();
        const auto& game = *analysis.Player->game;
        for (int id : game.GetAliveMajors()) {
            const auto& other = game.players[id];
            if (&other == analysis.Player) continue;
            for (const auto& [slot, city] : other.GetCities()->GetList()) consider(city);
        }
        best /= FixedPoint{count ? count : 1};
        best = -best;
    }
    const auto income = ValueManager::NormalizeYields(best * data.m_amount, production, analysis.Player);
    const auto value = ValueManager::DiscountTimedIncomeStream(income, FixedPoint{analysis.DiscountRate},
                                                               analysis.StartTurn, analysis.TimeHorizon);
    Simulation::YieldAnalysis::Accumulate(analysis, value.AsInt());
    return true;
}

// Linux XP2 RVA 0x20decb0
AdjustProjectProductionEffect::ProjectProductionData::ProjectProductionData() = default;

// Linux XP2 RVA 0x20e1850
AdjustProjectProductionEffect::ProjectProductionData::~ProjectProductionData() = default;

} // namespace GameCore::AI
