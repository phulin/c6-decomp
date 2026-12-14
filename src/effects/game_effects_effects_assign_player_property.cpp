
#if 0 // XP2 scaffold
// GameEffects::Effects::AssignPlayerProperty
// XP2 pending 0x2433a50
GameEffects::Effects::AssignPlayerProperty::~AssignPlayerProperty() {
    /* XP2 assembly
    0x2433a50: push   rbx
    0x2433a51: mov    rbx,rdi
    0x2433a54: mov    rax,QWORD PTR [rip+0x16da135]        # 3b0db90 <vtable for GameEffects::Effects::AssignPlayerProperty+0xc84a8>
    0x2433a5b: add    rax,0x10
    0x2433a5f: mov    QWORD PTR [rbx],rax
    0x2433a62: lea    rdi,[rbx+0x28]
    0x2433a66: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x2433a6b: lea    rdi,[rbx+0x10]
    0x2433a6f: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x2433a74: mov    rdi,rbx
    0x2433a77: pop    rbx
    0x2433a78: jmp    1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    */
    throw "TODO: reconstruct 0x2433a50";
}
// XP2 pending 0x2433a80
GameEffects::Effects::AssignPlayerProperty::~AssignPlayerProperty() {
    /* XP2 assembly
    0x2433a80: push   rbx
    0x2433a81: mov    rbx,rdi
    0x2433a84: call   1e5a710 <GameEffects::Effects::AssignPlayerProperty::~AssignPlayerProperty()@plt>
    0x2433a89: mov    rdi,rbx
    0x2433a8c: pop    rbx
    0x2433a8d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2433a80";
}
// XP2 pending 0x24d01d0
GameEffects::Effects::AssignPlayerProperty::AssignPlayerProperty() {
    /* XP2 assembly
    0x24d01d0: push   rbx
    0x24d01d1: mov    rbx,rdi
    0x24d01d4: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x24d01d9: mov    rax,QWORD PTR [rip+0x163d9b0]        # 3b0db90 <vtable for GameEffects::Effects::AssignPlayerProperty+0xc84a8>
    0x24d01e0: add    rax,0x10
    0x24d01e4: mov    QWORD PTR [rbx],rax
    0x24d01e7: xorps  xmm0,xmm0
    0x24d01ea: movups XMMWORD PTR [rbx+0x30],xmm0
    0x24d01ee: movups XMMWORD PTR [rbx+0x20],xmm0
    0x24d01f2: movups XMMWORD PTR [rbx+0x10],xmm0
    0x24d01f6: pop    rbx
    0x24d01f7: ret
    */
    throw "TODO: reconstruct 0x24d01d0";
}
// XP2 pending 0x235db70
const char * GameEffects::Effects::AssignPlayerProperty::GetTypeName() {
    /* XP2 assembly
    0x235db70: lea    rax,[rip+0xab5b9d]        # 2e13714 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x1c64>
    0x235db77: ret
    */
    throw "TODO: reconstruct 0x235db70";
}
// XP2 pending 0x235db80
void GameEffects::Effects::AssignPlayerProperty::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x235db80: ret
    */
    throw "TODO: reconstruct 0x235db80";
}
// XP2 pending 0x235db90
bool GameEffects::Effects::AssignPlayerProperty::Initialize(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x235db90: push   r14
    0x235db92: push   rbx
    0x235db93: sub    rsp,0x78
    0x235db97: mov    r14,rdi
    0x235db9a: lea    rdi,[rsp+0x58]
    0x235db9f: call   1eb32b0 <GameEffects::ArgumentProcessor::ArgumentProcessor(GameEffects::EffectParameters const&)@plt>
    0x235dba4: lea    rsi,[rip+0xacd92a]        # 2e2b4d5 <typeinfo name for GameCore::AI::InfluenceMap::UpdateInfluenceMap()::$_2+0x315>
    0x235dbab: lea    rdi,[rsp+0x48]
    0x235dbb0: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x235dbb5: mov    rdx,QWORD PTR [rsp+0x48]
    0x235dbba: mov    rcx,QWORD PTR [rsp+0x50]
    0x235dbbf: lea    r8,[rip+0xa9f18c]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x235dbc6: lea    rdi,[rsp+0x10]
    0x235dbcb: lea    rsi,[rsp+0x58]
    0x235dbd0: call   1e1f8d0 <GameEffects::ArgumentProcessor::GetStringValue(eastl::basic_string_view<char>, char const*) const@plt>
    0x235dbd5: lea    rbx,[r14+0x10]
    0x235dbd9: test   BYTE PTR [r14+0x10],0x1
    0x235dbde: jne    235dbf8
    0x235dbe0: lea    rdi,[rbx+0x1]
    0x235dbe4: mov    BYTE PTR [rsp+0xf],0x0
    0x235dbe9: lea    rsi,[rsp+0xf]
    0x235dbee: call   1ea91c0 <std::__1::char_traits<char>::assign(char&, char const&)@plt>
    0x235dbf3: mov    BYTE PTR [rbx],0x0
    0x235dbf6: jmp    235dc13
    0x235dbf8: mov    rdi,QWORD PTR [r14+0x20]
    0x235dbfc: mov    BYTE PTR [rsp+0xf],0x0
    0x235dc01: lea    rsi,[rsp+0xf]
    0x235dc06: call   1ea91c0 <std::__1::char_traits<char>::assign(char&, char const&)@plt>
    0x235dc0b: mov    QWORD PTR [r14+0x18],0x0
    0x235dc13: xor    esi,esi
    0x235dc15: mov    rdi,rbx
    0x235dc18: call   1f8f050 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::reserve(unsigned long)@plt>
    0x235dc1d: mov    rax,QWORD PTR [rsp+0x20]
    0x235dc22: mov    QWORD PTR [rbx+0x10],rax
    0x235dc26: movaps xmm0,XMMWORD PTR [rsp+0x10]
    0x235dc2b: movups XMMWORD PTR [rbx],xmm0
    0x235dc2e: xorps  xmm0,xmm0
    0x235dc31: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x235dc36: mov    QWORD PTR [rsp+0x20],0x0
    0x235dc3f: lea    rdi,[rsp+0x10]
    0x235dc44: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x235dc49: lea    rsi,[rip+0xaad2ec]        # 2e0af3c <typeinfo name for GameCore::AI::GameCollectionAnalysis+0x19c>
    0x235dc50: lea    rdi,[rsp+0x38]
    0x235dc55: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x235dc5a: mov    rdx,QWORD PTR [rsp+0x38]
    0x235dc5f: mov    rcx,QWORD PTR [rsp+0x40]
    0x235dc64: lea    r8,[rip+0xa9f0e7]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x235dc6b: lea    rdi,[rsp+0x10]
    0x235dc70: lea    rsi,[rsp+0x58]
    0x235dc75: call   1e1f8d0 <GameEffects::ArgumentProcessor::GetStringValue(eastl::basic_string_view<char>, char const*) const@plt>
    0x235dc7a: lea    rbx,[r14+0x28]
    0x235dc7e: test   BYTE PTR [r14+0x28],0x1
    0x235dc83: jne    235dc9d
    0x235dc85: lea    rdi,[rbx+0x1]
    0x235dc89: mov    BYTE PTR [rsp+0xf],0x0
    0x235dc8e: lea    rsi,[rsp+0xf]
    0x235dc93: call   1ea91c0 <std::__1::char_traits<char>::assign(char&, char const&)@plt>
    0x235dc98: mov    BYTE PTR [rbx],0x0
    0x235dc9b: jmp    235dcb8
    0x235dc9d: mov    rdi,QWORD PTR [r14+0x38]
    0x235dca1: mov    BYTE PTR [rsp+0xf],0x0
    0x235dca6: lea    rsi,[rsp+0xf]
    0x235dcab: call   1ea91c0 <std::__1::char_traits<char>::assign(char&, char const&)@plt>
    0x235dcb0: mov    QWORD PTR [r14+0x30],0x0
    0x235dcb8: xor    esi,esi
    0x235dcba: mov    rdi,rbx
    0x235dcbd: call   1f8f050 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::reserve(unsigned long)@plt>
    0x235dcc2: mov    rax,QWORD PTR [rsp+0x20]
    0x235dcc7: mov    QWORD PTR [rbx+0x10],rax
    0x235dccb: movaps xmm0,XMMWORD PTR [rsp+0x10]
    0x235dcd0: movups XMMWORD PTR [rbx],xmm0
    0x235dcd3: xorps  xmm0,xmm0
    0x235dcd6: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x235dcdb: mov    QWORD PTR [rsp+0x20],0x0
    0x235dce4: lea    rdi,[rsp+0x10]
    0x235dce9: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x235dcee: lea    rsi,[rip+0xb3cdba]        # 2e9aaaf <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x537f>
    0x235dcf5: lea    rdi,[rsp+0x28]
    0x235dcfa: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x235dcff: mov    rdx,QWORD PTR [rsp+0x28]
    0x235dd04: mov    rcx,QWORD PTR [rsp+0x30]
    0x235dd09: lea    r8,[rip+0xa9f042]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x235dd10: lea    rdi,[rsp+0x10]
    0x235dd15: lea    rsi,[rsp+0x58]
    0x235dd1a: call   1e1f8d0 <GameEffects::ArgumentProcessor::GetStringValue(eastl::basic_string_view<char>, char const*) const@plt>
    0x235dd1f: test   BYTE PTR [rsp+0x10],0x1
    0x235dd24: je     235dd2d
    0x235dd26: mov    rdi,QWORD PTR [rsp+0x20]
    0x235dd2b: jmp    235dd32
    0x235dd2d: lea    rdi,[rsp+0x11]
    0x235dd32: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x235dd37: mov    DWORD PTR [r14+0x8],eax
    0x235dd3b: lea    rdi,[rsp+0x10]
    0x235dd40: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x235dd45: lea    rdi,[rsp+0x58]
    0x235dd4a: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x235dd4f: mov    al,0x1
    0x235dd51: add    rsp,0x78
    0x235dd55: pop    rbx
    0x235dd56: pop    r14
    0x235dd58: ret
    0x235dd59: mov    rbx,rax
    0x235dd5c: lea    rdi,[rsp+0x10]
    0x235dd61: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x235dd66: jmp    235dd7f
    0x235dd68: mov    rdi,rax
    0x235dd6b: call   1fcd1f0 <__clang_call_terminate>
    0x235dd70: mov    rdi,rax
    0x235dd73: call   1fcd1f0 <__clang_call_terminate>
    0x235dd78: jmp    235dd7c
    0x235dd7a: jmp    235dd7c
    0x235dd7c: mov    rbx,rax
    0x235dd7f: lea    rdi,[rsp+0x58]
    0x235dd84: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x235dd89: mov    rdi,rbx
    0x235dd8c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x235db90";
}
// XP2 pending 0x235dda0
bool GameEffects::Effects::AssignPlayerProperty::Apply(GameEffects::PlayerReference object) {
    /* XP2 assembly
    0x235dda0: push   r15
    0x235dda2: push   r14
    0x235dda4: push   r12
    0x235dda6: push   rbx
    0x235dda7: push   rax
    0x235dda8: mov    r15,rdi
    0x235ddab: mov    rdi,rsi
    0x235ddae: call   1e35260 <GameCore::Player::Instance::EditDynamicProperties()@plt>
    0x235ddb3: mov    r14,rax
    0x235ddb6: lea    rbx,[r15+0x10]
    0x235ddba: mov    rdi,rbx
    0x235ddbd: call   1e0da00 <GameEffects::LexicalConversion::GetLexicalType(std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const&)@plt>
    0x235ddc2: cmp    eax,0x3
    0x235ddc5: je     235de3a
    0x235ddc7: cmp    eax,0x2
    0x235ddca: je     235de09
    0x235ddcc: cmp    eax,0x1
    0x235ddcf: jne    235de55
    0x235ddd5: mov    DWORD PTR [rsp+0x4],0x0
    0x235dddd: lea    r12,[rsp+0x4]
    0x235dde2: mov    rdi,rbx
    0x235dde5: mov    rsi,r12
    0x235dde8: call   1e99dc0 <GameEffects::LexicalConversion::Convert(std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const&, int&)@plt>
    0x235dded: mov    esi,DWORD PTR [r15+0x8]
    0x235ddf1: mov    ecx,0x2
    0x235ddf6: mov    r8d,0x1000000
    0x235ddfc: mov    rdi,r14
    0x235ddff: mov    rdx,r12
    0x235de02: call   1e03490 <Data::TypedVariant* Data::TypedVariantMap::SetVariant<int>(unsigned int, int const&, Data::VariantValueType, unsigned int)@plt>
    0x235de07: jmp    235de65
    0x235de09: mov    DWORD PTR [rsp],0x0
    0x235de10: mov    r12,rsp
    0x235de13: mov    rdi,rbx
    0x235de16: mov    rsi,r12
    0x235de19: call   1f322c0 <GameEffects::LexicalConversion::Convert(std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const&, float&)@plt>
    0x235de1e: mov    esi,DWORD PTR [r15+0x8]
    0x235de22: mov    ecx,0x4
    0x235de27: mov    r8d,0x1000000
    0x235de2d: mov    rdi,r14
    0x235de30: mov    rdx,r12
    0x235de33: call   1e3c8a0 <Data::TypedVariant* Data::TypedVariantMap::SetVariant<float>(unsigned int, float const&, Data::VariantValueType, unsigned int)@plt>
    0x235de38: jmp    235de65
    0x235de3a: mov    rax,QWORD PTR [r14]
    0x235de3d: mov    rax,QWORD PTR [rax+0xb8]
    0x235de44: mov    esi,DWORD PTR [r15+0x8]
    0x235de48: test   BYTE PTR [r15+0x10],0x1
    0x235de4d: jne    235de59
    0x235de4f: add    rbx,0x1
    0x235de53: jmp    235de5d
    0x235de55: xor    eax,eax
    0x235de57: jmp    235de67
    0x235de59: mov    rbx,QWORD PTR [r15+0x20]
    0x235de5d: mov    rdi,r14
    0x235de60: mov    rdx,rbx
    0x235de63: call   rax
    0x235de65: mov    al,0x1
    0x235de67: add    rsp,0x8
    0x235de6b: pop    rbx
    0x235de6c: pop    r12
    0x235de6e: pop    r14
    0x235de70: pop    r15
    0x235de72: ret
    */
    throw "TODO: reconstruct 0x235dda0";
}
// XP2 pending 0x235de80
bool GameEffects::Effects::AssignPlayerProperty::Remove(GameEffects::PlayerReference object) {
    /* XP2 assembly
    0x235de80: push   r15
    0x235de82: push   r14
    0x235de84: push   r12
    0x235de86: push   rbx
    0x235de87: push   rax
    0x235de88: mov    rbx,rdi
    0x235de8b: mov    rdi,rsi
    0x235de8e: call   1e35260 <GameCore::Player::Instance::EditDynamicProperties()@plt>
    0x235de93: mov    r14,rax
    0x235de96: mov    al,BYTE PTR [rbx+0x28]
    0x235de99: test   al,0x1
    0x235de9b: jne    235defe
    0x235de9d: shr    al,1
    0x235de9f: movzx  eax,al
    0x235dea2: test   rax,rax
    0x235dea5: je     235df07
    0x235dea7: lea    r15,[rbx+0x28]
    0x235deab: lea    rdi,[rbx+0x10]
    0x235deaf: call   1e0da00 <GameEffects::LexicalConversion::GetLexicalType(std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const&)@plt>
    0x235deb4: cmp    eax,0x3
    0x235deb7: je     235df48
    0x235debd: cmp    eax,0x2
    0x235dec0: je     235df18
    0x235dec2: cmp    eax,0x1
    0x235dec5: jne    235df61
    0x235decb: mov    DWORD PTR [rsp+0x4],0x0
    0x235ded3: lea    r12,[rsp+0x4]
    0x235ded8: mov    rdi,r15
    0x235dedb: mov    rsi,r12
    0x235dede: call   1e99dc0 <GameEffects::LexicalConversion::Convert(std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const&, int&)@plt>
    0x235dee3: mov    esi,DWORD PTR [rbx+0x8]
    0x235dee6: mov    ecx,0x2
    0x235deeb: mov    r8d,0x1000000
    0x235def1: mov    rdi,r14
    0x235def4: mov    rdx,r12
    0x235def7: call   1e03490 <Data::TypedVariant* Data::TypedVariantMap::SetVariant<int>(unsigned int, int const&, Data::VariantValueType, unsigned int)@plt>
    0x235defc: jmp    235df71
    0x235defe: mov    rax,QWORD PTR [rbx+0x30]
    0x235df02: test   rax,rax
    0x235df05: jne    235dea7
    0x235df07: mov    rax,QWORD PTR [r14]
    0x235df0a: mov    esi,DWORD PTR [rbx+0x8]
    0x235df0d: mov    rdi,r14
    0x235df10: call   QWORD PTR [rax+0x148]
    0x235df16: jmp    235df71
    0x235df18: mov    DWORD PTR [rsp],0x0
    0x235df1f: mov    r12,rsp
    0x235df22: mov    rdi,r15
    0x235df25: mov    rsi,r12
    0x235df28: call   1f322c0 <GameEffects::LexicalConversion::Convert(std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const&, float&)@plt>
    0x235df2d: mov    esi,DWORD PTR [rbx+0x8]
    0x235df30: mov    ecx,0x4
    0x235df35: mov    r8d,0x1000000
    0x235df3b: mov    rdi,r14
    0x235df3e: mov    rdx,r12
    0x235df41: call   1e3c8a0 <Data::TypedVariant* Data::TypedVariantMap::SetVariant<float>(unsigned int, float const&, Data::VariantValueType, unsigned int)@plt>
    0x235df46: jmp    235df71
    0x235df48: mov    rax,QWORD PTR [r14]
    0x235df4b: mov    rax,QWORD PTR [rax+0xb8]
    0x235df52: mov    esi,DWORD PTR [rbx+0x8]
    0x235df55: test   BYTE PTR [rbx+0x28],0x1
    0x235df59: jne    235df65
    0x235df5b: add    r15,0x1
    0x235df5f: jmp    235df69
    0x235df61: xor    eax,eax
    0x235df63: jmp    235df73
    0x235df65: mov    r15,QWORD PTR [rbx+0x38]
    0x235df69: mov    rdi,r14
    0x235df6c: mov    rdx,r15
    0x235df6f: call   rax
    0x235df71: mov    al,0x1
    0x235df73: add    rsp,0x8
    0x235df77: pop    rbx
    0x235df78: pop    r12
    0x235df7a: pop    r14
    0x235df7c: pop    r15
    0x235df7e: ret
    */
    throw "TODO: reconstruct 0x235de80";
}
#endif // XP2 scaffold
