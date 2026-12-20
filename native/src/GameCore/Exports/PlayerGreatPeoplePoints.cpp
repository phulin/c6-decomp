#include "GameCore/Exports/PlayerGreatPeoplePoints.hpp"
#include "GameCore/Cache/Player/GreatPeoplePoints.hpp"
#include "GameCore/Messages/Manager.hpp"
#include "GameCore/Player/GreatPeoplePoints.hpp"
#include "GameCore/PlayerGreatPeoplePoints/Reflection/Variants1.hpp"

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c8fa30
PlayerGreatPeoplePoints::PlayerGreatPeoplePoints(GameCore::Player::GreatPeoplePoints * pkGreatPeoplePoints)
    : m_pkPlayerGreatPeoplePoints(pkGreatPeoplePoints), m_pkCachePlayerGreatPeoplePoints(nullptr), m_uiRefCount(1) {}

// Linux XP2 RVA 0x2c8fa70
PlayerGreatPeoplePoints::PlayerGreatPeoplePoints(const GameCore::Cache::Player::GreatPeoplePoints * pkGreatPeoplePoints)
    : m_pkPlayerGreatPeoplePoints(nullptr), m_pkCachePlayerGreatPeoplePoints(pkGreatPeoplePoints), m_uiRefCount(1) {}

// Linux XP2 RVA 0x2c8fb20
void PlayerGreatPeoplePoints::Destroy() {
    DecrementReference();
}

// Linux XP2 RVA 0x2c8fc00
unsigned int PlayerGreatPeoplePoints::IncrementReference() {
    return ++m_uiRefCount;
}

// Linux XP2 RVA 0x2c8fc10
unsigned int PlayerGreatPeoplePoints::DecrementReference() {
    if (m_uiRefCount != 1) return --m_uiRefCount;
    delete this;
    return 0;
}

} // namespace GameCore::Exports
