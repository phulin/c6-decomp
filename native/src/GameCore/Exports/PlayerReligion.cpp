#include "GameCore/Exports/PlayerReligion.hpp"
#include "GameCore/Cache/Player/Religion.hpp"
#include "GameCore/Messages/Manager.hpp"
#include "GameCore/Player/Religion.hpp"
#include "GameCore/PlayerReligion/Reflection/Variants1.hpp"

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c8ff50
PlayerReligion::PlayerReligion(GameCore::Player::Religion * pkReligion)
    : m_pkPlayerReligion(pkReligion), m_pkCachePlayerReligion(nullptr), m_uiRefCount(1) {}

// Linux XP2 RVA 0x2c8ff90
PlayerReligion::PlayerReligion(const GameCore::Cache::Player::Religion * pkReligion)
    : m_pkPlayerReligion(nullptr), m_pkCachePlayerReligion(pkReligion), m_uiRefCount(1) {}

// Linux XP2 RVA 0x2c90040
void PlayerReligion::Destroy() {
    DecrementReference();
}

// Linux XP2 RVA 0x2c90330
unsigned int PlayerReligion::IncrementReference() {
    return ++m_uiRefCount;
}

// Linux XP2 RVA 0x2c90340
unsigned int PlayerReligion::DecrementReference() {
    if (m_uiRefCount != 1) return --m_uiRefCount;
    delete this;
    return 0;
}

} // namespace GameCore::Exports
