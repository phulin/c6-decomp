#include "GameCore/Exports/GameGreatPeople.hpp"
#include "GameCore/Game/GreatPeople.hpp"
#include "GameCore/GameGreatPeople/Reflection/TimelineEntry1.hpp"
#include "GameCore/Messages/Manager.hpp"

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c88320
GameGreatPeople::GameGreatPeople(GameCore::Game::GreatPeople * pkGameGreatPeople)
    : m_pkGameGreatPeople(pkGameGreatPeople), m_uiRefCount(1) {}

// Linux XP2 RVA 0x2c883c0
void GameGreatPeople::Destroy() {
    DecrementReference();
}

// Linux XP2 RVA 0x2c88490
unsigned int GameGreatPeople::IncrementReference() {
    return ++m_uiRefCount;
}

// Linux XP2 RVA 0x2c884a0
unsigned int GameGreatPeople::DecrementReference() {
    if (m_uiRefCount != 1) return --m_uiRefCount;
    delete this;
    return 0;
}

} // namespace GameCore::Exports
