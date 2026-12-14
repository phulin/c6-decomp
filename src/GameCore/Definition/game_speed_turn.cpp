#include "GameCore/Definition/game_speed_turn.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21f9fd0
void GameSpeed_Turn::SetGameSpeedType(const char* gameSpeedType) {
    m_GameSpeedType = gameSpeedType ? gameSpeedType : "";
}

// Linux XP2 RVA 0x2235630
GameSpeed_Turn::GameSpeed_Turn() = default;

// Linux XP2 RVA 0x227c2c0
// Linux XP2 RVA 0x227c2f0
GameSpeed_Turn::~GameSpeed_Turn() = default;

// Linux XP2 RVA 0x231c190
void GameSpeed_Turn::ResolveProperties(Database::IDatabaseQuery1*) {}

} // namespace GameCore::Definition
