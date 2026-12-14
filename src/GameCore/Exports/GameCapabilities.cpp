#include "GameCore/Exports/GameCapabilities.hpp"
#include "GameCore/Messages/Manager.hpp"

namespace GameCore::Exports {

// Linux XP2 RVA 0x293b1c0
void GameCapabilities::operator delete(void * p) {
    Context::Free(p);
}

// Linux XP2 RVA 0x293b1d0
void* GameCapabilities::operator new(size_t bytes) {
    return Context::Allocate(bytes);
}

// Linux XP2 RVA 0x293b1e0
GameCapabilities::GameCapabilities(const GameCore::Game::Capabilities::Manager * pkGameCapabilities)
    : m_pkGameCapabilities(pkGameCapabilities), m_uiRefCount(1) {}

// Linux XP2 RVA 0x293b210
GameCapabilities::~GameCapabilities() = default;

// Linux XP2 RVA 0x293b220
void * GameCapabilities::QueryInterface(::Types::GUID guidInterface) {
    if (guidInterface == Interfaces::ICvUnknown::GetInterfaceId() ||
        guidInterface == Interfaces::IGameCapabilities1::GetInterfaceId()) {
        IncrementReference();
        return static_cast<Interfaces::IGameCapabilities1*>(this);
    }
    return nullptr;
}

// Linux XP2 RVA 0x293b280
void GameCapabilities::Destroy() {
    DecrementReference();
}

// XP2 pending 0x293b290
bool GameCapabilities::HasCapability(const char * pszCapability) const {
    /* XP2 assembly
    0x293b290: mov    rdi,QWORD PTR [rdi+0x8]
    0x293b294: test   rdi,rdi
    0x293b297: je     293b29e
    0x293b299: jmp    1eb7780 <GameCore::Game::Capabilities::Manager::HasCapability(char const*) const@plt>
    0x293b29e: xor    eax,eax
    0x293b2a0: ret
    */
    xp2::unimplemented(0x293b290);
}

// XP2 pending 0x293b2b0
bool GameCapabilities::HasCapability(GameCore::Game::CapabilityTypes::Types eType) const {
    /* XP2 assembly
    0x293b2b0: mov    rdi,QWORD PTR [rdi+0x8]
    0x293b2b4: test   rdi,rdi
    0x293b2b7: je     293b2be
    0x293b2b9: jmp    1f2d3b0 <GameCore::Game::Capabilities::Manager::HasCapability(unsigned int) const@plt>
    0x293b2be: xor    eax,eax
    0x293b2c0: ret
    */
    xp2::unimplemented(0x293b2b0);
}

// Linux XP2 RVA 0x293b330
unsigned int GameCapabilities::IncrementReference() {
    return ++m_uiRefCount;
}

// Linux XP2 RVA 0x293b340
unsigned int GameCapabilities::DecrementReference() {
    if (m_uiRefCount != 1) return --m_uiRefCount;
    delete this;
    return 0;
}

} // namespace GameCore::Exports
