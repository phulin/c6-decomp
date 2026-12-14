
#if 0 // XP2 scaffold
// GameCore::Interfaces::IPlayerStats1
// XP2 pending 0x2c90580
GameCore::Interfaces::IPlayerStats1::IPlayerStats1() {
    /* XP2 assembly
    0x2c90580: push   rbx
    0x2c90581: mov    rbx,rdi
    0x2c90584: call   1ed6a50 <GameCore::Interfaces::ICvUnknown::ICvUnknown()@plt>
    0x2c90589: mov    rax,QWORD PTR [rip+0xe78b70]        # 3b09100 <vtable for GameCore::Interfaces::IPlayerStats1+0x19838>
    0x2c90590: add    rax,0x10
    0x2c90594: mov    QWORD PTR [rbx],rax
    0x2c90597: pop    rbx
    0x2c90598: ret
    */
    throw "TODO: reconstruct 0x2c90580";
}
// XP2 pending 0x2c8d1e0
Types::GUID GameCore::Interfaces::IPlayerStats1::GetInterfaceId() {
    /* XP2 assembly
    0x2c8d1e0: movabs rax,0x4771d754b7623efe
    0x2c8d1ea: movabs rdx,0x512af1d36b277d87
    0x2c8d1f4: ret
    */
    throw "TODO: reconstruct 0x2c8d1e0";
}
#endif // XP2 scaffold
