#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/AI/AdjustBlockUnitEntryEffect.hpp"

#include "GameCore/AI/WarEvaluation.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Player/Culture.hpp"
#include "GameCore/Player/Stats.hpp"
#include "Simulation/YieldAnalysis.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x20c3d80
GameEffectAnalysis::AnalysisData* AdjustBlockUnitEntryEffect::InitializeData(
    const GameEffects::ArgumentList& arguments) const {
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const auto type = processor.GetDefinitionIndex("UnitType", Definitions::GetUnitDefinitions(), UINT32_MAX);
    if (type == UINT32_MAX) return nullptr;
    auto data = std::make_unique<BlockUnitEntryData>();
    data->m_unit = UnitTypes(type);
    return data.release();
}

// Linux XP2 RVA 0x20c3e50
bool AdjustBlockUnitEntryEffect::Analyze(
    GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    const auto* data = static_cast<const BlockUnitEntryData*>(baseData);
    if (!data) return false;
    if (!analysis.Player) return true;
    const auto& player = *analysis.Player;
    const auto band = Definitions::GetUnitDefinitions().FindIndex("UNIT_ROCK_BAND");
    if (band == -1 || band != int(data->m_unit)) return true;
    if (!player.game) return false;
    if (!player.game->IsMajor(player.GetID())) return true;
    if (!player.GetCulture()) return false;
    const auto& game = *player.game;
    const auto team = game.GetTeam(player.GetID());
    const auto* relations = Simulation::WarEvaluation::Relations(player);
    const int domestic = player.GetCulture()->GetStaycationers();
    unsigned pressure = 0;
    int mostDominated = 0;
    for (int id : game.GetAliveMajors()) {
        const int rivalTeam = game.GetTeam(id);
        if (rivalTeam == team) continue;
        if (!relations || !player.GetDiplomacy()) return false;
        if (!player.GetDiplomacy()->HasMet(id, *relations)) continue;
        const auto& rival = game.players[id];
        const auto* culture = rival.GetCulture();
        if (!culture || !rival.GetStats() || !rival.GetDiplomacy()) return false;
        // GetTouristsTo sums arrivals from met living majors, including teammates.
        unsigned arrivals = 0;
        for (int origin : game.GetAliveMajors())
            if (origin != id && rival.GetDiplomacy()->HasMet(origin, *relations))
                arrivals += unsigned(culture->GetTouristsFrom(origin));
        const int tourists = int(arrivals);
        const int bands = rival.GetStats()->GetNumUnitsOfType(band, 0, false, false);
        if (int(arrivals + 1000u) <= domestic || tourists > domestic || bands <= 0) continue;
        const auto gap = FixedPoint{1000} + FixedPoint{tourists} - FixedPoint{domestic};
        pressure += unsigned((gap / FixedPoint{100}).Ceil()) * unsigned(bands);
        int dominated = 0;
        for (int target : game.GetAliveMajors())
            if (game.GetTeam(target) != rivalTeam && rival.GetDiplomacy()->HasMet(target, *relations))
                dominated += culture->IsDominantOver(target);
        mostDominated = std::max(mostDominated, dominated);
    }
    if (int(pressure) <= 0) return true;
    const auto opponents = FixedPoint{int(game.GetAliveMajorsCount())} - FixedPoint{1};
    if (!(opponents > FixedPoint{0})) return true;
    const int percent = (FixedPoint{mostDominated} * FixedPoint{100} / opponents).Floor();
    const auto yield = PseudoYieldTypes{ValueManager::PseudoYieldIndex("PSEUDOYIELD_TOURISM")};
    const auto weight = ValueManager::NormalizePseudoYields(FixedPoint{1}, yield, &player, PlayerTypes{-1});
    Simulation::YieldAnalysis::Accumulate(analysis, (weight * FixedPoint{int(pressure * unsigned(percent))}).AsInt());
    return true;
}

// Linux XP2 RVA 0x20de310
AdjustBlockUnitEntryEffect::BlockUnitEntryData::BlockUnitEntryData() = default;

// Linux XP2 RVA 0x20e12b0
AdjustBlockUnitEntryEffect::BlockUnitEntryData::~BlockUnitEntryData() = default;

} // namespace GameCore::AI
