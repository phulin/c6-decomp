
#if 0 // XP2 scaffold
// GameCore::Rules::IInstance
// XP2 pending 0x2bd3ce0
GameCore::Rules::IInstance::IInstance() {
    /* XP2 assembly
    0x2bd3ce0: push   rbx
    0x2bd3ce1: mov    rbx,rdi
    0x2bd3ce4: call   1e8a120 <GameCore::Interfaces::ICore::ICore()@plt>
    0x2bd3ce9: mov    rax,QWORD PTR [rip+0xf48c10]        # 3b1c900 <vtable for GameCore::Rules::IInstance+0x3a138>
    0x2bd3cf0: add    rax,0x10
    0x2bd3cf4: mov    QWORD PTR [rbx],rax
    0x2bd3cf7: pop    rbx
    0x2bd3cf8: ret
    */
    throw "TODO: reconstruct 0x2bd3ce0";
}
// XP2 pending 0x2bd3df0
GameCore::Rules::IInstance::~IInstance() {
    /* XP2 assembly
    0x2bd3df0: ud2
    */
    throw "TODO: reconstruct 0x2bd3df0";
}
// XP2 pending 0x2bd3e00
void GameCore::Rules::IInstance::InitializePostLoad() {
    /* XP2 assembly
    0x2bd3e00: ret
    */
    throw "TODO: reconstruct 0x2bd3e00";
}
#endif // XP2 scaffold
