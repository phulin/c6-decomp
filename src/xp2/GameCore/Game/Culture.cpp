#include "xp2/GameCore/Game/Culture.hpp"

namespace xp2::GameCore::Game {

// XP2 pending 0x21dffe0
xp2::Type<"eastl::vector<GameCore::CivicTypes, eastl::allocator>::const_iterator"> Culture::begin() const {
    /* XP2 assembly
    0x21dffe0: add    rdi,0xf0
    0x21dffe7: jmp    1e6c440 <eastl::vector<GameCore::CivicTypes, eastl::allocator>::begin() const@plt>
    */
    xp2::unimplemented(0x21dffe0);
}

// XP2 pending 0x21dfff0
xp2::Type<"eastl::vector<GameCore::CivicTypes, eastl::allocator>::const_iterator"> Culture::end() const {
    /* XP2 assembly
    0x21dfff0: add    rdi,0xf0
    0x21dfff7: jmp    1f493c0 <eastl::vector<GameCore::CivicTypes, eastl::allocator>::end() const@plt>
    */
    xp2::unimplemented(0x21dfff0);
}

// XP2 pending 0x27467b0
const GameCore::Game::CivicList & Culture::GetActiveCivics() const {
    /* XP2 assembly
    0x27467b0: lea    rax,[rdi+0xf0]
    0x27467b7: ret
    */
    xp2::unimplemented(0x27467b0);
}

// XP2 pending 0x2977380
GameCore::Game::Culture * Culture::CreateComponent() {
    /* XP2 assembly
    0x2977380: push   rbp
    0x2977381: push   r14
    0x2977383: push   rbx
    0x2977384: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x2977389: mov    ebp,eax
    0x297738b: lea    rdx,[rip+0x5bff07]        # 2f37299 <typeinfo name for GameCore::Game::Culture+0x19>
    0x2977392: mov    edi,0x160
    0x2977397: mov    ecx,0xa4
    0x297739c: mov    r8d,0x33
    0x29773a2: xor    r9d,r9d
    0x29773a5: mov    esi,ebp
    0x29773a7: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x29773ac: mov    rbx,rax
    0x29773af: mov    rdi,rbx
    0x29773b2: call   1f93580 <GameCore::Game::Culture::Culture()@plt>
    0x29773b7: mov    rax,rbx
    0x29773ba: pop    rbx
    0x29773bb: pop    r14
    0x29773bd: pop    rbp
    0x29773be: ret
    0x29773bf: mov    r14,rax
    0x29773c2: lea    rdx,[rip+0x5bfed0]        # 2f37299 <typeinfo name for GameCore::Game::Culture+0x19>
    0x29773c9: mov    ecx,0xa4
    0x29773ce: mov    r8d,0x33
    0x29773d4: xor    r9d,r9d
    0x29773d7: mov    rdi,rbx
    0x29773da: mov    esi,ebp
    0x29773dc: call   1e29870 <operator delete(void*, int, char const*, int, int, int)@plt>
    0x29773e1: mov    rdi,r14
    0x29773e4: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2977380);
}

// XP2 pending 0x2977850
// XP2 pending 0x29778b0
Culture::~Culture() {
    /* XP2 assembly
    0x2977850: push   rbx
    0x2977851: mov    rbx,rdi
    0x2977854: mov    rax,QWORD PTR [rip+0x118ec05]        # 3b06460 <vtable for GameCore::Game::Culture+0x3da40>
    0x297785b: add    rax,0x10
    0x297785f: mov    QWORD PTR [rbx],rax
    0x2977862: lea    rdi,[rbx+0x140]
    0x2977869: call   1f954c0 <eastl::vector<GameCore::CivicTypes, eastl::allocator>::~vector()@plt>
    0x297786e: lea    rdi,[rbx+0x110]
    0x2977875: call   1fa3280 <FAutoVariable<eastl::vector<GameCore::Game::GreatWork, eastl::allocator>, GameCore::Game::Culture>::~FAutoVariable()@plt>
    0x297787a: lea    rdi,[rbx+0xe0]
    0x2977881: call   1ee1600 <FAutoVariable<eastl::vector<GameCore::CivicTypes, eastl::allocator>, GameCore::Game::Culture>::~FAutoVariable()@plt>
    0x2977886: lea    rdi,[rbx+0xb0]
    0x297788d: call   1efd1e0 <FAutoVariable<eastl::vector<GameCore::Game::CivicNode, eastl::allocator>, GameCore::Game::Culture>::~FAutoVariable()@plt>
    0x2977892: lea    rdi,[rbx+0x18]
    0x2977896: call   1eaae70 <FAutoArchive::~FAutoArchive()@plt>
    0x297789b: mov    rdi,rbx
    0x297789e: pop    rbx
    0x297789f: jmp    1e73730 <GameCore::Game::Component::IInstance::~IInstance()@plt>
    */
    /* XP2 assembly
    0x29778b0: push   rbx
    0x29778b1: mov    rbx,rdi
    0x29778b4: call   1e8fab0 <GameCore::Game::Culture::~Culture()@plt>
    0x29778b9: mov    rdi,rbx
    0x29778bc: pop    rbx
    0x29778bd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2977850);
}

} // namespace xp2::GameCore::Game
