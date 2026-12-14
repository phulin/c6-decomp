
#if 0 // XP2 scaffold
// GameEffects::Effects::DiplomacyTension
// XP2 pending 0x2438a80
GameEffects::Effects::DiplomacyTension::~DiplomacyTension() {
    /* XP2 assembly
    0x2438a80: push   rbx
    0x2438a81: mov    rbx,rdi
    0x2438a84: call   1e2ba10 <GameEffects::Effects::DiplomacySimpleEffect::~DiplomacySimpleEffect()@plt>
    0x2438a89: mov    rdi,rbx
    0x2438a8c: pop    rbx
    0x2438a8d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2438a80";
}
// XP2 pending 0x261c9e0
GameEffects::Effects::DiplomacyTension::DiplomacyTension() {
    /* XP2 assembly
    0x261c9e0: push   rbx
    0x261c9e1: mov    rbx,rdi
    0x261c9e4: call   1f6ef40 <GameEffects::Effects::DiplomacySimpleEffect::DiplomacySimpleEffect()@plt>
    0x261c9e9: mov    rax,QWORD PTR [rip+0x15015a8]        # 3b1df98 <vtable for GameEffects::Effects::DiplomacyTension+0xbf760>
    0x261c9f0: add    rax,0x10
    0x261c9f4: mov    QWORD PTR [rbx],rax
    0x261c9f7: pop    rbx
    0x261c9f8: ret
    */
    throw "TODO: reconstruct 0x261c9e0";
}
// XP2 pending 0x23dc350
const char * GameEffects::Effects::DiplomacyTension::GetTypeName() {
    /* XP2 assembly
    0x23dc350: lea    rax,[rip+0xac80d9]        # 2ea4430 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xed00>
    0x23dc357: ret
    */
    throw "TODO: reconstruct 0x23dc350";
}
// XP2 pending 0x23dc360
void GameEffects::Effects::DiplomacyTension::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23dc360: ret
    */
    throw "TODO: reconstruct 0x23dc360";
}
// XP2 pending 0x23dc370
bool GameEffects::Effects::DiplomacyTension::Apply(const GameEffects::PlayerReference & object, int modifierId) {
    /* XP2 assembly
    0x23dc370: push   rbp
    0x23dc371: push   r15
    0x23dc373: push   r14
    0x23dc375: push   r12
    0x23dc377: push   rbx
    0x23dc378: mov    r14d,edx
    0x23dc37b: mov    rbx,rsi
    0x23dc37e: mov    rbp,rdi
    0x23dc381: call   1f58e90 <GameCore::Game::DiplomaticRelations::Get()@plt>
    0x23dc386: mov    r15,rax
    0x23dc389: mov    rdi,rbp
    0x23dc38c: call   1e33f80 <GameEffects::Effects::DiplomacyBaseEffect::GetOwner() const@plt>
    0x23dc391: mov    rdi,rax
    0x23dc394: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x23dc399: mov    r12d,eax
    0x23dc39c: mov    rdi,QWORD PTR [rbx]
    0x23dc39f: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x23dc3a4: mov    rdi,r15
    0x23dc3a7: mov    esi,r12d
    0x23dc3aa: mov    edx,eax
    0x23dc3ac: call   1e96b40 <GameCore::Game::DiplomaticRelations::GetTensionScore(GameCore::PlayerTypes, GameCore::PlayerTypes) const@plt>
    0x23dc3b1: mov    rdi,rbp
    0x23dc3b4: mov    esi,eax
    0x23dc3b6: call   1e8af70 <GameEffects::Effects::DiplomacyBaseEffect::SetModifierValue(int)@plt>
    0x23dc3bb: mov    rdi,rbp
    0x23dc3be: mov    rsi,rbx
    0x23dc3c1: mov    edx,r14d
    0x23dc3c4: call   1f1e1b0 <GameEffects::Effects::DiplomacySimpleEffect::Apply(GameCore::Player::Instance* const&, int)@plt>
    0x23dc3c9: mov    rdi,rbp
    0x23dc3cc: mov    rsi,rbx
    0x23dc3cf: mov    edx,r14d
    0x23dc3d2: call   1f82ac0 <GameEffects::Effects::DiplomacyTension::Remove(GameCore::Player::Instance* const&, int)@plt>
    0x23dc3d7: mov    al,0x1
    0x23dc3d9: pop    rbx
    0x23dc3da: pop    r12
    0x23dc3dc: pop    r14
    0x23dc3de: pop    r15
    0x23dc3e0: pop    rbp
    0x23dc3e1: ret
    */
    throw "TODO: reconstruct 0x23dc370";
}
// XP2 pending 0x23dc3f0
bool GameEffects::Effects::DiplomacyTension::Remove(const GameEffects::PlayerReference & object, int modifierId) {
    /* XP2 assembly
    0x23dc3f0: push   rax
    0x23dc3f1: call   1e5f5c0 <GameEffects::Effects::DiplomacySimpleEffect::Remove(GameCore::Player::Instance* const&, int)@plt>
    0x23dc3f6: mov    al,0x1
    0x23dc3f8: pop    rcx
    0x23dc3f9: ret
    */
    throw "TODO: reconstruct 0x23dc3f0";
}
// XP2 pending 0x23dc400
bool GameEffects::Effects::DiplomacyTension::SupportsRemove() const {
    /* XP2 assembly
    0x23dc400: xor    eax,eax
    0x23dc402: ret
    */
    throw "TODO: reconstruct 0x23dc400";
}
// XP2 pending 0x23dc410
void GameEffects::Effects::DiplomacyTension::PushTextArguments(GameEffects::LocalizedString & str, int modifierId, GameEffects::ModifierObjectReference subject) const {
    /* XP2 assembly
    0x23dc410: push   rbx
    0x23dc411: sub    rsp,0x10
    0x23dc415: mov    rax,QWORD PTR [rcx]
    0x23dc418: mov    QWORD PTR [rsp],rax
    0x23dc41c: mov    rax,QWORD PTR [rcx+0x8]
    0x23dc420: mov    QWORD PTR [rsp+0x8],rax
    0x23dc425: test   rax,rax
    0x23dc428: je     23dc433
    0x23dc42a: lock add QWORD PTR [rax+0x8],0x1
    0x23dc433: mov    rcx,rsp
    0x23dc436: call   1e86ef0 <GameEffects::Effects::DiplomacySimpleEffect::PushTextArguments(Localization::String&, int, std::__1::shared_ptr<GameEffects::IModifierObject>) const@plt>
    0x23dc43b: mov    rdi,rsp
    0x23dc43e: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x23dc443: add    rsp,0x10
    0x23dc447: pop    rbx
    0x23dc448: ret
    0x23dc449: mov    rbx,rax
    0x23dc44c: mov    rdi,rsp
    0x23dc44f: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x23dc454: mov    rdi,rbx
    0x23dc457: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x23dc410";
}
// XP2 pending 0x2438aa0
const char * GameEffects::Effects::DiplomacyTension::GetEffectNameTextKey(GameCore::PlayerTypes other) const {
    /* XP2 assembly
    0x2438aa0: lea    rax,[rip+0xa6d3d7]        # 2ea5e7e <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x1074e>
    0x2438aa7: ret
    */
    throw "TODO: reconstruct 0x2438aa0";
}
#endif // XP2 scaffold
