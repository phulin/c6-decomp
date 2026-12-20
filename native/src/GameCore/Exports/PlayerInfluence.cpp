#include "GameCore/Exports/PlayerInfluence.hpp"
#include "GameCore/Cache/Player/Influence.hpp"
#include "GameCore/Messages/Manager.hpp"
#include "GameCore/Player/Influence.hpp"
#include "GameCore/PlayerInfluence/Reflection/Variants1.hpp"

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c8fc50
PlayerInfluence::PlayerInfluence(GameCore::Player::Influence * pkInfluence)
    : m_pkPlayerInfluence(pkInfluence), m_pkCachePlayerInfluence(nullptr), m_uiRefCount(1) {}

// Linux XP2 RVA 0x2c8fc90
PlayerInfluence::PlayerInfluence(const GameCore::Cache::Player::Influence * pkInfluence)
    : m_pkPlayerInfluence(nullptr), m_pkCachePlayerInfluence(pkInfluence), m_uiRefCount(1) {}

// Linux XP2 RVA 0x2c8fd40
void PlayerInfluence::Destroy() {
    DecrementReference();
}

// Linux XP2 RVA 0x2c8ff00
unsigned int PlayerInfluence::IncrementReference() {
    return ++m_uiRefCount;
}

// Linux XP2 RVA 0x2c8ff10
unsigned int PlayerInfluence::DecrementReference() {
    if (m_uiRefCount != 1) return --m_uiRefCount;
    delete this;
    return 0;
}

} // namespace GameCore::Exports
