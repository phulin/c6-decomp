#include "xp2/GameCore/Game/Capabilities/Manager.hpp"

namespace xp2::GameCore::Game::Capabilities {

// XP2 pending 0x290deb0
Manager::~Manager() {
    /* XP2 assembly
    0x290deb0: push   rbx
    0x290deb1: mov    rbx,rdi
    0x290deb4: lea    rdi,[rbx+0x18]
    0x290deb8: call   1e0a8b0 <std::__1::__list_imp<GameCore::Game::Capabilities::PlayerAllowances, std::__1::allocator<GameCore::Game::Capabilities::PlayerAllowances> >::~__list_imp()@plt>
    0x290debd: mov    rdi,rbx
    0x290dec0: pop    rbx
    0x290dec1: jmp    1fb2f70 <std::__1::__vector_base<GameCore::Game::Capabilities::Instance, std::__1::allocator<GameCore::Game::Capabilities::Instance> >::~__vector_base()@plt>
    */
    xp2::unimplemented(0x290deb0);
}

// XP2 pending 0x29658e0
const GameCore::Game::Capabilities::Manager & Manager::GetInstance() {
    /* XP2 assembly
    0x29658e0: push   rax
    0x29658e1: call   1e3ea60 <GameCore::Game::Capabilities::Manager::Get()@plt>
    0x29658e6: pop    rcx
    0x29658e7: ret
    */
    xp2::unimplemented(0x29658e0);
}

// XP2 pending 0x29658f0
bool Manager::HasInstance() {
    /* XP2 assembly
    0x29658f0: push   rax
    0x29658f1: call   1e050a0 <GameCore::Context::Globals::GetContext()@plt>
    0x29658f6: test   rax,rax
    0x29658f9: je     296590b
    0x29658fb: mov    rdi,rax
    0x29658fe: call   1e87350 <GameCore::Context::Instance::GetCapabilities() const@plt>
    0x2965903: test   rax,rax
    0x2965906: setne  al
    0x2965909: jmp    296590d
    0x296590b: xor    eax,eax
    0x296590d: pop    rcx
    0x296590e: ret
    */
    xp2::unimplemented(0x29658f0);
}

} // namespace xp2::GameCore::Game::Capabilities
