
#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustUnitDisasterCharges
// XP2 pending 0x24384c0
GameEffects::Effects::AdjustUnitDisasterCharges::~AdjustUnitDisasterCharges() {
    /* XP2 assembly
    0x24384c0: push   rbx
    0x24384c1: mov    rbx,rdi
    0x24384c4: mov    rax,QWORD PTR [rip+0x16d64a5]        # 3b0e970 <vtable for GameEffects::Effects::AdjustUnitDisasterCharges+0xb1708>
    0x24384cb: add    rax,0x10
    0x24384cf: mov    QWORD PTR [rbx],rax
    0x24384d2: lea    rdi,[rbx+0x10]
    0x24384d6: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x24384db: mov    rdi,rbx
    0x24384de: pop    rbx
    0x24384df: jmp    1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    */
    throw "TODO: reconstruct 0x24384c0";
}
// XP2 pending 0x24384f0
GameEffects::Effects::AdjustUnitDisasterCharges::~AdjustUnitDisasterCharges() {
    /* XP2 assembly
    0x24384f0: push   rbx
    0x24384f1: mov    rbx,rdi
    0x24384f4: call   1e67fb0 <GameEffects::Effects::AdjustUnitDisasterCharges::~AdjustUnitDisasterCharges()@plt>
    0x24384f9: mov    rdi,rbx
    0x24384fc: pop    rbx
    0x24384fd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24384f0";
}
// XP2 pending 0x2611300
GameEffects::Effects::AdjustUnitDisasterCharges::AdjustUnitDisasterCharges() {
    /* XP2 assembly
    0x2611300: push   rbx
    0x2611301: mov    rbx,rdi
    0x2611304: call   1e04b20 <GameEffects::Effects::UnitEffect::UnitEffect()@plt>
    0x2611309: mov    rax,QWORD PTR [rip+0x14fd660]        # 3b0e970 <vtable for GameEffects::Effects::AdjustUnitDisasterCharges+0xb1708>
    0x2611310: add    rax,0x10
    0x2611314: mov    QWORD PTR [rbx],rax
    0x2611317: xorps  xmm0,xmm0
    0x261131a: movups XMMWORD PTR [rbx+0x10],xmm0
    0x261131e: pop    rbx
    0x261131f: ret
    */
    throw "TODO: reconstruct 0x2611300";
}
// XP2 pending 0x23d7a40
const char * GameEffects::Effects::AdjustUnitDisasterCharges::GetTypeName() {
    /* XP2 assembly
    0x23d7a40: lea    rax,[rip+0xacc1eb]        # 2ea3c32 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xe502>
    0x23d7a47: ret
    */
    throw "TODO: reconstruct 0x23d7a40";
}
// XP2 pending 0x23d7a50
void GameEffects::Effects::AdjustUnitDisasterCharges::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23d7a50: ret
    */
    throw "TODO: reconstruct 0x23d7a50";
}
// XP2 pending 0x23d7960
bool GameEffects::Effects::AdjustUnitDisasterCharges::Initialize(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x23d7960: push   r14
    0x23d7962: push   rbx
    0x23d7963: sub    rsp,0x48
    0x23d7967: mov    rbx,rsi
    0x23d796a: mov    r14,rdi
    0x23d796d: mov    rax,QWORD PTR [rbx+0x18]
    0x23d7971: mov    QWORD PTR [rsp+0x18],rax
    0x23d7976: mov    rcx,QWORD PTR [rbx+0x20]
    0x23d797a: mov    QWORD PTR [rsp+0x20],rcx
    0x23d797f: test   rcx,rcx
    0x23d7982: je     23d798d
    0x23d7984: lock add QWORD PTR [rcx+0x8],0x1
    0x23d798d: mov    rcx,QWORD PTR [r14+0x10]
    0x23d7991: mov    QWORD PTR [rsp+0x18],rcx
    0x23d7996: mov    QWORD PTR [r14+0x10],rax
    0x23d799a: mov    rax,QWORD PTR [rsp+0x20]
    0x23d799f: mov    rcx,QWORD PTR [r14+0x18]
    0x23d79a3: mov    QWORD PTR [rsp+0x20],rcx
    0x23d79a8: mov    QWORD PTR [r14+0x18],rax
    0x23d79ac: lea    rdi,[rsp+0x18]
    0x23d79b1: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x23d79b6: lea    rdi,[rsp+0x18]
    0x23d79bb: mov    rsi,rbx
    0x23d79be: call   1eb32b0 <GameEffects::ArgumentProcessor::ArgumentProcessor(GameEffects::EffectParameters const&)@plt>
    0x23d79c3: lea    rsi,[rip+0xac11ec]        # 2e98bb6 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3486>
    0x23d79ca: lea    rdi,[rsp+0x38]
    0x23d79cf: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x23d79d4: lea    rdi,[rsp+0x8]
    0x23d79d9: xor    esi,esi
    0x23d79db: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x23d79e0: mov    rdx,QWORD PTR [rsp+0x38]
    0x23d79e5: mov    rcx,QWORD PTR [rsp+0x40]
    0x23d79ea: lea    rdi,[rsp+0x10]
    0x23d79ef: lea    rsi,[rsp+0x18]
    0x23d79f4: lea    r8,[rsp+0x8]
    0x23d79f9: call   1ebcf80 <GameEffects::ArgumentProcessor::GetNumericValue(eastl::basic_string_view<char>, FixedPointT<8u> const&) const@plt>
    0x23d79fe: lea    rdi,[rsp+0x10]
    0x23d7a03: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x23d7a08: mov    DWORD PTR [r14+0x8],eax
    0x23d7a0c: lea    rdi,[rsp+0x18]
    0x23d7a11: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x23d7a16: mov    al,0x1
    0x23d7a18: add    rsp,0x48
    0x23d7a1c: pop    rbx
    0x23d7a1d: pop    r14
    0x23d7a1f: ret
    0x23d7a20: jmp    23d7a22
    0x23d7a22: mov    rbx,rax
    0x23d7a25: lea    rdi,[rsp+0x18]
    0x23d7a2a: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x23d7a2f: mov    rdi,rbx
    0x23d7a32: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x23d7960";
}
// XP2 pending 0x23d7a60
bool GameEffects::Effects::AdjustUnitDisasterCharges::Apply(GameEffects::UnitReference object) {
    /* XP2 assembly
    0x23d7a60: push   r14
    0x23d7a62: push   rbx
    0x23d7a63: push   rax
    0x23d7a64: mov    rbx,rsi
    0x23d7a67: mov    r14,rdi
    0x23d7a6a: mov    rdi,rbx
    0x23d7a6d: call   1e391b0 <GameCore::Unit::Instance::GetDisasterCharges() const@plt>
    0x23d7a72: test   eax,eax
    0x23d7a74: jle    23d7a82
    0x23d7a76: mov    esi,DWORD PTR [r14+0x8]
    0x23d7a7a: mov    rdi,rbx
    0x23d7a7d: call   1e8da60 <GameCore::Unit::Instance::ChangeDisasterCharges(int)@plt>
    0x23d7a82: mov    al,0x1
    0x23d7a84: add    rsp,0x8
    0x23d7a88: pop    rbx
    0x23d7a89: pop    r14
    0x23d7a8b: ret
    */
    throw "TODO: reconstruct 0x23d7a60";
}
// XP2 pending 0x23d7a90
bool GameEffects::Effects::AdjustUnitDisasterCharges::Remove(GameEffects::UnitReference object) {
    /* XP2 assembly
    0x23d7a90: push   r14
    0x23d7a92: push   rbx
    0x23d7a93: push   rax
    0x23d7a94: mov    rbx,rsi
    0x23d7a97: mov    r14,rdi
    0x23d7a9a: mov    rdi,rbx
    0x23d7a9d: call   1e391b0 <GameCore::Unit::Instance::GetDisasterCharges() const@plt>
    0x23d7aa2: test   eax,eax
    0x23d7aa4: jle    23d7adc
    0x23d7aa6: mov    esi,DWORD PTR [r14+0x8]
    0x23d7aaa: neg    esi
    0x23d7aac: mov    rdi,rbx
    0x23d7aaf: call   1e8da60 <GameCore::Unit::Instance::ChangeDisasterCharges(int)@plt>
    0x23d7ab4: mov    rdi,rbx
    0x23d7ab7: call   1e391b0 <GameCore::Unit::Instance::GetDisasterCharges() const@plt>
    0x23d7abc: test   eax,eax
    0x23d7abe: jne    23d7adc
    0x23d7ac0: call   1f89c90 <GameCore::Unit::Manager::Edit()@plt>
    0x23d7ac5: mov    r8,QWORD PTR [rax]
    0x23d7ac8: mov    edx,0x1
    0x23d7acd: mov    ecx,0xffffffff
    0x23d7ad2: mov    rdi,rax
    0x23d7ad5: mov    rsi,rbx
    0x23d7ad8: call   QWORD PTR [r8+0x68]
    0x23d7adc: mov    al,0x1
    0x23d7ade: add    rsp,0x8
    0x23d7ae2: pop    rbx
    0x23d7ae3: pop    r14
    0x23d7ae5: ret
    */
    throw "TODO: reconstruct 0x23d7a90";
}
#endif // XP2 scaffold
