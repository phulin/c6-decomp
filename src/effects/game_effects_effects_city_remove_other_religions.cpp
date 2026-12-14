
#if 0 // XP2 scaffold
// GameEffects::Effects::CityRemoveOtherReligions
// XP2 pending 0x2433c00
GameEffects::Effects::CityRemoveOtherReligions::~CityRemoveOtherReligions() {
    /* XP2 assembly
    0x2433c00: push   rbx
    0x2433c01: mov    rbx,rdi
    0x2433c04: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2433c09: mov    rdi,rbx
    0x2433c0c: pop    rbx
    0x2433c0d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2433c00";
}
// XP2 pending 0x24d33a0
GameEffects::Effects::CityRemoveOtherReligions::CityRemoveOtherReligions() {
    /* XP2 assembly
    0x24d33a0: push   rbx
    0x24d33a1: mov    rbx,rdi
    0x24d33a4: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x24d33a9: mov    rax,QWORD PTR [rip+0x1648c70]        # 3b1c020 <vtable for GameEffects::Effects::CityRemoveOtherReligions+0xd6328>
    0x24d33b0: add    rax,0x10
    0x24d33b4: mov    QWORD PTR [rbx],rax
    0x24d33b7: pop    rbx
    0x24d33b8: ret
    */
    throw "TODO: reconstruct 0x24d33a0";
}
// XP2 pending 0x235f2a0
const char * GameEffects::Effects::CityRemoveOtherReligions::GetTypeName() {
    /* XP2 assembly
    0x235f2a0: lea    rax,[rip+0xb3a664]        # 2e9990b <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x41db>
    0x235f2a7: ret
    */
    throw "TODO: reconstruct 0x235f2a0";
}
// XP2 pending 0x235f2b0
void GameEffects::Effects::CityRemoveOtherReligions::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x235f2b0: ret
    */
    throw "TODO: reconstruct 0x235f2b0";
}
// XP2 pending 0x235f2c0
bool GameEffects::Effects::CityRemoveOtherReligions::Initialize(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x235f2c0: push   rbx
    0x235f2c1: sub    rsp,0x40
    0x235f2c5: mov    rbx,rdi
    0x235f2c8: lea    rdi,[rsp+0x20]
    0x235f2cd: call   1eb32b0 <GameEffects::ArgumentProcessor::ArgumentProcessor(GameEffects::EffectParameters const&)@plt>
    0x235f2d2: lea    rsi,[rip+0xb398dd]        # 2e98bb6 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3486>
    0x235f2d9: lea    rdi,[rsp+0x10]
    0x235f2de: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x235f2e3: mov    rdi,rsp
    0x235f2e6: xor    esi,esi
    0x235f2e8: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x235f2ed: mov    rdx,QWORD PTR [rsp+0x10]
    0x235f2f2: mov    rcx,QWORD PTR [rsp+0x18]
    0x235f2f7: lea    rdi,[rsp+0x8]
    0x235f2fc: lea    rsi,[rsp+0x20]
    0x235f301: mov    r8,rsp
    0x235f304: call   1ebcf80 <GameEffects::ArgumentProcessor::GetNumericValue(eastl::basic_string_view<char>, FixedPointT<8u> const&) const@plt>
    0x235f309: lea    rdi,[rsp+0x8]
    0x235f30e: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x235f313: mov    DWORD PTR [rbx+0x8],eax
    0x235f316: lea    rdi,[rsp+0x20]
    0x235f31b: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x235f320: mov    al,0x1
    0x235f322: add    rsp,0x40
    0x235f326: pop    rbx
    0x235f327: ret
    0x235f328: jmp    235f32a
    0x235f32a: mov    rbx,rax
    0x235f32d: lea    rdi,[rsp+0x20]
    0x235f332: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x235f337: mov    rdi,rbx
    0x235f33a: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x235f2c0";
}
// XP2 pending 0x235f340
bool GameEffects::Effects::CityRemoveOtherReligions::Apply(GameEffects::CityReference object) {
    /* XP2 assembly
    0x235f340: push   rbp
    0x235f341: push   r15
    0x235f343: push   r14
    0x235f345: push   rbx
    0x235f346: push   rax
    0x235f347: mov    rbx,rsi
    0x235f34a: mov    r14,rdi
    0x235f34d: mov    rdi,rbx
    0x235f350: call   1ed4ef0 <GameCore::City::IInstance::GetOwner() const@plt>
    0x235f355: mov    edi,eax
    0x235f357: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x235f35c: mov    rdi,rax
    0x235f35f: call   1e76360 <GameCore::Player::Instance::GetReligion() const@plt>
    0x235f364: mov    rdi,rax
    0x235f367: call   1fb8ea0 <GameCore::Player::Religion::GetReligionTypeCreated() const@plt>
    0x235f36c: mov    r15d,eax
    0x235f36f: mov    rdi,rbx
    0x235f372: call   1e59c80 <GameCore::City::Instance::EditReligion()@plt>
    0x235f377: mov    rbp,rax
    0x235f37a: mov    r14d,DWORD PTR [r14+0x8]
    0x235f37e: mov    rdi,rbx
    0x235f381: call   1ed4ef0 <GameCore::City::IInstance::GetOwner() const@plt>
    0x235f386: mov    rdi,rbp
    0x235f389: mov    esi,r15d
    0x235f38c: mov    edx,r14d
    0x235f38f: mov    ecx,eax
    0x235f391: call   1f5bcb0 <GameCore::City::Religion::RemoveOtherReligions(GameCore::ReligionTypes, int, GameCore::PlayerTypes)@plt>
    0x235f396: mov    al,0x1
    0x235f398: add    rsp,0x8
    0x235f39c: pop    rbx
    0x235f39d: pop    r14
    0x235f39f: pop    r15
    0x235f3a1: pop    rbp
    0x235f3a2: ret
    */
    throw "TODO: reconstruct 0x235f340";
}
// XP2 pending 0x235f3b0
bool GameEffects::Effects::CityRemoveOtherReligions::Remove(GameEffects::CityReference object) {
    /* XP2 assembly
    0x235f3b0: push   rbp
    0x235f3b1: push   r15
    0x235f3b3: push   r14
    0x235f3b5: push   r12
    0x235f3b7: push   rbx
    0x235f3b8: mov    rbx,rsi
    0x235f3bb: mov    r14,rdi
    0x235f3be: mov    rdi,rbx
    0x235f3c1: call   1ed4ef0 <GameCore::City::IInstance::GetOwner() const@plt>
    0x235f3c6: mov    edi,eax
    0x235f3c8: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x235f3cd: mov    rdi,rax
    0x235f3d0: call   1e76360 <GameCore::Player::Instance::GetReligion() const@plt>
    0x235f3d5: mov    rdi,rax
    0x235f3d8: call   1fb8ea0 <GameCore::Player::Religion::GetReligionTypeCreated() const@plt>
    0x235f3dd: mov    r15d,eax
    0x235f3e0: mov    rdi,rbx
    0x235f3e3: call   1e59c80 <GameCore::City::Instance::EditReligion()@plt>
    0x235f3e8: mov    r12,rax
    0x235f3eb: xor    ebp,ebp
    0x235f3ed: sub    ebp,DWORD PTR [r14+0x8]
    0x235f3f1: mov    rdi,rbx
    0x235f3f4: call   1ed4ef0 <GameCore::City::IInstance::GetOwner() const@plt>
    0x235f3f9: mov    rdi,r12
    0x235f3fc: mov    esi,r15d
    0x235f3ff: mov    edx,ebp
    0x235f401: mov    ecx,eax
    0x235f403: call   1f5bcb0 <GameCore::City::Religion::RemoveOtherReligions(GameCore::ReligionTypes, int, GameCore::PlayerTypes)@plt>
    0x235f408: mov    al,0x1
    0x235f40a: pop    rbx
    0x235f40b: pop    r12
    0x235f40d: pop    r14
    0x235f40f: pop    r15
    0x235f411: pop    rbp
    0x235f412: ret
    */
    throw "TODO: reconstruct 0x235f3b0";
}
#endif // XP2 scaffold
