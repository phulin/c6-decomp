#include "GameCore/Exports/PlayerTrade.hpp"
#include "GameCore/Cache/Player/Trade.hpp"
#include "GameCore/Messages/Manager.hpp"
#include "GameCore/Player/Trade.hpp"
#include "GameCore/PlayerTrade/Reflection/Variants1.hpp"

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c90bf0
PlayerTrade::PlayerTrade(GameCore::Player::Trade * pkTrade)
    : m_pkPlayerTrade(pkTrade), m_pkCachePlayerTrade(nullptr), m_uiRefCount(1) {}

// Linux XP2 RVA 0x2c90c30
PlayerTrade::PlayerTrade(const GameCore::Cache::Player::Trade * pkTrade)
    : m_pkPlayerTrade(nullptr), m_pkCachePlayerTrade(pkTrade), m_uiRefCount(1) {}

// Linux XP2 RVA 0x2c90ce0
void PlayerTrade::Destroy() {
    DecrementReference();
}

// Linux XP2 RVA 0x2c90d80
unsigned int PlayerTrade::IncrementReference() {
    return ++m_uiRefCount;
}

// Linux XP2 RVA 0x2c90d90
unsigned int PlayerTrade::DecrementReference() {
    if (m_uiRefCount != 1) return --m_uiRefCount;
    delete this;
    return 0;
}

} // namespace GameCore::Exports
