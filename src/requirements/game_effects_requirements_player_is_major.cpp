
#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerIsMajor
// XP2 pending 0x2435280
GameEffects::Requirements::PlayerIsMajor::~PlayerIsMajor() {
    /* XP2 assembly
    0x2435280: push   rbx
    0x2435281: mov    rbx,rdi
    0x2435284: call   1f6a070 <GameEffects::Requirements::ConstRequirement::~ConstRequirement()@plt>
    0x2435289: mov    rdi,rbx
    0x243528c: pop    rbx
    0x243528d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2435280";
}
// XP2 pending 0x252e540
GameEffects::Requirements::PlayerIsMajor::PlayerIsMajor() {
    /* XP2 assembly
    0x252e540: push   rbx
    0x252e541: mov    rbx,rdi
    0x252e544: call   1e49240 <GameEffects::Requirements::ConstRequirement::ConstRequirement()@plt>
    0x252e549: mov    rax,QWORD PTR [rip+0x15e8e40]        # 3b17390 <vtable for GameEffects::Requirements::PlayerIsMajor+0xca668>
    0x252e550: add    rax,0x10
    0x252e554: mov    QWORD PTR [rbx],rax
    0x252e557: pop    rbx
    0x252e558: ret
    */
    throw "TODO: reconstruct 0x252e540";
}
// XP2 pending 0x2386400
const char * GameEffects::Requirements::PlayerIsMajor::GetTypeName() {
    /* XP2 assembly
    0x2386400: lea    rax,[rip+0xb16647]        # 2e9ca4e <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x731e>
    0x2386407: ret
    */
    throw "TODO: reconstruct 0x2386400";
}
// XP2 pending 0x2386410
void GameEffects::Requirements::PlayerIsMajor::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2386410: ret
    */
    throw "TODO: reconstruct 0x2386410";
}
// XP2 pending 0x2386420
bool GameEffects::Requirements::PlayerIsMajor::OnInitialize(const GameEffects::RequirementParameters & parameters) {
    /* XP2 assembly
    0x2386420: push   rbx
    0x2386421: mov    rbx,rdi
    0x2386424: call   1effa70 <GameEffects::Requirements::ConstRequirement::GetSubject() const@plt>
    0x2386429: mov    rdi,QWORD PTR [rax]
    0x238642c: call   1eafba0 <GameEffects::IPlayerInterface* GameEffects::IModifierObject::QueryInterface<GameEffects::IPlayerInterface>()@plt>
    0x2386431: test   rax,rax
    0x2386434: jne    238644b
    0x2386436: mov    rdi,rbx
    0x2386439: call   1f6c070 <GameEffects::Requirements::ConstRequirement::GetContext() const@plt>
    0x238643e: mov    rdi,QWORD PTR [rax]
    0x2386441: call   1eafba0 <GameEffects::IPlayerInterface* GameEffects::IModifierObject::QueryInterface<GameEffects::IPlayerInterface>()@plt>
    0x2386446: test   rax,rax
    0x2386449: je     238646d
    0x238644b: mov    rcx,QWORD PTR [rax]
    0x238644e: mov    rdi,rax
    0x2386451: call   QWORD PTR [rcx+0x8]
    0x2386454: test   rax,rax
    0x2386457: je     238646d
    0x2386459: mov    rdi,rax
    0x238645c: call   1e9f910 <GameCore::Player::Instance::IsMajor() const@plt>
    0x2386461: movzx  eax,al
    0x2386464: mov    esi,0x3
    0x2386469: sub    esi,eax
    0x238646b: jmp    2386472
    0x238646d: mov    esi,0x3
    0x2386472: mov    rdi,rbx
    0x2386475: call   1e0c670 <GameEffects::Requirements::ConstRequirement::SetState(GameEffects::RequirementState)@plt>
    0x238647a: mov    al,0x1
    0x238647c: pop    rbx
    0x238647d: ret
    */
    throw "TODO: reconstruct 0x2386420";
}
#endif // XP2 scaffold
