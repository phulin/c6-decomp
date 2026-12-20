#include "GameCore/AI/AdjustSpaceRaceProductionEffect.hpp"
#include "Simulation/YieldAnalysis.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/AI/CityBuild.hpp"
#include "GameCore/Definition/Project.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/PseudoYield.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Player/Stats.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x20cc220
GameEffectAnalysis::AnalysisData* AdjustSpaceRaceProductionEffect::InitializeData(
    const GameEffects::ArgumentList& arguments) const {
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = FixedPoint::FromRaw(processor.GetNumericValue("Amount", 0)).AsInt();
    if (!amount) return nullptr;
    auto data = std::make_unique<AdjustSpaceRaceData>();
    data->m_amount = float(amount) * 0.01f;
    return data.release();
}

// Linux XP2 RVA 0x20cc360
bool AdjustSpaceRaceProductionEffect::Analyze(
    GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    if (!baseData) return false;
    if (!analysis.City) return true;
    const auto& data = *static_cast<const AdjustSpaceRaceData*>(baseData);
    const auto& city = *analysis.City;
    const auto* owner = Context::Globals::GetMap()->game.GetPlayer(city.GetOwner());
    const auto race = PseudoYieldTypes(Definitions::GetPseudoYieldDefinitions().FindIndex("PSEUDOYIELD_SPACE_RACE"));
    const auto value = ValueManager::NormalizePseudoYields(FixedPoint{1}, race, owner, PlayerTypes{-1});
    for (const auto& row : Definitions::GetProjectDefinitions()) {
        const int index = row->GetCollectionIndex();
        if (!row->IsSpaceRace()) continue;
        if (owner->GetStats()->projects.GetNumProjectsAdvanced(index)) {
            Simulation::YieldAnalysis::Accumulate(analysis, value.AsInt());
            continue;
        }
        const auto* rates = city.yields ? &*city.yields : city.m_pCityBuildAI ? city.m_pCityBuildAI->yields : nullptr;
        if (!rates || !city.queue.effects.projects) return false;
        const auto turns = [&](FixedPoint bonus) {
            return city.queue.GetTurnsLeft({Simulation::ProductionKind::project, index}, {},
                                           rates->GetProductionYield(), bonus.GetRaw());
        };
        const int baseline = turns({});
        const int adjusted = turns(data.m_amount);
        if (adjusted >= analysis.TimeHorizon) continue;
        const FixedPoint discount{analysis.DiscountRate};
        const auto earlier = ValueManager::DiscountFixedAmount(value, discount, adjusted);
        const auto original = ValueManager::DiscountFixedAmount(value, discount, baseline);
        Simulation::YieldAnalysis::Accumulate(analysis, (earlier - original).AsInt());
    }
    return true;
}

// Linux XP2 RVA 0x20dedd0
AdjustSpaceRaceProductionEffect::AdjustSpaceRaceData::AdjustSpaceRaceData() = default;

// Linux XP2 RVA 0x20e18d0
AdjustSpaceRaceProductionEffect::AdjustSpaceRaceData::~AdjustSpaceRaceData() = default;

} // namespace GameCore::AI
