
#if 0 // XP2 scaffold
// GameEffects::Requirements::GameClimateLevelAtLeast
// XP2 pending 0x23f2680
GameEffects::Requirements::GameClimateLevelAtLeast::~GameClimateLevelAtLeast() {
    /* XP2 assembly
    0x23f2680: push   r15
    0x23f2682: push   r14
    0x23f2684: push   rbx
    0x23f2685: mov    rbx,rdi
    0x23f2688: mov    rax,QWORD PTR [rip+0x17189a1]        # 3b0b030 <vtable for GameEffects::Requirements::GameClimateLevelAtLeast+0xd32a0>
    0x23f268f: add    rax,0x10
    0x23f2693: mov    QWORD PTR [rbx],rax
    0x23f2696: lea    r14,[rbx+0x88]
    0x23f269d: mov    rdi,r14
    0x23f26a0: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23f26a5: mov    rdi,r14
    0x23f26a8: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23f26ad: mov    rdi,rbx
    0x23f26b0: pop    rbx
    0x23f26b1: pop    r14
    0x23f26b3: pop    r15
    0x23f26b5: jmp    1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23f26ba: mov    r15,rax
    0x23f26bd: mov    rdi,r14
    0x23f26c0: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23f26c5: mov    rdi,rbx
    0x23f26c8: call   1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23f26cd: mov    rdi,r15
    0x23f26d0: call   1fcd1f0 <__clang_call_terminate>
    */
    throw "TODO: reconstruct 0x23f2680";
}
// XP2 pending 0x23f26e0
GameEffects::Requirements::GameClimateLevelAtLeast::~GameClimateLevelAtLeast() {
    /* XP2 assembly
    0x23f26e0: push   rbx
    0x23f26e1: mov    rbx,rdi
    0x23f26e4: call   1f45740 <GameEffects::Requirements::GameClimateLevelAtLeast::~GameClimateLevelAtLeast()@plt>
    0x23f26e9: mov    rdi,rbx
    0x23f26ec: pop    rbx
    0x23f26ed: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x23f26e0";
}
// XP2 pending 0x23f2530
void GameEffects::Requirements::GameClimateLevelAtLeast::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23f2530: ret
    */
    throw "TODO: reconstruct 0x23f2530";
}
#endif // XP2 scaffold
