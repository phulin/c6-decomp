
#if 0 // XP2 scaffold
// GameCore::Game::IInstance
// XP2 pending 0x29f52a0
GameCore::Game::IInstance::IInstance() {
    /* XP2 assembly
    0x29f52a0: push   rbx
    0x29f52a1: mov    rbx,rdi
    0x29f52a4: call   1e8a120 <GameCore::Interfaces::ICore::ICore()@plt>
    0x29f52a9: lea    rdi,[rbx+0x8]
    0x29f52ad: call   1f82df0 <CoreComponentContainer<GameCore::Game::Component::IInstance>::CoreComponentContainer()@plt>
    0x29f52b2: mov    rax,QWORD PTR [rip+0x1125e8f]        # 3b1b148 <vtable for GameCore::Game::IInstance+0x480f8>
    0x29f52b9: add    rax,0x10
    0x29f52bd: mov    QWORD PTR [rbx],rax
    0x29f52c0: pop    rbx
    0x29f52c1: ret
    */
    throw "TODO: reconstruct 0x29f52a0";
}
// XP2 pending 0x29f52d0
GameCore::Game::IInstance::~IInstance() {
    /* XP2 assembly
    0x29f52d0: push   rbx
    0x29f52d1: mov    rbx,rdi
    0x29f52d4: lea    rdi,[rbx+0x8]
    0x29f52d8: call   1f43b60 <CoreComponentContainer<GameCore::Game::Component::IInstance>::~CoreComponentContainer()@plt>
    0x29f52dd: mov    rdi,rbx
    0x29f52e0: pop    rbx
    0x29f52e1: jmp    1ef9c30 <GameCore::Interfaces::ICore::~ICore()@plt>
    */
    throw "TODO: reconstruct 0x29f52d0";
}
// XP2 pending 0x29f52f0
GameCore::Game::IInstance::~IInstance() {
    /* XP2 assembly
    0x29f52f0: ud2
    */
    throw "TODO: reconstruct 0x29f52f0";
}
#endif // XP2 scaffold
