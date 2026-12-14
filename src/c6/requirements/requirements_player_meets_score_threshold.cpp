#include "c6/requirements/requirements_player_meets_score_threshold.hpp"
#include "c6/requirements/scenario.hpp"
#include "c6/fixed_point.hpp"
#include "c6/initialization/player_events.hpp"

namespace c6::requirements {

// Linux XP2 RVA 0x2387690
void PlayerMeetsScoreThreshold::GetTypeInfo(GameEffects::TypeInfo&) {}

namespace scenario_events = c6::modifiers::events;

// Linux XP2 RVA 0x2387870
// Linux XP2 RVA 0x23878d0
PlayerMeetsScoreThreshold::~PlayerMeetsScoreThreshold() {
    if (m_OnGameTurnIncrementedEventHandle) m_OnGameTurnIncrementedEventHandle();
}

// Linux XP2 RVA 0x2387a20
int PlayerMeetsScoreThreshold::GetRequiredScoreThisDifficulty(int handicap) {
    auto score = std::uint32_t(m_iScoreLowestDifficulty) + std::uint32_t(m_iIncrementPerDifficulty) * handicap;
    if (std::uint32_t(handicap) == data_->difficulties.GetCount() - 1u)
        score += m_iExtraIncrementHighestDifficulty;
    return std::int32_t(score);
}

// Linux XP2 RVA 0x23876a0
bool PlayerMeetsScoreThreshold::OnInitialize(const c6::requirements::Parameters& parameters) {
    if (!data_) return false;
    const auto args = data_->Arguments(parameters);
    m_iScoreLowestDifficulty = FixedPointT<8>::AsInt(args.GetNumericValue("ScoreLowestDifficulty", 100 * 256));
    m_iIncrementPerDifficulty = FixedPointT<8>::AsInt(args.GetNumericValue("IncrementPerDifficulty", 100 * 256));
    m_iExtraIncrementHighestDifficulty = FixedPointT<8>::AsInt(args.GetNumericValue("ExtraIncrementHighestDifficulty", 100 * 256));
    if (m_OnGameTurnIncrementedEventHandle) m_OnGameTurnIncrementedEventHandle();
    auto& signals = data_->Game().GetSignals();
    // Both XP2 turn listeners bind the player start signal at +0x990.
    m_OnGameTurnIncrementedEventHandle = signals.player_turn_start.Subscribe(
        // Linux XP2 RVA 0x2404960
        [this](int) { OnGameTurnIncremented(); });
    return true;
}

// Linux XP2 RVA 0x23878f0
c6::requirements::State PlayerMeetsScoreThreshold::Test() {
    auto* view = data_->Query<scenario_events::GameInterface>(GetContext());
    const auto* game = view ? view->GetGame() : nullptr;
    auto* subject = data_->Query<scenario_events::PlayerInterface>(GetSubject());
    if (!game || !subject) return NotMet;
    const auto& majors = game->GetPlayerManager().GetAliveMajors();
    if (std::ranges::find(majors, subject->GetPlayerId()) == majors.end()) return NotMet;
    const auto* player = subject->GetPlayer();
    return player && player->score >= GetRequiredScoreThisDifficulty(player->difficulty) ? Met : NotMet;
}

// Linux XP2 RVA 0x2387a60
void PlayerMeetsScoreThreshold::OnGameTurnIncremented() {
    Invalidate();
}

} // namespace c6::requirements
