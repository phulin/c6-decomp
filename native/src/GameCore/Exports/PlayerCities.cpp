#include "GameCore/Exports/PlayerCities.hpp"
#include "GameCore/Cache/Player/Cities.hpp"
#include "GameCore/Interfaces/ICity1.hpp"
#include "GameCore/Messages/Manager.hpp"
#include "GameCore/Player/Cities.hpp"

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c8d280
PlayerCities::PlayerCities(GameCore::Player::Cities * pkPlayerCities)
    : m_pkPlayerCities(pkPlayerCities), m_pkCachePlayerCities(nullptr), m_uiRefCount(1) {}

// Linux XP2 RVA 0x2c8d2c0
PlayerCities::PlayerCities(const GameCore::Cache::Player::Cities * pkPlayerCities)
    : m_pkPlayerCities(nullptr), m_pkCachePlayerCities(pkPlayerCities), m_uiRefCount(1) {}

// Linux XP2 RVA 0x2c8d370
void PlayerCities::Destroy() {
    DecrementReference();
}

// Linux XP2 RVA 0x2c8d750
unsigned int PlayerCities::IncrementReference() {
    return ++m_uiRefCount;
}

// Linux XP2 RVA 0x2c8d760
unsigned int PlayerCities::DecrementReference() {
    if (m_uiRefCount != 1) return --m_uiRefCount;
    delete this;
    return 0;
}

} // namespace GameCore::Exports
