
#if 0 // XP2 scaffold
// GameEffects::Effects::DiplomacyAgendaKaitiakitanga
// XP2 pending 0x2438960
GameEffects::Effects::DiplomacyAgendaKaitiakitanga::~DiplomacyAgendaKaitiakitanga() {
    /* XP2 assembly
    0x2438960: push   rbx
    0x2438961: mov    rbx,rdi
    0x2438964: call   1e2ba10 <GameEffects::Effects::DiplomacySimpleEffect::~DiplomacySimpleEffect()@plt>
    0x2438969: mov    rdi,rbx
    0x243896c: pop    rbx
    0x243896d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2438960";
}
// XP2 pending 0x261a720
GameEffects::Effects::DiplomacyAgendaKaitiakitanga::DiplomacyAgendaKaitiakitanga() {
    /* XP2 assembly
    0x261a720: push   rbx
    0x261a721: mov    rbx,rdi
    0x261a724: call   1f6ef40 <GameEffects::Effects::DiplomacySimpleEffect::DiplomacySimpleEffect()@plt>
    0x261a729: mov    rax,QWORD PTR [rip+0x1501968]        # 3b1c098 <vtable for GameEffects::Effects::DiplomacyAgendaKaitiakitanga+0xbdce0>
    0x261a730: add    rax,0x10
    0x261a734: mov    QWORD PTR [rbx],rax
    0x261a737: pop    rbx
    0x261a738: ret
    */
    throw "TODO: reconstruct 0x261a720";
}
// XP2 pending 0x23daca0
const char * GameEffects::Effects::DiplomacyAgendaKaitiakitanga::GetTypeName() {
    /* XP2 assembly
    0x23daca0: lea    rax,[rip+0xac9680]        # 2ea4327 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xebf7>
    0x23daca7: ret
    */
    throw "TODO: reconstruct 0x23daca0";
}
// XP2 pending 0x23dacb0
void GameEffects::Effects::DiplomacyAgendaKaitiakitanga::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23dacb0: ret
    */
    throw "TODO: reconstruct 0x23dacb0";
}
// XP2 pending 0x23dae50
bool GameEffects::Effects::DiplomacyAgendaKaitiakitanga::Apply(const GameEffects::PlayerReference & object, int modifierId) {
    /* XP2 assembly
    0x23dae50: push   rbp
    0x23dae51: push   r15
    0x23dae53: push   r14
    0x23dae55: push   r13
    0x23dae57: push   r12
    0x23dae59: push   rbx
    0x23dae5a: sub    rsp,0x48
    0x23dae5e: mov    ebx,edx
    0x23dae60: mov    r14,rdi
    0x23dae63: mov    QWORD PTR [rsp+0x18],rsi
    0x23dae68: mov    rdi,QWORD PTR [rsi]
    0x23dae6b: call   1e9f910 <GameCore::Player::Instance::IsMajor() const@plt>
    0x23dae70: xor    esi,esi
    0x23dae72: test   al,al
    0x23dae74: je     23db389
    0x23dae7a: mov    DWORD PTR [rsp+0x40],ebx
    0x23dae7e: mov    rdi,r14
    0x23dae81: call   1e33f80 <GameEffects::Effects::DiplomacyBaseEffect::GetOwner() const@plt>
    0x23dae86: mov    rdi,rax
    0x23dae89: call   1f08f10 <GameCore::Player::Instance::GetStats() const@plt>
    0x23dae8e: mov    rbx,rax
    0x23dae91: mov    rax,QWORD PTR [rsp+0x18]
    0x23dae96: mov    rdi,QWORD PTR [rax]
    0x23dae99: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x23dae9e: mov    rdi,rbx
    0x23daea1: mov    esi,eax
    0x23daea3: call   1f04860 <GameCore::Player::Stats::GetMetOtherPlayerPlotFeatureRemovedCount(GameCore::PlayerTypes) const@plt>
    0x23daea8: mov    DWORD PTR [rsp+0xc],eax
    0x23daeac: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x23daeb1: mov    rdi,rax
    0x23daeb4: call   1ee92e0 <GameCore::Player::Manager::GetAliveMajors() const@plt>
    0x23daeb9: mov    rbp,rax
    0x23daebc: mov    rdi,rbp
    0x23daebf: call   1e21510 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::begin() const@plt>
    0x23daec4: mov    rbx,rax
    0x23daec7: mov    rdi,rbp
    0x23daeca: call   1e08e80 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::end() const@plt>
    0x23daecf: mov    r12,rax
    0x23daed2: mov    DWORD PTR [rsp+0x2c],0x1
    0x23daeda: mov    DWORD PTR [rsp+0x28],0x1
    0x23daee2: mov    DWORD PTR [rsp+0x20],0x1
    0x23daeea: cmp    rbx,r12
    0x23daeed: je     23daf6a
    0x23daeef: mov    DWORD PTR [rsp+0x20],0x1
    0x23daef7: mov    DWORD PTR [rsp+0x28],0x1
    0x23daeff: nop
    0x23daf00: mov    r13,QWORD PTR [rbx]
    0x23daf03: mov    rdi,r13
    0x23daf06: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x23daf0b: mov    ebp,eax
    0x23daf0d: mov    rax,QWORD PTR [rsp+0x18]
    0x23daf12: mov    rdi,QWORD PTR [rax]
    0x23daf15: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x23daf1a: cmp    ebp,eax
    0x23daf1c: je     23daf61
    0x23daf1e: mov    rdi,r13
    0x23daf21: call   1e9f910 <GameCore::Player::Instance::IsMajor() const@plt>
    0x23daf26: test   al,al
    0x23daf28: je     23daf61
    0x23daf2a: add    DWORD PTR [rsp+0x20],0x1
    0x23daf2f: mov    rdi,r14
    0x23daf32: call   1e33f80 <GameEffects::Effects::DiplomacyBaseEffect::GetOwner() const@plt>
    0x23daf37: mov    rdi,rax
    0x23daf3a: call   1f08f10 <GameCore::Player::Instance::GetStats() const@plt>
    0x23daf3f: mov    rbp,rax
    0x23daf42: mov    rdi,r13
    0x23daf45: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x23daf4a: mov    rdi,rbp
    0x23daf4d: mov    esi,eax
    0x23daf4f: call   1f04860 <GameCore::Player::Stats::GetMetOtherPlayerPlotFeatureRemovedCount(GameCore::PlayerTypes) const@plt>
    0x23daf54: xor    ecx,ecx
    0x23daf56: cmp    eax,DWORD PTR [rsp+0xc]
    0x23daf5a: setle  cl
    0x23daf5d: add    DWORD PTR [rsp+0x28],ecx
    0x23daf61: add    rbx,0x8
    0x23daf65: cmp    r12,rbx
    0x23daf68: jne    23daf00
    0x23daf6a: mov    QWORD PTR [rsp+0x38],r14
    0x23daf6f: mov    rdi,r14
    0x23daf72: call   1e33f80 <GameEffects::Effects::DiplomacyBaseEffect::GetOwner() const@plt>
    0x23daf77: mov    rdi,rax
    0x23daf7a: call   1f08f10 <GameCore::Player::Instance::GetStats() const@plt>
    0x23daf7f: mov    rbx,rax
    0x23daf82: mov    rax,QWORD PTR [rsp+0x18]
    0x23daf87: mov    rdi,QWORD PTR [rax]
    0x23daf8a: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x23daf8f: mov    rdi,rbx
    0x23daf92: mov    esi,eax
    0x23daf94: call   1e49f60 <GameCore::Player::Stats::GetMetOtherPlayerPlacedForestCount(GameCore::PlayerTypes) const@plt>
    0x23daf99: mov    r15d,eax
    0x23daf9c: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x23dafa1: mov    rdi,rax
    0x23dafa4: call   1ee92e0 <GameCore::Player::Manager::GetAliveMajors() const@plt>
    0x23dafa9: mov    rbx,rax
    0x23dafac: mov    rdi,rbx
    0x23dafaf: call   1e21510 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::begin() const@plt>
    0x23dafb4: mov    rbp,rax
    0x23dafb7: mov    rdi,rbx
    0x23dafba: call   1e08e80 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::end() const@plt>
    0x23dafbf: mov    QWORD PTR [rsp+0x30],rax
    0x23dafc4: cmp    rbp,rax
    0x23dafc7: je     23db07e
    0x23dafcd: mov    DWORD PTR [rsp+0x2c],0x1
    0x23dafd5: mov    DWORD PTR [rsp+0x14],r15d
    0x23dafda: mov    rbx,QWORD PTR [rsp+0x30]
    0x23dafdf: nop
    0x23dafe0: mov    r13,QWORD PTR [rbp+0x0]
    0x23dafe4: mov    rdi,r13
    0x23dafe7: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x23dafec: mov    r12d,eax
    0x23dafef: mov    rax,QWORD PTR [rsp+0x18]
    0x23daff4: mov    rdi,QWORD PTR [rax]
    0x23daff7: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x23daffc: cmp    r12d,eax
    0x23dafff: je     23db071
    0x23db001: mov    rdi,r13
    0x23db004: call   1e9f910 <GameCore::Player::Instance::IsMajor() const@plt>
    0x23db009: test   al,al
    0x23db00b: je     23db071
    0x23db00d: mov    r12,QWORD PTR [rsp+0x38]
    0x23db012: mov    rdi,r12
    0x23db015: call   1e33f80 <GameEffects::Effects::DiplomacyBaseEffect::GetOwner() const@plt>
    0x23db01a: mov    rdi,rax
    0x23db01d: call   1f08f10 <GameCore::Player::Instance::GetStats() const@plt>
    0x23db022: mov    rbx,rax
    0x23db025: mov    rdi,r13
    0x23db028: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x23db02d: mov    rdi,rbx
    0x23db030: mov    esi,eax
    0x23db032: call   1e49f60 <GameCore::Player::Stats::GetMetOtherPlayerPlacedForestCount(GameCore::PlayerTypes) const@plt>
    0x23db037: xor    ecx,ecx
    0x23db039: cmp    eax,DWORD PTR [rsp+0x14]
    0x23db03d: setg   cl
    0x23db040: add    DWORD PTR [rsp+0x2c],ecx
    0x23db044: mov    rdi,r12
    0x23db047: call   1e33f80 <GameEffects::Effects::DiplomacyBaseEffect::GetOwner() const@plt>
    0x23db04c: mov    rdi,rax
    0x23db04f: call   1f08f10 <GameCore::Player::Instance::GetStats() const@plt>
    0x23db054: mov    rbx,rax
    0x23db057: mov    rdi,r13
    0x23db05a: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x23db05f: mov    rdi,rbx
    0x23db062: mov    rbx,QWORD PTR [rsp+0x30]
    0x23db067: mov    esi,eax
    0x23db069: call   1e49f60 <GameCore::Player::Stats::GetMetOtherPlayerPlacedForestCount(GameCore::PlayerTypes) const@plt>
    0x23db06e: add    r15d,eax
    0x23db071: add    rbp,0x8
    0x23db075: cmp    rbx,rbp
    0x23db078: jne    23dafe0
    0x23db07e: cmp    DWORD PTR [rsp+0xc],0x0
    0x23db083: setg   BYTE PTR [rsp+0x13]
    0x23db088: mov    DWORD PTR [rsp+0x44],r15d
    0x23db08d: test   r15d,r15d
    0x23db090: setg   BYTE PTR [rsp+0x12]
    0x23db095: mov    rdi,QWORD PTR [rsp+0x38]
    0x23db09a: call   1e33f80 <GameEffects::Effects::DiplomacyBaseEffect::GetOwner() const@plt>
    0x23db09f: mov    rdi,rax
    0x23db0a2: call   1f08f10 <GameCore::Player::Instance::GetStats() const@plt>
    0x23db0a7: mov    rbx,rax
    0x23db0aa: mov    rax,QWORD PTR [rsp+0x18]
    0x23db0af: mov    rdi,QWORD PTR [rax]
    0x23db0b2: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x23db0b7: mov    rdi,rbx
    0x23db0ba: mov    esi,eax
    0x23db0bc: call   1e24410 <GameCore::Player::Stats::GetMetOtherPlayerParkConstructedCount(GameCore::PlayerTypes) const@plt>
    0x23db0c1: mov    r14d,eax
    0x23db0c4: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x23db0c9: mov    rdi,rax
    0x23db0cc: call   1ee92e0 <GameCore::Player::Manager::GetAliveMajors() const@plt>
    0x23db0d1: mov    rbx,rax
    0x23db0d4: mov    rdi,rbx
    0x23db0d7: call   1e21510 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::begin() const@plt>
    0x23db0dc: mov    rbp,rax
    0x23db0df: mov    rdi,rbx
    0x23db0e2: call   1e08e80 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::end() const@plt>
    0x23db0e7: mov    r13,rax
    0x23db0ea: mov    DWORD PTR [rsp+0x30],0x1
    0x23db0f2: cmp    rbp,r13
    0x23db0f5: je     23db1b5
    0x23db0fb: mov    DWORD PTR [rsp+0x14],0x1
    0x23db103: mov    DWORD PTR [rsp+0x24],r14d
    0x23db108: mov    DWORD PTR [rsp+0xc],r14d
    0x23db10d: mov    r12,QWORD PTR [rsp+0x38]
    0x23db112: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x23db120: mov    r14,QWORD PTR [rbp+0x0]
    0x23db124: mov    rdi,r14
    0x23db127: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x23db12c: mov    ebx,eax
    0x23db12e: mov    rax,QWORD PTR [rsp+0x18]
    0x23db133: mov    rdi,QWORD PTR [rax]
    0x23db136: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x23db13b: cmp    ebx,eax
    0x23db13d: je     23db1a6
    0x23db13f: mov    rdi,r14
    0x23db142: call   1e9f910 <GameCore::Player::Instance::IsMajor() const@plt>
    0x23db147: test   al,al
    0x23db149: je     23db1a6
    0x23db14b: mov    rdi,r12
    0x23db14e: call   1e33f80 <GameEffects::Effects::DiplomacyBaseEffect::GetOwner() const@plt>
    0x23db153: mov    rdi,rax
    0x23db156: call   1f08f10 <GameCore::Player::Instance::GetStats() const@plt>
    0x23db15b: mov    rbx,rax
    0x23db15e: mov    rdi,r14
    0x23db161: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x23db166: mov    rdi,rbx
    0x23db169: mov    esi,eax
    0x23db16b: call   1e24410 <GameCore::Player::Stats::GetMetOtherPlayerParkConstructedCount(GameCore::PlayerTypes) const@plt>
    0x23db170: xor    ecx,ecx
    0x23db172: cmp    eax,DWORD PTR [rsp+0x24]
    0x23db176: setg   cl
    0x23db179: add    DWORD PTR [rsp+0x14],ecx
    0x23db17d: mov    rdi,r12
    0x23db180: call   1e33f80 <GameEffects::Effects::DiplomacyBaseEffect::GetOwner() const@plt>
    0x23db185: mov    rdi,rax
    0x23db188: call   1f08f10 <GameCore::Player::Instance::GetStats() const@plt>
    0x23db18d: mov    rbx,rax
    0x23db190: mov    rdi,r14
    0x23db193: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x23db198: mov    rdi,rbx
    0x23db19b: mov    esi,eax
    0x23db19d: call   1e24410 <GameCore::Player::Stats::GetMetOtherPlayerParkConstructedCount(GameCore::PlayerTypes) const@plt>
    0x23db1a2: add    DWORD PTR [rsp+0xc],eax
    0x23db1a6: add    rbp,0x8
    0x23db1aa: cmp    r13,rbp
    0x23db1ad: jne    23db120
    0x23db1b3: jmp    23db1c2
    0x23db1b5: mov    DWORD PTR [rsp+0x14],0x1
    0x23db1bd: mov    DWORD PTR [rsp+0xc],r14d
    0x23db1c2: cmp    DWORD PTR [rsp+0xc],0x0
    0x23db1c7: setg   BYTE PTR [rsp+0x11]
    0x23db1cc: call   1f36760 <GameCore::Game::Climate::Manager::Get()@plt>
    0x23db1d1: mov    rbx,rax
    0x23db1d4: mov    rax,QWORD PTR [rsp+0x18]
    0x23db1d9: mov    rdi,QWORD PTR [rax]
    0x23db1dc: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x23db1e1: xor    edx,edx
    0x23db1e3: mov    rdi,rbx
    0x23db1e6: mov    esi,eax
    0x23db1e8: call   1f5f7f0 <GameCore::Game::Climate::Manager::GetPlayerCO2Footprint(GameCore::PlayerTypes, bool) const@plt>
    0x23db1ed: mov    r13d,eax
    0x23db1f0: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x23db1f5: mov    rdi,rax
    0x23db1f8: call   1ee92e0 <GameCore::Player::Manager::GetAliveMajors() const@plt>
    0x23db1fd: mov    rbp,rax
    0x23db200: mov    rdi,rbp
    0x23db203: call   1e21510 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::begin() const@plt>
    0x23db208: mov    rbx,rax
    0x23db20b: mov    rdi,rbp
    0x23db20e: call   1e08e80 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::end() const@plt>
    0x23db213: mov    r14,rax
    0x23db216: cmp    rbx,r14
    0x23db219: je     23db2ab
    0x23db21f: mov    DWORD PTR [rsp+0x30],0x1
    0x23db227: mov    DWORD PTR [rsp+0x24],r13d
    0x23db22c: nop    DWORD PTR [rax+0x0]
    0x23db230: mov    r12,QWORD PTR [rbx]
    0x23db233: mov    rdi,r12
    0x23db236: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x23db23b: mov    ebp,eax
    0x23db23d: mov    rax,QWORD PTR [rsp+0x18]
    0x23db242: mov    rdi,QWORD PTR [rax]
    0x23db245: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x23db24a: cmp    ebp,eax
    0x23db24c: je     23db2a2
    0x23db24e: mov    rdi,r12
    0x23db251: call   1e9f910 <GameCore::Player::Instance::IsMajor() const@plt>
    0x23db256: test   al,al
    0x23db258: je     23db2a2
    0x23db25a: call   1f36760 <GameCore::Game::Climate::Manager::Get()@plt>
    0x23db25f: mov    rbp,rax
    0x23db262: mov    rdi,r12
    0x23db265: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x23db26a: xor    edx,edx
    0x23db26c: mov    rdi,rbp
    0x23db26f: mov    esi,eax
    0x23db271: call   1f5f7f0 <GameCore::Game::Climate::Manager::GetPlayerCO2Footprint(GameCore::PlayerTypes, bool) const@plt>
    0x23db276: xor    ecx,ecx
    0x23db278: cmp    eax,DWORD PTR [rsp+0x24]
    0x23db27c: setle  cl
    0x23db27f: add    DWORD PTR [rsp+0x30],ecx
    0x23db283: call   1f36760 <GameCore::Game::Climate::Manager::Get()@plt>
    0x23db288: mov    rbp,rax
    0x23db28b: mov    rdi,r12
    0x23db28e: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x23db293: xor    edx,edx
    0x23db295: mov    rdi,rbp
    0x23db298: mov    esi,eax
    0x23db29a: call   1f5f7f0 <GameCore::Game::Climate::Manager::GetPlayerCO2Footprint(GameCore::PlayerTypes, bool) const@plt>
    0x23db29f: add    r13d,eax
    0x23db2a2: add    rbx,0x8
    0x23db2a6: cmp    r14,rbx
    0x23db2a9: jne    23db230
    0x23db2ab: test   r13d,r13d
    0x23db2ae: setg   al
    0x23db2b1: cmp    DWORD PTR [rsp+0x20],0x2
    0x23db2b6: jl     23db375
    0x23db2bc: mov    cl,BYTE PTR [rsp+0x13]
    0x23db2c0: or     cl,BYTE PTR [rsp+0x12]
    0x23db2c4: or     cl,BYTE PTR [rsp+0x11]
    0x23db2c8: or     cl,al
    0x23db2ca: mov    ebx,DWORD PTR [rsp+0x40]
    0x23db2ce: mov    r14,QWORD PTR [rsp+0x38]
    0x23db2d3: mov    esi,0x0
    0x23db2d8: je     23db389
    0x23db2de: xor    edi,edi
    0x23db2e0: xor    eax,eax
    0x23db2e2: cmp    DWORD PTR [rsp+0xc],0x0
    0x23db2e7: setg   al
    0x23db2ea: mov    esi,DWORD PTR [rsp+0x14]
    0x23db2ee: cmovle esi,edi
    0x23db2f1: xor    ecx,ecx
    0x23db2f3: cmp    DWORD PTR [rsp+0x44],0x0
    0x23db2f8: mov    edx,DWORD PTR [rsp+0x2c]
    0x23db2fc: cmovle edx,edi
    0x23db2ff: setg   cl
    0x23db302: add    eax,ecx
    0x23db304: add    edx,DWORD PTR [rsp+0x28]
    0x23db308: add    edx,esi
    0x23db30a: xor    ecx,ecx
    0x23db30c: test   r13d,r13d
    0x23db30f: setg   cl
    0x23db312: lea    ecx,[rcx+rax*1+0x1]
    0x23db316: mov    eax,DWORD PTR [rsp+0x30]
    0x23db31a: cmovle eax,edi
    0x23db31d: add    eax,edx
    0x23db31f: cdq
    0x23db320: idiv   ecx
    0x23db322: movss  xmm0,DWORD PTR [rip+0xa1f942]        # 2dfac6c <_fini+0xc98>
    0x23db32a: movaps xmm2,xmm0
    0x23db32d: subss  xmm2,DWORD PTR [r14+0x78]
    0x23db333: mov    ecx,DWORD PTR [rsp+0x20]
    0x23db337: cvtsi2ss xmm1,ecx
    0x23db33b: mulss  xmm2,xmm1
    0x23db33f: cvttss2si ecx,xmm2
    0x23db343: test   ecx,ecx
    0x23db345: mov    edx,0x1
    0x23db34a: cmovg  edx,ecx
    0x23db34d: cmp    eax,edx
    0x23db34f: jle    23db382
    0x23db351: xorps  xmm2,xmm2
    0x23db354: cvtsi2ss xmm2,eax
    0x23db358: subss  xmm0,DWORD PTR [r14+0x7c]
    0x23db35e: mulss  xmm0,xmm1
    0x23db362: ucomiss xmm2,xmm0
    0x23db365: mov    esi,0x0
    0x23db36a: jb     23db389
    0x23db36c: mov    esi,DWORD PTR [r14+0x84]
    0x23db373: jmp    23db389
    0x23db375: mov    ebx,DWORD PTR [rsp+0x40]
    0x23db379: mov    r14,QWORD PTR [rsp+0x38]
    0x23db37e: xor    esi,esi
    0x23db380: jmp    23db389
    0x23db382: mov    esi,DWORD PTR [r14+0x80]
    0x23db389: mov    rdi,r14
    0x23db38c: call   1e8af70 <GameEffects::Effects::DiplomacyBaseEffect::SetModifierValue(int)@plt>
    0x23db391: mov    rdi,r14
    0x23db394: mov    rsi,QWORD PTR [rsp+0x18]
    0x23db399: mov    edx,ebx
    0x23db39b: call   1f1e1b0 <GameEffects::Effects::DiplomacySimpleEffect::Apply(GameCore::Player::Instance* const&, int)@plt>
    0x23db3a0: mov    al,0x1
    0x23db3a2: add    rsp,0x48
    0x23db3a6: pop    rbx
    0x23db3a7: pop    r12
    0x23db3a9: pop    r13
    0x23db3ab: pop    r14
    0x23db3ad: pop    r15
    0x23db3af: pop    rbp
    0x23db3b0: ret
    */
    throw "TODO: reconstruct 0x23dae50";
}
// XP2 pending 0x23db3c0
bool GameEffects::Effects::DiplomacyAgendaKaitiakitanga::Remove(const GameEffects::PlayerReference & object, int modifierId) {
    /* XP2 assembly
    0x23db3c0: mov    al,0x1
    0x23db3c2: ret
    */
    throw "TODO: reconstruct 0x23db3c0";
}
// XP2 pending 0x2438980
const char * GameEffects::Effects::DiplomacyAgendaKaitiakitanga::GetEffectNameTextKey(GameCore::PlayerTypes other) const {
    /* XP2 assembly
    0x2438980: lea    rax,[rip+0xa6d403]        # 2ea5d8a <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x1065a>
    0x2438987: ret
    */
    throw "TODO: reconstruct 0x2438980";
}
// XP2 pending 0x23dacc0
bool GameEffects::Effects::DiplomacyAgendaKaitiakitanga::DiplomacySimpleEffect_Initialize(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x23dacc0: push   rbx
    0x23dacc1: sub    rsp,0x70
    0x23dacc5: mov    rbx,rdi
    0x23dacc8: lea    rdi,[rsp+0x10]
    0x23daccd: call   1eb32b0 <GameEffects::ArgumentProcessor::ArgumentProcessor(GameEffects::EffectParameters const&)@plt>
    0x23dacd2: lea    rsi,[rip+0xabf55c]        # 2e9a235 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x4b05>
    0x23dacd9: lea    rdi,[rsp+0x60]
    0x23dacde: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x23dace3: mov    rdi,rsp
    0x23dace6: mov    esi,0x3c
    0x23daceb: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x23dacf0: mov    rdx,QWORD PTR [rsp+0x60]
    0x23dacf5: mov    rcx,QWORD PTR [rsp+0x68]
    0x23dacfa: lea    rdi,[rsp+0x8]
    0x23dacff: lea    rsi,[rsp+0x10]
    0x23dad04: mov    r8,rsp
    0x23dad07: call   1ebcf80 <GameEffects::ArgumentProcessor::GetNumericValue(eastl::basic_string_view<char>, FixedPointT<8u> const&) const@plt>
    0x23dad0c: lea    rdi,[rsp+0x8]
    0x23dad11: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x23dad16: cvtsi2ss xmm0,eax
    0x23dad1a: mulss  xmm0,DWORD PTR [rip+0xa22e62]        # 2dfdb84 <typeinfo name for std::__1::__function::__base<GameCore::AI::OffTurnProcessingStatus ()>+0x54>
    0x23dad22: movss  DWORD PTR [rbx+0x78],xmm0
    0x23dad27: lea    rsi,[rip+0xabf515]        # 2e9a243 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x4b13>
    0x23dad2e: lea    rdi,[rsp+0x50]
    0x23dad33: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x23dad38: mov    rdi,rsp
    0x23dad3b: mov    esi,0x28
    0x23dad40: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x23dad45: mov    rdx,QWORD PTR [rsp+0x50]
    0x23dad4a: mov    rcx,QWORD PTR [rsp+0x58]
    0x23dad4f: lea    rdi,[rsp+0x8]
    0x23dad54: lea    rsi,[rsp+0x10]
    0x23dad59: mov    r8,rsp
    0x23dad5c: call   1ebcf80 <GameEffects::ArgumentProcessor::GetNumericValue(eastl::basic_string_view<char>, FixedPointT<8u> const&) const@plt>
    0x23dad61: lea    rdi,[rsp+0x8]
    0x23dad66: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x23dad6b: xorps  xmm0,xmm0
    0x23dad6e: cvtsi2ss xmm0,eax
    0x23dad72: mulss  xmm0,DWORD PTR [rip+0xa22e0a]        # 2dfdb84 <typeinfo name for std::__1::__function::__base<GameCore::AI::OffTurnProcessingStatus ()>+0x54>
    0x23dad7a: movss  DWORD PTR [rbx+0x7c],xmm0
    0x23dad7f: lea    rsi,[rip+0xabf4ce]        # 2e9a254 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x4b24>
    0x23dad86: lea    rdi,[rsp+0x40]
    0x23dad8b: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x23dad90: mov    rdi,rsp
    0x23dad93: mov    esi,0x8
    0x23dad98: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x23dad9d: mov    rdx,QWORD PTR [rsp+0x40]
    0x23dada2: mov    rcx,QWORD PTR [rsp+0x48]
    0x23dada7: lea    rdi,[rsp+0x8]
    0x23dadac: lea    rsi,[rsp+0x10]
    0x23dadb1: mov    r8,rsp
    0x23dadb4: call   1ebcf80 <GameEffects::ArgumentProcessor::GetNumericValue(eastl::basic_string_view<char>, FixedPointT<8u> const&) const@plt>
    0x23dadb9: lea    rdi,[rsp+0x8]
    0x23dadbe: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x23dadc3: mov    DWORD PTR [rbx+0x80],eax
    0x23dadc9: lea    rsi,[rip+0xabf497]        # 2e9a267 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x4b37>
    0x23dadd0: lea    rdi,[rsp+0x30]
    0x23dadd5: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x23dadda: mov    rdi,rsp
    0x23daddd: mov    esi,0xfffffff8
    0x23dade2: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x23dade7: mov    rdx,QWORD PTR [rsp+0x30]
    0x23dadec: mov    rcx,QWORD PTR [rsp+0x38]
    0x23dadf1: lea    rdi,[rsp+0x8]
    0x23dadf6: lea    rsi,[rsp+0x10]
    0x23dadfb: mov    r8,rsp
    0x23dadfe: call   1ebcf80 <GameEffects::ArgumentProcessor::GetNumericValue(eastl::basic_string_view<char>, FixedPointT<8u> const&) const@plt>
    0x23dae03: lea    rdi,[rsp+0x8]
    0x23dae08: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x23dae0d: mov    DWORD PTR [rbx+0x84],eax
    0x23dae13: lea    rdi,[rsp+0x10]
    0x23dae18: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x23dae1d: mov    al,0x1
    0x23dae1f: add    rsp,0x70
    0x23dae23: pop    rbx
    0x23dae24: ret
    0x23dae25: jmp    23dae33
    0x23dae27: jmp    23dae33
    0x23dae29: jmp    23dae33
    0x23dae2b: jmp    23dae33
    0x23dae2d: jmp    23dae33
    0x23dae2f: jmp    23dae33
    0x23dae31: jmp    23dae33
    0x23dae33: mov    rbx,rax
    0x23dae36: lea    rdi,[rsp+0x10]
    0x23dae3b: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x23dae40: mov    rdi,rbx
    0x23dae43: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x23dacc0";
}
#endif // XP2 scaffold
