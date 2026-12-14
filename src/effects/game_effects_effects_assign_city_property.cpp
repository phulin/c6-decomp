
#if 0 // XP2 scaffold
// GameEffects::Effects::AssignCityProperty
// XP2 pending 0x2433960
GameEffects::Effects::AssignCityProperty::~AssignCityProperty() {
    /* XP2 assembly
    0x2433960: push   rbx
    0x2433961: mov    rbx,rdi
    0x2433964: mov    rax,QWORD PTR [rip+0x16deec5]        # 3b12830 <vtable for GameEffects::Effects::AssignCityProperty+0xcd328>
    0x243396b: add    rax,0x10
    0x243396f: mov    QWORD PTR [rbx],rax
    0x2433972: lea    rdi,[rbx+0x28]
    0x2433976: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x243397b: lea    rdi,[rbx+0x10]
    0x243397f: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x2433984: mov    rdi,rbx
    0x2433987: pop    rbx
    0x2433988: jmp    1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    */
    throw "TODO: reconstruct 0x2433960";
}
// XP2 pending 0x2433990
GameEffects::Effects::AssignCityProperty::~AssignCityProperty() {
    /* XP2 assembly
    0x2433990: push   rbx
    0x2433991: mov    rbx,rdi
    0x2433994: call   1f0b3f0 <GameEffects::Effects::AssignCityProperty::~AssignCityProperty()@plt>
    0x2433999: mov    rdi,rbx
    0x243399c: pop    rbx
    0x243399d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2433990";
}
// XP2 pending 0x24cf150
GameEffects::Effects::AssignCityProperty::AssignCityProperty() {
    /* XP2 assembly
    0x24cf150: push   rbx
    0x24cf151: mov    rbx,rdi
    0x24cf154: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x24cf159: mov    rax,QWORD PTR [rip+0x16436d0]        # 3b12830 <vtable for GameEffects::Effects::AssignCityProperty+0xcd328>
    0x24cf160: add    rax,0x10
    0x24cf164: mov    QWORD PTR [rbx],rax
    0x24cf167: xorps  xmm0,xmm0
    0x24cf16a: movups XMMWORD PTR [rbx+0x30],xmm0
    0x24cf16e: movups XMMWORD PTR [rbx+0x20],xmm0
    0x24cf172: movups XMMWORD PTR [rbx+0x10],xmm0
    0x24cf176: pop    rbx
    0x24cf177: ret
    */
    throw "TODO: reconstruct 0x24cf150";
}
// XP2 pending 0x235cfa0
const char * GameEffects::Effects::AssignCityProperty::GetTypeName() {
    /* XP2 assembly
    0x235cfa0: lea    rax,[rip+0xab6715]        # 2e136bc <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x1c0c>
    0x235cfa7: ret
    */
    throw "TODO: reconstruct 0x235cfa0";
}
// XP2 pending 0x235cfb0
void GameEffects::Effects::AssignCityProperty::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x235cfb0: ret
    */
    throw "TODO: reconstruct 0x235cfb0";
}
// XP2 pending 0x235cfc0
bool GameEffects::Effects::AssignCityProperty::Initialize(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x235cfc0: push   r14
    0x235cfc2: push   rbx
    0x235cfc3: sub    rsp,0x78
    0x235cfc7: mov    r14,rdi
    0x235cfca: lea    rdi,[rsp+0x58]
    0x235cfcf: call   1eb32b0 <GameEffects::ArgumentProcessor::ArgumentProcessor(GameEffects::EffectParameters const&)@plt>
    0x235cfd4: lea    rsi,[rip+0xace4fa]        # 2e2b4d5 <typeinfo name for GameCore::AI::InfluenceMap::UpdateInfluenceMap()::$_2+0x315>
    0x235cfdb: lea    rdi,[rsp+0x48]
    0x235cfe0: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x235cfe5: mov    rdx,QWORD PTR [rsp+0x48]
    0x235cfea: mov    rcx,QWORD PTR [rsp+0x50]
    0x235cfef: lea    r8,[rip+0xa9fd5c]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x235cff6: lea    rdi,[rsp+0x10]
    0x235cffb: lea    rsi,[rsp+0x58]
    0x235d000: call   1e1f8d0 <GameEffects::ArgumentProcessor::GetStringValue(eastl::basic_string_view<char>, char const*) const@plt>
    0x235d005: lea    rbx,[r14+0x10]
    0x235d009: test   BYTE PTR [r14+0x10],0x1
    0x235d00e: jne    235d028
    0x235d010: lea    rdi,[rbx+0x1]
    0x235d014: mov    BYTE PTR [rsp+0xf],0x0
    0x235d019: lea    rsi,[rsp+0xf]
    0x235d01e: call   1ea91c0 <std::__1::char_traits<char>::assign(char&, char const&)@plt>
    0x235d023: mov    BYTE PTR [rbx],0x0
    0x235d026: jmp    235d043
    0x235d028: mov    rdi,QWORD PTR [r14+0x20]
    0x235d02c: mov    BYTE PTR [rsp+0xf],0x0
    0x235d031: lea    rsi,[rsp+0xf]
    0x235d036: call   1ea91c0 <std::__1::char_traits<char>::assign(char&, char const&)@plt>
    0x235d03b: mov    QWORD PTR [r14+0x18],0x0
    0x235d043: xor    esi,esi
    0x235d045: mov    rdi,rbx
    0x235d048: call   1f8f050 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::reserve(unsigned long)@plt>
    0x235d04d: mov    rax,QWORD PTR [rsp+0x20]
    0x235d052: mov    QWORD PTR [rbx+0x10],rax
    0x235d056: movaps xmm0,XMMWORD PTR [rsp+0x10]
    0x235d05b: movups XMMWORD PTR [rbx],xmm0
    0x235d05e: xorps  xmm0,xmm0
    0x235d061: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x235d066: mov    QWORD PTR [rsp+0x20],0x0
    0x235d06f: lea    rdi,[rsp+0x10]
    0x235d074: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x235d079: lea    rsi,[rip+0xaadebc]        # 2e0af3c <typeinfo name for GameCore::AI::GameCollectionAnalysis+0x19c>
    0x235d080: lea    rdi,[rsp+0x38]
    0x235d085: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x235d08a: mov    rdx,QWORD PTR [rsp+0x38]
    0x235d08f: mov    rcx,QWORD PTR [rsp+0x40]
    0x235d094: lea    r8,[rip+0xa9fcb7]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x235d09b: lea    rdi,[rsp+0x10]
    0x235d0a0: lea    rsi,[rsp+0x58]
    0x235d0a5: call   1e1f8d0 <GameEffects::ArgumentProcessor::GetStringValue(eastl::basic_string_view<char>, char const*) const@plt>
    0x235d0aa: lea    rbx,[r14+0x28]
    0x235d0ae: test   BYTE PTR [r14+0x28],0x1
    0x235d0b3: jne    235d0cd
    0x235d0b5: lea    rdi,[rbx+0x1]
    0x235d0b9: mov    BYTE PTR [rsp+0xf],0x0
    0x235d0be: lea    rsi,[rsp+0xf]
    0x235d0c3: call   1ea91c0 <std::__1::char_traits<char>::assign(char&, char const&)@plt>
    0x235d0c8: mov    BYTE PTR [rbx],0x0
    0x235d0cb: jmp    235d0e8
    0x235d0cd: mov    rdi,QWORD PTR [r14+0x38]
    0x235d0d1: mov    BYTE PTR [rsp+0xf],0x0
    0x235d0d6: lea    rsi,[rsp+0xf]
    0x235d0db: call   1ea91c0 <std::__1::char_traits<char>::assign(char&, char const&)@plt>
    0x235d0e0: mov    QWORD PTR [r14+0x30],0x0
    0x235d0e8: xor    esi,esi
    0x235d0ea: mov    rdi,rbx
    0x235d0ed: call   1f8f050 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::reserve(unsigned long)@plt>
    0x235d0f2: mov    rax,QWORD PTR [rsp+0x20]
    0x235d0f7: mov    QWORD PTR [rbx+0x10],rax
    0x235d0fb: movaps xmm0,XMMWORD PTR [rsp+0x10]
    0x235d100: movups XMMWORD PTR [rbx],xmm0
    0x235d103: xorps  xmm0,xmm0
    0x235d106: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x235d10b: mov    QWORD PTR [rsp+0x20],0x0
    0x235d114: lea    rdi,[rsp+0x10]
    0x235d119: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x235d11e: lea    rsi,[rip+0xb3d98a]        # 2e9aaaf <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x537f>
    0x235d125: lea    rdi,[rsp+0x28]
    0x235d12a: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x235d12f: mov    rdx,QWORD PTR [rsp+0x28]
    0x235d134: mov    rcx,QWORD PTR [rsp+0x30]
    0x235d139: lea    r8,[rip+0xa9fc12]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x235d140: lea    rdi,[rsp+0x10]
    0x235d145: lea    rsi,[rsp+0x58]
    0x235d14a: call   1e1f8d0 <GameEffects::ArgumentProcessor::GetStringValue(eastl::basic_string_view<char>, char const*) const@plt>
    0x235d14f: test   BYTE PTR [rsp+0x10],0x1
    0x235d154: je     235d15d
    0x235d156: mov    rdi,QWORD PTR [rsp+0x20]
    0x235d15b: jmp    235d162
    0x235d15d: lea    rdi,[rsp+0x11]
    0x235d162: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x235d167: mov    DWORD PTR [r14+0x8],eax
    0x235d16b: lea    rdi,[rsp+0x10]
    0x235d170: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x235d175: lea    rdi,[rsp+0x58]
    0x235d17a: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x235d17f: mov    al,0x1
    0x235d181: add    rsp,0x78
    0x235d185: pop    rbx
    0x235d186: pop    r14
    0x235d188: ret
    0x235d189: mov    rbx,rax
    0x235d18c: lea    rdi,[rsp+0x10]
    0x235d191: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x235d196: jmp    235d1af
    0x235d198: mov    rdi,rax
    0x235d19b: call   1fcd1f0 <__clang_call_terminate>
    0x235d1a0: mov    rdi,rax
    0x235d1a3: call   1fcd1f0 <__clang_call_terminate>
    0x235d1a8: jmp    235d1ac
    0x235d1aa: jmp    235d1ac
    0x235d1ac: mov    rbx,rax
    0x235d1af: lea    rdi,[rsp+0x58]
    0x235d1b4: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x235d1b9: mov    rdi,rbx
    0x235d1bc: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x235cfc0";
}
// XP2 pending 0x235d1d0
bool GameEffects::Effects::AssignCityProperty::Apply(GameEffects::CityReference object) {
    /* XP2 assembly
    0x235d1d0: push   r15
    0x235d1d2: push   r14
    0x235d1d4: push   rbx
    0x235d1d5: sub    rsp,0x10
    0x235d1d9: mov    r15,rdi
    0x235d1dc: mov    rdi,rsi
    0x235d1df: call   1f1c170 <GameCore::City::Instance::EditDynamicProperties()@plt>
    0x235d1e4: mov    r14,rax
    0x235d1e7: lea    rbx,[r15+0x10]
    0x235d1eb: mov    rdi,rbx
    0x235d1ee: call   1e0da00 <GameEffects::LexicalConversion::GetLexicalType(std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const&)@plt>
    0x235d1f3: cmp    eax,0x3
    0x235d1f6: je     235d25a
    0x235d1f8: cmp    eax,0x2
    0x235d1fb: je     235d22d
    0x235d1fd: cmp    eax,0x1
    0x235d200: jne    235d275
    0x235d202: mov    DWORD PTR [rsp+0xc],0x0
    0x235d20a: lea    rsi,[rsp+0xc]
    0x235d20f: mov    rdi,rbx
    0x235d212: call   1e99dc0 <GameEffects::LexicalConversion::Convert(std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const&, int&)@plt>
    0x235d217: mov    rax,QWORD PTR [r14]
    0x235d21a: mov    esi,DWORD PTR [r15+0x8]
    0x235d21e: mov    edx,DWORD PTR [rsp+0xc]
    0x235d222: mov    rdi,r14
    0x235d225: call   QWORD PTR [rax+0x90]
    0x235d22b: jmp    235d285
    0x235d22d: mov    DWORD PTR [rsp+0x8],0x0
    0x235d235: lea    rsi,[rsp+0x8]
    0x235d23a: mov    rdi,rbx
    0x235d23d: call   1f322c0 <GameEffects::LexicalConversion::Convert(std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const&, float&)@plt>
    0x235d242: mov    rax,QWORD PTR [r14]
    0x235d245: mov    esi,DWORD PTR [r15+0x8]
    0x235d249: movss  xmm0,DWORD PTR [rsp+0x8]
    0x235d24f: mov    rdi,r14
    0x235d252: call   QWORD PTR [rax+0xa0]
    0x235d258: jmp    235d285
    0x235d25a: mov    rax,QWORD PTR [r14]
    0x235d25d: mov    rax,QWORD PTR [rax+0xb8]
    0x235d264: mov    esi,DWORD PTR [r15+0x8]
    0x235d268: test   BYTE PTR [r15+0x10],0x1
    0x235d26d: jne    235d279
    0x235d26f: add    rbx,0x1
    0x235d273: jmp    235d27d
    0x235d275: xor    eax,eax
    0x235d277: jmp    235d287
    0x235d279: mov    rbx,QWORD PTR [r15+0x20]
    0x235d27d: mov    rdi,r14
    0x235d280: mov    rdx,rbx
    0x235d283: call   rax
    0x235d285: mov    al,0x1
    0x235d287: add    rsp,0x10
    0x235d28b: pop    rbx
    0x235d28c: pop    r14
    0x235d28e: pop    r15
    0x235d290: ret
    */
    throw "TODO: reconstruct 0x235d1d0";
}
// XP2 pending 0x235d2a0
bool GameEffects::Effects::AssignCityProperty::Remove(GameEffects::CityReference object) {
    /* XP2 assembly
    0x235d2a0: push   r15
    0x235d2a2: push   r14
    0x235d2a4: push   rbx
    0x235d2a5: sub    rsp,0x10
    0x235d2a9: mov    rbx,rdi
    0x235d2ac: mov    rdi,rsi
    0x235d2af: call   1f1c170 <GameCore::City::Instance::EditDynamicProperties()@plt>
    0x235d2b4: mov    r14,rax
    0x235d2b7: mov    al,BYTE PTR [rbx+0x28]
    0x235d2ba: test   al,0x1
    0x235d2bc: jne    235d312
    0x235d2be: shr    al,1
    0x235d2c0: movzx  eax,al
    0x235d2c3: test   rax,rax
    0x235d2c6: je     235d31b
    0x235d2c8: lea    r15,[rbx+0x28]
    0x235d2cc: lea    rdi,[rbx+0x10]
    0x235d2d0: call   1e0da00 <GameEffects::LexicalConversion::GetLexicalType(std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const&)@plt>
    0x235d2d5: cmp    eax,0x3
    0x235d2d8: je     235d358
    0x235d2da: cmp    eax,0x2
    0x235d2dd: je     235d32c
    0x235d2df: cmp    eax,0x1
    0x235d2e2: jne    235d371
    0x235d2e8: mov    DWORD PTR [rsp+0xc],0x0
    0x235d2f0: lea    rsi,[rsp+0xc]
    0x235d2f5: mov    rdi,r15
    0x235d2f8: call   1e99dc0 <GameEffects::LexicalConversion::Convert(std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const&, int&)@plt>
    0x235d2fd: mov    rax,QWORD PTR [r14]
    0x235d300: mov    esi,DWORD PTR [rbx+0x8]
    0x235d303: mov    edx,DWORD PTR [rsp+0xc]
    0x235d307: mov    rdi,r14
    0x235d30a: call   QWORD PTR [rax+0x90]
    0x235d310: jmp    235d381
    0x235d312: mov    rax,QWORD PTR [rbx+0x30]
    0x235d316: test   rax,rax
    0x235d319: jne    235d2c8
    0x235d31b: mov    rax,QWORD PTR [r14]
    0x235d31e: mov    esi,DWORD PTR [rbx+0x8]
    0x235d321: mov    rdi,r14
    0x235d324: call   QWORD PTR [rax+0x148]
    0x235d32a: jmp    235d381
    0x235d32c: mov    DWORD PTR [rsp+0x8],0x0
    0x235d334: lea    rsi,[rsp+0x8]
    0x235d339: mov    rdi,r15
    0x235d33c: call   1f322c0 <GameEffects::LexicalConversion::Convert(std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const&, float&)@plt>
    0x235d341: mov    rax,QWORD PTR [r14]
    0x235d344: mov    esi,DWORD PTR [rbx+0x8]
    0x235d347: movss  xmm0,DWORD PTR [rsp+0x8]
    0x235d34d: mov    rdi,r14
    0x235d350: call   QWORD PTR [rax+0xa0]
    0x235d356: jmp    235d381
    0x235d358: mov    rax,QWORD PTR [r14]
    0x235d35b: mov    rax,QWORD PTR [rax+0xb8]
    0x235d362: mov    esi,DWORD PTR [rbx+0x8]
    0x235d365: test   BYTE PTR [rbx+0x28],0x1
    0x235d369: jne    235d375
    0x235d36b: add    r15,0x1
    0x235d36f: jmp    235d379
    0x235d371: xor    eax,eax
    0x235d373: jmp    235d383
    0x235d375: mov    r15,QWORD PTR [rbx+0x38]
    0x235d379: mov    rdi,r14
    0x235d37c: mov    rdx,r15
    0x235d37f: call   rax
    0x235d381: mov    al,0x1
    0x235d383: add    rsp,0x10
    0x235d387: pop    rbx
    0x235d388: pop    r14
    0x235d38a: pop    r15
    0x235d38c: ret
    */
    throw "TODO: reconstruct 0x235d2a0";
}
#endif // XP2 scaffold
