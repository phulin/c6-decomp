
#if 0 // XP2 scaffold
// GameEffects::Requirements::GameTurnAtLeast
// XP2 pending 0x237a680
GameEffects::Requirements::GameTurnAtLeast::~GameTurnAtLeast() {
    /* XP2 assembly
    0x237a680: push   r15
    0x237a682: push   r14
    0x237a684: push   rbx
    0x237a685: mov    rbx,rdi
    0x237a688: mov    rax,QWORD PTR [rip+0x178b569]        # 3b05bf8 <vtable for GameEffects::Requirements::GameTurnAtLeast+0xda5c8>
    0x237a68f: add    rax,0x10
    0x237a693: mov    QWORD PTR [rbx],rax
    0x237a696: lea    r14,[rbx+0x88]
    0x237a69d: mov    rdi,r14
    0x237a6a0: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x237a6a5: mov    rdi,r14
    0x237a6a8: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x237a6ad: mov    rdi,rbx
    0x237a6b0: pop    rbx
    0x237a6b1: pop    r14
    0x237a6b3: pop    r15
    0x237a6b5: jmp    1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x237a6ba: mov    r15,rax
    0x237a6bd: mov    rdi,r14
    0x237a6c0: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x237a6c5: mov    rdi,rbx
    0x237a6c8: call   1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x237a6cd: mov    rdi,r15
    0x237a6d0: call   1fcd1f0 <__clang_call_terminate>
    */
    throw "TODO: reconstruct 0x237a680";
}
// XP2 pending 0x237a6e0
GameEffects::Requirements::GameTurnAtLeast::~GameTurnAtLeast() {
    /* XP2 assembly
    0x237a6e0: push   rbx
    0x237a6e1: mov    rbx,rdi
    0x237a6e4: call   1e9d130 <GameEffects::Requirements::GameTurnAtLeast::~GameTurnAtLeast()@plt>
    0x237a6e9: mov    rdi,rbx
    0x237a6ec: pop    rbx
    0x237a6ed: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x237a6e0";
}
// XP2 pending 0x237a3d0
void GameEffects::Requirements::GameTurnAtLeast::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x237a3d0: ret
    */
    throw "TODO: reconstruct 0x237a3d0";
}
// XP2 pending 0x237a3e0
void GameEffects::Requirements::GameTurnAtLeast::PushTextArguments(GameEffects::LocalizedString & str) const {
    /* XP2 assembly
    0x237a3e0: push   rbp
    0x237a3e1: push   r15
    0x237a3e3: push   r14
    0x237a3e5: push   rbx
    0x237a3e6: push   rax
    0x237a3e7: mov    r15,rsi
    0x237a3ea: mov    r14,rdi
    0x237a3ed: call   1f74420 <GameEffects::Requirements::SimpleRequirement::GetSubject() const@plt>
    0x237a3f2: mov    rdi,QWORD PTR [rax]
    0x237a3f5: call   1f51c80 <GameEffects::IGameInterface* GameEffects::IModifierObject::QueryInterface<GameEffects::IGameInterface>()@plt>
    0x237a3fa: mov    rbx,rax
    0x237a3fd: test   rbx,rbx
    0x237a400: je     237a48f
    0x237a406: mov    rax,QWORD PTR [rbx]
    0x237a409: mov    rdi,rbx
    0x237a40c: call   QWORD PTR [rax+0x8]
    0x237a40f: mov    rdi,rax
    0x237a412: call   1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x237a417: mov    ebp,eax
    0x237a419: mov    rax,QWORD PTR [rbx]
    0x237a41c: mov    rdi,rbx
    0x237a41f: call   QWORD PTR [rax+0x8]
    0x237a422: mov    rdi,rax
    0x237a425: call   1f0ad90 <GameCore::Game::Instance::GetGameStartTurn() const@plt>
    0x237a42a: sub    ebp,eax
    0x237a42c: mov    rdi,r15
    0x237a42f: mov    esi,ebp
    0x237a431: call   1f7d3d0 <Localization::String::PushArgument(int)@plt>
    0x237a436: mov    rdi,r15
    0x237a439: call   1ec0130 <Localization::String::GetArgumentCount() const@plt>
    0x237a43e: lea    rdx,[rip+0xb21ae3]        # 2e9bf28 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x67f8>
    0x237a445: mov    rdi,r15
    0x237a448: mov    esi,eax
    0x237a44a: call   1f97a40 <Localization::String::NameArgument(unsigned int, char const*)@plt>
    0x237a44f: mov    rdi,r14
    0x237a452: call   1ec17e0 <GameEffects::Requirements::GameTurnAtLeast::IsTurnAtLeast() const@plt>
    0x237a457: movzx  edi,al
    0x237a45a: add    edi,edi
    0x237a45c: call   1f95c20 <GameEffects::SubRequirementStateIcon(GameEffects::SubRequirementState)@plt>
    0x237a461: mov    rdi,r15
    0x237a464: mov    rsi,rax
    0x237a467: call   1f91940 <Localization::String::PushArgument(char const*)@plt>
    0x237a46c: mov    rdi,r15
    0x237a46f: call   1ec0130 <Localization::String::GetArgumentCount() const@plt>
    0x237a474: lea    rdx,[rip+0xb22ff4]        # 2e9d46f <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x7d3f>
    0x237a47b: mov    rdi,r15
    0x237a47e: mov    esi,eax
    0x237a480: add    rsp,0x8
    0x237a484: pop    rbx
    0x237a485: pop    r14
    0x237a487: pop    r15
    0x237a489: pop    rbp
    0x237a48a: jmp    1f97a40 <Localization::String::NameArgument(unsigned int, char const*)@plt>
    0x237a48f: add    rsp,0x8
    0x237a493: pop    rbx
    0x237a494: pop    r14
    0x237a496: pop    r15
    0x237a498: pop    rbp
    0x237a499: ret
    */
    throw "TODO: reconstruct 0x237a3e0";
}
#endif // XP2 scaffold
