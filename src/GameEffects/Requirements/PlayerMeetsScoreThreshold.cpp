#include "GameEffects/Requirements/PlayerMeetsScoreThreshold.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "GameEffects/Requirements/Scenario.hpp"
#include "FixedPointT.hpp"
#include "GameCore/Player/EventManager.hpp"

namespace GameEffects::Requirements {

PlayerMeetsScoreThreshold::PlayerMeetsScoreThreshold(Simulation::Requirements::Scenario& data) : data_(&data) {}

// Linux XP2 RVA 0x2387690
void PlayerMeetsScoreThreshold::GetTypeInfo(GameEffects::TypeInfo&) {}

} // namespace GameEffects::Requirements

namespace Simulation::Requirements {

namespace scenario_events = Simulation::Modifiers::Events;

}

namespace GameEffects::Requirements {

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
bool PlayerMeetsScoreThreshold::OnInitialize(const Simulation::Requirements::Parameters& parameters) {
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
GameEffects::RequirementState PlayerMeetsScoreThreshold::Test() {
    const auto context = data_->Resolve(GetContext());
    const auto* interface = context ? context->QueryInterface<IGameInterface>() : nullptr;
    const auto* view = dynamic_cast<const Simulation::Modifiers::Events::GameContext*>(interface);
    const auto* game = view ? view->GetInitializer() : nullptr;
    const auto object = data_->Resolve(GetSubject());
    const auto* subject = object ? object->QueryInterface<IPlayerInterface>() : nullptr;
    if (!game || !subject) return GameEffects::RequirementState::NotMet;
    const auto& majors = game->GetPlayerManager().GetAliveMajors();
    const int id = int(subject->GetPlayerId());
    // Linux XP2 RVA 0x2404970
    const auto matches = [&id](const GameCore::Player::Instance* major) {
        return major && major->GetID() == id;
    };
    if (std::ranges::none_of(majors, matches, [game](int slot) { return game->GetPlayer(slot); }))
        return RequirementState::NotMet;
    const auto* player = subject->GetPlayer();
    return player && player->score >= GetRequiredScoreThisDifficulty(player->difficulty) ? GameEffects::RequirementState::Met : GameEffects::RequirementState::NotMet;
}

// Linux XP2 RVA 0x2387a60
void PlayerMeetsScoreThreshold::OnGameTurnIncremented() {
    Invalidate();
}

} // namespace GameEffects::Requirements
