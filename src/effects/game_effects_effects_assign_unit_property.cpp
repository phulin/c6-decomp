
#if 0 // XP2 scaffold
// GameEffects::Effects::AssignUnitProperty
// XP2 pending 0x2433aa0
GameEffects::Effects::AssignUnitProperty::~AssignUnitProperty() {
    /* XP2 assembly
    0x2433aa0: push   rbx
    0x2433aa1: mov    rbx,rdi
    0x2433aa4: mov    rax,QWORD PTR [rip+0x16d7065]        # 3b0ab10 <vtable for GameEffects::Effects::AssignUnitProperty+0xc5388>
    0x2433aab: add    rax,0x10
    0x2433aaf: mov    QWORD PTR [rbx],rax
    0x2433ab2: lea    rdi,[rbx+0x28]
    0x2433ab6: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x2433abb: lea    rdi,[rbx+0x10]
    0x2433abf: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x2433ac4: mov    rdi,rbx
    0x2433ac7: pop    rbx
    0x2433ac8: jmp    1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    */
    throw "TODO: reconstruct 0x2433aa0";
}
// XP2 pending 0x2433ad0
GameEffects::Effects::AssignUnitProperty::~AssignUnitProperty() {
    /* XP2 assembly
    0x2433ad0: push   rbx
    0x2433ad1: mov    rbx,rdi
    0x2433ad4: call   1eaa570 <GameEffects::Effects::AssignUnitProperty::~AssignUnitProperty()@plt>
    0x2433ad9: mov    rdi,rbx
    0x2433adc: pop    rbx
    0x2433add: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2433ad0";
}
// XP2 pending 0x24d0750
GameEffects::Effects::AssignUnitProperty::AssignUnitProperty() {
    /* XP2 assembly
    0x24d0750: push   rbx
    0x24d0751: mov    rbx,rdi
    0x24d0754: call   1e04b20 <GameEffects::Effects::UnitEffect::UnitEffect()@plt>
    0x24d0759: mov    rax,QWORD PTR [rip+0x163a3b0]        # 3b0ab10 <vtable for GameEffects::Effects::AssignUnitProperty+0xc5388>
    0x24d0760: add    rax,0x10
    0x24d0764: mov    QWORD PTR [rbx],rax
    0x24d0767: xorps  xmm0,xmm0
    0x24d076a: movups XMMWORD PTR [rbx+0x30],xmm0
    0x24d076e: movups XMMWORD PTR [rbx+0x20],xmm0
    0x24d0772: movups XMMWORD PTR [rbx+0x10],xmm0
    0x24d0776: pop    rbx
    0x24d0777: ret
    */
    throw "TODO: reconstruct 0x24d0750";
}
// XP2 pending 0x235df80
const char * GameEffects::Effects::AssignUnitProperty::GetTypeName() {
    /* XP2 assembly
    0x235df80: lea    rax,[rip+0xab57ab]        # 2e13732 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x1c82>
    0x235df87: ret
    */
    throw "TODO: reconstruct 0x235df80";
}
// XP2 pending 0x235df90
void GameEffects::Effects::AssignUnitProperty::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x235df90: ret
    */
    throw "TODO: reconstruct 0x235df90";
}
// XP2 pending 0x235dfa0
bool GameEffects::Effects::AssignUnitProperty::Initialize(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x235dfa0: push   r14
    0x235dfa2: push   rbx
    0x235dfa3: sub    rsp,0x78
    0x235dfa7: mov    r14,rdi
    0x235dfaa: lea    rdi,[rsp+0x58]
    0x235dfaf: call   1eb32b0 <GameEffects::ArgumentProcessor::ArgumentProcessor(GameEffects::EffectParameters const&)@plt>
    0x235dfb4: lea    rsi,[rip+0xacd51a]        # 2e2b4d5 <typeinfo name for GameCore::AI::InfluenceMap::UpdateInfluenceMap()::$_2+0x315>
    0x235dfbb: lea    rdi,[rsp+0x48]
    0x235dfc0: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x235dfc5: mov    rdx,QWORD PTR [rsp+0x48]
    0x235dfca: mov    rcx,QWORD PTR [rsp+0x50]
    0x235dfcf: lea    r8,[rip+0xa9ed7c]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x235dfd6: lea    rdi,[rsp+0x10]
    0x235dfdb: lea    rsi,[rsp+0x58]
    0x235dfe0: call   1e1f8d0 <GameEffects::ArgumentProcessor::GetStringValue(eastl::basic_string_view<char>, char const*) const@plt>
    0x235dfe5: lea    rbx,[r14+0x10]
    0x235dfe9: test   BYTE PTR [r14+0x10],0x1
    0x235dfee: jne    235e008
    0x235dff0: lea    rdi,[rbx+0x1]
    0x235dff4: mov    BYTE PTR [rsp+0xf],0x0
    0x235dff9: lea    rsi,[rsp+0xf]
    0x235dffe: call   1ea91c0 <std::__1::char_traits<char>::assign(char&, char const&)@plt>
    0x235e003: mov    BYTE PTR [rbx],0x0
    0x235e006: jmp    235e023
    0x235e008: mov    rdi,QWORD PTR [r14+0x20]
    0x235e00c: mov    BYTE PTR [rsp+0xf],0x0
    0x235e011: lea    rsi,[rsp+0xf]
    0x235e016: call   1ea91c0 <std::__1::char_traits<char>::assign(char&, char const&)@plt>
    0x235e01b: mov    QWORD PTR [r14+0x18],0x0
    0x235e023: xor    esi,esi
    0x235e025: mov    rdi,rbx
    0x235e028: call   1f8f050 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::reserve(unsigned long)@plt>
    0x235e02d: mov    rax,QWORD PTR [rsp+0x20]
    0x235e032: mov    QWORD PTR [rbx+0x10],rax
    0x235e036: movaps xmm0,XMMWORD PTR [rsp+0x10]
    0x235e03b: movups XMMWORD PTR [rbx],xmm0
    0x235e03e: xorps  xmm0,xmm0
    0x235e041: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x235e046: mov    QWORD PTR [rsp+0x20],0x0
    0x235e04f: lea    rdi,[rsp+0x10]
    0x235e054: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x235e059: lea    rsi,[rip+0xaacedc]        # 2e0af3c <typeinfo name for GameCore::AI::GameCollectionAnalysis+0x19c>
    0x235e060: lea    rdi,[rsp+0x38]
    0x235e065: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x235e06a: mov    rdx,QWORD PTR [rsp+0x38]
    0x235e06f: mov    rcx,QWORD PTR [rsp+0x40]
    0x235e074: lea    r8,[rip+0xa9ecd7]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x235e07b: lea    rdi,[rsp+0x10]
    0x235e080: lea    rsi,[rsp+0x58]
    0x235e085: call   1e1f8d0 <GameEffects::ArgumentProcessor::GetStringValue(eastl::basic_string_view<char>, char const*) const@plt>
    0x235e08a: lea    rbx,[r14+0x28]
    0x235e08e: test   BYTE PTR [r14+0x28],0x1
    0x235e093: jne    235e0ad
    0x235e095: lea    rdi,[rbx+0x1]
    0x235e099: mov    BYTE PTR [rsp+0xf],0x0
    0x235e09e: lea    rsi,[rsp+0xf]
    0x235e0a3: call   1ea91c0 <std::__1::char_traits<char>::assign(char&, char const&)@plt>
    0x235e0a8: mov    BYTE PTR [rbx],0x0
    0x235e0ab: jmp    235e0c8
    0x235e0ad: mov    rdi,QWORD PTR [r14+0x38]
    0x235e0b1: mov    BYTE PTR [rsp+0xf],0x0
    0x235e0b6: lea    rsi,[rsp+0xf]
    0x235e0bb: call   1ea91c0 <std::__1::char_traits<char>::assign(char&, char const&)@plt>
    0x235e0c0: mov    QWORD PTR [r14+0x30],0x0
    0x235e0c8: xor    esi,esi
    0x235e0ca: mov    rdi,rbx
    0x235e0cd: call   1f8f050 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::reserve(unsigned long)@plt>
    0x235e0d2: mov    rax,QWORD PTR [rsp+0x20]
    0x235e0d7: mov    QWORD PTR [rbx+0x10],rax
    0x235e0db: movaps xmm0,XMMWORD PTR [rsp+0x10]
    0x235e0e0: movups XMMWORD PTR [rbx],xmm0
    0x235e0e3: xorps  xmm0,xmm0
    0x235e0e6: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x235e0eb: mov    QWORD PTR [rsp+0x20],0x0
    0x235e0f4: lea    rdi,[rsp+0x10]
    0x235e0f9: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x235e0fe: lea    rsi,[rip+0xb3c9aa]        # 2e9aaaf <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x537f>
    0x235e105: lea    rdi,[rsp+0x28]
    0x235e10a: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x235e10f: mov    rdx,QWORD PTR [rsp+0x28]
    0x235e114: mov    rcx,QWORD PTR [rsp+0x30]
    0x235e119: lea    r8,[rip+0xa9ec32]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x235e120: lea    rdi,[rsp+0x10]
    0x235e125: lea    rsi,[rsp+0x58]
    0x235e12a: call   1e1f8d0 <GameEffects::ArgumentProcessor::GetStringValue(eastl::basic_string_view<char>, char const*) const@plt>
    0x235e12f: test   BYTE PTR [rsp+0x10],0x1
    0x235e134: je     235e13d
    0x235e136: mov    rdi,QWORD PTR [rsp+0x20]
    0x235e13b: jmp    235e142
    0x235e13d: lea    rdi,[rsp+0x11]
    0x235e142: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x235e147: mov    DWORD PTR [r14+0x8],eax
    0x235e14b: lea    rdi,[rsp+0x10]
    0x235e150: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x235e155: lea    rdi,[rsp+0x58]
    0x235e15a: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x235e15f: mov    al,0x1
    0x235e161: add    rsp,0x78
    0x235e165: pop    rbx
    0x235e166: pop    r14
    0x235e168: ret
    0x235e169: mov    rbx,rax
    0x235e16c: lea    rdi,[rsp+0x10]
    0x235e171: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x235e176: jmp    235e18f
    0x235e178: mov    rdi,rax
    0x235e17b: call   1fcd1f0 <__clang_call_terminate>
    0x235e180: mov    rdi,rax
    0x235e183: call   1fcd1f0 <__clang_call_terminate>
    0x235e188: jmp    235e18c
    0x235e18a: jmp    235e18c
    0x235e18c: mov    rbx,rax
    0x235e18f: lea    rdi,[rsp+0x58]
    0x235e194: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x235e199: mov    rdi,rbx
    0x235e19c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x235dfa0";
}
// XP2 pending 0x235e1b0
bool GameEffects::Effects::AssignUnitProperty::Apply(GameEffects::UnitReference object) {
    /* XP2 assembly
    0x235e1b0: push   r15
    0x235e1b2: push   r14
    0x235e1b4: push   rbx
    0x235e1b5: sub    rsp,0x10
    0x235e1b9: mov    r15,rdi
    0x235e1bc: mov    rdi,rsi
    0x235e1bf: call   1ed45b0 <GameCore::Unit::Instance::EditDynamicProperties()@plt>
    0x235e1c4: mov    r14,rax
    0x235e1c7: lea    rbx,[r15+0x10]
    0x235e1cb: mov    rdi,rbx
    0x235e1ce: call   1e0da00 <GameEffects::LexicalConversion::GetLexicalType(std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const&)@plt>
    0x235e1d3: cmp    eax,0x3
    0x235e1d6: je     235e23a
    0x235e1d8: cmp    eax,0x2
    0x235e1db: je     235e20d
    0x235e1dd: cmp    eax,0x1
    0x235e1e0: jne    235e255
    0x235e1e2: mov    DWORD PTR [rsp+0xc],0x0
    0x235e1ea: lea    rsi,[rsp+0xc]
    0x235e1ef: mov    rdi,rbx
    0x235e1f2: call   1e99dc0 <GameEffects::LexicalConversion::Convert(std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const&, int&)@plt>
    0x235e1f7: mov    rax,QWORD PTR [r14]
    0x235e1fa: mov    esi,DWORD PTR [r15+0x8]
    0x235e1fe: mov    edx,DWORD PTR [rsp+0xc]
    0x235e202: mov    rdi,r14
    0x235e205: call   QWORD PTR [rax+0x90]
    0x235e20b: jmp    235e265
    0x235e20d: mov    DWORD PTR [rsp+0x8],0x0
    0x235e215: lea    rsi,[rsp+0x8]
    0x235e21a: mov    rdi,rbx
    0x235e21d: call   1f322c0 <GameEffects::LexicalConversion::Convert(std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const&, float&)@plt>
    0x235e222: mov    rax,QWORD PTR [r14]
    0x235e225: mov    esi,DWORD PTR [r15+0x8]
    0x235e229: movss  xmm0,DWORD PTR [rsp+0x8]
    0x235e22f: mov    rdi,r14
    0x235e232: call   QWORD PTR [rax+0xa0]
    0x235e238: jmp    235e265
    0x235e23a: mov    rax,QWORD PTR [r14]
    0x235e23d: mov    rax,QWORD PTR [rax+0xb8]
    0x235e244: mov    esi,DWORD PTR [r15+0x8]
    0x235e248: test   BYTE PTR [r15+0x10],0x1
    0x235e24d: jne    235e259
    0x235e24f: add    rbx,0x1
    0x235e253: jmp    235e25d
    0x235e255: xor    eax,eax
    0x235e257: jmp    235e267
    0x235e259: mov    rbx,QWORD PTR [r15+0x20]
    0x235e25d: mov    rdi,r14
    0x235e260: mov    rdx,rbx
    0x235e263: call   rax
    0x235e265: mov    al,0x1
    0x235e267: add    rsp,0x10
    0x235e26b: pop    rbx
    0x235e26c: pop    r14
    0x235e26e: pop    r15
    0x235e270: ret
    */
    throw "TODO: reconstruct 0x235e1b0";
}
// XP2 pending 0x235e280
bool GameEffects::Effects::AssignUnitProperty::Remove(GameEffects::UnitReference object) {
    /* XP2 assembly
    0x235e280: push   r15
    0x235e282: push   r14
    0x235e284: push   rbx
    0x235e285: sub    rsp,0x10
    0x235e289: mov    rbx,rdi
    0x235e28c: mov    rdi,rsi
    0x235e28f: call   1ed45b0 <GameCore::Unit::Instance::EditDynamicProperties()@plt>
    0x235e294: mov    r14,rax
    0x235e297: mov    al,BYTE PTR [rbx+0x28]
    0x235e29a: test   al,0x1
    0x235e29c: jne    235e2f2
    0x235e29e: shr    al,1
    0x235e2a0: movzx  eax,al
    0x235e2a3: test   rax,rax
    0x235e2a6: je     235e2fb
    0x235e2a8: lea    r15,[rbx+0x28]
    0x235e2ac: lea    rdi,[rbx+0x10]
    0x235e2b0: call   1e0da00 <GameEffects::LexicalConversion::GetLexicalType(std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const&)@plt>
    0x235e2b5: cmp    eax,0x3
    0x235e2b8: je     235e338
    0x235e2ba: cmp    eax,0x2
    0x235e2bd: je     235e30c
    0x235e2bf: cmp    eax,0x1
    0x235e2c2: jne    235e351
    0x235e2c8: mov    DWORD PTR [rsp+0xc],0x0
    0x235e2d0: lea    rsi,[rsp+0xc]
    0x235e2d5: mov    rdi,r15
    0x235e2d8: call   1e99dc0 <GameEffects::LexicalConversion::Convert(std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const&, int&)@plt>
    0x235e2dd: mov    rax,QWORD PTR [r14]
    0x235e2e0: mov    esi,DWORD PTR [rbx+0x8]
    0x235e2e3: mov    edx,DWORD PTR [rsp+0xc]
    0x235e2e7: mov    rdi,r14
    0x235e2ea: call   QWORD PTR [rax+0x90]
    0x235e2f0: jmp    235e361
    0x235e2f2: mov    rax,QWORD PTR [rbx+0x30]
    0x235e2f6: test   rax,rax
    0x235e2f9: jne    235e2a8
    0x235e2fb: mov    rax,QWORD PTR [r14]
    0x235e2fe: mov    esi,DWORD PTR [rbx+0x8]
    0x235e301: mov    rdi,r14
    0x235e304: call   QWORD PTR [rax+0x148]
    0x235e30a: jmp    235e361
    0x235e30c: mov    DWORD PTR [rsp+0x8],0x0
    0x235e314: lea    rsi,[rsp+0x8]
    0x235e319: mov    rdi,r15
    0x235e31c: call   1f322c0 <GameEffects::LexicalConversion::Convert(std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const&, float&)@plt>
    0x235e321: mov    rax,QWORD PTR [r14]
    0x235e324: mov    esi,DWORD PTR [rbx+0x8]
    0x235e327: movss  xmm0,DWORD PTR [rsp+0x8]
    0x235e32d: mov    rdi,r14
    0x235e330: call   QWORD PTR [rax+0xa0]
    0x235e336: jmp    235e361
    0x235e338: mov    rax,QWORD PTR [r14]
    0x235e33b: mov    rax,QWORD PTR [rax+0xb8]
    0x235e342: mov    esi,DWORD PTR [rbx+0x8]
    0x235e345: test   BYTE PTR [rbx+0x28],0x1
    0x235e349: jne    235e355
    0x235e34b: add    r15,0x1
    0x235e34f: jmp    235e359
    0x235e351: xor    eax,eax
    0x235e353: jmp    235e363
    0x235e355: mov    r15,QWORD PTR [rbx+0x38]
    0x235e359: mov    rdi,r14
    0x235e35c: mov    rdx,r15
    0x235e35f: call   rax
    0x235e361: mov    al,0x1
    0x235e363: add    rsp,0x10
    0x235e367: pop    rbx
    0x235e368: pop    r14
    0x235e36a: pop    r15
    0x235e36c: ret
    */
    throw "TODO: reconstruct 0x235e280";
}
#endif // XP2 scaffold
