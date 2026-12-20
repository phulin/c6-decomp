#include "GameCore/Exports/GameReligion.hpp"
#include "GameCore/Game/Religion.hpp"
#include "GameCore/GameReligion/Reflection/ReligionEntry1.hpp"
#include "GameCore/Messages/Manager.hpp"

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c88ad0
GameReligion::GameReligion(GameCore::Game::Religion * pkGameReligion)
    : m_pkGameReligion(pkGameReligion), m_uiRefCount(1) {}

// Linux XP2 RVA 0x2c88b70
void GameReligion::Destroy() {
    DecrementReference();
}

// Linux XP2 RVA 0x2c88c40
unsigned int GameReligion::IncrementReference() {
    return ++m_uiRefCount;
}

// Linux XP2 RVA 0x2c88c50
unsigned int GameReligion::DecrementReference() {
    if (m_uiRefCount != 1) return --m_uiRefCount;
    delete this;
    return 0;
}

} // namespace GameCore::Exports
