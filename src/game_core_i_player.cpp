
#if 0 // XP2 scaffold
// GameCore::Interfaces::IPlayer1
// XP2 pending 0x2c8d150
GameCore::Interfaces::IPlayer1::IPlayer1() {
    /* XP2 assembly
    0x2c8d150: push   rbx
    0x2c8d151: mov    rbx,rdi
    0x2c8d154: call   1ed6a50 <GameCore::Interfaces::ICvUnknown::ICvUnknown()@plt>
    0x2c8d159: mov    rax,QWORD PTR [rip+0xe88598]        # 3b156f8 <vtable for GameCore::Interfaces::IPlayer1+0x26b70>
    0x2c8d160: add    rax,0x10
    0x2c8d164: mov    QWORD PTR [rbx],rax
    0x2c8d167: pop    rbx
    0x2c8d168: ret
    */
    throw "TODO: reconstruct 0x2c8d150";
}
// XP2 pending 0x2c8d170
Types::GUID GameCore::Interfaces::IPlayer1::GetInterfaceId() {
    /* XP2 assembly
    0x2c8d170: movabs rax,0x4998498a40e29452
    0x2c8d17a: movabs rdx,0xf8d9b7f56d5f3ebb
    0x2c8d184: ret
    */
    throw "TODO: reconstruct 0x2c8d170";
}
#endif // XP2 scaffold
