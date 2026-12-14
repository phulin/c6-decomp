
#if 0 // XP2 scaffold
// GameEffects::Requirements::CityIsOriginalCapital
// XP2 pending 0x2434fa0
GameEffects::Requirements::CityIsOriginalCapital::~CityIsOriginalCapital() {
    /* XP2 assembly
    0x2434fa0: push   rbx
    0x2434fa1: mov    rbx,rdi
    0x2434fa4: call   1f6a070 <GameEffects::Requirements::ConstRequirement::~ConstRequirement()@plt>
    0x2434fa9: mov    rdi,rbx
    0x2434fac: pop    rbx
    0x2434fad: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2434fa0";
}
// XP2 pending 0x2503190
GameEffects::Requirements::CityIsOriginalCapital::CityIsOriginalCapital() {
    /* XP2 assembly
    0x2503190: push   rbx
    0x2503191: mov    rbx,rdi
    0x2503194: call   1e49240 <GameEffects::Requirements::ConstRequirement::ConstRequirement()@plt>
    0x2503199: mov    rax,QWORD PTR [rip+0x1618858]        # 3b1b9f8 <vtable for GameEffects::Requirements::CityIsOriginalCapital+0xd0a60>
    0x25031a0: add    rax,0x10
    0x25031a4: mov    QWORD PTR [rbx],rax
    0x25031a7: pop    rbx
    0x25031a8: ret
    */
    throw "TODO: reconstruct 0x2503190";
}
// XP2 pending 0x23771c0
const char * GameEffects::Requirements::CityIsOriginalCapital::GetTypeName() {
    /* XP2 assembly
    0x23771c0: lea    rax,[rip+0xb249c9]        # 2e9bb90 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x6460>
    0x23771c7: ret
    */
    throw "TODO: reconstruct 0x23771c0";
}
// XP2 pending 0x23771d0
void GameEffects::Requirements::CityIsOriginalCapital::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23771d0: ret
    */
    throw "TODO: reconstruct 0x23771d0";
}
// XP2 pending 0x23771e0
bool GameEffects::Requirements::CityIsOriginalCapital::OnInitialize(const GameEffects::RequirementParameters & parameters) {
    /* XP2 assembly
    0x23771e0: push   rbx
    0x23771e1: sub    rsp,0x20
    0x23771e5: mov    rbx,rdi
    0x23771e8: mov    rdi,rsp
    0x23771eb: call   1e2fde0 <GameEffects::ArgumentProcessor::ArgumentProcessor(GameEffects::RequirementParameters const&)@plt>
    0x23771f0: mov    rdi,rbx
    0x23771f3: call   1effa70 <GameEffects::Requirements::ConstRequirement::GetSubject() const@plt>
    0x23771f8: mov    rdi,QWORD PTR [rax]
    0x23771fb: call   1e63040 <GameEffects::ICityInterface* GameEffects::IModifierObject::QueryInterface<GameEffects::ICityInterface>()@plt>
    0x2377200: test   rax,rax
    0x2377203: jne    237721a
    0x2377205: mov    rdi,rbx
    0x2377208: call   1f6c070 <GameEffects::Requirements::ConstRequirement::GetContext() const@plt>
    0x237720d: mov    rdi,QWORD PTR [rax]
    0x2377210: call   1e63040 <GameEffects::ICityInterface* GameEffects::IModifierObject::QueryInterface<GameEffects::ICityInterface>()@plt>
    0x2377215: test   rax,rax
    0x2377218: je     237723c
    0x237721a: mov    rcx,QWORD PTR [rax]
    0x237721d: mov    rdi,rax
    0x2377220: call   QWORD PTR [rcx+0x8]
    0x2377223: test   rax,rax
    0x2377226: je     237723c
    0x2377228: mov    rdi,rax
    0x237722b: call   1f0a7c0 <GameCore::City::Instance::IsOriginalCapital() const@plt>
    0x2377230: movzx  eax,al
    0x2377233: mov    esi,0x3
    0x2377238: sub    esi,eax
    0x237723a: jmp    2377241
    0x237723c: mov    esi,0x3
    0x2377241: mov    rdi,rbx
    0x2377244: call   1e0c670 <GameEffects::Requirements::ConstRequirement::SetState(GameEffects::RequirementState)@plt>
    0x2377249: mov    rdi,rsp
    0x237724c: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x2377251: mov    al,0x1
    0x2377253: add    rsp,0x20
    0x2377257: pop    rbx
    0x2377258: ret
    0x2377259: jmp    237725b
    0x237725b: mov    rbx,rax
    0x237725e: mov    rdi,rsp
    0x2377261: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x2377266: mov    rdi,rbx
    0x2377269: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x23771e0";
}
#endif // XP2 scaffold
