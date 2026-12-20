#include "Simulation/CityTransfer/Player.hpp"
#include "Simulation/CityTransfer/Roster.hpp"
#include "GameCore/AI/AdjustAllianceYieldFromReligionEffect.hpp"

#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/City/Founding.hpp"
#include "GameCore/City/Transfer.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "GameCore/Game/Religion.hpp"
#include "GameCore/Player/Religion.hpp"
#include "Simulation/YieldAnalysis.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x20dc5e0
GameEffectAnalysis::AnalysisData* AdjustAllianceYieldFromReligionEffect::InitializeData(
    const GameEffects::ArgumentList& arguments) const {
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const float amount = FixedPoint::FromRaw(processor.GetNumericValue("Amount", 0)).AsFloat();
    if (amount == 0.0f) return nullptr;
    auto data = std::make_unique<AllianceYieldData>();
    data->m_Amount = amount;
    return data.release();
}

// Linux XP2 RVA 0x20dc710
bool AdjustAllianceYieldFromReligionEffect::Analyze(
    GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    const auto* data = static_cast<const AllianceYieldData*>(baseData);
    if (!data) return false;
    if (!analysis.Player || analysis.Opponent == PlayerTypes{-1}) return true;
    const auto* game = analysis.Player->game;
    const auto* ally = game ? game->GetPlayer(int(analysis.Opponent)) : nullptr;
    const auto* religion = ally ? ally->GetReligion() : nullptr;
    const auto* roster = analysis.Player->roster;
    if (!religion || !roster) return false;
    const auto* founded = religion->GetReligionCreated(roster->player.world.cities.religions);
    if (!founded) return true;
    FixedPoint income{0};
    const auto* cities = analysis.Player->GetCities();
    if (!cities) return false;
    for (const auto& [id, city] : cities->GetList()) {
        const int followers = city.GetReligion().GetNumFollowers(founded->type);
        const auto yield = YieldTypes(Definitions::GetYieldDefinitions().FindIndex("YIELD_FAITH"));
        income += ValueManager::NormalizeYields(data->m_Amount * FixedPoint{followers}, yield, analysis.Player);
    }
    const auto value = ValueManager::DiscountTimedIncomeStream(
        income, FixedPoint{analysis.DiscountRate}, analysis.StartTurn, analysis.TimeHorizon);
    Simulation::YieldAnalysis::Accumulate(analysis, value.AsInt());
    return true;
}

// Linux XP2 RVA 0x20e0bd0
AdjustAllianceYieldFromReligionEffect::AllianceYieldData::AllianceYieldData() = default;

// Linux XP2 RVA 0x20e2b90
AdjustAllianceYieldFromReligionEffect::AllianceYieldData::~AllianceYieldData() = default;

} // namespace GameCore::AI
