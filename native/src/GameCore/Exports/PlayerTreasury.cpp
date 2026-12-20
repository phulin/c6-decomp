#include "GameCore/Exports/PlayerTreasury.hpp"
#include "GameCore/Cache/Player/Treasury.hpp"
#include "GameCore/Messages/Manager.hpp"
#include "GameCore/Player/Treasury.hpp"
#include "GameCore/PlayerTreasury/Reflection/Variants1.hpp"

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c90dd0
PlayerTreasury::PlayerTreasury(GameCore::Player::Treasury * pkTreasury)
    : m_pkPlayerTreasury(pkTreasury), m_pkCachePlayerTreasury(nullptr), m_uiRefCount(1) {}

// Linux XP2 RVA 0x2c90e10
PlayerTreasury::PlayerTreasury(const GameCore::Cache::Player::Treasury * pkTreasury)
    : m_pkPlayerTreasury(nullptr), m_pkCachePlayerTreasury(pkTreasury), m_uiRefCount(1) {}

// Linux XP2 RVA 0x2c90ec0
void PlayerTreasury::Destroy() {
    DecrementReference();
}

// Linux XP2 RVA 0x2c910c0
unsigned int PlayerTreasury::IncrementReference() {
    return ++m_uiRefCount;
}

// Linux XP2 RVA 0x2c910d0
unsigned int PlayerTreasury::DecrementReference() {
    if (m_uiRefCount != 1) return --m_uiRefCount;
    delete this;
    return 0;
}

} // namespace GameCore::Exports
