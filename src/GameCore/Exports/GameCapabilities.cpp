#include "GameCore/Game/CapabilityTypes/Types.hpp"
#include "GameCore/Game/Functions.hpp"
#include "GameCore/Exports/Context.hpp"
#include "Types/Functions.hpp"
#include "Types/guid_t.hpp"
#include "GameCore/Exports/GameCapabilities.hpp"
#include "GameCore/Game/Capabilities/Manager.hpp"
#include "GameCore/Messages/Manager.hpp"
#include "au/GameCore/Exports/GameCapabilities.cpp.h"

namespace GameCore::Exports {

// Linux XP2 RVA 0x293b1e0
GameCapabilities::GameCapabilities(const GameCore::Game::Capabilities::Manager * pkGameCapabilities)
    : m_pkGameCapabilities(pkGameCapabilities), m_uiRefCount(1) {}

// Linux XP2 RVA 0x293b280
void GameCapabilities::Destroy() {
    DecrementReference();
}

// Linux XP2 RVA 0x293b330
unsigned int GameCapabilities::IncrementReference() {
    return ++m_uiRefCount;
}

// Linux XP2 RVA 0x293b340
unsigned int GameCapabilities::DecrementReference() {
    if (m_uiRefCount == 1) {
        delete this;
        return 0;
    }
    return --m_uiRefCount;
}

} // namespace GameCore::Exports

namespace GameCore::Exports {

// Linux XP2 RVA 0x293b1c0
void GameCapabilities::operator delete(void * p) {
    Context::Free(p);
}

// Linux XP2 RVA 0x293b1d0
void * GameCapabilities::operator new(size_t bytes) {
    return Context::Allocate(bytes);
}


// Linux XP2 RVA 0x293b220
void * GameCapabilities::QueryInterface(::Types::GUID guidInterface) {
    if (guidInterface == Interfaces::ICvUnknown::GetInterfaceId() ||
        guidInterface == Interfaces::IGameCapabilities1::GetInterfaceId()) {
        IncrementReference();
        return static_cast<Interfaces::IGameCapabilities1*>(this);
    }
    return nullptr;
}

} // namespace GameCore::Exports

namespace GameCore::Exports {
GameCapabilities::~GameCapabilities() = default;
}

namespace GameCore::Exports {

// Linux XP2 RVA 0x293b290
bool GameCapabilities::HasCapability(const char * pszCapability) const {
    if (m_pkGameCapabilities) return m_pkGameCapabilities->HasCapability(pszCapability);
    return false;
}

} // namespace GameCore::Exports

namespace GameCore::Exports {

// Linux XP2 RVA 0x293b2b0
bool GameCapabilities::HasCapability(GameCore::Game::CapabilityTypes::Types eType) const {
    if (m_pkGameCapabilities) return m_pkGameCapabilities->HasCapability(static_cast<unsigned int>(eType));
    return false;
}

} // namespace GameCore::Exports
