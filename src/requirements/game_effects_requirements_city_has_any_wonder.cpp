
#if 0 // XP2 scaffold
// GameEffects::Requirements::CityHasAnyWonder
// XP2 pending 0x2375180
GameEffects::Requirements::CityHasAnyWonder::~CityHasAnyWonder() {
    /* XP2 assembly
    0x2375180: push   r15
    0x2375182: push   r14
    0x2375184: push   rbx
    0x2375185: mov    r15,rdi
    0x2375188: mov    rax,QWORD PTR [rip+0x179d771]        # 3b12900 <vtable for GameEffects::Requirements::CityHasAnyWonder+0xe8310>
    0x237518f: add    rax,0x10
    0x2375193: mov    QWORD PTR [r15],rax
    0x2375196: lea    r14,[r15+0x88]
    0x237519d: mov    rdi,r14
    0x23751a0: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23751a5: lea    rbx,[r15+0x98]
    0x23751ac: mov    rdi,rbx
    0x23751af: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23751b4: mov    rdi,rbx
    0x23751b7: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23751bc: mov    rdi,r14
    0x23751bf: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23751c4: mov    rdi,r15
    0x23751c7: pop    rbx
    0x23751c8: pop    r14
    0x23751ca: pop    r15
    0x23751cc: jmp    1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23751d1: mov    rbx,rax
    0x23751d4: lea    rdi,[r15+0x98]
    0x23751db: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23751e0: mov    rdi,r14
    0x23751e3: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23751e8: mov    rdi,r15
    0x23751eb: call   1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23751f0: mov    rdi,rbx
    0x23751f3: call   1fcd1f0 <__clang_call_terminate>
    */
    throw "TODO: reconstruct 0x2375180";
}
// XP2 pending 0x2375200
GameEffects::Requirements::CityHasAnyWonder::~CityHasAnyWonder() {
    /* XP2 assembly
    0x2375200: push   rbx
    0x2375201: mov    rbx,rdi
    0x2375204: call   1ef0cc0 <GameEffects::Requirements::CityHasAnyWonder::~CityHasAnyWonder()@plt>
    0x2375209: mov    rdi,rbx
    0x237520c: pop    rbx
    0x237520d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2375200";
}
// XP2 pending 0x2375040
void GameEffects::Requirements::CityHasAnyWonder::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2375040: ret
    */
    throw "TODO: reconstruct 0x2375040";
}
#endif // XP2 scaffold
