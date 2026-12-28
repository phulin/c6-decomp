#include "GameCore/Exports/Context.hpp"
#include "Types/Functions.hpp"
#include "Types/guid_t.hpp"
#include "GameCore/Exports/GameSummary.hpp"
#include "GameCore/GameSummary/Instance.hpp"
#include "GameCore/Messages/Manager.hpp"
#include "au/GameCore/Exports/GameSummary.cpp.h"

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c88e60
GameSummary::GameSummary(GameCore::GameSummary::Instance * pkGameSummary)
    : m_pkGameSummary(pkGameSummary), m_uiRefCount(1) {}

// Linux XP2 RVA 0x2c88f00
void GameSummary::Destroy() {
    DecrementReference();
}

// Linux XP2 RVA 0x2c891c0
unsigned int GameSummary::IncrementReference() {
    return ++m_uiRefCount;
}

// Linux XP2 RVA 0x2c891d0
unsigned int GameSummary::DecrementReference() {
    if (m_uiRefCount == 1) {
        delete this;
        return 0;
    }
    return --m_uiRefCount;
}

} // namespace GameCore::Exports

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c88e40
void GameSummary::operator delete(void * p) {
    Context::Free(p);
}

// Linux XP2 RVA 0x2c88e50
void * GameSummary::operator new(size_t bytes) {
    return Context::Allocate(bytes);
}


// Linux XP2 RVA 0x2c88ea0
void * GameSummary::QueryInterface(::Types::GUID guidInterface) {
    if (guidInterface == Interfaces::ICvUnknown::GetInterfaceId() ||
        guidInterface == Interfaces::IGameSummary1::GetInterfaceId()) {
        IncrementReference();
        return static_cast<Interfaces::IGameSummary1*>(this);
    }
    return nullptr;
}

} // namespace GameCore::Exports

namespace GameCore::Exports {
GameSummary::~GameSummary() = default;
}
