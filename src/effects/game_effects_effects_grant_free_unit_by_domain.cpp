
#if 0 // XP2 scaffold
// GameEffects::Effects::GrantFreeUnitByDomain
// XP2 pending 0x2434570
GameEffects::Effects::GrantFreeUnitByDomain::~GrantFreeUnitByDomain() {
    /* XP2 assembly
    0x2434570: push   rbx
    0x2434571: mov    rbx,rdi
    0x2434574: mov    rax,QWORD PTR [rip+0x16e263d]        # 3b16bb8 <vtable for GameEffects::Effects::GrantFreeUnitByDomain+0xce580>
    0x243457b: add    rax,0x10
    0x243457f: mov    QWORD PTR [rbx],rax
    0x2434582: lea    rdi,[rbx+0x8]
    0x2434586: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x243458b: mov    rdi,rbx
    0x243458e: pop    rbx
    0x243458f: jmp    1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    */
    throw "TODO: reconstruct 0x2434570";
}
// XP2 pending 0x24345a0
GameEffects::Effects::GrantFreeUnitByDomain::~GrantFreeUnitByDomain() {
    /* XP2 assembly
    0x24345a0: push   rbx
    0x24345a1: mov    rbx,rdi
    0x24345a4: call   1e90c50 <GameEffects::Effects::GrantFreeUnitByDomain::~GrantFreeUnitByDomain()@plt>
    0x24345a9: mov    rdi,rbx
    0x24345ac: pop    rbx
    0x24345ad: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24345a0";
}
// XP2 pending 0x24e7b10
GameEffects::Effects::GrantFreeUnitByDomain::GrantFreeUnitByDomain() {
    /* XP2 assembly
    0x24e7b10: push   rbx
    0x24e7b11: mov    rbx,rdi
    0x24e7b14: call   1e04b20 <GameEffects::Effects::UnitEffect::UnitEffect()@plt>
    0x24e7b19: mov    rax,QWORD PTR [rip+0x162f098]        # 3b16bb8 <vtable for GameEffects::Effects::GrantFreeUnitByDomain+0xce580>
    0x24e7b20: add    rax,0x10
    0x24e7b24: mov    QWORD PTR [rbx],rax
    0x24e7b27: xorps  xmm0,xmm0
    0x24e7b2a: movups XMMWORD PTR [rbx+0x8],xmm0
    0x24e7b2e: mov    QWORD PTR [rbx+0x18],0x0
    0x24e7b36: pop    rbx
    0x24e7b37: ret
    */
    throw "TODO: reconstruct 0x24e7b10";
}
// XP2 pending 0x236b100
const char * GameEffects::Effects::GrantFreeUnitByDomain::GetTypeName() {
    /* XP2 assembly
    0x236b100: lea    rax,[rip+0xb2fe77]        # 2e9af7e <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x584e>
    0x236b107: ret
    */
    throw "TODO: reconstruct 0x236b100";
}
// XP2 pending 0x236b110
void GameEffects::Effects::GrantFreeUnitByDomain::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x236b110: ret
    */
    throw "TODO: reconstruct 0x236b110";
}
// XP2 pending 0x236b120
bool GameEffects::Effects::GrantFreeUnitByDomain::Initialize(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x236b120: push   r14
    0x236b122: push   rbx
    0x236b123: sub    rsp,0x58
    0x236b127: mov    r14,rdi
    0x236b12a: lea    rdi,[rsp+0x38]
    0x236b12f: call   1eb32b0 <GameEffects::ArgumentProcessor::ArgumentProcessor(GameEffects::EffectParameters const&)@plt>
    0x236b134: lea    rsi,[rip+0xa9fd06]        # 2e0ae41 <typeinfo name for GameCore::AI::GameCollectionAnalysis+0xa1>
    0x236b13b: lea    rdi,[rsp+0x28]
    0x236b140: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x236b145: mov    rdx,QWORD PTR [rsp+0x28]
    0x236b14a: mov    rcx,QWORD PTR [rsp+0x30]
    0x236b14f: lea    r8,[rip+0xa91bfc]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x236b156: lea    rdi,[rsp+0x10]
    0x236b15b: lea    rsi,[rsp+0x38]
    0x236b160: call   1e1f8d0 <GameEffects::ArgumentProcessor::GetStringValue(eastl::basic_string_view<char>, char const*) const@plt>
    0x236b165: lea    rbx,[r14+0x8]
    0x236b169: test   BYTE PTR [r14+0x8],0x1
    0x236b16e: jne    236b188
    0x236b170: lea    rdi,[rbx+0x1]
    0x236b174: mov    BYTE PTR [rsp+0xf],0x0
    0x236b179: lea    rsi,[rsp+0xf]
    0x236b17e: call   1ea91c0 <std::__1::char_traits<char>::assign(char&, char const&)@plt>
    0x236b183: mov    BYTE PTR [rbx],0x0
    0x236b186: jmp    236b1a3
    0x236b188: mov    rdi,QWORD PTR [r14+0x18]
    0x236b18c: mov    BYTE PTR [rsp+0xf],0x0
    0x236b191: lea    rsi,[rsp+0xf]
    0x236b196: call   1ea91c0 <std::__1::char_traits<char>::assign(char&, char const&)@plt>
    0x236b19b: mov    QWORD PTR [r14+0x10],0x0
    0x236b1a3: xor    esi,esi
    0x236b1a5: mov    rdi,rbx
    0x236b1a8: call   1f8f050 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::reserve(unsigned long)@plt>
    0x236b1ad: mov    rax,QWORD PTR [rsp+0x20]
    0x236b1b2: mov    QWORD PTR [rbx+0x10],rax
    0x236b1b6: movaps xmm0,XMMWORD PTR [rsp+0x10]
    0x236b1bb: movups XMMWORD PTR [rbx],xmm0
    0x236b1be: xorps  xmm0,xmm0
    0x236b1c1: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x236b1c6: mov    QWORD PTR [rsp+0x20],0x0
    0x236b1cf: lea    rdi,[rsp+0x10]
    0x236b1d4: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x236b1d9: lea    rdi,[rsp+0x38]
    0x236b1de: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x236b1e3: mov    al,0x1
    0x236b1e5: add    rsp,0x58
    0x236b1e9: pop    rbx
    0x236b1ea: pop    r14
    0x236b1ec: ret
    0x236b1ed: mov    rdi,rax
    0x236b1f0: call   1fcd1f0 <__clang_call_terminate>
    0x236b1f5: mov    rbx,rax
    0x236b1f8: lea    rdi,[rsp+0x38]
    0x236b1fd: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x236b202: mov    rdi,rbx
    0x236b205: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x236b120";
}
// XP2 pending 0x236b210
bool GameEffects::Effects::GrantFreeUnitByDomain::Apply(GameEffects::UnitReference object) {
    /* XP2 assembly
    0x236b210: push   rbp
    0x236b211: push   r15
    0x236b213: push   r14
    0x236b215: push   r13
    0x236b217: push   r12
    0x236b219: push   rbx
    0x236b21a: sub    rsp,0x38
    0x236b21e: mov    rbp,rsi
    0x236b221: mov    rbx,rdi
    0x236b224: mov    rdi,rbp
    0x236b227: call   1e41bc0 <GameCore::Unit::IInstance::GetOwner() const@plt>
    0x236b22c: mov    edi,eax
    0x236b22e: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x236b233: mov    r15,rax
    0x236b236: test   BYTE PTR [rbx+0x8],0x1
    0x236b23a: jne    236b246
    0x236b23c: add    rbx,0x8
    0x236b240: add    rbx,0x1
    0x236b244: jmp    236b24a
    0x236b246: mov    rbx,QWORD PTR [rbx+0x18]
    0x236b24a: mov    rdi,rbx
    0x236b24d: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x236b252: mov    edi,eax
    0x236b254: call   1f7d110 <GameCore::Definition::Utility::NameToDomainType(int)@plt>
    0x236b259: mov    ebx,eax
    0x236b25b: mov    rdi,r15
    0x236b25e: call   1f08f10 <GameCore::Player::Instance::GetStats() const@plt>
    0x236b263: mov    rdi,rax
    0x236b266: mov    esi,ebx
    0x236b268: call   1eda500 <GameCore::Player::Stats::GetBestUnitOfDomain(GameCore::DomainTypes) const@plt>
    0x236b26d: mov    ebx,eax
    0x236b26f: mov    r14b,0x1
    0x236b272: cmp    ebx,0xffffffff
    0x236b275: je     236b343
    0x236b27b: mov    rdi,rbp
    0x236b27e: call   1e9ef10 <GameCore::Unit::IInstance::GetPlot() const@plt>
    0x236b283: lea    rbp,[rsp+0x8]
    0x236b288: mov    rdi,rbp
    0x236b28b: mov    rsi,rax
    0x236b28e: call   1e28000 <GameCore::Map::Plot::Instance::GetLocation() const@plt>
    0x236b293: mov    rdi,rbp
    0x236b296: call   1f8db50 <GameCore::PlotCoord::IsValid() const@plt>
    0x236b29b: test   al,al
    0x236b29d: je     236b343
    0x236b2a3: call   1e12df0 <GameCore::Definitions::GetUnitDefinitions()@plt>
    0x236b2a8: mov    rdi,rax
    0x236b2ab: mov    esi,ebx
    0x236b2ad: call   1f905f0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::At(unsigned int) const@plt>
    0x236b2b2: mov    rbx,rax
    0x236b2b5: lea    r12,[rsp+0x18]
    0x236b2ba: mov    rdi,r12
    0x236b2bd: call   1e193e0 <GameCore::Unit::InitializationParameters::InitializationParameters()@plt>
    0x236b2c2: mov    rdi,rbx
    0x236b2c5: call   1fb4f50 <GameCore::Definition::Unit::GetUnitType() const@plt>
    0x236b2ca: mov    rdi,rax
    0x236b2cd: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x236b2d2: mov    DWORD PTR [rsp+0x1c],eax
    0x236b2d6: call   1f89c90 <GameCore::Unit::Manager::Edit()@plt>
    0x236b2db: mov    rbx,rax
    0x236b2de: mov    rax,QWORD PTR [rbx]
    0x236b2e1: mov    rbp,QWORD PTR [rax+0x60]
    0x236b2e5: lea    r13,[rsp+0x10]
    0x236b2ea: lea    rsi,[rsp+0x8]
    0x236b2ef: mov    rdi,r13
    0x236b2f2: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x236b2f7: mov    rdi,rbx
    0x236b2fa: mov    rsi,r15
    0x236b2fd: mov    rdx,r13
    0x236b300: mov    rcx,r12
    0x236b303: call   rbp
    0x236b305: mov    rbx,rax
    0x236b308: test   rbx,rbx
    0x236b30b: je     236b340
    0x236b30d: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x236b312: mov    rdi,rax
    0x236b315: call   1e88b20 <GameCore::Game::Instance::GetSignals()@plt>
    0x236b31a: lea    rdi,[rax+0x1440]
    0x236b321: xor    edx,edx
    0x236b323: mov    rsi,rbx
    0x236b326: call   1eff450 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance*, GameCore::City::Instance const*), GameCore::Message::SignalBase::CollectorDefault<void> >::Dispatch(GameCore::Unit::Instance*, GameCore::City::Instance const*)@plt>
    0x236b32b: mov    rdi,r15
    0x236b32e: call   1ee2e50 <GameCore::Player::Instance::EditStats()@plt>
    0x236b333: mov    rdi,rax
    0x236b336: mov    rsi,rbx
    0x236b339: call   1e40a80 <GameCore::Player::Stats::UnitConstructed(GameCore::Unit::Instance*)@plt>
    0x236b33e: jmp    236b343
    0x236b340: xor    r14d,r14d
    0x236b343: mov    eax,r14d
    0x236b346: add    rsp,0x38
    0x236b34a: pop    rbx
    0x236b34b: pop    r12
    0x236b34d: pop    r13
    0x236b34f: pop    r14
    0x236b351: pop    r15
    0x236b353: pop    rbp
    0x236b354: ret
    */
    throw "TODO: reconstruct 0x236b210";
}
// XP2 pending 0x236b360
bool GameEffects::Effects::GrantFreeUnitByDomain::Remove(GameEffects::UnitReference object) {
    /* XP2 assembly
    0x236b360: xor    eax,eax
    0x236b362: ret
    */
    throw "TODO: reconstruct 0x236b360";
}
// XP2 pending 0x236b370
bool GameEffects::Effects::GrantFreeUnitByDomain::SupportsRemove() const {
    /* XP2 assembly
    0x236b370: xor    eax,eax
    0x236b372: ret
    */
    throw "TODO: reconstruct 0x236b370";
}
#endif // XP2 scaffold
