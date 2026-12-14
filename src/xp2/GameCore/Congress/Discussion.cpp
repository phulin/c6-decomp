#include "xp2/GameCore/Congress/Discussion.hpp"

namespace xp2::GameCore::Congress {

// XP2 pending 0x2c4e4d0
void Discussion::LogVotes(GameCore::Interfaces::ILogFile1 * log, GameCore::PlayerTypes player, int numVotes) {
    /* XP2 assembly
    0x2c4e4d0: push   rbp
    0x2c4e4d1: push   r15
    0x2c4e4d3: push   r14
    0x2c4e4d5: push   r13
    0x2c4e4d7: push   r12
    0x2c4e4d9: push   rbx
    0x2c4e4da: push   rax
    0x2c4e4db: mov    r14d,ecx
    0x2c4e4de: mov    r15d,edx
    0x2c4e4e1: mov    rbx,rsi
    0x2c4e4e4: mov    rbp,rdi
    0x2c4e4e7: test   rbx,rbx
    0x2c4e4ea: je     2c4e557
    0x2c4e4ec: mov    rax,QWORD PTR [rbx]
    0x2c4e4ef: mov    rdi,rbx
    0x2c4e4f2: call   QWORD PTR [rax+0x38]
    0x2c4e4f5: test   al,al
    0x2c4e4f7: je     2c4e557
    0x2c4e4f9: mov    rax,QWORD PTR [rbx]
    0x2c4e4fc: mov    r13,QWORD PTR [rax+0x10]
    0x2c4e500: call   1dfea70 <GameCore::Game::GetInstance()@plt>
    0x2c4e505: mov    rdi,rax
    0x2c4e508: call   1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x2c4e50d: mov    r12d,eax
    0x2c4e510: call   1f7a0b0 <GameCore::Definitions::GetDiscussionDefinitions()@plt>
    0x2c4e515: mov    esi,DWORD PTR [rbp+0x130]
    0x2c4e51b: mov    rdi,rax
    0x2c4e51e: call   1f5d950 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Discussion>::Find(unsigned int) const@plt>
    0x2c4e523: mov    rdi,rax
    0x2c4e526: call   1f51de0 <GameCore::Definition::Discussion::GetDiscussionType() const@plt>
    0x2c4e52b: mov    rcx,rax
    0x2c4e52e: lea    rsi,[rip+0x3257e2]        # 2f73d17 <typeinfo name for GameCore::Congress::Manager::Initialize(GameCore::Game::IInstance*)::$_2+0x1f7>
    0x2c4e535: xor    eax,eax
    0x2c4e537: mov    rdi,rbx
    0x2c4e53a: mov    edx,r12d
    0x2c4e53d: mov    r8d,r15d
    0x2c4e540: mov    r9d,r14d
    0x2c4e543: mov    r11,r13
    0x2c4e546: add    rsp,0x8
    0x2c4e54a: pop    rbx
    0x2c4e54b: pop    r12
    0x2c4e54d: pop    r13
    0x2c4e54f: pop    r14
    0x2c4e551: pop    r15
    0x2c4e553: pop    rbp
    0x2c4e554: jmp    r11
    0x2c4e557: add    rsp,0x8
    0x2c4e55b: pop    rbx
    0x2c4e55c: pop    r12
    0x2c4e55e: pop    r13
    0x2c4e560: pop    r14
    0x2c4e562: pop    r15
    0x2c4e564: pop    rbp
    0x2c4e565: ret
    */
    xp2::unimplemented(0x2c4e4d0);
}

// XP2 pending 0x2c4f630
Discussion::~Discussion() {
    /* XP2 assembly
    0x2c4f630: mov    rax,QWORD PTR [rip+0xec8321]        # 3b17958 <vtable for GameCore::Congress::Discussion+0x302c0>
    0x2c4f637: add    rax,0x10
    0x2c4f63b: mov    QWORD PTR [rdi],rax
    0x2c4f63e: add    rdi,0x118
    0x2c4f645: jmp    1e02e40 <Types::Vector<GameCore::DiscussionTypes, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    */
    xp2::unimplemented(0x2c4f630);
}

// XP2 pending 0x2c4fec0
void Discussion::LogOptionsChosen(GameCore::Interfaces::ILogFile1 *, GameCore::PlayerTypes, int, int) {
    /* XP2 assembly
    0x2c4fec0: ret
    */
    xp2::unimplemented(0x2c4fec0);
}

} // namespace xp2::GameCore::Congress
