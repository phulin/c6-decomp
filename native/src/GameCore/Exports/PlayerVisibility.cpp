#include "GameCore/Exports/PlayerVisibility.hpp"
#include "GameCore/Cache/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Messages/Manager.hpp"
#include "GameCore/PlotCoord.hpp"

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c914e0
PlayerVisibility::PlayerVisibility(GameCore::Map::Player::Visibility::Instance * pkPlayerVisibility)
    : m_pkPlayerVisibility(pkPlayerVisibility), m_pkCachePlayerVisibility(nullptr), m_uiRefCount(1) {}

// Linux XP2 RVA 0x2c91520
PlayerVisibility::PlayerVisibility(const GameCore::Cache::Map::Player::Visibility::Instance * pkPlayerVisibility)
    : m_pkPlayerVisibility(nullptr), m_pkCachePlayerVisibility(pkPlayerVisibility), m_uiRefCount(1) {}

// Linux XP2 RVA 0x2c915d0
void PlayerVisibility::Destroy() {
    DecrementReference();
}

// Linux XP2 RVA 0x2c91840
unsigned int PlayerVisibility::IncrementReference() {
    return ++m_uiRefCount;
}

// Linux XP2 RVA 0x2c91850
unsigned int PlayerVisibility::DecrementReference() {
    if (m_uiRefCount != 1) return --m_uiRefCount;
    delete this;
    return 0;
}

} // namespace GameCore::Exports
