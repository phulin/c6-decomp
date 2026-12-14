
#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerIsBarbarian
// XP2 pending 0x2435260
GameEffects::Requirements::PlayerIsBarbarian::~PlayerIsBarbarian() {
    /* XP2 assembly
    0x2435260: push   rbx
    0x2435261: mov    rbx,rdi
    0x2435264: call   1f6a070 <GameEffects::Requirements::ConstRequirement::~ConstRequirement()@plt>
    0x2435269: mov    rdi,rbx
    0x243526c: pop    rbx
    0x243526d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2435260";
}
// XP2 pending 0x252cd20
GameEffects::Requirements::PlayerIsBarbarian::PlayerIsBarbarian() {
    /* XP2 assembly
    0x252cd20: push   rbx
    0x252cd21: mov    rbx,rdi
    0x252cd24: call   1e49240 <GameEffects::Requirements::ConstRequirement::ConstRequirement()@plt>
    0x252cd29: mov    rax,QWORD PTR [rip+0x15e3a68]        # 3b10798 <vtable for GameEffects::Requirements::PlayerIsBarbarian+0xc3b90>
    0x252cd30: add    rax,0x10
    0x252cd34: mov    QWORD PTR [rbx],rax
    0x252cd37: pop    rbx
    0x252cd38: ret
    */
    throw "TODO: reconstruct 0x252cd20";
}
// XP2 pending 0x2385e90
const char * GameEffects::Requirements::PlayerIsBarbarian::GetTypeName() {
    /* XP2 assembly
    0x2385e90: lea    rax,[rip+0xa8e375]        # 2e1420c <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x275c>
    0x2385e97: ret
    */
    throw "TODO: reconstruct 0x2385e90";
}
// XP2 pending 0x2385ea0
void GameEffects::Requirements::PlayerIsBarbarian::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2385ea0: ret
    */
    throw "TODO: reconstruct 0x2385ea0";
}
// XP2 pending 0x2385eb0
bool GameEffects::Requirements::PlayerIsBarbarian::OnInitialize(const GameEffects::RequirementParameters & parameters) {
    /* XP2 assembly
    0x2385eb0: push   rbx
    0x2385eb1: mov    rbx,rdi
    0x2385eb4: call   1effa70 <GameEffects::Requirements::ConstRequirement::GetSubject() const@plt>
    0x2385eb9: mov    rdi,QWORD PTR [rax]
    0x2385ebc: call   1eafba0 <GameEffects::IPlayerInterface* GameEffects::IModifierObject::QueryInterface<GameEffects::IPlayerInterface>()@plt>
    0x2385ec1: test   rax,rax
    0x2385ec4: jne    2385edb
    0x2385ec6: mov    rdi,rbx
    0x2385ec9: call   1f6c070 <GameEffects::Requirements::ConstRequirement::GetContext() const@plt>
    0x2385ece: mov    rdi,QWORD PTR [rax]
    0x2385ed1: call   1eafba0 <GameEffects::IPlayerInterface* GameEffects::IModifierObject::QueryInterface<GameEffects::IPlayerInterface>()@plt>
    0x2385ed6: test   rax,rax
    0x2385ed9: je     2385efd
    0x2385edb: mov    rcx,QWORD PTR [rax]
    0x2385ede: mov    rdi,rax
    0x2385ee1: call   QWORD PTR [rcx+0x8]
    0x2385ee4: test   rax,rax
    0x2385ee7: je     2385efd
    0x2385ee9: mov    rdi,rax
    0x2385eec: call   1f6ea20 <GameCore::Player::Instance::IsBarbarian() const@plt>
    0x2385ef1: movzx  eax,al
    0x2385ef4: mov    esi,0x3
    0x2385ef9: sub    esi,eax
    0x2385efb: jmp    2385f02
    0x2385efd: mov    esi,0x3
    0x2385f02: mov    rdi,rbx
    0x2385f05: call   1e0c670 <GameEffects::Requirements::ConstRequirement::SetState(GameEffects::RequirementState)@plt>
    0x2385f0a: mov    al,0x1
    0x2385f0c: pop    rbx
    0x2385f0d: ret
    */
    throw "TODO: reconstruct 0x2385eb0";
}
#endif // XP2 scaffold
