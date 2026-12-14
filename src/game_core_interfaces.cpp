
#if 0 // XP2 scaffold
// GameCore::Interfaces::ICvUnknown
// XP2 pending 0x293b360
GameCore::Interfaces::ICvUnknown::ICvUnknown() {
    /* XP2 assembly
    0x293b360: mov    rax,QWORD PTR [rip+0x11e4b61]        # 3b1fec8 <vtable for GameCore::Interfaces::ICvUnknown+0x58df0>
    0x293b367: add    rax,0x10
    0x293b36b: mov    QWORD PTR [rdi],rax
    0x293b36e: ret
    */
    throw "TODO: reconstruct 0x293b360";
}
// XP2 pending 0x293b2f0
Types::GUID GameCore::Interfaces::ICvUnknown::GetInterfaceId() {
    /* XP2 assembly
    0x293b2f0: movabs rax,0x4668d960d70014ae
    0x293b2fa: movabs rdx,0x9a6bb3c5a98897bd
    0x293b304: ret
    */
    throw "TODO: reconstruct 0x293b2f0";
}
// XP2 pending 0x290bba0
void GameCore::Interfaces::ICvUnknown::operator delete(void * p) {
    /* XP2 assembly
    0x290bba0: push   rax
    0x290bba1: test   rdi,rdi
    0x290bba4: je     290bbac
    0x290bba6: mov    rax,QWORD PTR [rdi]
    0x290bba9: call   QWORD PTR [rax+0x8]
    0x290bbac: pop    rax
    0x290bbad: ret
    0x290bbae: mov    rdi,rax
    0x290bbb1: call   1fcd1f0 <__clang_call_terminate>
    */
    throw "TODO: reconstruct 0x290bba0";
}
#endif // XP2 scaffold
