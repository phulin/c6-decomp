#include "GameCore/Game/Eras.hpp"
#include "GameCore/Exports/GameEras.hpp"

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c88280
int GameEras::GetPlayerCurrentScore(GameCore::PlayerTypes ePlayer) const {
    return m_Eras.GetPlayerCurrentScore(ePlayer);
}

// Linux XP2 RVA 0x2c882a0
bool GameEras::HasDarkAge(GameCore::PlayerTypes ePlayer) const {
    return m_Eras.HasDarkAge(ePlayer);
}

// Linux XP2 RVA 0x2c88290
bool GameEras::HasGoldenAge(GameCore::PlayerTypes ePlayer) const {
    return m_Eras.HasGoldenAge(ePlayer);
}

} // namespace GameCore::Exports

namespace GameCore::Exports {

} // namespace GameCore::Exports

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c88270
void GameEras::Destroy() {
    DecrementReference();
}

} // namespace GameCore::Exports
