
#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerEraAtLeast
// XP2 pending 0x237e0f0
GameEffects::Requirements::PlayerEraAtLeast::~PlayerEraAtLeast() {
    /* XP2 assembly
    0x237e0f0: push   r15
    0x237e0f2: push   r14
    0x237e0f4: push   rbx
    0x237e0f5: mov    rbx,rdi
    0x237e0f8: mov    rax,QWORD PTR [rip+0x178b7b1]        # 3b098b0 <vtable for GameEffects::Requirements::PlayerEraAtLeast+0xdd990>
    0x237e0ff: add    rax,0x10
    0x237e103: mov    QWORD PTR [rbx],rax
    0x237e106: lea    r14,[rbx+0x88]
    0x237e10d: mov    rdi,r14
    0x237e110: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x237e115: mov    rdi,r14
    0x237e118: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x237e11d: mov    rdi,rbx
    0x237e120: pop    rbx
    0x237e121: pop    r14
    0x237e123: pop    r15
    0x237e125: jmp    1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x237e12a: mov    r15,rax
    0x237e12d: mov    rdi,r14
    0x237e130: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x237e135: mov    rdi,rbx
    0x237e138: call   1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x237e13d: mov    rdi,r15
    0x237e140: call   1fcd1f0 <__clang_call_terminate>
    */
    throw "TODO: reconstruct 0x237e0f0";
}
// XP2 pending 0x237e150
GameEffects::Requirements::PlayerEraAtLeast::~PlayerEraAtLeast() {
    /* XP2 assembly
    0x237e150: push   rbx
    0x237e151: mov    rbx,rdi
    0x237e154: call   1eea8c0 <GameEffects::Requirements::PlayerEraAtLeast::~PlayerEraAtLeast()@plt>
    0x237e159: mov    rdi,rbx
    0x237e15c: pop    rbx
    0x237e15d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x237e150";
}
// XP2 pending 0x237dfa0
void GameEffects::Requirements::PlayerEraAtLeast::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x237dfa0: ret
    */
    throw "TODO: reconstruct 0x237dfa0";
}
#endif // XP2 scaffold
