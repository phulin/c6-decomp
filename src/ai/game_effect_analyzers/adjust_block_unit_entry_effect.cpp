
#if 0 // XP2 scaffold
// GameCore::AI::AdjustBlockUnitEntryEffect
// XP2 pending 0x20c3d80
GameCore::AI::GameEffectAnalysis::AnalysisData * GameCore::AI::AdjustBlockUnitEntryEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    /* XP2 assembly
    0x20c3d80: push   rbp
    0x20c3d81: push   rbx
    0x20c3d82: sub    rsp,0x48
    0x20c3d86: xorps  xmm0,xmm0
    0x20c3d89: movaps XMMWORD PTR [rsp],xmm0
    0x20c3d8d: lea    rdi,[rsp+0x28]
    0x20c3d92: mov    rdx,rsp
    0x20c3d95: call   1f46870 <GameEffects::ArgumentProcessor::ArgumentProcessor(std::__1::vector<GameEffects::ArgumentDefinition, GameEffects::Memory::Allocator<GameEffects::ArgumentDefinition> > const&, std::__1::shared_ptr<GameEffects::IModifierObject> const&)@plt>
    0x20c3d9a: mov    rdi,rsp
    0x20c3d9d: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20c3da2: lea    rsi,[rip+0xe45cd1]        # 2f09a7a <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x21a>
    0x20c3da9: lea    rdi,[rsp+0x18]
    0x20c3dae: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x20c3db3: call   1e12df0 <GameCore::Definitions::GetUnitDefinitions()@plt>
    0x20c3db8: mov    rsi,QWORD PTR [rsp+0x18]
    0x20c3dbd: mov    rdx,QWORD PTR [rsp+0x20]
    0x20c3dc2: lea    rdi,[rsp+0x28]
    0x20c3dc7: mov    r8d,0xffffffff
    0x20c3dcd: mov    rcx,rax
    0x20c3dd0: call   1eb2a90 <unsigned int GameEffects::ArgumentProcessor::GetDefinitionIndex<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit> >(eastl::basic_string_view<char>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit> const&, unsigned int) const@plt>
    0x20c3dd5: mov    ebp,eax
    0x20c3dd7: cmp    ebp,0xffffffff
    0x20c3dda: je     20c3e12
    0x20c3ddc: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x20c3de1: lea    rdx,[rip+0xd47000]        # 2e0ade8 <typeinfo name for GameCore::AI::GameCollectionAnalysis+0x48>
    0x20c3de8: mov    edi,0x10
    0x20c3ded: mov    ecx,0x8cb
    0x20c3df2: mov    r8d,0x33
    0x20c3df8: xor    r9d,r9d
    0x20c3dfb: mov    esi,eax
    0x20c3dfd: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x20c3e02: mov    rbx,rax
    0x20c3e05: mov    rdi,rbx
    0x20c3e08: call   1f117c0 <GameCore::AI::AdjustBlockUnitEntryEffect::BlockUnitEntryData::BlockUnitEntryData()@plt>
    0x20c3e0d: mov    DWORD PTR [rbx+0x8],ebp
    0x20c3e10: jmp    20c3e14
    0x20c3e12: xor    ebx,ebx
    0x20c3e14: lea    rdi,[rsp+0x28]
    0x20c3e19: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20c3e1e: mov    rax,rbx
    0x20c3e21: add    rsp,0x48
    0x20c3e25: pop    rbx
    0x20c3e26: pop    rbp
    0x20c3e27: ret
    0x20c3e28: mov    rbx,rax
    0x20c3e2b: mov    rdi,rsp
    0x20c3e2e: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20c3e33: mov    rdi,rbx
    0x20c3e36: call   1f76d40 <_Unwind_Resume@plt>
    0x20c3e3b: mov    rbx,rax
    0x20c3e3e: lea    rdi,[rsp+0x28]
    0x20c3e43: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20c3e48: mov    rdi,rbx
    0x20c3e4b: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x20c3d80";
}
// XP2 pending 0x20c3e50
bool GameCore::AI::AdjustBlockUnitEntryEffect::Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const {
    /* XP2 assembly
    0x20c3e50: push   rbp
    0x20c3e51: push   r15
    0x20c3e53: push   r14
    0x20c3e55: push   r13
    0x20c3e57: push   r12
    0x20c3e59: push   rbx
    0x20c3e5a: sub    rsp,0x88
    0x20c3e61: mov    r15,rdx
    0x20c3e64: mov    r12,rsi
    0x20c3e67: test   r15,r15
    0x20c3e6a: je     20c4286
    0x20c3e70: mov    bpl,0x1
    0x20c3e73: cmp    QWORD PTR [r12+0x80],0x0
    0x20c3e7c: je     20c4288
    0x20c3e82: cmp    DWORD PTR [r15+0x8],0xffffffff
    0x20c3e87: je     20c4288
    0x20c3e8d: lea    rdi,[rip+0xd47011]        # 2e0aea5 <typeinfo name for GameCore::AI::GameCollectionAnalysis+0x105>
    0x20c3e94: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x20c3e99: mov    ebx,eax
    0x20c3e9b: call   1e12df0 <GameCore::Definitions::GetUnitDefinitions()@plt>
    0x20c3ea0: mov    rdi,rax
    0x20c3ea3: mov    esi,ebx
    0x20c3ea5: call   1eb18e0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::Find(unsigned int) const@plt>
    0x20c3eaa: test   rax,rax
    0x20c3ead: je     20c4288
    0x20c3eb3: mov    rdi,rax
    0x20c3eb6: call   1f94000 <GameCore::Definition::Unit::GetCollectionIndex() const@plt>
    0x20c3ebb: cmp    eax,DWORD PTR [r15+0x8]
    0x20c3ebf: jne    20c4288
    0x20c3ec5: mov    rdi,QWORD PTR [r12+0x80]
    0x20c3ecd: call   1e9f910 <GameCore::Player::Instance::IsMajor() const@plt>
    0x20c3ed2: test   al,al
    0x20c3ed4: je     20c4288
    0x20c3eda: mov    rdi,QWORD PTR [r12+0x80]
    0x20c3ee2: call   1f75e90 <GameCore::Player::Instance::GetCulture() const@plt>
    0x20c3ee7: mov    rdi,rax
    0x20c3eea: call   1e03a10 <GameCore::Player::Culture::GetStaycationers() const@plt>
    0x20c3eef: mov    DWORD PTR [rsp+0x48],eax
    0x20c3ef3: mov    rdi,QWORD PTR [r12+0x80]
    0x20c3efb: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x20c3f00: mov    rdi,QWORD PTR [r12+0x80]
    0x20c3f08: call   1eb03c0 <GameCore::Player::Instance::GetTeam() const@plt>
    0x20c3f0d: mov    DWORD PTR [rsp+0x4c],eax
    0x20c3f11: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x20c3f16: mov    rdi,rax
    0x20c3f19: call   1ee92e0 <GameCore::Player::Manager::GetAliveMajors() const@plt>
    0x20c3f1e: mov    rbx,rax
    0x20c3f21: mov    rdi,rbx
    0x20c3f24: call   1e21510 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::begin() const@plt>
    0x20c3f29: mov    r13,rax
    0x20c3f2c: mov    rdi,rbx
    0x20c3f2f: call   1e08e80 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::end() const@plt>
    0x20c3f34: mov    QWORD PTR [rsp+0x58],rax
    0x20c3f39: cmp    r13,rax
    0x20c3f3c: je     20c429c
    0x20c3f42: mov    DWORD PTR [rsp+0x24],0x0
    0x20c3f4a: xor    ebx,ebx
    0x20c3f4c: mov    QWORD PTR [rsp+0x50],r12
    0x20c3f51: mov    QWORD PTR [rsp+0x28],r15
    0x20c3f56: cs nop WORD PTR [rax+rax*1+0x0]
    0x20c3f60: mov    DWORD PTR [rsp+0xc],ebx
    0x20c3f64: mov    rdi,QWORD PTR [r13+0x0]
    0x20c3f68: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x20c3f6d: mov    ebp,eax
    0x20c3f6f: mov    rdi,QWORD PTR [r13+0x0]
    0x20c3f73: call   1eb03c0 <GameCore::Player::Instance::GetTeam() const@plt>
    0x20c3f78: mov    ebx,eax
    0x20c3f7a: cmp    DWORD PTR [rsp+0x4c],ebx
    0x20c3f7e: je     20c4130
    0x20c3f84: mov    rdi,QWORD PTR [r12+0x80]
    0x20c3f8c: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x20c3f91: mov    rdi,rax
    0x20c3f94: mov    esi,ebp
    0x20c3f96: call   1fb9448 <GameCore::Player::Diplomacy::HasMet(GameCore::PlayerTypes) const@plt>
    0x20c3f9b: test   al,al
    0x20c3f9d: je     20c4130
    0x20c3fa3: mov    rdi,QWORD PTR [r13+0x0]
    0x20c3fa7: call   1f75e90 <GameCore::Player::Instance::GetCulture() const@plt>
    0x20c3fac: mov    rdi,rax
    0x20c3faf: call   1e893e0 <GameCore::Player::Culture::GetTouristsTo() const@plt>
    0x20c3fb4: mov    ebp,eax
    0x20c3fb6: mov    rdi,QWORD PTR [r13+0x0]
    0x20c3fba: call   1f08f10 <GameCore::Player::Instance::GetStats() const@plt>
    0x20c3fbf: mov    esi,DWORD PTR [r15+0x8]
    0x20c3fc3: xor    r14d,r14d
    0x20c3fc6: xor    edx,edx
    0x20c3fc8: xor    ecx,ecx
    0x20c3fca: xor    r8d,r8d
    0x20c3fcd: mov    rdi,rax
    0x20c3fd0: call   1e1b570 <GameCore::Player::Stats::GetNumUnitsOfType(GameCore::UnitTypes, GameCore::MilitaryFormationTypes, bool, bool) const@plt>
    0x20c3fd5: mov    r15d,eax
    0x20c3fd8: lea    eax,[rbp+0x3e8]
    0x20c3fde: mov    ecx,DWORD PTR [rsp+0x48]
    0x20c3fe2: cmp    eax,ecx
    0x20c3fe4: jle    20c411c
    0x20c3fea: cmp    ebp,ecx
    0x20c3fec: jg     20c411c
    0x20c3ff2: test   r15d,r15d
    0x20c3ff5: jle    20c411c
    0x20c3ffb: mov    r14d,ecx
    0x20c3ffe: mov    esi,0x3e8
    0x20c4003: lea    r12,[rsp+0x40]
    0x20c4008: mov    rdi,r12
    0x20c400b: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20c4010: lea    r12,[rsp+0x10]
    0x20c4015: mov    rdi,r12
    0x20c4018: mov    esi,ebp
    0x20c401a: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20c401f: lea    rbp,[rsp+0x38]
    0x20c4024: mov    rdi,rbp
    0x20c4027: lea    rsi,[rsp+0x40]
    0x20c402c: mov    rdx,r12
    0x20c402f: call   1e08610 <FixedPointT<8u>::operator+(FixedPointT<8u> const&) const@plt>
    0x20c4034: lea    rbp,[rsp+0x18]
    0x20c4039: mov    rdi,rbp
    0x20c403c: mov    esi,r14d
    0x20c403f: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20c4044: lea    r14,[rsp+0x80]
    0x20c404c: mov    rdi,r14
    0x20c404f: lea    rsi,[rsp+0x38]
    0x20c4054: mov    rdx,rbp
    0x20c4057: call   1f0ac40 <FixedPointT<8u>::operator-(FixedPointT<8u> const&) const@plt>
    0x20c405c: mov    esi,0x64
    0x20c4061: lea    rbp,[rsp+0x30]
    0x20c4066: mov    rdi,rbp
    0x20c4069: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20c406e: lea    r12,[rsp+0x20]
    0x20c4073: mov    rdi,r12
    0x20c4076: mov    rsi,r14
    0x20c4079: mov    rdx,rbp
    0x20c407c: call   1dff260 <FixedPointT<8u>::operator/(FixedPointT<8u> const&) const@plt>
    0x20c4081: mov    rdi,r12
    0x20c4084: call   1e8b4c0 <FixedPointT<8u>::Ceil() const@plt>
    0x20c4089: imul   eax,r15d
    0x20c408d: mov    DWORD PTR [rsp+0x44],eax
    0x20c4091: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x20c4096: mov    rdi,rax
    0x20c4099: call   1ee92e0 <GameCore::Player::Manager::GetAliveMajors() const@plt>
    0x20c409e: mov    rbp,rax
    0x20c40a1: mov    rdi,rbp
    0x20c40a4: call   1e21510 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::begin() const@plt>
    0x20c40a9: mov    r15,rax
    0x20c40ac: mov    rdi,rbp
    0x20c40af: call   1e08e80 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::end() const@plt>
    0x20c40b4: mov    r12,rax
    0x20c40b7: xor    r14d,r14d
    0x20c40ba: cmp    r15,r12
    0x20c40bd: je     20c410f
    0x20c40bf: nop
    0x20c40c0: mov    rdi,QWORD PTR [r15]
    0x20c40c3: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x20c40c8: mov    ebp,eax
    0x20c40ca: mov    rdi,QWORD PTR [r15]
    0x20c40cd: call   1eb03c0 <GameCore::Player::Instance::GetTeam() const@plt>
    0x20c40d2: cmp    eax,ebx
    0x20c40d4: je     20c4106
    0x20c40d6: mov    rdi,QWORD PTR [r13+0x0]
    0x20c40da: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x20c40df: mov    rdi,rax
    0x20c40e2: mov    esi,ebp
    0x20c40e4: call   1fb9448 <GameCore::Player::Diplomacy::HasMet(GameCore::PlayerTypes) const@plt>
    0x20c40e9: test   al,al
    0x20c40eb: je     20c4106
    0x20c40ed: mov    rdi,QWORD PTR [r13+0x0]
    0x20c40f1: call   1f75e90 <GameCore::Player::Instance::GetCulture() const@plt>
    0x20c40f6: mov    rdi,rax
    0x20c40f9: mov    esi,ebp
    0x20c40fb: call   1fb9750 <GameCore::Player::Culture::IsDominantOver(GameCore::PlayerTypes) const@plt>
    0x20c4100: movzx  eax,al
    0x20c4103: add    r14d,eax
    0x20c4106: add    r15,0x8
    0x20c410a: cmp    r12,r15
    0x20c410d: jne    20c40c0
    0x20c410f: mov    eax,DWORD PTR [rsp+0x44]
    0x20c4113: add    DWORD PTR [rsp+0x24],eax
    0x20c4117: mov    r12,QWORD PTR [rsp+0x50]
    0x20c411c: mov    r15,QWORD PTR [rsp+0x28]
    0x20c4121: jmp    20c4133
    0x20c4123: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x20c4130: xor    r14d,r14d
    0x20c4133: mov    ebx,DWORD PTR [rsp+0xc]
    0x20c4137: cmp    r14d,ebx
    0x20c413a: cmovge ebx,r14d
    0x20c413e: add    r13,0x8
    0x20c4142: cmp    r13,QWORD PTR [rsp+0x58]
    0x20c4147: jne    20c3f60
    0x20c414d: mov    r13d,DWORD PTR [rsp+0x24]
    0x20c4152: test   r13d,r13d
    0x20c4155: mov    bpl,0x1
    0x20c4158: jle    20c4288
    0x20c415e: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x20c4163: mov    rdi,rax
    0x20c4166: call   1fb9790 <GameCore::Player::Manager::GetAliveMajorsCount() const@plt>
    0x20c416b: lea    r14,[rsp+0x78]
    0x20c4170: mov    rdi,r14
    0x20c4173: mov    esi,eax
    0x20c4175: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20c417a: lea    r12,[rsp+0x10]
    0x20c417f: mov    esi,0x1
    0x20c4184: mov    rdi,r12
    0x20c4187: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20c418c: lea    r15,[rsp+0x20]
    0x20c4191: mov    rdi,r15
    0x20c4194: mov    rsi,r14
    0x20c4197: mov    rdx,r12
    0x20c419a: call   1f0ac40 <FixedPointT<8u>::operator-(FixedPointT<8u> const&) const@plt>
    0x20c419f: lea    r14,[rsp+0x10]
    0x20c41a4: xor    esi,esi
    0x20c41a6: mov    rdi,r14
    0x20c41a9: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20c41ae: mov    rdi,r15
    0x20c41b1: mov    rsi,r14
    0x20c41b4: call   1e6bce0 <FixedPointT<8u>::operator>(FixedPointT<8u> const&) const@plt>
    0x20c41b9: test   al,al
    0x20c41bb: je     20c4288
    0x20c41c1: lea    r14,[rsp+0x70]
    0x20c41c6: mov    rdi,r14
    0x20c41c9: mov    esi,ebx
    0x20c41cb: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20c41d0: lea    rbx,[rsp+0x18]
    0x20c41d5: mov    esi,0x64
    0x20c41da: mov    rdi,rbx
    0x20c41dd: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20c41e2: lea    r15,[rsp+0x68]
    0x20c41e7: mov    rdi,r15
    0x20c41ea: mov    rsi,r14
    0x20c41ed: mov    rdx,rbx
    0x20c41f0: call   1e67fc0 <FixedPointT<8u>::operator*(FixedPointT<8u> const&) const@plt>
    0x20c41f5: lea    rbx,[rsp+0x10]
    0x20c41fa: lea    rdx,[rsp+0x20]
    0x20c41ff: mov    rdi,rbx
    0x20c4202: mov    rsi,r15
    0x20c4205: call   1dff260 <FixedPointT<8u>::operator/(FixedPointT<8u> const&) const@plt>
    0x20c420a: mov    rdi,rbx
    0x20c420d: call   1eff410 <FixedPointT<8u>::Floor() const@plt>
    0x20c4212: imul   r13d,eax
    0x20c4216: lea    r15,[rsp+0x60]
    0x20c421b: mov    esi,0x1
    0x20c4220: mov    rdi,r15
    0x20c4223: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20c4228: mov    rax,QWORD PTR [rip+0x1a59539]        # 3b1d768 <GameCore::PSEUDOYIELD_TOURISM-0xe3010>
    0x20c422f: mov    edx,DWORD PTR [rax]
    0x20c4231: mov    rbx,QWORD PTR [rsp+0x50]
    0x20c4236: mov    rcx,QWORD PTR [rbx+0x80]
    0x20c423d: lea    r14,[rsp+0x10]
    0x20c4242: mov    r8d,0xffffffff
    0x20c4248: mov    rdi,r14
    0x20c424b: mov    rsi,r15
    0x20c424e: call   1edd2c0 <GameCore::AI::ValueManager::NormalizePseudoYields(FixedPointT<8u>, GameCore::PseudoYieldTypes, GameCore::Player::Instance const*, GameCore::PlayerTypes)@plt>
    0x20c4253: lea    r15,[rsp+0x30]
    0x20c4258: mov    rdi,r15
    0x20c425b: mov    esi,r13d
    0x20c425e: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20c4263: lea    r12,[rsp+0x18]
    0x20c4268: mov    rdi,r12
    0x20c426b: mov    rsi,r14
    0x20c426e: mov    rdx,r15
    0x20c4271: call   1e67fc0 <FixedPointT<8u>::operator*(FixedPointT<8u> const&) const@plt>
    0x20c4276: mov    rdi,r12
    0x20c4279: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x20c427e: add    DWORD PTR [rbx+0xc0],eax
    0x20c4284: jmp    20c4288
    0x20c4286: xor    ebp,ebp
    0x20c4288: mov    eax,ebp
    0x20c428a: add    rsp,0x88
    0x20c4291: pop    rbx
    0x20c4292: pop    r12
    0x20c4294: pop    r13
    0x20c4296: pop    r14
    0x20c4298: pop    r15
    0x20c429a: pop    rbp
    0x20c429b: ret
    0x20c429c: mov    bpl,0x1
    0x20c429f: jmp    20c4288
    */
    throw "TODO: reconstruct 0x20c3e50";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::AdjustBlockUnitEntryEffect::BlockUnitEntryData
// XP2 pending 0x20de310
GameCore::AI::AdjustBlockUnitEntryEffect::BlockUnitEntryData::BlockUnitEntryData() {
    /* XP2 assembly
    0x20de310: push   rbx
    0x20de311: mov    rbx,rdi
    0x20de314: call   1e100b0 <GameCore::AI::GameEffectAnalysis::AnalysisData::AnalysisData()@plt>
    0x20de319: mov    rax,QWORD PTR [rip+0x1a3d198]        # 3b1b4b8 <vtable for GameCore::AI::AdjustBlockUnitEntryEffect::BlockUnitEntryData+0x109a30>
    0x20de320: add    rax,0x10
    0x20de324: mov    QWORD PTR [rbx],rax
    0x20de327: pop    rbx
    0x20de328: ret
    */
    throw "TODO: reconstruct 0x20de310";
}
// XP2 pending 0x20e12b0
GameCore::AI::AdjustBlockUnitEntryEffect::BlockUnitEntryData::~BlockUnitEntryData() {
    /* XP2 assembly
    0x20e12b0: push   rbx
    0x20e12b1: mov    rbx,rdi
    0x20e12b4: call   1e40870 <GameCore::AI::GameEffectAnalysis::AnalysisData::~AnalysisData()@plt>
    0x20e12b9: mov    rdi,rbx
    0x20e12bc: pop    rbx
    0x20e12bd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x20e12b0";
}
#endif // XP2 scaffold
