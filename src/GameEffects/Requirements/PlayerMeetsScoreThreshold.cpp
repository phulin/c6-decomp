#include "GameEffects/Requirements/PlayerMeetsScoreThreshold.hpp"
#include "FixedPointT.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/Instance.hpp"
#include "GameEffects/IGameInterface.hpp"
#include "GameEffects/IModifierObject.hpp"
#include "GameEffects/IPlayerInterface.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Message/Signal.inl"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Manager.hpp"
#include "au/GameEffects/Requirements/PlayerMeetsScoreThreshold.cpp.h"

#include <algorithm>
#include <cstdint>

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x2387690
void PlayerMeetsScoreThreshold::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23876a0
bool PlayerMeetsScoreThreshold::OnInitialize(const GameEffects::RequirementParameters & parameters) {
    GameEffects::ArgumentProcessor arguments(parameters);
    m_iScoreLowestDifficulty = arguments.GetNumericValue("ScoreLowestDifficulty", 100).AsInt();
    m_iIncrementPerDifficulty = arguments.GetNumericValue("IncrementPerDifficulty", 100).AsInt();
    m_iExtraIncrementHighestDifficulty = arguments.GetNumericValue("ExtraIncrementHighestDifficulty", 100).AsInt();
    auto& signals = parameters.GameEffects.GetSignals();
    m_OnGameTurnIncrementedEventHandle = signals.OnPlayerTurnStarted.Subscribe(
        // Linux XP2 RVA 0x2404960
        [this](GameCore::Player::Instance * const &) {
            OnGameTurnIncremented();
        });
    return true;
}

// Linux XP2 RVA 0x23878f0
GameEffects::RequirementState PlayerMeetsScoreThreshold::Test() {
    auto * gameInterface = GetContext()->QueryInterface<GameEffects::IGameInterface>();
    if (gameInterface) {
        auto * playerInterface = GetSubject()->QueryInterface<GameEffects::IPlayerInterface>();
        if (!playerInterface)
            playerInterface = GetSubject()->QueryInterface<GameEffects::IPlayerInterface>();
        if (playerInterface) {
            const GameCore::PlayerTypes playerId = playerInterface->GetPlayerId();
            const auto * game = gameInterface->GetGame();
            if (game) {
                const auto & players = game->GetPlayerManager().GetAliveMajors();
                const bool hasOurPlayer = std::any_of(players.begin(), players.end(),
                    // Linux XP2 RVA 0x2404970
                    [&playerId](const GameCore::Player::Instance * player) {
                        return player->GetID() == playerId;
                    });
                if (hasOurPlayer) {
                    const int requiredScore = GetRequiredScoreThisDifficulty(
                        playerInterface->GetPlayer()->GetHandicap());
                    return playerInterface->GetPlayer()->GetScore() >= requiredScore
                        ? GameEffects::RequirementState::Met
                        : GameEffects::RequirementState::NotMet;
                }
            }
        }
    }
    return GameEffects::RequirementState::NotMet;
}

// Linux XP2 RVA 0x2387a20
int PlayerMeetsScoreThreshold::GetRequiredScoreThisDifficulty(GameCore::HandicapTypes eHandicap) {
    const auto & difficultyDefinitions = GameCore::Definitions::GetDifficultyDefinitions();
    std::uint32_t score = static_cast<std::uint32_t>(m_iIncrementPerDifficulty) *
        static_cast<std::uint32_t>(eHandicap) + static_cast<std::uint32_t>(m_iScoreLowestDifficulty);
    const int highestDifficulty = static_cast<int>(difficultyDefinitions.GetCount()) - 1;
    if (highestDifficulty == static_cast<int>(eHandicap))
        score += static_cast<std::uint32_t>(m_iExtraIncrementHighestDifficulty);
    return static_cast<int>(score);
}

// Linux XP2 RVA 0x2387a60
void PlayerMeetsScoreThreshold::OnGameTurnIncremented() {
    Invalidate();
}

// Linux XP2 RVA 0x2387870
// Linux XP2 RVA 0x23878d0
PlayerMeetsScoreThreshold::~PlayerMeetsScoreThreshold() {
    m_OnGameTurnIncrementedEventHandle.Unsubscribe();
}

// Linux XP2 RVA 0x2387680
const char* PlayerMeetsScoreThreshold::GetTypeName() {
    return "REQUIREMENT_PLAYER_MEETS_SCORE_THRESHOLD";
}

} // namespace GameEffects::Requirements

#include "GameEffects/IRequirementFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/RequirementFactory.inl"
#include "GameEffects/Requirements/PlayerMeetsScoreThreshold.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerMeetsScoreThreshold>> autoregPlayerMeetsScoreThreshold;
}
