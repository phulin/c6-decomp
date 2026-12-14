
#if 0 // XP2 scaffold
// GameEffects::Effects::DiplomacyConvertCity
// XP2 pending 0x24340a0
GameEffects::Effects::DiplomacyConvertCity::~DiplomacyConvertCity() {
    /* XP2 assembly
    0x24340a0: push   rbx
    0x24340a1: mov    rbx,rdi
    0x24340a4: call   1e2ba10 <GameEffects::Effects::DiplomacySimpleEffect::~DiplomacySimpleEffect()@plt>
    0x24340a9: mov    rdi,rbx
    0x24340ac: pop    rbx
    0x24340ad: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24340a0";
}
// XP2 pending 0x24dcb10
GameEffects::Effects::DiplomacyConvertCity::DiplomacyConvertCity() {
    /* XP2 assembly
    0x24dcb10: push   rbx
    0x24dcb11: mov    rbx,rdi
    0x24dcb14: call   1f6ef40 <GameEffects::Effects::DiplomacySimpleEffect::DiplomacySimpleEffect()@plt>
    0x24dcb19: mov    rax,QWORD PTR [rip+0x162bee8]        # 3b08a08 <vtable for GameEffects::Effects::DiplomacyConvertCity+0xc1970>
    0x24dcb20: add    rax,0x10
    0x24dcb24: mov    QWORD PTR [rbx],rax
    0x24dcb27: pop    rbx
    0x24dcb28: ret
    */
    throw "TODO: reconstruct 0x24dcb10";
}
// XP2 pending 0x23669e0
const char * GameEffects::Effects::DiplomacyConvertCity::GetTypeName() {
    /* XP2 assembly
    0x23669e0: lea    rax,[rip+0xb33ed8]        # 2e9a8bf <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x518f>
    0x23669e7: ret
    */
    throw "TODO: reconstruct 0x23669e0";
}
// XP2 pending 0x23669f0
void GameEffects::Effects::DiplomacyConvertCity::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23669f0: ret
    */
    throw "TODO: reconstruct 0x23669f0";
}
// XP2 pending 0x2366a90
bool GameEffects::Effects::DiplomacyConvertCity::Apply(const GameEffects::PlayerReference & object, int modifierId) {
    /* XP2 assembly
    0x2366a90: push   rbp
    0x2366a91: push   r15
    0x2366a93: push   r14
    0x2366a95: push   r12
    0x2366a97: push   rbx
    0x2366a98: mov    r14d,edx
    0x2366a9b: mov    r15,rsi
    0x2366a9e: mov    rbp,rdi
    0x2366aa1: mov    rdi,QWORD PTR [r15]
    0x2366aa4: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2366aa9: call   1e8de30 <GameCore::Trade::Manager::Get()@plt>
    0x2366aae: mov    r12,rax
    0x2366ab1: mov    rdi,rbp
    0x2366ab4: call   1e33f80 <GameEffects::Effects::DiplomacyBaseEffect::GetOwner() const@plt>
    0x2366ab9: mov    rdi,rax
    0x2366abc: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2366ac1: mov    ebx,eax
    0x2366ac3: mov    rdi,QWORD PTR [r15]
    0x2366ac6: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2366acb: mov    rdi,r12
    0x2366ace: mov    esi,ebx
    0x2366ad0: mov    edx,eax
    0x2366ad2: call   1eba7c0 <GameCore::Trade::Manager::CountOutgoingRoutesTo(GameCore::PlayerTypes, GameCore::PlayerTypes) const@plt>
    0x2366ad7: test   eax,eax
    0x2366ad9: jg     2366b0d
    0x2366adb: call   1e8de30 <GameCore::Trade::Manager::Get()@plt>
    0x2366ae0: mov    r12,rax
    0x2366ae3: mov    rdi,QWORD PTR [r15]
    0x2366ae6: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2366aeb: mov    ebx,eax
    0x2366aed: mov    rdi,rbp
    0x2366af0: call   1e33f80 <GameEffects::Effects::DiplomacyBaseEffect::GetOwner() const@plt>
    0x2366af5: mov    rdi,rax
    0x2366af8: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2366afd: mov    rdi,r12
    0x2366b00: mov    esi,ebx
    0x2366b02: mov    edx,eax
    0x2366b04: call   1eba7c0 <GameCore::Trade::Manager::CountOutgoingRoutesTo(GameCore::PlayerTypes, GameCore::PlayerTypes) const@plt>
    0x2366b09: test   eax,eax
    0x2366b0b: jle    2366b31
    0x2366b0d: mov    esi,DWORD PTR [rbp+0x78]
    0x2366b10: mov    rdi,rbp
    0x2366b13: call   1e8af70 <GameEffects::Effects::DiplomacyBaseEffect::SetModifierValue(int)@plt>
    0x2366b18: mov    rdi,rbp
    0x2366b1b: mov    rsi,r15
    0x2366b1e: mov    edx,r14d
    0x2366b21: call   1f1e1b0 <GameEffects::Effects::DiplomacySimpleEffect::Apply(GameCore::Player::Instance* const&, int)@plt>
    0x2366b26: mov    al,0x1
    0x2366b28: pop    rbx
    0x2366b29: pop    r12
    0x2366b2b: pop    r14
    0x2366b2d: pop    r15
    0x2366b2f: pop    rbp
    0x2366b30: ret
    0x2366b31: xor    esi,esi
    0x2366b33: jmp    2366b10
    */
    throw "TODO: reconstruct 0x2366a90";
}
// XP2 pending 0x2366b40
bool GameEffects::Effects::DiplomacyConvertCity::Remove(const GameEffects::PlayerReference & object, int modifierId) {
    /* XP2 assembly
    0x2366b40: mov    al,0x1
    0x2366b42: ret
    */
    throw "TODO: reconstruct 0x2366b40";
}
// XP2 pending 0x2366b50
bool GameEffects::Effects::DiplomacyConvertCity::SupportsRemove() const {
    /* XP2 assembly
    0x2366b50: xor    eax,eax
    0x2366b52: ret
    */
    throw "TODO: reconstruct 0x2366b50";
}
// XP2 pending 0x2366b60
void GameEffects::Effects::DiplomacyConvertCity::PushTextArguments(GameEffects::LocalizedString & str, int modifierId, GameEffects::ModifierObjectReference subject) const {
    /* XP2 assembly
    0x2366b60: push   r14
    0x2366b62: push   rbx
    0x2366b63: sub    rsp,0x18
    0x2366b67: mov    rbx,rsi
    0x2366b6a: mov    r14,rdi
    0x2366b6d: mov    rax,QWORD PTR [rcx]
    0x2366b70: mov    QWORD PTR [rsp+0x8],rax
    0x2366b75: mov    rax,QWORD PTR [rcx+0x8]
    0x2366b79: mov    QWORD PTR [rsp+0x10],rax
    0x2366b7e: test   rax,rax
    0x2366b81: je     2366b8c
    0x2366b83: lock add QWORD PTR [rax+0x8],0x1
    0x2366b8c: lea    rcx,[rsp+0x8]
    0x2366b91: mov    rdi,r14
    0x2366b94: mov    rsi,rbx
    0x2366b97: call   1e86ef0 <GameEffects::Effects::DiplomacySimpleEffect::PushTextArguments(Localization::String&, int, std::__1::shared_ptr<GameEffects::IModifierObject>) const@plt>
    0x2366b9c: lea    rdi,[rsp+0x8]
    0x2366ba1: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x2366ba6: mov    esi,DWORD PTR [r14+0x78]
    0x2366baa: mov    rdi,rbx
    0x2366bad: call   1f688c0 <Localization::String& operator<< <int>(Localization::String&, int)@plt>
    0x2366bb2: mov    rdi,rbx
    0x2366bb5: call   1ec0130 <Localization::String::GetArgumentCount() const@plt>
    0x2366bba: lea    rdx,[rip+0xb33d1c]        # 2e9a8dd <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x51ad>
    0x2366bc1: mov    rdi,rbx
    0x2366bc4: mov    esi,eax
    0x2366bc6: call   1f97a40 <Localization::String::NameArgument(unsigned int, char const*)@plt>
    0x2366bcb: add    rsp,0x18
    0x2366bcf: pop    rbx
    0x2366bd0: pop    r14
    0x2366bd2: ret
    0x2366bd3: mov    rbx,rax
    0x2366bd6: lea    rdi,[rsp+0x8]
    0x2366bdb: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x2366be0: mov    rdi,rbx
    0x2366be3: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2366b60";
}
// XP2 pending 0x2366a00
bool GameEffects::Effects::DiplomacyConvertCity::DiplomacySimpleEffect_Initialize(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x2366a00: push   rbx
    0x2366a01: sub    rsp,0x40
    0x2366a05: mov    rbx,rdi
    0x2366a08: lea    rdi,[rsp+0x20]
    0x2366a0d: call   1eb32b0 <GameEffects::ArgumentProcessor::ArgumentProcessor(GameEffects::EffectParameters const&)@plt>
    0x2366a12: lea    rsi,[rip+0xb33ec4]        # 2e9a8dd <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x51ad>
    0x2366a19: lea    rdi,[rsp+0x10]
    0x2366a1e: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x2366a23: mov    rdi,rsp
    0x2366a26: mov    esi,0x2
    0x2366a2b: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2366a30: mov    rdx,QWORD PTR [rsp+0x10]
    0x2366a35: mov    rcx,QWORD PTR [rsp+0x18]
    0x2366a3a: lea    rdi,[rsp+0x8]
    0x2366a3f: lea    rsi,[rsp+0x20]
    0x2366a44: mov    r8,rsp
    0x2366a47: call   1ebcf80 <GameEffects::ArgumentProcessor::GetNumericValue(eastl::basic_string_view<char>, FixedPointT<8u> const&) const@plt>
    0x2366a4c: lea    rdi,[rsp+0x8]
    0x2366a51: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x2366a56: mov    DWORD PTR [rbx+0x78],eax
    0x2366a59: lea    rdi,[rsp+0x20]
    0x2366a5e: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x2366a63: mov    al,0x1
    0x2366a65: add    rsp,0x40
    0x2366a69: pop    rbx
    0x2366a6a: ret
    0x2366a6b: jmp    2366a6d
    0x2366a6d: mov    rbx,rax
    0x2366a70: lea    rdi,[rsp+0x20]
    0x2366a75: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x2366a7a: mov    rdi,rbx
    0x2366a7d: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2366a00";
}
// XP2 pending 0x24340c0
const char * GameEffects::Effects::DiplomacyConvertCity::GetEffectNameTextKey(GameCore::PlayerTypes other) const {
    /* XP2 assembly
    0x24340c0: lea    rax,[rip+0xa7199f]        # 2ea5a66 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x10336>
    0x24340c7: ret
    */
    throw "TODO: reconstruct 0x24340c0";
}
#endif // XP2 scaffold
