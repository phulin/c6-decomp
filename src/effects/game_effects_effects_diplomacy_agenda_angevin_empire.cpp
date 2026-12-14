
#if 0 // XP2 scaffold
// GameEffects::Effects::DiplomacyAgendaAngevinEmpire
// XP2 pending 0x24388a0
GameEffects::Effects::DiplomacyAgendaAngevinEmpire::~DiplomacyAgendaAngevinEmpire() {
    /* XP2 assembly
    0x24388a0: push   rbx
    0x24388a1: mov    rbx,rdi
    0x24388a4: call   1e2ba10 <GameEffects::Effects::DiplomacySimpleEffect::~DiplomacySimpleEffect()@plt>
    0x24388a9: mov    rdi,rbx
    0x24388ac: pop    rbx
    0x24388ad: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24388a0";
}
// XP2 pending 0x2618fe0
GameEffects::Effects::DiplomacyAgendaAngevinEmpire::DiplomacyAgendaAngevinEmpire() {
    /* XP2 assembly
    0x2618fe0: push   rbx
    0x2618fe1: mov    rbx,rdi
    0x2618fe4: call   1f6ef40 <GameEffects::Effects::DiplomacySimpleEffect::DiplomacySimpleEffect()@plt>
    0x2618fe9: mov    rax,QWORD PTR [rip+0x14f0ab8]        # 3b09aa8 <vtable for GameEffects::Effects::DiplomacyAgendaAngevinEmpire+0xab9f0>
    0x2618ff0: add    rax,0x10
    0x2618ff4: mov    QWORD PTR [rbx],rax
    0x2618ff7: pop    rbx
    0x2618ff8: ret
    */
    throw "TODO: reconstruct 0x2618fe0";
}
// XP2 pending 0x23d9e10
const char * GameEffects::Effects::DiplomacyAgendaAngevinEmpire::GetTypeName() {
    /* XP2 assembly
    0x23d9e10: lea    rax,[rip+0xaca3c7]        # 2ea41de <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xeaae>
    0x23d9e17: ret
    */
    throw "TODO: reconstruct 0x23d9e10";
}
// XP2 pending 0x23d9e20
void GameEffects::Effects::DiplomacyAgendaAngevinEmpire::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23d9e20: ret
    */
    throw "TODO: reconstruct 0x23d9e20";
}
// XP2 pending 0x23d9fc0
bool GameEffects::Effects::DiplomacyAgendaAngevinEmpire::Apply(const GameEffects::PlayerReference & object, int modifierId) {
    /* XP2 assembly
    0x23d9fc0: push   rbp
    0x23d9fc1: push   r15
    0x23d9fc3: push   r14
    0x23d9fc5: push   r13
    0x23d9fc7: push   r12
    0x23d9fc9: push   rbx
    0x23d9fca: sub    rsp,0x58
    0x23d9fce: mov    r14d,edx
    0x23d9fd1: mov    rbp,rsi
    0x23d9fd4: mov    r12,rdi
    0x23d9fd7: mov    rdi,QWORD PTR [rbp+0x0]
    0x23d9fdb: call   1e9f910 <GameCore::Player::Instance::IsMajor() const@plt>
    0x23d9fe0: xor    r15d,r15d
    0x23d9fe3: test   al,al
    0x23d9fe5: je     23da216
    0x23d9feb: mov    rdi,r12
    0x23d9fee: call   1e33f80 <GameEffects::Effects::DiplomacyBaseEffect::GetOwner() const@plt>
    0x23d9ff3: mov    rdi,rax
    0x23d9ff6: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x23d9ffb: mov    rdi,rax
    0x23d9ffe: call   1eed140 <GameCore::Player::Cities::GetCount() const@plt>
    0x23da003: test   eax,eax
    0x23da005: je     23da216
    0x23da00b: mov    DWORD PTR [rsp+0x4],r14d
    0x23da010: call   1ebacf0 <GameCore::Context::Globals::GetParameters()@plt>
    0x23da015: mov    rdi,rax
    0x23da018: call   1f945c0 <GameCore::Game::GlobalParameters::DIPLOMACY_ADJACENT_EMPIRE_RANGE() const@plt>
    0x23da01d: mov    r14d,eax
    0x23da020: call   1ebacf0 <GameCore::Context::Globals::GetParameters()@plt>
    0x23da025: mov    rdi,rax
    0x23da028: call   1ed3dd0 <GameCore::Game::GlobalParameters::DIPLOMACY_ADJACENT_EMPIRE_CITIES_REQUIRED() const@plt>
    0x23da02d: mov    DWORD PTR [rsp+0x2c],eax
    0x23da031: mov    rdi,r12
    0x23da034: call   1e33f80 <GameEffects::Effects::DiplomacyBaseEffect::GetOwner() const@plt>
    0x23da039: mov    rdi,rax
    0x23da03c: call   1f08f10 <GameCore::Player::Instance::GetStats() const@plt>
    0x23da041: mov    rdi,rax
    0x23da044: call   1f5d650 <GameCore::Player::Stats::GetPopulation() const@plt>
    0x23da049: mov    ebx,eax
    0x23da04b: mov    rdi,r12
    0x23da04e: call   1e33f80 <GameEffects::Effects::DiplomacyBaseEffect::GetOwner() const@plt>
    0x23da053: mov    rdi,rax
    0x23da056: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x23da05b: mov    rdi,rax
    0x23da05e: call   1eed140 <GameCore::Player::Cities::GetCount() const@plt>
    0x23da063: mov    ecx,eax
    0x23da065: xor    r15d,r15d
    0x23da068: xor    edx,edx
    0x23da06a: mov    eax,ebx
    0x23da06c: div    ecx
    0x23da06e: mov    DWORD PTR [rsp+0x24],eax
    0x23da072: mov    QWORD PTR [rsp+0x10],rbp
    0x23da077: mov    rdi,QWORD PTR [rbp+0x0]
    0x23da07b: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x23da080: mov    rbp,rax
    0x23da083: mov    rdi,rbp
    0x23da086: call   1f00c70 <GameCore::Player::Cities::begin() const@plt>
    0x23da08b: mov    QWORD PTR [rsp+0x18],rax
    0x23da090: mov    rdi,rbp
    0x23da093: call   1f27f60 <GameCore::Player::Cities::end() const@plt>
    0x23da098: mov    QWORD PTR [rsp+0x40],rax
    0x23da09d: lea    rdi,[rsp+0x18]
    0x23da0a2: lea    rsi,[rsp+0x40]
    0x23da0a7: call   1e9e500 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x23da0ac: test   al,al
    0x23da0ae: je     23da20c
    0x23da0b4: mov    DWORD PTR [rsp+0x28],r14d
    0x23da0b9: mov    DWORD PTR [rsp+0xc],0x0
    0x23da0c1: lea    rbp,[rsp+0x18]
    0x23da0c6: lea    r15,[rsp+0x50]
    0x23da0cb: lea    r13,[rsp+0x48]
    0x23da0d0: mov    DWORD PTR [rsp+0x8],0x0
    0x23da0d8: mov    QWORD PTR [rsp+0x30],r12
    0x23da0dd: nop    DWORD PTR [rax]
    0x23da0e0: mov    rdi,rbp
    0x23da0e3: call   1e8c370 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator*() const@plt>
    0x23da0e8: mov    QWORD PTR [rsp+0x38],rax
    0x23da0ed: mov    rdi,r12
    0x23da0f0: call   1e33f80 <GameEffects::Effects::DiplomacyBaseEffect::GetOwner() const@plt>
    0x23da0f5: mov    rdi,rax
    0x23da0f8: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x23da0fd: mov    r14,r13
    0x23da100: mov    r13,rax
    0x23da103: mov    rdi,r13
    0x23da106: call   1f00c70 <GameCore::Player::Cities::begin() const@plt>
    0x23da10b: mov    QWORD PTR [rsp+0x50],rax
    0x23da110: mov    rdi,r13
    0x23da113: mov    r13,r14
    0x23da116: call   1f27f60 <GameCore::Player::Cities::end() const@plt>
    0x23da11b: mov    QWORD PTR [rsp+0x48],rax
    0x23da120: mov    rdi,r15
    0x23da123: mov    rsi,r13
    0x23da126: call   1e9e500 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x23da12b: mov    ebp,0x0
    0x23da130: test   al,al
    0x23da132: mov    r12d,DWORD PTR [rsp+0x28]
    0x23da137: je     23da19a
    0x23da139: xor    ebp,ebp
    0x23da13b: nop    DWORD PTR [rax+rax*1+0x0]
    0x23da140: mov    rdi,r15
    0x23da143: call   1e8c370 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator*() const@plt>
    0x23da148: mov    rbx,rax
    0x23da14b: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x23da150: mov    r13,rax
    0x23da153: mov    rdi,rbx
    0x23da156: call   1eb8090 <GameCore::City::IInstance::GetLocation() const@plt>
    0x23da15b: mov    rbx,rax
    0x23da15e: mov    rdi,QWORD PTR [rsp+0x38]
    0x23da163: call   1eb8090 <GameCore::City::IInstance::GetLocation() const@plt>
    0x23da168: mov    rdi,r13
    0x23da16b: mov    r13,r14
    0x23da16e: mov    rsi,rbx
    0x23da171: mov    rdx,rax
    0x23da174: call   1efc160 <GameCore::Map::IInstance::GetPlotDistance(GameCore::PlotCoord const&, GameCore::PlotCoord const&) const@plt>
    0x23da179: xor    ecx,ecx
    0x23da17b: cmp    eax,r12d
    0x23da17e: setle  cl
    0x23da181: add    ebp,ecx
    0x23da183: mov    rdi,r15
    0x23da186: call   1f360a0 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator++()@plt>
    0x23da18b: mov    rdi,r15
    0x23da18e: mov    rsi,r13
    0x23da191: call   1e9e500 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x23da196: test   al,al
    0x23da198: jne    23da140
    0x23da19a: mov    rdi,QWORD PTR [rsp+0x38]
    0x23da19f: cmp    ebp,DWORD PTR [rsp+0x2c]
    0x23da1a3: jl     23da1b3
    0x23da1a5: add    DWORD PTR [rsp+0xc],0x1
    0x23da1aa: call   1fb9540 <GameCore::City::Instance::GetPopulation() const@plt>
    0x23da1af: add    DWORD PTR [rsp+0x8],eax
    0x23da1b3: mov    r12,QWORD PTR [rsp+0x30]
    0x23da1b8: lea    rbp,[rsp+0x18]
    0x23da1bd: mov    rdi,rbp
    0x23da1c0: call   1f360a0 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator++()@plt>
    0x23da1c5: mov    rdi,rbp
    0x23da1c8: lea    rsi,[rsp+0x40]
    0x23da1cd: call   1e9e500 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x23da1d2: test   al,al
    0x23da1d4: jne    23da0e0
    0x23da1da: xor    r15d,r15d
    0x23da1dd: mov    ecx,DWORD PTR [rsp+0xc]
    0x23da1e1: test   ecx,ecx
    0x23da1e3: jle    23da20c
    0x23da1e5: mov    eax,DWORD PTR [rsp+0x8]
    0x23da1e9: cdq
    0x23da1ea: idiv   ecx
    0x23da1ec: cvtsi2ss xmm0,eax
    0x23da1f0: mov    eax,DWORD PTR [rsp+0x24]
    0x23da1f4: cvtsi2ss xmm1,eax
    0x23da1f8: divss  xmm0,xmm1
    0x23da1fc: ucomiss xmm0,DWORD PTR [r12+0x78]
    0x23da202: jbe    23da240
    0x23da204: mov    r15d,DWORD PTR [r12+0x80]
    0x23da20c: mov    r14d,DWORD PTR [rsp+0x4]
    0x23da211: mov    rbp,QWORD PTR [rsp+0x10]
    0x23da216: mov    rdi,r12
    0x23da219: mov    esi,r15d
    0x23da21c: call   1e8af70 <GameEffects::Effects::DiplomacyBaseEffect::SetModifierValue(int)@plt>
    0x23da221: mov    rdi,r12
    0x23da224: mov    rsi,rbp
    0x23da227: mov    edx,r14d
    0x23da22a: call   1f1e1b0 <GameEffects::Effects::DiplomacySimpleEffect::Apply(GameCore::Player::Instance* const&, int)@plt>
    0x23da22f: mov    al,0x1
    0x23da231: add    rsp,0x58
    0x23da235: pop    rbx
    0x23da236: pop    r12
    0x23da238: pop    r13
    0x23da23a: pop    r14
    0x23da23c: pop    r15
    0x23da23e: pop    rbp
    0x23da23f: ret
    0x23da240: movss  xmm1,DWORD PTR [r12+0x7c]
    0x23da247: ucomiss xmm1,xmm0
    0x23da24a: mov    r14d,DWORD PTR [rsp+0x4]
    0x23da24f: mov    rbp,QWORD PTR [rsp+0x10]
    0x23da254: jbe    23da216
    0x23da256: mov    r15d,DWORD PTR [r12+0x84]
    0x23da25e: jmp    23da216
    */
    throw "TODO: reconstruct 0x23d9fc0";
}
// XP2 pending 0x23da260
bool GameEffects::Effects::DiplomacyAgendaAngevinEmpire::Remove(const GameEffects::PlayerReference & object, int modifierId) {
    /* XP2 assembly
    0x23da260: mov    al,0x1
    0x23da262: ret
    */
    throw "TODO: reconstruct 0x23da260";
}
// XP2 pending 0x24388c0
const char * GameEffects::Effects::DiplomacyAgendaAngevinEmpire::GetEffectNameTextKey(GameCore::PlayerTypes other) const {
    /* XP2 assembly
    0x24388c0: lea    rax,[rip+0xa6d411]        # 2ea5cd8 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x105a8>
    0x24388c7: ret
    */
    throw "TODO: reconstruct 0x24388c0";
}
// XP2 pending 0x23d9e30
bool GameEffects::Effects::DiplomacyAgendaAngevinEmpire::DiplomacySimpleEffect_Initialize(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x23d9e30: push   rbx
    0x23d9e31: sub    rsp,0x70
    0x23d9e35: mov    rbx,rdi
    0x23d9e38: lea    rdi,[rsp+0x10]
    0x23d9e3d: call   1eb32b0 <GameEffects::ArgumentProcessor::ArgumentProcessor(GameEffects::EffectParameters const&)@plt>
    0x23d9e42: lea    rsi,[rip+0xaca3bc]        # 2ea4205 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xead5>
    0x23d9e49: lea    rdi,[rsp+0x60]
    0x23d9e4e: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x23d9e53: mov    rdi,rsp
    0x23d9e56: mov    esi,0x6e
    0x23d9e5b: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x23d9e60: mov    rdx,QWORD PTR [rsp+0x60]
    0x23d9e65: mov    rcx,QWORD PTR [rsp+0x68]
    0x23d9e6a: lea    rdi,[rsp+0x8]
    0x23d9e6f: lea    rsi,[rsp+0x10]
    0x23d9e74: mov    r8,rsp
    0x23d9e77: call   1ebcf80 <GameEffects::ArgumentProcessor::GetNumericValue(eastl::basic_string_view<char>, FixedPointT<8u> const&) const@plt>
    0x23d9e7c: lea    rdi,[rsp+0x8]
    0x23d9e81: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x23d9e86: cvtsi2ss xmm0,eax
    0x23d9e8a: mulss  xmm0,DWORD PTR [rip+0xa23cf2]        # 2dfdb84 <typeinfo name for std::__1::__function::__base<GameCore::AI::OffTurnProcessingStatus ()>+0x54>
    0x23d9e92: movss  DWORD PTR [rbx+0x78],xmm0
    0x23d9e97: lea    rsi,[rip+0xaca37f]        # 2ea421d <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xeaed>
    0x23d9e9e: lea    rdi,[rsp+0x50]
    0x23d9ea3: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x23d9ea8: mov    rdi,rsp
    0x23d9eab: mov    esi,0x46
    0x23d9eb0: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x23d9eb5: mov    rdx,QWORD PTR [rsp+0x50]
    0x23d9eba: mov    rcx,QWORD PTR [rsp+0x58]
    0x23d9ebf: lea    rdi,[rsp+0x8]
    0x23d9ec4: lea    rsi,[rsp+0x10]
    0x23d9ec9: mov    r8,rsp
    0x23d9ecc: call   1ebcf80 <GameEffects::ArgumentProcessor::GetNumericValue(eastl::basic_string_view<char>, FixedPointT<8u> const&) const@plt>
    0x23d9ed1: lea    rdi,[rsp+0x8]
    0x23d9ed6: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x23d9edb: xorps  xmm0,xmm0
    0x23d9ede: cvtsi2ss xmm0,eax
    0x23d9ee2: mulss  xmm0,DWORD PTR [rip+0xa23c9a]        # 2dfdb84 <typeinfo name for std::__1::__function::__base<GameCore::AI::OffTurnProcessingStatus ()>+0x54>
    0x23d9eea: movss  DWORD PTR [rbx+0x7c],xmm0
    0x23d9eef: lea    rsi,[rip+0xac035e]        # 2e9a254 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x4b24>
    0x23d9ef6: lea    rdi,[rsp+0x40]
    0x23d9efb: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x23d9f00: mov    rdi,rsp
    0x23d9f03: mov    esi,0x8
    0x23d9f08: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x23d9f0d: mov    rdx,QWORD PTR [rsp+0x40]
    0x23d9f12: mov    rcx,QWORD PTR [rsp+0x48]
    0x23d9f17: lea    rdi,[rsp+0x8]
    0x23d9f1c: lea    rsi,[rsp+0x10]
    0x23d9f21: mov    r8,rsp
    0x23d9f24: call   1ebcf80 <GameEffects::ArgumentProcessor::GetNumericValue(eastl::basic_string_view<char>, FixedPointT<8u> const&) const@plt>
    0x23d9f29: lea    rdi,[rsp+0x8]
    0x23d9f2e: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x23d9f33: mov    DWORD PTR [rbx+0x80],eax
    0x23d9f39: lea    rsi,[rip+0xac0327]        # 2e9a267 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x4b37>
    0x23d9f40: lea    rdi,[rsp+0x30]
    0x23d9f45: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x23d9f4a: mov    rdi,rsp
    0x23d9f4d: mov    esi,0xfffffff8
    0x23d9f52: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x23d9f57: mov    rdx,QWORD PTR [rsp+0x30]
    0x23d9f5c: mov    rcx,QWORD PTR [rsp+0x38]
    0x23d9f61: lea    rdi,[rsp+0x8]
    0x23d9f66: lea    rsi,[rsp+0x10]
    0x23d9f6b: mov    r8,rsp
    0x23d9f6e: call   1ebcf80 <GameEffects::ArgumentProcessor::GetNumericValue(eastl::basic_string_view<char>, FixedPointT<8u> const&) const@plt>
    0x23d9f73: lea    rdi,[rsp+0x8]
    0x23d9f78: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x23d9f7d: mov    DWORD PTR [rbx+0x84],eax
    0x23d9f83: lea    rdi,[rsp+0x10]
    0x23d9f88: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x23d9f8d: mov    al,0x1
    0x23d9f8f: add    rsp,0x70
    0x23d9f93: pop    rbx
    0x23d9f94: ret
    0x23d9f95: jmp    23d9fa3
    0x23d9f97: jmp    23d9fa3
    0x23d9f99: jmp    23d9fa3
    0x23d9f9b: jmp    23d9fa3
    0x23d9f9d: jmp    23d9fa3
    0x23d9f9f: jmp    23d9fa3
    0x23d9fa1: jmp    23d9fa3
    0x23d9fa3: mov    rbx,rax
    0x23d9fa6: lea    rdi,[rsp+0x10]
    0x23d9fab: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x23d9fb0: mov    rdi,rbx
    0x23d9fb3: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x23d9e30";
}
#endif // XP2 scaffold
