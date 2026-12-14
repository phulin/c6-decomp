
#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustUnitCombatStrengthForEra
// XP2 pending 0x2432d20
GameEffects::Effects::AdjustUnitCombatStrengthForEra::~AdjustUnitCombatStrengthForEra() {
    /* XP2 assembly
    0x2432d20: push   rbx
    0x2432d21: mov    rbx,rdi
    0x2432d24: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2432d29: mov    rdi,rbx
    0x2432d2c: pop    rbx
    0x2432d2d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2432d20";
}
// XP2 pending 0x24b41a0
GameEffects::Effects::AdjustUnitCombatStrengthForEra::AdjustUnitCombatStrengthForEra() {
    /* XP2 assembly
    0x24b41a0: push   rbx
    0x24b41a1: mov    rbx,rdi
    0x24b41a4: call   1e04b20 <GameEffects::Effects::UnitEffect::UnitEffect()@plt>
    0x24b41a9: mov    rax,QWORD PTR [rip+0x165b7c8]        # 3b0f978 <vtable for GameEffects::Effects::AdjustUnitCombatStrengthForEra+0xcd660>
    0x24b41b0: add    rax,0x10
    0x24b41b4: mov    QWORD PTR [rbx],rax
    0x24b41b7: pop    rbx
    0x24b41b8: ret
    */
    throw "TODO: reconstruct 0x24b41a0";
}
// XP2 pending 0x23561a0
const char * GameEffects::Effects::AdjustUnitCombatStrengthForEra::GetTypeName() {
    /* XP2 assembly
    0x23561a0: lea    rax,[rip+0xb4296c]        # 2e98b13 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x33e3>
    0x23561a7: ret
    */
    throw "TODO: reconstruct 0x23561a0";
}
// XP2 pending 0x23561b0
void GameEffects::Effects::AdjustUnitCombatStrengthForEra::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23561b0: ret
    */
    throw "TODO: reconstruct 0x23561b0";
}
// XP2 pending 0x23561c0
bool GameEffects::Effects::AdjustUnitCombatStrengthForEra::Initialize(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x23561c0: push   rbx
    0x23561c1: sub    rsp,0xe0
    0x23561c8: mov    rbx,rdi
    0x23561cb: lea    rdi,[rsp+0x20]
    0x23561d0: call   1eb32b0 <GameEffects::ArgumentProcessor::ArgumentProcessor(GameEffects::EffectParameters const&)@plt>
    0x23561d5: lea    rsi,[rip+0xb42962]        # 2e98b3e <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x340e>
    0x23561dc: lea    rdi,[rsp+0xd0]
    0x23561e4: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x23561e9: mov    rdi,rsp
    0x23561ec: xor    esi,esi
    0x23561ee: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x23561f3: mov    rdx,QWORD PTR [rsp+0xd0]
    0x23561fb: mov    rcx,QWORD PTR [rsp+0xd8]
    0x2356203: lea    rdi,[rsp+0x8]
    0x2356208: lea    rsi,[rsp+0x20]
    0x235620d: mov    r8,rsp
    0x2356210: call   1ebcf80 <GameEffects::ArgumentProcessor::GetNumericValue(eastl::basic_string_view<char>, FixedPointT<8u> const&) const@plt>
    0x2356215: lea    rdi,[rsp+0x8]
    0x235621a: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x235621f: mov    DWORD PTR [rbx+0xc],eax
    0x2356222: lea    rsi,[rip+0xb42926]        # 2e98b4f <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x341f>
    0x2356229: lea    rdi,[rsp+0xc0]
    0x2356231: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x2356236: mov    rdi,rsp
    0x2356239: xor    esi,esi
    0x235623b: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2356240: mov    rdx,QWORD PTR [rsp+0xc0]
    0x2356248: mov    rcx,QWORD PTR [rsp+0xc8]
    0x2356250: lea    rdi,[rsp+0x8]
    0x2356255: lea    rsi,[rsp+0x20]
    0x235625a: mov    r8,rsp
    0x235625d: call   1ebcf80 <GameEffects::ArgumentProcessor::GetNumericValue(eastl::basic_string_view<char>, FixedPointT<8u> const&) const@plt>
    0x2356262: lea    rdi,[rsp+0x8]
    0x2356267: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x235626c: mov    DWORD PTR [rbx+0x14],eax
    0x235626f: lea    rsi,[rip+0xb428ec]        # 2e98b62 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3432>
    0x2356276: lea    rdi,[rsp+0xb0]
    0x235627e: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x2356283: mov    rdi,rsp
    0x2356286: xor    esi,esi
    0x2356288: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x235628d: mov    rdx,QWORD PTR [rsp+0xb0]
    0x2356295: mov    rcx,QWORD PTR [rsp+0xb8]
    0x235629d: lea    rdi,[rsp+0x8]
    0x23562a2: lea    rsi,[rsp+0x20]
    0x23562a7: mov    r8,rsp
    0x23562aa: call   1ebcf80 <GameEffects::ArgumentProcessor::GetNumericValue(eastl::basic_string_view<char>, FixedPointT<8u> const&) const@plt>
    0x23562af: lea    rdi,[rsp+0x8]
    0x23562b4: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x23562b9: mov    DWORD PTR [rbx+0x10],eax
    0x23562bc: lea    rsi,[rip+0xb428b1]        # 2e98b74 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3444>
    0x23562c3: lea    rdi,[rsp+0xa0]
    0x23562cb: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x23562d0: mov    rdi,rsp
    0x23562d3: xor    esi,esi
    0x23562d5: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x23562da: mov    rdx,QWORD PTR [rsp+0xa0]
    0x23562e2: mov    rcx,QWORD PTR [rsp+0xa8]
    0x23562ea: lea    rdi,[rsp+0x8]
    0x23562ef: lea    rsi,[rsp+0x20]
    0x23562f4: mov    r8,rsp
    0x23562f7: call   1ebcf80 <GameEffects::ArgumentProcessor::GetNumericValue(eastl::basic_string_view<char>, FixedPointT<8u> const&) const@plt>
    0x23562fc: lea    rdi,[rsp+0x8]
    0x2356301: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x2356306: mov    DWORD PTR [rbx+0x18],eax
    0x2356309: lea    rsi,[rip+0xb42879]        # 2e98b89 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3459>
    0x2356310: lea    rdi,[rsp+0x90]
    0x2356318: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x235631d: mov    rdi,rsp
    0x2356320: xor    esi,esi
    0x2356322: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2356327: mov    rdx,QWORD PTR [rsp+0x90]
    0x235632f: mov    rcx,QWORD PTR [rsp+0x98]
    0x2356337: lea    rdi,[rsp+0x8]
    0x235633c: lea    rsi,[rsp+0x20]
    0x2356341: mov    r8,rsp
    0x2356344: call   1ebcf80 <GameEffects::ArgumentProcessor::GetNumericValue(eastl::basic_string_view<char>, FixedPointT<8u> const&) const@plt>
    0x2356349: lea    rdi,[rsp+0x8]
    0x235634e: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x2356353: mov    DWORD PTR [rbx+0x1c],eax
    0x2356356: lea    rsi,[rip+0xb42840]        # 2e98b9d <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x346d>
    0x235635d: lea    rdi,[rsp+0x80]
    0x2356365: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x235636a: mov    rdi,rsp
    0x235636d: xor    esi,esi
    0x235636f: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2356374: mov    rdx,QWORD PTR [rsp+0x80]
    0x235637c: mov    rcx,QWORD PTR [rsp+0x88]
    0x2356384: lea    rdi,[rsp+0x8]
    0x2356389: lea    rsi,[rsp+0x20]
    0x235638e: mov    r8,rsp
    0x2356391: call   1ebcf80 <GameEffects::ArgumentProcessor::GetNumericValue(eastl::basic_string_view<char>, FixedPointT<8u> const&) const@plt>
    0x2356396: lea    rdi,[rsp+0x8]
    0x235639b: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x23563a0: mov    DWORD PTR [rbx+0x20],eax
    0x23563a3: lea    rsi,[rip+0xb42803]        # 2e98bad <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x347d>
    0x23563aa: lea    rdi,[rsp+0x70]
    0x23563af: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x23563b4: mov    rdi,rsp
    0x23563b7: xor    esi,esi
    0x23563b9: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x23563be: mov    rdx,QWORD PTR [rsp+0x70]
    0x23563c3: mov    rcx,QWORD PTR [rsp+0x78]
    0x23563c8: lea    rdi,[rsp+0x8]
    0x23563cd: lea    rsi,[rsp+0x20]
    0x23563d2: mov    r8,rsp
    0x23563d5: call   1ebcf80 <GameEffects::ArgumentProcessor::GetNumericValue(eastl::basic_string_view<char>, FixedPointT<8u> const&) const@plt>
    0x23563da: lea    rdi,[rsp+0x8]
    0x23563df: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x23563e4: mov    DWORD PTR [rbx+0x24],eax
    0x23563e7: lea    rsi,[rip+0xb427cf]        # 2e98bbd <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x348d>
    0x23563ee: lea    rdi,[rsp+0x60]
    0x23563f3: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x23563f8: mov    rdi,rsp
    0x23563fb: xor    esi,esi
    0x23563fd: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2356402: mov    rdx,QWORD PTR [rsp+0x60]
    0x2356407: mov    rcx,QWORD PTR [rsp+0x68]
    0x235640c: lea    rdi,[rsp+0x8]
    0x2356411: lea    rsi,[rsp+0x20]
    0x2356416: mov    r8,rsp
    0x2356419: call   1ebcf80 <GameEffects::ArgumentProcessor::GetNumericValue(eastl::basic_string_view<char>, FixedPointT<8u> const&) const@plt>
    0x235641e: lea    rdi,[rsp+0x8]
    0x2356423: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x2356428: mov    DWORD PTR [rbx+0x28],eax
    0x235642b: lea    rsi,[rip+0xb427a0]        # 2e98bd2 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x34a2>
    0x2356432: lea    rdi,[rsp+0x50]
    0x2356437: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x235643c: mov    rdi,rsp
    0x235643f: xor    esi,esi
    0x2356441: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2356446: mov    rdx,QWORD PTR [rsp+0x50]
    0x235644b: mov    rcx,QWORD PTR [rsp+0x58]
    0x2356450: lea    rdi,[rsp+0x8]
    0x2356455: lea    rsi,[rsp+0x20]
    0x235645a: mov    r8,rsp
    0x235645d: call   1ebcf80 <GameEffects::ArgumentProcessor::GetNumericValue(eastl::basic_string_view<char>, FixedPointT<8u> const&) const@plt>
    0x2356462: lea    rdi,[rsp+0x8]
    0x2356467: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x235646c: mov    DWORD PTR [rbx+0x2c],eax
    0x235646f: lea    rsi,[rip+0xc0ada8]        # 2f6121e <Serialization::CurrentVersion+0x4e>
    0x2356476: lea    rdi,[rsp+0x40]
    0x235647b: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x2356480: mov    rdx,QWORD PTR [rsp+0x40]
    0x2356485: mov    rcx,QWORD PTR [rsp+0x48]
    0x235648a: lea    r8,[rip+0xaa68c1]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x2356491: lea    rdi,[rsp+0x8]
    0x2356496: lea    rsi,[rsp+0x20]
    0x235649b: call   1e1f8d0 <GameEffects::ArgumentProcessor::GetStringValue(eastl::basic_string_view<char>, char const*) const@plt>
    0x23564a0: lea    rdi,[rip+0xbdec08]        # 2f350af <typeinfo name for GameCore::FreeCities::Instance::CreateUnits(char const*, GameCore::PlotCoord const&, int, int)::$_1+0x4f>
    0x23564a7: call   1efa060 <std::__1::char_traits<char>::length(char const*)@plt>
    0x23564ac: mov    cl,BYTE PTR [rsp+0x8]
    0x23564b0: test   cl,0x1
    0x23564b3: je     23564c1
    0x23564b5: mov    rcx,QWORD PTR [rsp+0x10]
    0x23564ba: cmp    rax,rcx
    0x23564bd: je     23564cb
    0x23564bf: jmp    23564f0
    0x23564c1: shr    cl,1
    0x23564c3: movzx  ecx,cl
    0x23564c6: cmp    rax,rcx
    0x23564c9: jne    23564f0
    0x23564cb: lea    rcx,[rip+0xbdebdd]        # 2f350af <typeinfo name for GameCore::FreeCities::Instance::CreateUnits(char const*, GameCore::PlotCoord const&, int, int)::$_1+0x4f>
    0x23564d2: lea    rdi,[rsp+0x8]
    0x23564d7: xor    esi,esi
    0x23564d9: mov    rdx,0xffffffffffffffff
    0x23564e0: mov    r8,rax
    0x23564e3: call   1e2d070 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::compare(unsigned long, unsigned long, char const*, unsigned long) const@plt>
    0x23564e8: test   eax,eax
    0x23564ea: je     23565e8
    0x23564f0: lea    rdi,[rip+0xbdebf3]        # 2f350ea <typeinfo name for GameCore::FreeCities::Instance::CreateUnits(char const*, GameCore::PlotCoord const&, int, int)::$_1+0x8a>
    0x23564f7: call   1efa060 <std::__1::char_traits<char>::length(char const*)@plt>
    0x23564fc: mov    cl,BYTE PTR [rsp+0x8]
    0x2356500: test   cl,0x1
    0x2356503: je     2356511
    0x2356505: mov    rcx,QWORD PTR [rsp+0x10]
    0x235650a: cmp    rax,rcx
    0x235650d: je     235651b
    0x235650f: jmp    2356540
    0x2356511: shr    cl,1
    0x2356513: movzx  ecx,cl
    0x2356516: cmp    rax,rcx
    0x2356519: jne    2356540
    0x235651b: lea    rcx,[rip+0xbdebc8]        # 2f350ea <typeinfo name for GameCore::FreeCities::Instance::CreateUnits(char const*, GameCore::PlotCoord const&, int, int)::$_1+0x8a>
    0x2356522: lea    rdi,[rsp+0x8]
    0x2356527: xor    esi,esi
    0x2356529: mov    rdx,0xffffffffffffffff
    0x2356530: mov    r8,rax
    0x2356533: call   1e2d070 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::compare(unsigned long, unsigned long, char const*, unsigned long) const@plt>
    0x2356538: test   eax,eax
    0x235653a: je     23565f1
    0x2356540: lea    rdi,[rip+0xbcefa1]        # 2f254e8 <typeinfo name for GameCore::Combat::Manager::DetonateWMD(GameCore::PlayerTypes, GameCore::WMDTypes, GameCore::PlotCoord const&)::$_0+0x9f8>
    0x2356547: call   1efa060 <std::__1::char_traits<char>::length(char const*)@plt>
    0x235654c: mov    cl,BYTE PTR [rsp+0x8]
    0x2356550: test   cl,0x1
    0x2356553: je     2356561
    0x2356555: mov    rcx,QWORD PTR [rsp+0x10]
    0x235655a: cmp    rax,rcx
    0x235655d: je     235656b
    0x235655f: jmp    235658c
    0x2356561: shr    cl,1
    0x2356563: movzx  ecx,cl
    0x2356566: cmp    rax,rcx
    0x2356569: jne    235658c
    0x235656b: lea    rcx,[rip+0xbcef76]        # 2f254e8 <typeinfo name for GameCore::Combat::Manager::DetonateWMD(GameCore::PlayerTypes, GameCore::WMDTypes, GameCore::PlotCoord const&)::$_0+0x9f8>
    0x2356572: lea    rdi,[rsp+0x8]
    0x2356577: xor    esi,esi
    0x2356579: mov    rdx,0xffffffffffffffff
    0x2356580: mov    r8,rax
    0x2356583: call   1e2d070 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::compare(unsigned long, unsigned long, char const*, unsigned long) const@plt>
    0x2356588: test   eax,eax
    0x235658a: je     23565fa
    0x235658c: lea    rdi,[rip+0xb42578]        # 2e98b0b <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x33db>
    0x2356593: call   1efa060 <std::__1::char_traits<char>::length(char const*)@plt>
    0x2356598: mov    cl,BYTE PTR [rsp+0x8]
    0x235659c: test   cl,0x1
    0x235659f: je     23565b1
    0x23565a1: mov    rcx,QWORD PTR [rsp+0x10]
    0x23565a6: cmp    rax,rcx
    0x23565a9: je     23565bb
    0x23565ab: add    rbx,0x8
    0x23565af: jmp    23565e0
    0x23565b1: shr    cl,1
    0x23565b3: movzx  ecx,cl
    0x23565b6: cmp    rax,rcx
    0x23565b9: jne    23565ab
    0x23565bb: lea    rcx,[rip+0xb42549]        # 2e98b0b <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x33db>
    0x23565c2: lea    rdi,[rsp+0x8]
    0x23565c7: xor    esi,esi
    0x23565c9: mov    rdx,0xffffffffffffffff
    0x23565d0: mov    r8,rax
    0x23565d3: call   1e2d070 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::compare(unsigned long, unsigned long, char const*, unsigned long) const@plt>
    0x23565d8: add    rbx,0x8
    0x23565dc: test   eax,eax
    0x23565de: je     2356603
    0x23565e0: mov    DWORD PTR [rbx],0x1
    0x23565e6: jmp    2356609
    0x23565e8: mov    DWORD PTR [rbx+0x8],0x1
    0x23565ef: jmp    2356609
    0x23565f1: mov    DWORD PTR [rbx+0x8],0x2
    0x23565f8: jmp    2356609
    0x23565fa: mov    DWORD PTR [rbx+0x8],0x3
    0x2356601: jmp    2356609
    0x2356603: mov    DWORD PTR [rbx],0x4
    0x2356609: lea    rdi,[rsp+0x8]
    0x235660e: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x2356613: lea    rdi,[rsp+0x20]
    0x2356618: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x235661d: mov    al,0x1
    0x235661f: add    rsp,0xe0
    0x2356626: pop    rbx
    0x2356627: ret
    0x2356628: mov    rdi,rax
    0x235662b: call   1fcd1f0 <__clang_call_terminate>
    0x2356630: mov    rdi,rax
    0x2356633: call   1fcd1f0 <__clang_call_terminate>
    0x2356638: mov    rdi,rax
    0x235663b: call   1fcd1f0 <__clang_call_terminate>
    0x2356640: mov    rdi,rax
    0x2356643: call   1fcd1f0 <__clang_call_terminate>
    0x2356648: jmp    235666c
    0x235664a: jmp    235666c
    0x235664c: jmp    235666c
    0x235664e: jmp    235666c
    0x2356650: jmp    235666c
    0x2356652: jmp    235666c
    0x2356654: jmp    235666c
    0x2356656: jmp    235666c
    0x2356658: jmp    235666c
    0x235665a: jmp    235666c
    0x235665c: jmp    235666c
    0x235665e: jmp    235666c
    0x2356660: jmp    235666c
    0x2356662: jmp    235666c
    0x2356664: jmp    235666c
    0x2356666: jmp    235666c
    0x2356668: jmp    235666c
    0x235666a: jmp    235666c
    0x235666c: mov    rbx,rax
    0x235666f: lea    rdi,[rsp+0x20]
    0x2356674: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x2356679: mov    rdi,rbx
    0x235667c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x23561c0";
}
// XP2 pending 0x2356690
bool GameEffects::Effects::AdjustUnitCombatStrengthForEra::Apply(GameEffects::UnitReference object) {
    /* XP2 assembly
    0x2356690: push   rbp
    0x2356691: push   r14
    0x2356693: push   rbx
    0x2356694: mov    rbx,rsi
    0x2356697: mov    rbp,rdi
    0x235669a: call   1e4ae70 <GameEffects::Effects::AdjustUnitCombatStrengthForEra::GetEraAmount(GameCore::Unit::Instance*) const@plt>
    0x235669f: mov    r14d,eax
    0x23566a2: test   r14d,r14d
    0x23566a5: je     2356714
    0x23566a7: mov    eax,DWORD PTR [rbp+0x8]
    0x23566aa: add    eax,0xffffffff
    0x23566ad: cmp    eax,0x3
    0x23566b0: ja     2356714
    0x23566b2: lea    rcx,[rip+0xb068db]        # 2e5cf94 <typeinfo name for GameCore::Definition::Yield+0xd4>
    0x23566b9: movsxd rax,DWORD PTR [rcx+rax*4]
    0x23566bd: add    rax,rcx
    0x23566c0: jmp    rax
    0x23566c2: mov    rdi,rbx
    0x23566c5: call   1fae230 <GameCore::Unit::Instance::EditCombatModifiers()@plt>
    0x23566ca: mov    rdi,rax
    0x23566cd: mov    esi,r14d
    0x23566d0: call   1ec7220 <GameCore::Unit::CombatModifiers::ChangeCombatStrengthModifier(int)@plt>
    0x23566d5: jmp    2356714
    0x23566d7: mov    rdi,rbx
    0x23566da: call   1fae230 <GameCore::Unit::Instance::EditCombatModifiers()@plt>
    0x23566df: mov    rdi,rax
    0x23566e2: mov    esi,r14d
    0x23566e5: call   1f37320 <GameCore::Unit::CombatModifiers::ChangeRangedStrengthModifier(int)@plt>
    0x23566ea: jmp    2356714
    0x23566ec: mov    rdi,rbx
    0x23566ef: call   1fae230 <GameCore::Unit::Instance::EditCombatModifiers()@plt>
    0x23566f4: mov    rdi,rax
    0x23566f7: mov    esi,r14d
    0x23566fa: call   1f58a40 <GameCore::Unit::CombatModifiers::ChangeBombardStrengthModifier(int)@plt>
    0x23566ff: jmp    2356714
    0x2356701: mov    rdi,rbx
    0x2356704: call   1fae230 <GameCore::Unit::Instance::EditCombatModifiers()@plt>
    0x2356709: mov    rdi,rax
    0x235670c: mov    esi,r14d
    0x235670f: call   1f5e5a0 <GameCore::Unit::CombatModifiers::ChangeAntiAirStrengthModifier(int)@plt>
    0x2356714: mov    al,0x1
    0x2356716: pop    rbx
    0x2356717: pop    r14
    0x2356719: pop    rbp
    0x235671a: ret
    */
    throw "TODO: reconstruct 0x2356690";
}
// XP2 pending 0x2356810
bool GameEffects::Effects::AdjustUnitCombatStrengthForEra::Remove(GameEffects::UnitReference object) {
    /* XP2 assembly
    0x2356810: push   rbp
    0x2356811: push   r14
    0x2356813: push   rbx
    0x2356814: mov    rbx,rsi
    0x2356817: mov    rbp,rdi
    0x235681a: call   1e4ae70 <GameEffects::Effects::AdjustUnitCombatStrengthForEra::GetEraAmount(GameCore::Unit::Instance*) const@plt>
    0x235681f: mov    r14d,eax
    0x2356822: test   r14d,r14d
    0x2356825: je     23568a0
    0x2356827: mov    eax,DWORD PTR [rbp+0x8]
    0x235682a: add    eax,0xffffffff
    0x235682d: cmp    eax,0x3
    0x2356830: ja     23568a0
    0x2356832: lea    rcx,[rip+0xb0676b]        # 2e5cfa4 <typeinfo name for GameCore::Definition::Yield+0xe4>
    0x2356839: movsxd rax,DWORD PTR [rcx+rax*4]
    0x235683d: add    rax,rcx
    0x2356840: jmp    rax
    0x2356842: mov    rdi,rbx
    0x2356845: call   1fae230 <GameCore::Unit::Instance::EditCombatModifiers()@plt>
    0x235684a: neg    r14d
    0x235684d: mov    rdi,rax
    0x2356850: mov    esi,r14d
    0x2356853: call   1ec7220 <GameCore::Unit::CombatModifiers::ChangeCombatStrengthModifier(int)@plt>
    0x2356858: jmp    23568a0
    0x235685a: mov    rdi,rbx
    0x235685d: call   1fae230 <GameCore::Unit::Instance::EditCombatModifiers()@plt>
    0x2356862: neg    r14d
    0x2356865: mov    rdi,rax
    0x2356868: mov    esi,r14d
    0x235686b: call   1f37320 <GameCore::Unit::CombatModifiers::ChangeRangedStrengthModifier(int)@plt>
    0x2356870: jmp    23568a0
    0x2356872: mov    rdi,rbx
    0x2356875: call   1fae230 <GameCore::Unit::Instance::EditCombatModifiers()@plt>
    0x235687a: neg    r14d
    0x235687d: mov    rdi,rax
    0x2356880: mov    esi,r14d
    0x2356883: call   1f58a40 <GameCore::Unit::CombatModifiers::ChangeBombardStrengthModifier(int)@plt>
    0x2356888: jmp    23568a0
    0x235688a: mov    rdi,rbx
    0x235688d: call   1fae230 <GameCore::Unit::Instance::EditCombatModifiers()@plt>
    0x2356892: neg    r14d
    0x2356895: mov    rdi,rax
    0x2356898: mov    esi,r14d
    0x235689b: call   1f5e5a0 <GameCore::Unit::CombatModifiers::ChangeAntiAirStrengthModifier(int)@plt>
    0x23568a0: mov    al,0x1
    0x23568a2: pop    rbx
    0x23568a3: pop    r14
    0x23568a5: pop    rbp
    0x23568a6: ret
    */
    throw "TODO: reconstruct 0x2356810";
}
// XP2 pending 0x2356720
int GameEffects::Effects::AdjustUnitCombatStrengthForEra::GetEraAmount(GameEffects::UnitReference object) const {
    /* XP2 assembly
    0x2356720: push   rbp
    0x2356721: push   rbx
    0x2356722: push   rax
    0x2356723: mov    rbx,rdi
    0x2356726: mov    rdi,rsi
    0x2356729: call   1e41bc0 <GameCore::Unit::IInstance::GetOwner() const@plt>
    0x235672e: mov    edi,eax
    0x2356730: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x2356735: call   1f652f0 <GameCore::Game::Eras::Get()@plt>
    0x235673a: mov    rdi,rax
    0x235673d: call   1fb9098 <GameCore::Game::Eras::GetCurrentEra() const@plt>
    0x2356742: mov    ebp,eax
    0x2356744: add    eax,0x1
    0x2356747: cmp    eax,0x1
    0x235674a: ja     235675b
    0x235674c: call   1f0b670 <GameCore::Rules::Era::Get()@plt>
    0x2356751: mov    rdi,rax
    0x2356754: call   1e96a10 <GameCore::Rules::Era::Shared::Instance::GetFirstEra()@plt>
    0x2356759: mov    ebp,eax
    0x235675b: call   1f0c300 <GameCore::Definitions::GetEraDefinitions()@plt>
    0x2356760: mov    rdi,rax
    0x2356763: mov    esi,ebp
    0x2356765: call   1e4cae0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era>::At(unsigned int) const@plt>
    0x235676a: xor    ebp,ebp
    0x235676c: test   rax,rax
    0x235676f: je     23567fc
    0x2356775: mov    rdi,rax
    0x2356778: call   1f4a180 <GameCore::Definition::Era::GetEraTypeHash() const@plt>
    0x235677d: cmp    eax,0xf63c8009
    0x2356782: jle    23567a5
    0x2356784: cmp    eax,0x3293c0c8
    0x2356789: jle    23567bf
    0x235678b: cmp    eax,0x3293c0c9
    0x2356790: je     23567e5
    0x2356792: cmp    eax,0x53804a82
    0x2356797: je     23567ea
    0x2356799: cmp    eax,0x74246bec
    0x235679e: jne    23567fc
    0x23567a0: mov    ebp,DWORD PTR [rbx+0x24]
    0x23567a3: jmp    23567fc
    0x23567a5: cmp    eax,0xa503a0cf
    0x23567aa: jg     23567d2
    0x23567ac: cmp    eax,0x81393e1d
    0x23567b1: je     23567ef
    0x23567b3: cmp    eax,0x91a5c357
    0x23567b8: jne    23567fc
    0x23567ba: mov    ebp,DWORD PTR [rbx+0xc]
    0x23567bd: jmp    23567fc
    0x23567bf: cmp    eax,0xf63c800a
    0x23567c4: je     23567f4
    0x23567c6: cmp    eax,0x1a436c9a
    0x23567cb: jne    23567fc
    0x23567cd: mov    ebp,DWORD PTR [rbx+0x20]
    0x23567d0: jmp    23567fc
    0x23567d2: cmp    eax,0xa503a0d0
    0x23567d7: je     23567f9
    0x23567d9: cmp    eax,0xe7d909fe
    0x23567de: jne    23567fc
    0x23567e0: mov    ebp,DWORD PTR [rbx+0x10]
    0x23567e3: jmp    23567fc
    0x23567e5: mov    ebp,DWORD PTR [rbx+0x18]
    0x23567e8: jmp    23567fc
    0x23567ea: mov    ebp,DWORD PTR [rbx+0x14]
    0x23567ed: jmp    23567fc
    0x23567ef: mov    ebp,DWORD PTR [rbx+0x2c]
    0x23567f2: jmp    23567fc
    0x23567f4: mov    ebp,DWORD PTR [rbx+0x28]
    0x23567f7: jmp    23567fc
    0x23567f9: mov    ebp,DWORD PTR [rbx+0x1c]
    0x23567fc: mov    eax,ebp
    0x23567fe: add    rsp,0x8
    0x2356802: pop    rbx
    0x2356803: pop    rbp
    0x2356804: ret
    */
    throw "TODO: reconstruct 0x2356720";
}
#endif // XP2 scaffold
