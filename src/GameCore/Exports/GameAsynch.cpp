#include "GameCore/Exports/Context.hpp"
#include "Types/Functions.hpp"
#include "Types/guid_t.hpp"
#include "GameCore/Exports/GameAsynch.hpp"
#include "GameCore/Cache/Game/Instance.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Messages/Manager.hpp"
#include "au/GameCore/Exports/GameAsynch.cpp.h"

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c86bd0
GameAsynch::GameAsynch(GameCore::Game::Instance * pkGame)
    : m_pkGame(pkGame), m_pkCacheGame(nullptr), m_uiRefCount(1) {}

// Linux XP2 RVA 0x2c86c10
GameAsynch::GameAsynch(const GameCore::Cache::Game::Instance * pkGame)
    : m_pkGame(nullptr), m_pkCacheGame(pkGame), m_uiRefCount(1) {}

// Linux XP2 RVA 0x2c86cc0
void GameAsynch::Destroy() {
    DecrementReference();
}

// Linux XP2 RVA 0x2c86eb0
unsigned int GameAsynch::IncrementReference() {
    return ++m_uiRefCount;
}

// Linux XP2 RVA 0x2c86ec0
unsigned int GameAsynch::DecrementReference() {
    if (m_uiRefCount == 1) {
        delete this;
        return 0;
    }
    return --m_uiRefCount;
}

} // namespace GameCore::Exports

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c86bb0
void GameAsynch::operator delete(void * p) {
    Context::Free(p);
}

// Linux XP2 RVA 0x2c86bc0
void * GameAsynch::operator new(size_t bytes) {
    return Context::Allocate(bytes);
}


// Linux XP2 RVA 0x2c86c60
void * GameAsynch::QueryInterface(::Types::GUID guidInterface) {
    if (guidInterface == Interfaces::ICvUnknown::GetInterfaceId() ||
        guidInterface == Interfaces::IGameAsynch1::GetInterfaceId()) {
        IncrementReference();
        return static_cast<Interfaces::IGameAsynch1*>(this);
    }
    return nullptr;
}

} // namespace GameCore::Exports

namespace GameCore::Exports {
GameAsynch::~GameAsynch() = default;
}
