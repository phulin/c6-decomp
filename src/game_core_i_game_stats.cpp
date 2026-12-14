
#if 0 // XP2 scaffold
// GameCore::Interfaces::IGameStats1
// XP2 pending 0x2c88d90
GameCore::Interfaces::IGameStats1::IGameStats1() {
    /* XP2 assembly
    0x2c88d90: push   rbx
    0x2c88d91: mov    rbx,rdi
    0x2c88d94: call   1ed6a50 <GameCore::Interfaces::ICvUnknown::ICvUnknown()@plt>
    0x2c88d99: mov    rax,QWORD PTR [rip+0xe90ea0]        # 3b19c40 <vtable for GameCore::Interfaces::IGameStats1+0x2c008>
    0x2c88da0: add    rax,0x10
    0x2c88da4: mov    QWORD PTR [rbx],rax
    0x2c88da7: pop    rbx
    0x2c88da8: ret
    */
    throw "TODO: reconstruct 0x2c88d90";
}
// XP2 pending 0x2c86b00
Types::GUID GameCore::Interfaces::IGameStats1::GetInterfaceId() {
    /* XP2 assembly
    0x2c86b00: movabs rax,0x4bc1f1b0eb36c8d8
    0x2c86b0a: movabs rdx,0x60da4a1a6df2d8ad
    0x2c86b14: ret
    */
    throw "TODO: reconstruct 0x2c86b00";
}
#endif // XP2 scaffold
