#include "xp2/GameCore/Game/Archaeology.hpp"

namespace xp2::GameCore::Game {

// XP2 pending 0x29614c0
// XP2 pending 0x2961520
Archaeology::~Archaeology() {
    /* XP2 assembly
    0x29614c0: push   rbx
    0x29614c1: mov    rbx,rdi
    0x29614c4: mov    rax,QWORD PTR [rip+0x11ba955]        # 3b1be20 <vtable for GameCore::Game::Archaeology+0x53fc0>
    0x29614cb: add    rax,0x10
    0x29614cf: mov    QWORD PTR [rbx],rax
    0x29614d2: lea    rdi,[rbx+0x140]
    0x29614d9: call   1fb9710 <eastl::vector<int, eastl::allocator>::~vector()@plt>
    0x29614de: lea    rdi,[rbx+0x110]
    0x29614e5: call   1f61ee0 <eastl::rbtree<int, eastl::pair<int const, GameCore::Game::TempArchaeologicalRecord>, eastl::less<int>, eastl::allocator, eastl::use_first<eastl::pair<int const, GameCore::Game::TempArchaeologicalRecord> >, true, true>::~rbtree()@plt>
    0x29614ea: lea    rdi,[rbx+0xf8]
    0x29614f1: call   1f256d0 <FAutoVariable<bool, GameCore::Game::Archaeology>::~FAutoVariable()@plt>
    0x29614f6: lea    rdi,[rbx+0xe0]
    0x29614fd: call   1f256d0 <FAutoVariable<bool, GameCore::Game::Archaeology>::~FAutoVariable()@plt>
    0x2961502: lea    rdi,[rbx+0xb0]
    0x2961509: call   1fab070 <FAutoVariable<eastl::vector<GameCore::Game::ArchaeologicalRecord, eastl::allocator>, GameCore::Game::Archaeology>::~FAutoVariable()@plt>
    0x296150e: lea    rdi,[rbx+0x18]
    0x2961512: call   1eaae70 <FAutoArchive::~FAutoArchive()@plt>
    0x2961517: mov    rdi,rbx
    0x296151a: pop    rbx
    0x296151b: jmp    1e73730 <GameCore::Game::Component::IInstance::~IInstance()@plt>
    */
    /* XP2 assembly
    0x2961520: push   rbx
    0x2961521: mov    rbx,rdi
    0x2961524: call   1e51580 <GameCore::Game::Archaeology::~Archaeology()@plt>
    0x2961529: mov    rdi,rbx
    0x296152c: pop    rbx
    0x296152d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x29614c0);
}

} // namespace xp2::GameCore::Game
