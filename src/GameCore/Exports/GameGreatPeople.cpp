#include "GameCore/Exports/Context.hpp"
#include "Types/Functions.hpp"
#include "Types/guid_t.hpp"
#include "GameCore/Exports/GameGreatPeople.hpp"
#include "GameCore/Game/GreatPeople.hpp"
#include "GameCore/GameGreatPeople/Reflection/TimelineEntry1.hpp"
#include "GameCore/Messages/Manager.hpp"
#include "au/GameCore/Exports/GameGreatPeople.cpp.h"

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
    if (m_uiRefCount == 1) {
        delete this;
        return 0;
    }
    return --m_uiRefCount;
}

} // namespace GameCore::Exports

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c88300
void GameGreatPeople::operator delete(void * p) {
    Context::Free(p);
}

// Linux XP2 RVA 0x2c88310
void * GameGreatPeople::operator new(size_t bytes) {
    return Context::Allocate(bytes);
}


// Linux XP2 RVA 0x2c88360
void * GameGreatPeople::QueryInterface(::Types::GUID guidInterface) {
    if (guidInterface == Interfaces::ICvUnknown::GetInterfaceId() ||
        guidInterface == Interfaces::IGameGreatPeople1::GetInterfaceId()) {
        IncrementReference();
        return static_cast<Interfaces::IGameGreatPeople1*>(this);
    }
    return nullptr;
}

} // namespace GameCore::Exports

namespace GameCore::Exports {
GameGreatPeople::~GameGreatPeople() = default;
}
