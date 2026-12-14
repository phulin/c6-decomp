
#if 0 // XP2 scaffold
// GameEffects::Requirements::UnitFormationClassMatches
// XP2 pending 0x2435670
GameEffects::Requirements::UnitFormationClassMatches::~UnitFormationClassMatches() {
    /* XP2 assembly
    0x2435670: push   rbx
    0x2435671: mov    rbx,rdi
    0x2435674: call   1f6a070 <GameEffects::Requirements::ConstRequirement::~ConstRequirement()@plt>
    0x2435679: mov    rdi,rbx
    0x243567c: pop    rbx
    0x243567d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2435670";
}
// XP2 pending 0x2559420
GameEffects::Requirements::UnitFormationClassMatches::UnitFormationClassMatches() {
    /* XP2 assembly
    0x2559420: push   rbx
    0x2559421: mov    rbx,rdi
    0x2559424: call   1e49240 <GameEffects::Requirements::ConstRequirement::ConstRequirement()@plt>
    0x2559429: mov    rax,QWORD PTR [rip+0x15b44c0]        # 3b0d8f0 <vtable for GameEffects::Requirements::UnitFormationClassMatches+0xbe8f8>
    0x2559430: add    rax,0x10
    0x2559434: mov    QWORD PTR [rbx],rax
    0x2559437: pop    rbx
    0x2559438: ret
    */
    throw "TODO: reconstruct 0x2559420";
}
// XP2 pending 0x2396b20
const char * GameEffects::Requirements::UnitFormationClassMatches::GetTypeName() {
    /* XP2 assembly
    0x2396b20: lea    rax,[rip+0xb06bd2]        # 2e9d6f9 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x7fc9>
    0x2396b27: ret
    */
    throw "TODO: reconstruct 0x2396b20";
}
// XP2 pending 0x2396b30
void GameEffects::Requirements::UnitFormationClassMatches::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2396b30: ret
    */
    throw "TODO: reconstruct 0x2396b30";
}
// XP2 pending 0x2396b40
bool GameEffects::Requirements::UnitFormationClassMatches::OnInitialize(const GameEffects::RequirementParameters & parameters) {
    /* XP2 assembly
    0x2396b40: push   rbp
    0x2396b41: push   r15
    0x2396b43: push   r14
    0x2396b45: push   r12
    0x2396b47: push   rbx
    0x2396b48: sub    rsp,0x50
    0x2396b4c: mov    r15,rdi
    0x2396b4f: lea    rdi,[rsp+0x30]
    0x2396b54: call   1e2fde0 <GameEffects::ArgumentProcessor::ArgumentProcessor(GameEffects::RequirementParameters const&)@plt>
    0x2396b59: lea    rsi,[rip+0xb06bc2]        # 2e9d722 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x7ff2>
    0x2396b60: lea    rdi,[rsp+0x20]
    0x2396b65: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x2396b6a: mov    rdx,QWORD PTR [rsp+0x20]
    0x2396b6f: mov    rcx,QWORD PTR [rsp+0x28]
    0x2396b74: lea    r8,[rip+0xa661d7]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x2396b7b: lea    rdi,[rsp+0x8]
    0x2396b80: lea    rsi,[rsp+0x30]
    0x2396b85: call   1e1f8d0 <GameEffects::ArgumentProcessor::GetStringValue(eastl::basic_string_view<char>, char const*) const@plt>
    0x2396b8a: mov    rdi,r15
    0x2396b8d: call   1effa70 <GameEffects::Requirements::ConstRequirement::GetSubject() const@plt>
    0x2396b92: mov    rdi,QWORD PTR [rax]
    0x2396b95: call   1e5e290 <GameEffects::IUnitInterface* GameEffects::IModifierObject::QueryInterface<GameEffects::IUnitInterface>()@plt>
    0x2396b9a: mov    r12d,0x3
    0x2396ba0: test   rax,rax
    0x2396ba3: je     2396c36
    0x2396ba9: mov    rcx,QWORD PTR [rax]
    0x2396bac: mov    rdi,rax
    0x2396baf: call   QWORD PTR [rcx+0x8]
    0x2396bb2: mov    rbx,rax
    0x2396bb5: test   rbx,rbx
    0x2396bb8: je     2396c36
    0x2396bba: call   1e12df0 <GameCore::Definitions::GetUnitDefinitions()@plt>
    0x2396bbf: mov    rbp,rax
    0x2396bc2: mov    rdi,rbx
    0x2396bc5: call   1e0fc50 <GameCore::Unit::IInstance::GetType() const@plt>
    0x2396bca: mov    rdi,rbp
    0x2396bcd: mov    esi,eax
    0x2396bcf: call   1f905f0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::At(unsigned int) const@plt>
    0x2396bd4: test   rax,rax
    0x2396bd7: je     2396c36
    0x2396bd9: mov    rdi,rax
    0x2396bdc: call   1f84d70 <GameCore::Definition::Unit::GetFormationClass() const@plt>
    0x2396be1: mov    r14,rax
    0x2396be4: test   r14,r14
    0x2396be7: je     2396c36
    0x2396be9: mov    rdi,r14
    0x2396bec: call   1efa060 <std::__1::char_traits<char>::length(char const*)@plt>
    0x2396bf1: mov    cl,BYTE PTR [rsp+0x8]
    0x2396bf5: test   cl,0x1
    0x2396bf8: je     2396c06
    0x2396bfa: mov    rcx,QWORD PTR [rsp+0x10]
    0x2396bff: cmp    rax,rcx
    0x2396c02: je     2396c10
    0x2396c04: jmp    2396c36
    0x2396c06: shr    cl,1
    0x2396c08: movzx  ecx,cl
    0x2396c0b: cmp    rax,rcx
    0x2396c0e: jne    2396c36
    0x2396c10: lea    rdi,[rsp+0x8]
    0x2396c15: xor    esi,esi
    0x2396c17: mov    rdx,0xffffffffffffffff
    0x2396c1e: mov    rcx,r14
    0x2396c21: mov    r8,rax
    0x2396c24: call   1e2d070 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::compare(unsigned long, unsigned long, char const*, unsigned long) const@plt>
    0x2396c29: cmp    eax,0x1
    0x2396c2c: mov    r12d,0x3
    0x2396c32: sbb    r12d,0x0
    0x2396c36: mov    rdi,r15
    0x2396c39: mov    esi,r12d
    0x2396c3c: call   1e0c670 <GameEffects::Requirements::ConstRequirement::SetState(GameEffects::RequirementState)@plt>
    0x2396c41: lea    rdi,[rsp+0x8]
    0x2396c46: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x2396c4b: lea    rdi,[rsp+0x30]
    0x2396c50: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x2396c55: mov    al,0x1
    0x2396c57: add    rsp,0x50
    0x2396c5b: pop    rbx
    0x2396c5c: pop    r12
    0x2396c5e: pop    r14
    0x2396c60: pop    r15
    0x2396c62: pop    rbp
    0x2396c63: ret
    0x2396c64: mov    rdi,rax
    0x2396c67: call   1fcd1f0 <__clang_call_terminate>
    0x2396c6c: jmp    2396c74
    0x2396c6e: jmp    2396c74
    0x2396c70: jmp    2396c74
    0x2396c72: jmp    2396c74
    0x2396c74: mov    rbx,rax
    0x2396c77: lea    rdi,[rsp+0x8]
    0x2396c7c: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x2396c81: jmp    2396c86
    0x2396c83: mov    rbx,rax
    0x2396c86: lea    rdi,[rsp+0x30]
    0x2396c8b: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x2396c90: mov    rdi,rbx
    0x2396c93: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2396b40";
}
#endif // XP2 scaffold
