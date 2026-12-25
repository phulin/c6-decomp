#include "GameCore/Cache/Game/Instance.hpp"

namespace GameCore::Cache::Game {

// Linux XP2 RVA 0x27226d0
const GameCore::Cache::Player::Instance & Instance::GetPlayer(GameCore::PlayerTypes ePlayer) const {
    return m_kPlayerManager.GetPlayer(ePlayer);
}

// Linux XP2 RVA 0x2722750
GameCore::Cache::Player::Instance & Instance::EditPlayer(GameCore::PlayerTypes ePlayer) {
    return m_kPlayerManager.EditPlayer(ePlayer);
}

} // namespace GameCore::Cache::Game
