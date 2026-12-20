#include "GameCore/Exports/PlayerDistricts.hpp"
#include "GameCore/Cache/Player/Districts.hpp"
#include "GameCore/Interfaces/IDistrict1.hpp"
#include "GameCore/Messages/Manager.hpp"
#include "GameCore/Player/Districts.hpp"

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c8f200
PlayerDistricts::PlayerDistricts(GameCore::Player::Districts * pkPlayerDistricts)
    : m_pkPlayerDistricts(pkPlayerDistricts), m_pkCachePlayerDistricts(nullptr), m_uiRefCount(1) {}

// Linux XP2 RVA 0x2c8f240
PlayerDistricts::PlayerDistricts(const GameCore::Cache::Player::Districts * pkPlayerDistricts)
    : m_pkPlayerDistricts(nullptr), m_pkCachePlayerDistricts(pkPlayerDistricts), m_uiRefCount(1) {}

// Linux XP2 RVA 0x2c8f2f0
void PlayerDistricts::Destroy() {
    DecrementReference();
}

// Linux XP2 RVA 0x2c8f560
unsigned int PlayerDistricts::IncrementReference() {
    return ++m_uiRefCount;
}

// Linux XP2 RVA 0x2c8f570
unsigned int PlayerDistricts::DecrementReference() {
    if (m_uiRefCount != 1) return --m_uiRefCount;
    delete this;
    return 0;
}

} // namespace GameCore::Exports
