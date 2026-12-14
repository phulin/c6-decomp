
#if 0 // XP2 scaffold
// GameEffects::Requirements::UnitDeathKilledBySpecificUnitType
// XP2 pending 0x24355d0
GameEffects::Requirements::UnitDeathKilledBySpecificUnitType::~UnitDeathKilledBySpecificUnitType() {
    /* XP2 assembly
    0x24355d0: push   rbx
    0x24355d1: mov    rbx,rdi
    0x24355d4: call   1f6a070 <GameEffects::Requirements::ConstRequirement::~ConstRequirement()@plt>
    0x24355d9: mov    rdi,rbx
    0x24355dc: pop    rbx
    0x24355dd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24355d0";
}
// XP2 pending 0x2556480
GameEffects::Requirements::UnitDeathKilledBySpecificUnitType::UnitDeathKilledBySpecificUnitType() {
    /* XP2 assembly
    0x2556480: push   rbx
    0x2556481: mov    rbx,rdi
    0x2556484: call   1e49240 <GameEffects::Requirements::ConstRequirement::ConstRequirement()@plt>
    0x2556489: mov    rax,QWORD PTR [rip+0x15b4f70]        # 3b0b400 <vtable for GameEffects::Requirements::UnitDeathKilledBySpecificUnitType+0xbc888>
    0x2556490: add    rax,0x10
    0x2556494: mov    QWORD PTR [rbx],rax
    0x2556497: pop    rbx
    0x2556498: ret
    */
    throw "TODO: reconstruct 0x2556480";
}
// XP2 pending 0x23962c0
const char * GameEffects::Requirements::UnitDeathKilledBySpecificUnitType::GetTypeName() {
    /* XP2 assembly
    0x23962c0: lea    rax,[rip+0xb07341]        # 2e9d608 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x7ed8>
    0x23962c7: ret
    */
    throw "TODO: reconstruct 0x23962c0";
}
// XP2 pending 0x23962d0
void GameEffects::Requirements::UnitDeathKilledBySpecificUnitType::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23962d0: ret
    */
    throw "TODO: reconstruct 0x23962d0";
}
// XP2 pending 0x23962e0
bool GameEffects::Requirements::UnitDeathKilledBySpecificUnitType::OnInitialize(const GameEffects::RequirementParameters & parameters) {
    /* XP2 assembly
    0x23962e0: push   rbp
    0x23962e1: push   r14
    0x23962e3: push   rbx
    0x23962e4: sub    rsp,0x30
    0x23962e8: mov    r14,rdi
    0x23962eb: lea    rdi,[rsp+0x10]
    0x23962f0: call   1e2fde0 <GameEffects::ArgumentProcessor::ArgumentProcessor(GameEffects::RequirementParameters const&)@plt>
    0x23962f5: lea    rsi,[rip+0xb7377e]        # 2f09a7a <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x21a>
    0x23962fc: mov    rdi,rsp
    0x23962ff: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x2396304: call   1e12df0 <GameCore::Definitions::GetUnitDefinitions()@plt>
    0x2396309: mov    rsi,QWORD PTR [rsp]
    0x239630d: mov    rdx,QWORD PTR [rsp+0x8]
    0x2396312: lea    rdi,[rsp+0x10]
    0x2396317: mov    r8d,0xffffffff
    0x239631d: mov    rcx,rax
    0x2396320: call   1eb2a90 <unsigned int GameEffects::ArgumentProcessor::GetDefinitionIndex<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit> >(eastl::basic_string_view<char>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit> const&, unsigned int) const@plt>
    0x2396325: mov    ebp,eax
    0x2396327: mov    rdi,r14
    0x239632a: call   1effa70 <GameEffects::Requirements::ConstRequirement::GetSubject() const@plt>
    0x239632f: mov    rdi,QWORD PTR [rax]
    0x2396332: call   1e01390 <GameEffects::IUnitDeathInterface* GameEffects::IModifierObject::TryQueryInterface<GameEffects::IUnitDeathInterface>()@plt>
    0x2396337: mov    rbx,rax
    0x239633a: mov    esi,0x3
    0x239633f: cmp    ebp,0xffffffff
    0x2396342: je     2396360
    0x2396344: test   rbx,rbx
    0x2396347: je     2396360
    0x2396349: mov    rax,QWORD PTR [rbx]
    0x239634c: mov    rdi,rbx
    0x239634f: call   QWORD PTR [rax+0x10]
    0x2396352: xor    ecx,ecx
    0x2396354: cmp    eax,ebp
    0x2396356: sete   cl
    0x2396359: mov    esi,0x3
    0x239635e: sub    esi,ecx
    0x2396360: test   rbx,rbx
    0x2396363: je     2396371
    0x2396365: mov    bl,0x1
    0x2396367: mov    rdi,r14
    0x239636a: call   1e0c670 <GameEffects::Requirements::ConstRequirement::SetState(GameEffects::RequirementState)@plt>
    0x239636f: jmp    2396373
    0x2396371: xor    ebx,ebx
    0x2396373: lea    rdi,[rsp+0x10]
    0x2396378: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x239637d: mov    eax,ebx
    0x239637f: add    rsp,0x30
    0x2396383: pop    rbx
    0x2396384: pop    r14
    0x2396386: pop    rbp
    0x2396387: ret
    0x2396388: jmp    239638a
    0x239638a: mov    rbx,rax
    0x239638d: lea    rdi,[rsp+0x10]
    0x2396392: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x2396397: mov    rdi,rbx
    0x239639a: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x23962e0";
}
#endif // XP2 scaffold
