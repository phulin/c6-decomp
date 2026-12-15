#include "GameEffects/Requirements/PlayerEnvironment.hpp"

#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Game/TeamVictory.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "GameCore/Player/Stats.hpp"
#include "FixedPointT.hpp"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x251a5c0
PlayerEnvironment::PlayerEnvironment(Simulation::Requirements::ScenarioBindings& data)
    : Simulation::Requirements::ScenarioRequirement(data) {}

// Linux XP2 RVA 0x237db30
void PlayerEnvironment::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x237db40
bool PlayerEnvironment::OnInitialize(const Simulation::Requirements::Parameters& parameters) {
    Disconnect(handles_);
    const auto args = data_.Arguments(parameters);
    m_iPlotFeatureRemovedValue = FixedPointT<8>::AsInt(
        args.GetNumericValue("PlotFeaturesRemovedValue", 5 * 256));
    m_iNationalParkConstructedValue = FixedPointT<8>::AsInt(
        args.GetNumericValue("NationalParksConstructedValue", 5 * 256));
    m_iForestPlacedValue = FixedPointT<8>::AsInt(
        args.GetNumericValue("ForestPlacedValue", 5 * 256));
    m_iOveralExploitationScoreThreshold = FixedPointT<8>::AsInt(
        args.GetNumericValue("TotalScoreThreshold", 50 * 256));
    m_bBelowThreshold = args.GetBooleanValue("BelowThreshold", false);
    auto& signals = data_.world.game.GetSignals();
    handles_[0] = signals.player_turn_start.Subscribe(
        // Linux XP2 RVA 0x24007b0
        [this](int player) { OnTurnStarted(player); });
    return true;
}

// Linux XP2 RVA 0x237ddb0
// Linux XP2 RVA 0x237de10
PlayerEnvironment::~PlayerEnvironment() { Disconnect(handles_); }

// Linux XP2 RVA 0x237de30
GameEffects::RequirementState PlayerEnvironment::Test() {
    const auto context = data_.Player(GetContext());
    const auto subject = data_.Player(GetSubject());
    if (!context || !subject || context == subject) return GameEffects::RequirementState::NotMet;
    const auto& stats = data_.Stats(*context);
    unsigned total = unsigned(stats.GetMetOtherPlayerParkConstructedCount(*subject)) * m_iNationalParkConstructedValue;
    total -= unsigned(stats.GetMetOtherPlayerPlotFeatureRemovedCount(*subject)) * m_iPlotFeatureRemovedValue;
    total += unsigned(stats.GetMetOtherPlayerPlacedForestCount(*subject)) * m_iForestPlacedValue;
    const int score = static_cast<int>(total);
    return (m_bBelowThreshold ? score < m_iOveralExploitationScoreThreshold
                              : score > m_iOveralExploitationScoreThreshold) ? GameEffects::RequirementState::Met : GameEffects::RequirementState::NotMet;
}

// Linux XP2 RVA 0x237df40
void PlayerEnvironment::OnTurnStarted(int player) {
    if (data_.Player(GetContext()) == player) Invalidate();
}

} // namespace GameEffects::Requirements
