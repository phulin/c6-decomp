#include "GameCore/Exports/PlayerCulture.hpp"
#include "GameCore/Cache/Player/Culture.hpp"
#include "GameCore/HashID.hpp"
#include "GameCore/Messages/Manager.hpp"
#include "GameCore/Player/Culture.hpp"
#include "GameCore/PlayerCulture/Reflection/Variants1.hpp"

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c8e200
PlayerCulture::PlayerCulture(GameCore::Player::Culture * pkCulture)
    : m_pkPlayerCulture(pkCulture), m_pkCachePlayerCulture(nullptr), m_uiRefCount(1) {}

// Linux XP2 RVA 0x2c8e240
PlayerCulture::PlayerCulture(const GameCore::Cache::Player::Culture * pkCulture)
    : m_pkPlayerCulture(nullptr), m_pkCachePlayerCulture(pkCulture), m_uiRefCount(1) {}

// Linux XP2 RVA 0x2c8e2f0
void PlayerCulture::Destroy() {
    DecrementReference();
}

// Linux XP2 RVA 0x2c8ec50
unsigned int PlayerCulture::IncrementReference() {
    return ++m_uiRefCount;
}

// Linux XP2 RVA 0x2c8ec60
unsigned int PlayerCulture::DecrementReference() {
    if (m_uiRefCount != 1) return --m_uiRefCount;
    delete this;
    return 0;
}

} // namespace GameCore::Exports
