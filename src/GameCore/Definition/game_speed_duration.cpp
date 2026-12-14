#include "GameCore/Definition/game_speed_duration.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21f9d20
void GameSpeed_Duration::SetGameSpeedScalingType(const char* gameSpeedScalingType) {
    m_GameSpeedScalingType = gameSpeedScalingType ? gameSpeedScalingType : "";
}

// Linux XP2 RVA 0x22353e0
GameSpeed_Duration::GameSpeed_Duration() = default;

// Linux XP2 RVA 0x227c1d0
// Linux XP2 RVA 0x227c200
GameSpeed_Duration::~GameSpeed_Duration() = default;

// Linux XP2 RVA 0x231c140
void GameSpeed_Duration::ResolveProperties(Database::IDatabaseQuery1*) {}

} // namespace GameCore::Definition
