
#if 0 // XP2 scaffold
// GameEffects::Effects::AssignGameProperty
// XP2 pending 0x2433a00
GameEffects::Effects::AssignGameProperty::~AssignGameProperty() {
    /* XP2 assembly
    0x2433a00: push   rbx
    0x2433a01: mov    rbx,rdi
    0x2433a04: mov    rax,QWORD PTR [rip+0x16d6c95]        # 3b0a6a0 <vtable for GameEffects::Effects::AssignGameProperty+0xc5058>
    0x2433a0b: add    rax,0x10
    0x2433a0f: mov    QWORD PTR [rbx],rax
    0x2433a12: lea    rdi,[rbx+0x28]
    0x2433a16: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x2433a1b: lea    rdi,[rbx+0x10]
    0x2433a1f: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x2433a24: mov    rdi,rbx
    0x2433a27: pop    rbx
    0x2433a28: jmp    1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    */
    throw "TODO: reconstruct 0x2433a00";
}
// XP2 pending 0x2433a30
GameEffects::Effects::AssignGameProperty::~AssignGameProperty() {
    /* XP2 assembly
    0x2433a30: push   rbx
    0x2433a31: mov    rbx,rdi
    0x2433a34: call   1ec2010 <GameEffects::Effects::AssignGameProperty::~AssignGameProperty()@plt>
    0x2433a39: mov    rdi,rbx
    0x2433a3c: pop    rbx
    0x2433a3d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2433a30";
}
// XP2 pending 0x24cfc50
GameEffects::Effects::AssignGameProperty::AssignGameProperty() {
    /* XP2 assembly
    0x24cfc50: push   rbx
    0x24cfc51: mov    rbx,rdi
    0x24cfc54: call   1e18760 <GameEffects::Effects::GameEffect::GameEffect()@plt>
    0x24cfc59: mov    rax,QWORD PTR [rip+0x163aa40]        # 3b0a6a0 <vtable for GameEffects::Effects::AssignGameProperty+0xc5058>
    0x24cfc60: add    rax,0x10
    0x24cfc64: mov    QWORD PTR [rbx],rax
    0x24cfc67: xorps  xmm0,xmm0
    0x24cfc6a: movups XMMWORD PTR [rbx+0x30],xmm0
    0x24cfc6e: movups XMMWORD PTR [rbx+0x20],xmm0
    0x24cfc72: movups XMMWORD PTR [rbx+0x10],xmm0
    0x24cfc76: pop    rbx
    0x24cfc77: ret
    */
    throw "TODO: reconstruct 0x24cfc50";
}
// XP2 pending 0x235d780
const char * GameEffects::Effects::AssignGameProperty::GetTypeName() {
    /* XP2 assembly
    0x235d780: lea    rax,[rip+0xab5f71]        # 2e136f8 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x1c48>
    0x235d787: ret
    */
    throw "TODO: reconstruct 0x235d780";
}
// XP2 pending 0x235d790
void GameEffects::Effects::AssignGameProperty::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x235d790: ret
    */
    throw "TODO: reconstruct 0x235d790";
}
// XP2 pending 0x235d7a0
bool GameEffects::Effects::AssignGameProperty::Initialize(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x235d7a0: push   r14
    0x235d7a2: push   rbx
    0x235d7a3: sub    rsp,0x78
    0x235d7a7: mov    r14,rdi
    0x235d7aa: lea    rdi,[rsp+0x58]
    0x235d7af: call   1eb32b0 <GameEffects::ArgumentProcessor::ArgumentProcessor(GameEffects::EffectParameters const&)@plt>
    0x235d7b4: lea    rsi,[rip+0xacdd1a]        # 2e2b4d5 <typeinfo name for GameCore::AI::InfluenceMap::UpdateInfluenceMap()::$_2+0x315>
    0x235d7bb: lea    rdi,[rsp+0x48]
    0x235d7c0: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x235d7c5: mov    rdx,QWORD PTR [rsp+0x48]
    0x235d7ca: mov    rcx,QWORD PTR [rsp+0x50]
    0x235d7cf: lea    r8,[rip+0xa9f57c]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x235d7d6: lea    rdi,[rsp+0x10]
    0x235d7db: lea    rsi,[rsp+0x58]
    0x235d7e0: call   1e1f8d0 <GameEffects::ArgumentProcessor::GetStringValue(eastl::basic_string_view<char>, char const*) const@plt>
    0x235d7e5: lea    rbx,[r14+0x10]
    0x235d7e9: test   BYTE PTR [r14+0x10],0x1
    0x235d7ee: jne    235d808
    0x235d7f0: lea    rdi,[rbx+0x1]
    0x235d7f4: mov    BYTE PTR [rsp+0xf],0x0
    0x235d7f9: lea    rsi,[rsp+0xf]
    0x235d7fe: call   1ea91c0 <std::__1::char_traits<char>::assign(char&, char const&)@plt>
    0x235d803: mov    BYTE PTR [rbx],0x0
    0x235d806: jmp    235d823
    0x235d808: mov    rdi,QWORD PTR [r14+0x20]
    0x235d80c: mov    BYTE PTR [rsp+0xf],0x0
    0x235d811: lea    rsi,[rsp+0xf]
    0x235d816: call   1ea91c0 <std::__1::char_traits<char>::assign(char&, char const&)@plt>
    0x235d81b: mov    QWORD PTR [r14+0x18],0x0
    0x235d823: xor    esi,esi
    0x235d825: mov    rdi,rbx
    0x235d828: call   1f8f050 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::reserve(unsigned long)@plt>
    0x235d82d: mov    rax,QWORD PTR [rsp+0x20]
    0x235d832: mov    QWORD PTR [rbx+0x10],rax
    0x235d836: movaps xmm0,XMMWORD PTR [rsp+0x10]
    0x235d83b: movups XMMWORD PTR [rbx],xmm0
    0x235d83e: xorps  xmm0,xmm0
    0x235d841: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x235d846: mov    QWORD PTR [rsp+0x20],0x0
    0x235d84f: lea    rdi,[rsp+0x10]
    0x235d854: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x235d859: lea    rsi,[rip+0xaad6dc]        # 2e0af3c <typeinfo name for GameCore::AI::GameCollectionAnalysis+0x19c>
    0x235d860: lea    rdi,[rsp+0x38]
    0x235d865: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x235d86a: mov    rdx,QWORD PTR [rsp+0x38]
    0x235d86f: mov    rcx,QWORD PTR [rsp+0x40]
    0x235d874: lea    r8,[rip+0xa9f4d7]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x235d87b: lea    rdi,[rsp+0x10]
    0x235d880: lea    rsi,[rsp+0x58]
    0x235d885: call   1e1f8d0 <GameEffects::ArgumentProcessor::GetStringValue(eastl::basic_string_view<char>, char const*) const@plt>
    0x235d88a: lea    rbx,[r14+0x28]
    0x235d88e: test   BYTE PTR [r14+0x28],0x1
    0x235d893: jne    235d8ad
    0x235d895: lea    rdi,[rbx+0x1]
    0x235d899: mov    BYTE PTR [rsp+0xf],0x0
    0x235d89e: lea    rsi,[rsp+0xf]
    0x235d8a3: call   1ea91c0 <std::__1::char_traits<char>::assign(char&, char const&)@plt>
    0x235d8a8: mov    BYTE PTR [rbx],0x0
    0x235d8ab: jmp    235d8c8
    0x235d8ad: mov    rdi,QWORD PTR [r14+0x38]
    0x235d8b1: mov    BYTE PTR [rsp+0xf],0x0
    0x235d8b6: lea    rsi,[rsp+0xf]
    0x235d8bb: call   1ea91c0 <std::__1::char_traits<char>::assign(char&, char const&)@plt>
    0x235d8c0: mov    QWORD PTR [r14+0x30],0x0
    0x235d8c8: xor    esi,esi
    0x235d8ca: mov    rdi,rbx
    0x235d8cd: call   1f8f050 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::reserve(unsigned long)@plt>
    0x235d8d2: mov    rax,QWORD PTR [rsp+0x20]
    0x235d8d7: mov    QWORD PTR [rbx+0x10],rax
    0x235d8db: movaps xmm0,XMMWORD PTR [rsp+0x10]
    0x235d8e0: movups XMMWORD PTR [rbx],xmm0
    0x235d8e3: xorps  xmm0,xmm0
    0x235d8e6: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x235d8eb: mov    QWORD PTR [rsp+0x20],0x0
    0x235d8f4: lea    rdi,[rsp+0x10]
    0x235d8f9: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x235d8fe: lea    rsi,[rip+0xb3d1aa]        # 2e9aaaf <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x537f>
    0x235d905: lea    rdi,[rsp+0x28]
    0x235d90a: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x235d90f: mov    rdx,QWORD PTR [rsp+0x28]
    0x235d914: mov    rcx,QWORD PTR [rsp+0x30]
    0x235d919: lea    r8,[rip+0xa9f432]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x235d920: lea    rdi,[rsp+0x10]
    0x235d925: lea    rsi,[rsp+0x58]
    0x235d92a: call   1e1f8d0 <GameEffects::ArgumentProcessor::GetStringValue(eastl::basic_string_view<char>, char const*) const@plt>
    0x235d92f: test   BYTE PTR [rsp+0x10],0x1
    0x235d934: je     235d93d
    0x235d936: mov    rdi,QWORD PTR [rsp+0x20]
    0x235d93b: jmp    235d942
    0x235d93d: lea    rdi,[rsp+0x11]
    0x235d942: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x235d947: mov    DWORD PTR [r14+0x8],eax
    0x235d94b: lea    rdi,[rsp+0x10]
    0x235d950: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x235d955: lea    rdi,[rsp+0x58]
    0x235d95a: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x235d95f: mov    al,0x1
    0x235d961: add    rsp,0x78
    0x235d965: pop    rbx
    0x235d966: pop    r14
    0x235d968: ret
    0x235d969: mov    rbx,rax
    0x235d96c: lea    rdi,[rsp+0x10]
    0x235d971: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x235d976: jmp    235d98f
    0x235d978: mov    rdi,rax
    0x235d97b: call   1fcd1f0 <__clang_call_terminate>
    0x235d980: mov    rdi,rax
    0x235d983: call   1fcd1f0 <__clang_call_terminate>
    0x235d988: jmp    235d98c
    0x235d98a: jmp    235d98c
    0x235d98c: mov    rbx,rax
    0x235d98f: lea    rdi,[rsp+0x58]
    0x235d994: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x235d999: mov    rdi,rbx
    0x235d99c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x235d7a0";
}
// XP2 pending 0x235d9b0
bool GameEffects::Effects::AssignGameProperty::Apply(GameEffects::GameReference object) {
    /* XP2 assembly
    0x235d9b0: push   r15
    0x235d9b2: push   r14
    0x235d9b4: push   rbx
    0x235d9b5: sub    rsp,0x10
    0x235d9b9: mov    r15,rdi
    0x235d9bc: mov    rdi,rsi
    0x235d9bf: call   1f21da0 <GameCore::Game::Instance::EditDynamicProperties()@plt>
    0x235d9c4: mov    r14,rax
    0x235d9c7: lea    rbx,[r15+0x10]
    0x235d9cb: mov    rdi,rbx
    0x235d9ce: call   1e0da00 <GameEffects::LexicalConversion::GetLexicalType(std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const&)@plt>
    0x235d9d3: cmp    eax,0x3
    0x235d9d6: je     235da3a
    0x235d9d8: cmp    eax,0x2
    0x235d9db: je     235da0d
    0x235d9dd: cmp    eax,0x1
    0x235d9e0: jne    235da55
    0x235d9e2: mov    DWORD PTR [rsp+0xc],0x0
    0x235d9ea: lea    rsi,[rsp+0xc]
    0x235d9ef: mov    rdi,rbx
    0x235d9f2: call   1e99dc0 <GameEffects::LexicalConversion::Convert(std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const&, int&)@plt>
    0x235d9f7: mov    rax,QWORD PTR [r14]
    0x235d9fa: mov    esi,DWORD PTR [r15+0x8]
    0x235d9fe: mov    edx,DWORD PTR [rsp+0xc]
    0x235da02: mov    rdi,r14
    0x235da05: call   QWORD PTR [rax+0x90]
    0x235da0b: jmp    235da65
    0x235da0d: mov    DWORD PTR [rsp+0x8],0x0
    0x235da15: lea    rsi,[rsp+0x8]
    0x235da1a: mov    rdi,rbx
    0x235da1d: call   1f322c0 <GameEffects::LexicalConversion::Convert(std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const&, float&)@plt>
    0x235da22: mov    rax,QWORD PTR [r14]
    0x235da25: mov    esi,DWORD PTR [r15+0x8]
    0x235da29: movss  xmm0,DWORD PTR [rsp+0x8]
    0x235da2f: mov    rdi,r14
    0x235da32: call   QWORD PTR [rax+0xa0]
    0x235da38: jmp    235da65
    0x235da3a: mov    rax,QWORD PTR [r14]
    0x235da3d: mov    rax,QWORD PTR [rax+0xb8]
    0x235da44: mov    esi,DWORD PTR [r15+0x8]
    0x235da48: test   BYTE PTR [r15+0x10],0x1
    0x235da4d: jne    235da59
    0x235da4f: add    rbx,0x1
    0x235da53: jmp    235da5d
    0x235da55: xor    eax,eax
    0x235da57: jmp    235da67
    0x235da59: mov    rbx,QWORD PTR [r15+0x20]
    0x235da5d: mov    rdi,r14
    0x235da60: mov    rdx,rbx
    0x235da63: call   rax
    0x235da65: mov    al,0x1
    0x235da67: add    rsp,0x10
    0x235da6b: pop    rbx
    0x235da6c: pop    r14
    0x235da6e: pop    r15
    0x235da70: ret
    */
    throw "TODO: reconstruct 0x235d9b0";
}
// XP2 pending 0x235da80
bool GameEffects::Effects::AssignGameProperty::Remove(GameEffects::GameReference object) {
    /* XP2 assembly
    0x235da80: push   r15
    0x235da82: push   r14
    0x235da84: push   rbx
    0x235da85: sub    rsp,0x10
    0x235da89: mov    rbx,rdi
    0x235da8c: mov    rdi,rsi
    0x235da8f: call   1f21da0 <GameCore::Game::Instance::EditDynamicProperties()@plt>
    0x235da94: mov    r14,rax
    0x235da97: mov    al,BYTE PTR [rbx+0x28]
    0x235da9a: test   al,0x1
    0x235da9c: jne    235daf2
    0x235da9e: shr    al,1
    0x235daa0: movzx  eax,al
    0x235daa3: test   rax,rax
    0x235daa6: je     235dafb
    0x235daa8: lea    r15,[rbx+0x28]
    0x235daac: lea    rdi,[rbx+0x10]
    0x235dab0: call   1e0da00 <GameEffects::LexicalConversion::GetLexicalType(std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const&)@plt>
    0x235dab5: cmp    eax,0x3
    0x235dab8: je     235db38
    0x235daba: cmp    eax,0x2
    0x235dabd: je     235db0c
    0x235dabf: cmp    eax,0x1
    0x235dac2: jne    235db51
    0x235dac8: mov    DWORD PTR [rsp+0xc],0x0
    0x235dad0: lea    rsi,[rsp+0xc]
    0x235dad5: mov    rdi,r15
    0x235dad8: call   1e99dc0 <GameEffects::LexicalConversion::Convert(std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const&, int&)@plt>
    0x235dadd: mov    rax,QWORD PTR [r14]
    0x235dae0: mov    esi,DWORD PTR [rbx+0x8]
    0x235dae3: mov    edx,DWORD PTR [rsp+0xc]
    0x235dae7: mov    rdi,r14
    0x235daea: call   QWORD PTR [rax+0x90]
    0x235daf0: jmp    235db61
    0x235daf2: mov    rax,QWORD PTR [rbx+0x30]
    0x235daf6: test   rax,rax
    0x235daf9: jne    235daa8
    0x235dafb: mov    rax,QWORD PTR [r14]
    0x235dafe: mov    esi,DWORD PTR [rbx+0x8]
    0x235db01: mov    rdi,r14
    0x235db04: call   QWORD PTR [rax+0x148]
    0x235db0a: jmp    235db61
    0x235db0c: mov    DWORD PTR [rsp+0x8],0x0
    0x235db14: lea    rsi,[rsp+0x8]
    0x235db19: mov    rdi,r15
    0x235db1c: call   1f322c0 <GameEffects::LexicalConversion::Convert(std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const&, float&)@plt>
    0x235db21: mov    rax,QWORD PTR [r14]
    0x235db24: mov    esi,DWORD PTR [rbx+0x8]
    0x235db27: movss  xmm0,DWORD PTR [rsp+0x8]
    0x235db2d: mov    rdi,r14
    0x235db30: call   QWORD PTR [rax+0xa0]
    0x235db36: jmp    235db61
    0x235db38: mov    rax,QWORD PTR [r14]
    0x235db3b: mov    rax,QWORD PTR [rax+0xb8]
    0x235db42: mov    esi,DWORD PTR [rbx+0x8]
    0x235db45: test   BYTE PTR [rbx+0x28],0x1
    0x235db49: jne    235db55
    0x235db4b: add    r15,0x1
    0x235db4f: jmp    235db59
    0x235db51: xor    eax,eax
    0x235db53: jmp    235db63
    0x235db55: mov    r15,QWORD PTR [rbx+0x38]
    0x235db59: mov    rdi,r14
    0x235db5c: mov    rdx,r15
    0x235db5f: call   rax
    0x235db61: mov    al,0x1
    0x235db63: add    rsp,0x10
    0x235db67: pop    rbx
    0x235db68: pop    r14
    0x235db6a: pop    r15
    0x235db6c: ret
    */
    throw "TODO: reconstruct 0x235da80";
}
#endif // XP2 scaffold
