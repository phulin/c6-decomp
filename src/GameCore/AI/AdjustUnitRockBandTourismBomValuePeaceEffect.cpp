#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/AI/AdjustUnitRockBandTourismBomValuePeaceEffect.hpp"

#include "GameCore/AI/WarEvaluation.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Game/GlobalParameters.hpp"
#include "GameCore/Player/Culture.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameEffects/Requirements/Relation.hpp"
#include "Simulation/YieldAnalysis.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x20cfc70
GameEffectAnalysis::AnalysisData* AdjustUnitRockBandTourismBomValuePeaceEffect::InitializeData(
    const GameEffects::ArgumentList& arguments) const {
    return Simulation::YieldAnalysis::InitializeAmount(arguments, &RockBandPeaceData::m_amount);
}

// Linux XP2 RVA 0x20cfd60
bool AdjustUnitRockBandTourismBomValuePeaceEffect::Analyze(
    GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    const auto* data = static_cast<const RockBandPeaceData*>(baseData);
    if (!data) return false;
    if (!analysis.Player || !analysis.Unit) return true;
    const auto& player = *analysis.Player;
    const auto band = Definitions::GetUnitDefinitions().FindIndex("UNIT_ROCK_BAND");
    if (band == -1) return true;
    if (!player.game || !player.GetCulture()) return false;
    const auto& game = *player.game;
    const auto team = game.GetTeam(player.GetID());
    const auto* relations = Simulation::WarEvaluation::Relations(player);
    if (!player.GetStats()) return false;
    const int bands = player.GetStats()->GetNumUnitsOfType(band, 0, false, false);
    int destinations = 0;
    for (int id : game.GetAliveMajors()) {
        if (game.GetTeam(id) == team) continue;
        if (!relations || !player.GetDiplomacy()) return false;
        if (!player.GetDiplomacy()->HasMet(id, *relations) || player.GetCulture()->IsDominantOver(id)) continue;
        const auto turn = game.GetCurrentGameTurn();
        const Simulation::Requirements::RelationQueries queries{*relations, turn, game.GetAliveMajorIDs(),
            [&](int other) { return std::ranges::find(game.GetAliveIDs(), other) != game.GetAliveIDs().end(); }};
        if (!queries.IsAtWarWithAnyMajorCiv(id)) ++destinations;
    }
    const auto* parameters = Context::Globals::GetParameters();
    if (!parameters) return false;
    const auto wonders = FixedPoint{parameters->TOURISM_BOMB_WONDER_ADDITIONAL()};
    const auto base = wonders * FixedPoint{std::min(bands, destinations)} * FixedPoint{data->m_amount};
    const auto amount = FixedPoint{(base / FixedPoint{100}).Ceil()};
    const auto yield = PseudoYieldTypes{ValueManager::PseudoYieldIndex("PSEUDOYIELD_TOURISM")};
    auto income = ValueManager::NormalizePseudoYields(amount, yield, &player, PlayerTypes{-1});
    const auto value = ValueManager::DiscountTimedIncomeStream(
        income, FixedPoint{analysis.DiscountRate}, analysis.StartTurn, analysis.TimeHorizon);
    Simulation::YieldAnalysis::Accumulate(analysis, value.AsInt());
    return true;
}

// Linux XP2 RVA 0x20df3a0
AdjustUnitRockBandTourismBomValuePeaceEffect::RockBandPeaceData::RockBandPeaceData() = default;

// Linux XP2 RVA 0x20e1ba0
AdjustUnitRockBandTourismBomValuePeaceEffect::RockBandPeaceData::~RockBandPeaceData() = default;

} // namespace GameCore::AI
