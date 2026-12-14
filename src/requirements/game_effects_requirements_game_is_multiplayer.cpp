
#if 0 // XP2 scaffold
// GameEffects::Requirements::GameIsMultiplayer
// XP2 pending 0x250f5f0
GameEffects::Requirements::GameIsMultiplayer::GameIsMultiplayer() {
    /* XP2 assembly
    0x250f5f0: push   rbx
    0x250f5f1: mov    rbx,rdi
    0x250f5f4: call   1ec2360 <GameEffects::Requirements::SimpleRequirement::SimpleRequirement()@plt>
    0x250f5f9: mov    rax,QWORD PTR [rip+0x15fc188]        # 3b0b788 <vtable for GameEffects::Requirements::GameIsMultiplayer+0xbfd50>
    0x250f600: add    rax,0x10
    0x250f604: mov    QWORD PTR [rbx],rax
    0x250f607: pop    rbx
    0x250f608: ret
    */
    throw "TODO: reconstruct 0x250f5f0";
}
// XP2 pending 0x237a350
GameEffects::Requirements::GameIsMultiplayer::~GameIsMultiplayer() {
    /* XP2 assembly
    0x237a350: push   rbx
    0x237a351: mov    rbx,rdi
    0x237a354: call   1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x237a359: mov    rdi,rbx
    0x237a35c: pop    rbx
    0x237a35d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x237a350";
}
// XP2 pending 0x237a320
const char * GameEffects::Requirements::GameIsMultiplayer::GetTypeName() {
    /* XP2 assembly
    0x237a320: lea    rax,[rip+0xb21bc3]        # 2e9beea <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x67ba>
    0x237a327: ret
    */
    throw "TODO: reconstruct 0x237a320";
}
// XP2 pending 0x237a330
void GameEffects::Requirements::GameIsMultiplayer::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x237a330: ret
    */
    throw "TODO: reconstruct 0x237a330";
}
// XP2 pending 0x237a340
bool GameEffects::Requirements::GameIsMultiplayer::OnInitialize(const GameEffects::RequirementParameters & parameters) {
    /* XP2 assembly
    0x237a340: mov    al,0x1
    0x237a342: ret
    */
    throw "TODO: reconstruct 0x237a340";
}
// XP2 pending 0x237a370
GameEffects::RequirementState GameEffects::Requirements::GameIsMultiplayer::Test() {
    /* XP2 assembly
    0x237a370: push   rbx
    0x237a371: call   1e0c690 <GameEffects::Requirements::SimpleRequirement::GetContext() const@plt>
    0x237a376: mov    rdi,QWORD PTR [rax]
    0x237a379: call   1f51c80 <GameEffects::IGameInterface* GameEffects::IModifierObject::QueryInterface<GameEffects::IGameInterface>()@plt>
    0x237a37e: mov    ebx,0x1
    0x237a383: test   rax,rax
    0x237a386: je     237a3ad
    0x237a388: mov    rcx,QWORD PTR [rax]
    0x237a38b: mov    rdi,rax
    0x237a38e: call   QWORD PTR [rcx+0x8]
    0x237a391: test   rax,rax
    0x237a394: je     237a3ad
    0x237a396: call   1e37ab0 <GameCore::Context::Globals::GetConfiguration()@plt>
    0x237a39b: mov    rdi,rax
    0x237a39e: call   1f1e8d0 <GameCore::Configuration::Game::Instance::IsAnyMultiplayer() const@plt>
    0x237a3a3: movzx  eax,al
    0x237a3a6: mov    ebx,0x3
    0x237a3ab: sub    ebx,eax
    0x237a3ad: mov    eax,ebx
    0x237a3af: pop    rbx
    0x237a3b0: ret
    */
    throw "TODO: reconstruct 0x237a370";
}
#endif // XP2 scaffold
