
#if 0 // XP2 scaffold
// GameEffects::Requirements::GameEraAtLeast
// XP2 pending 0x237a240
GameEffects::Requirements::GameEraAtLeast::~GameEraAtLeast() {
    /* XP2 assembly
    0x237a240: push   r15
    0x237a242: push   r14
    0x237a244: push   rbx
    0x237a245: mov    rbx,rdi
    0x237a248: mov    rax,QWORD PTR [rip+0x1797da9]        # 3b11ff8 <vtable for GameEffects::Requirements::GameEraAtLeast+0xe6a98>
    0x237a24f: add    rax,0x10
    0x237a253: mov    QWORD PTR [rbx],rax
    0x237a256: lea    r14,[rbx+0x88]
    0x237a25d: mov    rdi,r14
    0x237a260: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x237a265: mov    rdi,r14
    0x237a268: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x237a26d: mov    rdi,rbx
    0x237a270: pop    rbx
    0x237a271: pop    r14
    0x237a273: pop    r15
    0x237a275: jmp    1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x237a27a: mov    r15,rax
    0x237a27d: mov    rdi,r14
    0x237a280: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x237a285: mov    rdi,rbx
    0x237a288: call   1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x237a28d: mov    rdi,r15
    0x237a290: call   1fcd1f0 <__clang_call_terminate>
    */
    throw "TODO: reconstruct 0x237a240";
}
// XP2 pending 0x237a2a0
GameEffects::Requirements::GameEraAtLeast::~GameEraAtLeast() {
    /* XP2 assembly
    0x237a2a0: push   rbx
    0x237a2a1: mov    rbx,rdi
    0x237a2a4: call   1f47ab0 <GameEffects::Requirements::GameEraAtLeast::~GameEraAtLeast()@plt>
    0x237a2a9: mov    rdi,rbx
    0x237a2ac: pop    rbx
    0x237a2ad: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x237a2a0";
}
// XP2 pending 0x237a000
void GameEffects::Requirements::GameEraAtLeast::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x237a000: ret
    */
    throw "TODO: reconstruct 0x237a000";
}
// XP2 pending 0x237a010
void GameEffects::Requirements::GameEraAtLeast::PushTextArguments(GameEffects::LocalizedString & str) const {
    /* XP2 assembly
    0x237a010: push   rbx
    0x237a011: mov    rbx,rsi
    0x237a014: call   1f6b350 <GameEffects::Requirements::GameEraAtLeast::IsEraReached() const@plt>
    0x237a019: movzx  edi,al
    0x237a01c: add    edi,edi
    0x237a01e: call   1f95c20 <GameEffects::SubRequirementStateIcon(GameEffects::SubRequirementState)@plt>
    0x237a023: mov    rdi,rbx
    0x237a026: mov    rsi,rax
    0x237a029: call   1f91940 <Localization::String::PushArgument(char const*)@plt>
    0x237a02e: mov    rdi,rbx
    0x237a031: call   1ec0130 <Localization::String::GetArgumentCount() const@plt>
    0x237a036: lea    rdx,[rip+0xb23432]        # 2e9d46f <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x7d3f>
    0x237a03d: mov    rdi,rbx
    0x237a040: mov    esi,eax
    0x237a042: pop    rbx
    0x237a043: jmp    1f97a40 <Localization::String::NameArgument(unsigned int, char const*)@plt>
    */
    throw "TODO: reconstruct 0x237a010";
}
#endif // XP2 scaffold
