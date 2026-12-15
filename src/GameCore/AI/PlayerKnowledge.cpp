#include "GameCore/AI/PlayerKnowledge.hpp"

#include "GameCore/Game/Initialization.hpp"
#include "GameCore/Game/VictoryManager.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x1fffab0
PlayerKnowledge::PlayerKnowledge() noexcept : m_playerId{-1}, m_victoryProgress{} {}

// Linux XP2 RVA 0x1fffad0
void PlayerKnowledge::Update(const Simulation::Initialization::Initializer& game) {
    if (m_playerId == PlayerTypes{-1}) return;
    m_victoryProgress = 0;
    if (!game.victory) return;
    for (const auto& requirement : game.victory->GetVictoryRequirements()) {
        if (requirement.owner != TeamTypes(game.GetTeam(int(m_playerId))) || !requirement.set) continue;
        int current, total;
        if (!requirement.set->GetProgress(current, total) || total <= 0) continue;
        FixedPointT<8> numerator, denominator;
        numerator = current;
        denominator = total;
        const int progress = int(std::int64_t(numerator.raw) * 256 / denominator.raw);
        m_victoryProgress.raw = std::max(m_victoryProgress.raw, progress);
    }
}

// Linux XP2 RVA 0x2003e10
void PlayerKnowledge::Initialize(GameCore::PlayerTypes player) {
    m_playerId = player;
}

// Linux XP2 RVA 0x20046c0
FixedPointT<8> PlayerKnowledge::VictoryProgress() const {
    return m_victoryProgress;
}

// Linux XP2 RVA 0x20081e0
PlayerKnowledge::PlayerKnowledge(GameCore::AI::PlayerKnowledge &&) noexcept = default;

// Linux XP2 RVA 0x2008c40
PlayerKnowledge::PlayerKnowledge(const GameCore::AI::PlayerKnowledge &) = default;

} // namespace GameCore::AI
