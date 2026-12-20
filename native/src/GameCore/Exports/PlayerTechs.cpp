#include "GameCore/Exports/PlayerTechs.hpp"
#include "GameCore/Cache/Player/Techs.hpp"
#include "GameCore/Messages/Manager.hpp"
#include "GameCore/Player/Techs.hpp"
#include "GameCore/PlayerTechs/Reflection/Variants1.hpp"

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c905f0
PlayerTechs::PlayerTechs(GameCore::Player::Techs * pkTechs)
    : m_pkPlayerTechs(pkTechs), m_pkCachePlayerTechs(nullptr), m_uiRefCount(1) {}

// Linux XP2 RVA 0x2c90630
PlayerTechs::PlayerTechs(const GameCore::Cache::Player::Techs * pkTechs)
    : m_pkPlayerTechs(nullptr), m_pkCachePlayerTechs(pkTechs), m_uiRefCount(1) {}

// Linux XP2 RVA 0x2c906e0
void PlayerTechs::Destroy() {
    DecrementReference();
}

// Linux XP2 RVA 0x2c90b90
unsigned int PlayerTechs::IncrementReference() {
    return ++m_uiRefCount;
}

// Linux XP2 RVA 0x2c90ba0
unsigned int PlayerTechs::DecrementReference() {
    if (m_uiRefCount != 1) return --m_uiRefCount;
    delete this;
    return 0;
}

} // namespace GameCore::Exports
