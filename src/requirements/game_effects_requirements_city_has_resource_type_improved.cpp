
#if 0 // XP2 scaffold
// GameEffects::Requirements::CityHasResourceTypeImproved
// XP2 pending 0x2376cc0
GameEffects::Requirements::CityHasResourceTypeImproved::~CityHasResourceTypeImproved() {
    /* XP2 assembly
    0x2376cc0: push   rbp
    0x2376cc1: push   r15
    0x2376cc3: push   r14
    0x2376cc5: push   r13
    0x2376cc7: push   r12
    0x2376cc9: push   rbx
    0x2376cca: sub    rsp,0x18
    0x2376cce: mov    rbx,rdi
    0x2376cd1: mov    rax,QWORD PTR [rip+0x1791990]        # 3b08668 <vtable for GameEffects::Requirements::CityHasResourceTypeImproved+0xddc68>
    0x2376cd8: add    rax,0x10
    0x2376cdc: mov    QWORD PTR [rbx],rax
    0x2376cdf: lea    rdi,[rbx+0x90]
    0x2376ce6: mov    QWORD PTR [rsp],rdi
    0x2376cea: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x2376cef: lea    rdi,[rbx+0xa0]
    0x2376cf6: mov    QWORD PTR [rsp+0x10],rdi
    0x2376cfb: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x2376d00: lea    rdi,[rbx+0xb0]
    0x2376d07: mov    QWORD PTR [rsp+0x8],rdi
    0x2376d0c: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x2376d11: lea    r13,[rbx+0xc0]
    0x2376d18: mov    rdi,r13
    0x2376d1b: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x2376d20: lea    rbp,[rbx+0xd0]
    0x2376d27: mov    rdi,rbp
    0x2376d2a: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x2376d2f: lea    r14,[rbx+0xe0]
    0x2376d36: mov    rdi,r14
    0x2376d39: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x2376d3e: lea    r15,[rbx+0xf0]
    0x2376d45: mov    rdi,r15
    0x2376d48: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x2376d4d: lea    r12,[rbx+0x100]
    0x2376d54: mov    rdi,r12
    0x2376d57: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x2376d5c: mov    rdi,r12
    0x2376d5f: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2376d64: mov    rdi,r15
    0x2376d67: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2376d6c: mov    rdi,r14
    0x2376d6f: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2376d74: mov    rdi,rbp
    0x2376d77: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2376d7c: mov    rdi,r13
    0x2376d7f: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2376d84: mov    rdi,QWORD PTR [rsp+0x8]
    0x2376d89: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2376d8e: mov    rdi,QWORD PTR [rsp+0x10]
    0x2376d93: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2376d98: mov    rdi,QWORD PTR [rsp]
    0x2376d9c: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2376da1: mov    rdi,rbx
    0x2376da4: add    rsp,0x18
    0x2376da8: pop    rbx
    0x2376da9: pop    r12
    0x2376dab: pop    r13
    0x2376dad: pop    r14
    0x2376daf: pop    r15
    0x2376db1: pop    rbp
    0x2376db2: jmp    1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x2376db7: mov    rbp,rax
    0x2376dba: lea    rdi,[rbx+0x100]
    0x2376dc1: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2376dc6: lea    rdi,[rbx+0xf0]
    0x2376dcd: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2376dd2: lea    rdi,[rbx+0xe0]
    0x2376dd9: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2376dde: lea    rdi,[rbx+0xd0]
    0x2376de5: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2376dea: lea    rdi,[rbx+0xc0]
    0x2376df1: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2376df6: lea    rdi,[rbx+0xb0]
    0x2376dfd: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2376e02: lea    rdi,[rbx+0xa0]
    0x2376e09: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2376e0e: mov    rdi,QWORD PTR [rsp]
    0x2376e12: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2376e17: mov    rdi,rbx
    0x2376e1a: call   1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x2376e1f: mov    rdi,rbp
    0x2376e22: call   1fcd1f0 <__clang_call_terminate>
    */
    throw "TODO: reconstruct 0x2376cc0";
}
// XP2 pending 0x2376e30
GameEffects::Requirements::CityHasResourceTypeImproved::~CityHasResourceTypeImproved() {
    /* XP2 assembly
    0x2376e30: push   rbx
    0x2376e31: mov    rbx,rdi
    0x2376e34: call   1e486f0 <GameEffects::Requirements::CityHasResourceTypeImproved::~CityHasResourceTypeImproved()@plt>
    0x2376e39: mov    rdi,rbx
    0x2376e3c: pop    rbx
    0x2376e3d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2376e30";
}
// XP2 pending 0x23767e0
void GameEffects::Requirements::CityHasResourceTypeImproved::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23767e0: ret
    */
    throw "TODO: reconstruct 0x23767e0";
}
#endif // XP2 scaffold
