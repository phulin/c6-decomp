
#if 0 // XP2 scaffold
// GameCore::AI::AdjustAllianceYieldFromReligionEffect
// XP2 pending 0x20dc5e0
GameCore::AI::GameEffectAnalysis::AnalysisData * GameCore::AI::AdjustAllianceYieldFromReligionEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    /* XP2 assembly
    0x20dc5e0: push   rbp
    0x20dc5e1: push   r14
    0x20dc5e3: push   rbx
    0x20dc5e4: sub    rsp,0x50
    0x20dc5e8: xorps  xmm0,xmm0
    0x20dc5eb: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x20dc5f0: lea    rdi,[rsp+0x30]
    0x20dc5f5: lea    rdx,[rsp+0x10]
    0x20dc5fa: call   1f46870 <GameEffects::ArgumentProcessor::ArgumentProcessor(std::__1::vector<GameEffects::ArgumentDefinition, GameEffects::Memory::Allocator<GameEffects::ArgumentDefinition> > const&, std::__1::shared_ptr<GameEffects::IModifierObject> const&)@plt>
    0x20dc5ff: lea    rdi,[rsp+0x10]
    0x20dc604: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20dc609: lea    rsi,[rip+0xdbc5a6]        # 2e98bb6 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3486>
    0x20dc610: lea    rdi,[rsp+0x20]
    0x20dc615: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x20dc61a: lea    rdi,[rsp+0x8]
    0x20dc61f: xor    esi,esi
    0x20dc621: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20dc626: mov    rdx,QWORD PTR [rsp+0x20]
    0x20dc62b: mov    rcx,QWORD PTR [rsp+0x28]
    0x20dc630: lea    rdi,[rsp+0x10]
    0x20dc635: lea    rsi,[rsp+0x30]
    0x20dc63a: lea    r8,[rsp+0x8]
    0x20dc63f: call   1ebcf80 <GameEffects::ArgumentProcessor::GetNumericValue(eastl::basic_string_view<char>, FixedPointT<8u> const&) const@plt>
    0x20dc644: lea    rdi,[rsp+0x10]
    0x20dc649: call   1f44d60 <FixedPointT<8u>::AsFloat() const@plt>
    0x20dc64e: xorps  xmm1,xmm1
    0x20dc651: ucomiss xmm0,xmm1
    0x20dc654: jne    20dc658
    0x20dc656: jnp    20dc6a5
    0x20dc658: movss  DWORD PTR [rsp+0xc],xmm0
    0x20dc65e: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x20dc663: mov    ebp,eax
    0x20dc665: lea    rdx,[rip+0xd2e77c]        # 2e0ade8 <typeinfo name for GameCore::AI::GameCollectionAnalysis+0x48>
    0x20dc66c: mov    edi,0x10
    0x20dc671: mov    ecx,0x22d8
    0x20dc676: mov    r8d,0x33
    0x20dc67c: xor    r9d,r9d
    0x20dc67f: mov    esi,ebp
    0x20dc681: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x20dc686: mov    rbx,rax
    0x20dc689: mov    rdi,rbx
    0x20dc68c: call   1f87e20 <GameCore::AI::AdjustAllianceYieldFromReligionEffect::AllianceYieldData::AllianceYieldData()@plt>
    0x20dc691: mov    rdi,rbx
    0x20dc694: add    rdi,0x8
    0x20dc698: movss  xmm0,DWORD PTR [rsp+0xc]
    0x20dc69e: call   1f49130 <FixedPointT<8u>::operator=(float)@plt>
    0x20dc6a3: jmp    20dc6a7
    0x20dc6a5: xor    ebx,ebx
    0x20dc6a7: lea    rdi,[rsp+0x30]
    0x20dc6ac: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20dc6b1: mov    rax,rbx
    0x20dc6b4: add    rsp,0x50
    0x20dc6b8: pop    rbx
    0x20dc6b9: pop    r14
    0x20dc6bb: pop    rbp
    0x20dc6bc: ret
    0x20dc6bd: mov    r14,rax
    0x20dc6c0: lea    rdx,[rip+0xd2e721]        # 2e0ade8 <typeinfo name for GameCore::AI::GameCollectionAnalysis+0x48>
    0x20dc6c7: mov    ecx,0x22d8
    0x20dc6cc: mov    r8d,0x33
    0x20dc6d2: xor    r9d,r9d
    0x20dc6d5: mov    rdi,rbx
    0x20dc6d8: mov    esi,ebp
    0x20dc6da: call   1e29870 <operator delete(void*, int, char const*, int, int, int)@plt>
    0x20dc6df: jmp    20dc6fd
    0x20dc6e1: jmp    20dc6fa
    0x20dc6e3: mov    r14,rax
    0x20dc6e6: lea    rdi,[rsp+0x10]
    0x20dc6eb: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20dc6f0: mov    rdi,r14
    0x20dc6f3: call   1f76d40 <_Unwind_Resume@plt>
    0x20dc6f8: jmp    20dc6fa
    0x20dc6fa: mov    r14,rax
    0x20dc6fd: lea    rdi,[rsp+0x30]
    0x20dc702: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20dc707: mov    rdi,r14
    0x20dc70a: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x20dc5e0";
}
// XP2 pending 0x20dc710
bool GameCore::AI::AdjustAllianceYieldFromReligionEffect::Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const {
    /* XP2 assembly
    0x20dc710: push   rbp
    0x20dc711: push   r15
    0x20dc713: push   r14
    0x20dc715: push   r13
    0x20dc717: push   r12
    0x20dc719: push   rbx
    0x20dc71a: sub    rsp,0x48
    0x20dc71e: mov    r12,rdx
    0x20dc721: mov    r13,rsi
    0x20dc724: test   r12,r12
    0x20dc727: je     20dc8b0
    0x20dc72d: mov    bl,0x1
    0x20dc72f: cmp    QWORD PTR [r13+0x80],0x0
    0x20dc737: je     20dc8b2
    0x20dc73d: cmp    DWORD PTR [r13+0x40],0xffffffff
    0x20dc742: je     20dc8b2
    0x20dc748: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x20dc74d: mov    esi,DWORD PTR [r13+0x40]
    0x20dc751: mov    rdi,rax
    0x20dc754: call   1e97ac0 <GameCore::Player::Manager::GetPlayer(GameCore::PlayerTypes)@plt>
    0x20dc759: mov    rdi,rax
    0x20dc75c: call   1e76360 <GameCore::Player::Instance::GetReligion() const@plt>
    0x20dc761: mov    rdi,rax
    0x20dc764: call   1f71e60 <GameCore::Player::Religion::GetReligionCreated() const@plt>
    0x20dc769: test   rax,rax
    0x20dc76c: je     20dc8b2
    0x20dc772: mov    rdi,rsp
    0x20dc775: xor    esi,esi
    0x20dc777: mov    QWORD PTR [rsp+0x18],rax
    0x20dc77c: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20dc781: mov    rdi,QWORD PTR [r13+0x80]
    0x20dc788: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x20dc78d: mov    rbx,rax
    0x20dc790: mov    rdi,rbx
    0x20dc793: call   1f00c70 <GameCore::Player::Cities::begin() const@plt>
    0x20dc798: mov    QWORD PTR [rsp+0x8],rax
    0x20dc79d: mov    rdi,rbx
    0x20dc7a0: call   1f27f60 <GameCore::Player::Cities::end() const@plt>
    0x20dc7a5: mov    QWORD PTR [rsp+0x10],rax
    0x20dc7aa: lea    rdi,[rsp+0x8]
    0x20dc7af: lea    rsi,[rsp+0x10]
    0x20dc7b4: call   1e9e500 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x20dc7b9: test   al,al
    0x20dc7bb: je     20dc856
    0x20dc7c1: add    r12,0x8
    0x20dc7c5: lea    rbp,[rsp+0x8]
    0x20dc7ca: lea    rbx,[rsp+0x30]
    0x20dc7cf: lea    r14,[rsp+0x38]
    0x20dc7d4: lea    r15,[rsp+0x40]
    0x20dc7d9: nop    DWORD PTR [rax+0x0]
    0x20dc7e0: mov    rdi,rbp
    0x20dc7e3: call   1e8c370 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator*() const@plt>
    0x20dc7e8: mov    rdi,rax
    0x20dc7eb: call   1f105c0 <GameCore::City::Instance::GetReligion() const@plt>
    0x20dc7f0: mov    rcx,QWORD PTR [rsp+0x18]
    0x20dc7f5: mov    esi,DWORD PTR [rcx]
    0x20dc7f7: mov    rdi,rax
    0x20dc7fa: call   1e27550 <GameCore::City::Religion::GetNumFollowers(GameCore::ReligionTypes) const@plt>
    0x20dc7ff: mov    rdi,rbx
    0x20dc802: mov    esi,eax
    0x20dc804: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20dc809: mov    rdi,r14
    0x20dc80c: mov    rsi,r12
    0x20dc80f: mov    rdx,rbx
    0x20dc812: call   1e67fc0 <FixedPointT<8u>::operator*(FixedPointT<8u> const&) const@plt>
    0x20dc817: mov    rax,QWORD PTR [rip+0x1a3325a]        # 3b0fa78 <GameCore::YIELD_FAITH-0xf7e7c>
    0x20dc81e: mov    edx,DWORD PTR [rax]
    0x20dc820: mov    rcx,QWORD PTR [r13+0x80]
    0x20dc827: mov    rdi,r15
    0x20dc82a: mov    rsi,r14
    0x20dc82d: call   1e09920 <GameCore::AI::ValueManager::NormalizeYields(FixedPointT<8u>, GameCore::YieldTypes, GameCore::Player::Instance const*)@plt>
    0x20dc832: mov    rdi,rsp
    0x20dc835: mov    rsi,r15
    0x20dc838: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x20dc83d: mov    rdi,rbp
    0x20dc840: call   1f360a0 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator++()@plt>
    0x20dc845: mov    rdi,rbp
    0x20dc848: lea    rsi,[rsp+0x10]
    0x20dc84d: call   1e9e500 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x20dc852: test   al,al
    0x20dc854: jne    20dc7e0
    0x20dc856: lea    r14,[rsp+0x28]
    0x20dc85b: mov    rsi,rsp
    0x20dc85e: mov    rdi,r14
    0x20dc861: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x20dc866: movss  xmm0,DWORD PTR [r13+0xbc]
    0x20dc86f: lea    rbp,[rsp+0x20]
    0x20dc874: mov    rdi,rbp
    0x20dc877: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x20dc87c: mov    ecx,DWORD PTR [r13+0xb4]
    0x20dc883: mov    r8d,DWORD PTR [r13+0xb8]
    0x20dc88a: lea    rbx,[rsp+0x8]
    0x20dc88f: mov    rdi,rbx
    0x20dc892: mov    rsi,r14
    0x20dc895: mov    rdx,rbp
    0x20dc898: call   1ea41f0 <GameCore::AI::ValueManager::DiscountTimedIncomeStream(FixedPointT<8u>, FixedPointT<8u>, int, int)@plt>
    0x20dc89d: mov    rdi,rbx
    0x20dc8a0: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x20dc8a5: add    DWORD PTR [r13+0xc0],eax
    0x20dc8ac: mov    bl,0x1
    0x20dc8ae: jmp    20dc8b2
    0x20dc8b0: xor    ebx,ebx
    0x20dc8b2: mov    eax,ebx
    0x20dc8b4: add    rsp,0x48
    0x20dc8b8: pop    rbx
    0x20dc8b9: pop    r12
    0x20dc8bb: pop    r13
    0x20dc8bd: pop    r14
    0x20dc8bf: pop    r15
    0x20dc8c1: pop    rbp
    0x20dc8c2: ret
    */
    throw "TODO: reconstruct 0x20dc710";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::AdjustAllianceYieldFromReligionEffect::AllianceYieldData
// XP2 pending 0x20e0bd0
GameCore::AI::AdjustAllianceYieldFromReligionEffect::AllianceYieldData::AllianceYieldData() {
    /* XP2 assembly
    0x20e0bd0: push   rbx
    0x20e0bd1: mov    rbx,rdi
    0x20e0bd4: call   1e100b0 <GameCore::AI::GameEffectAnalysis::AnalysisData::AnalysisData()@plt>
    0x20e0bd9: mov    rax,QWORD PTR [rip+0x1a31818]        # 3b123f8 <vtable for GameCore::AI::AdjustAllianceYieldFromReligionEffect::AllianceYieldData+0xfe3f0>
    0x20e0be0: add    rax,0x10
    0x20e0be4: mov    QWORD PTR [rbx],rax
    0x20e0be7: add    rbx,0x8
    0x20e0beb: mov    rdi,rbx
    0x20e0bee: pop    rbx
    0x20e0bef: jmp    1e4f8f0 <FixedPointT<8u>::FixedPointT()@plt>
    */
    throw "TODO: reconstruct 0x20e0bd0";
}
// XP2 pending 0x20e2b90
GameCore::AI::AdjustAllianceYieldFromReligionEffect::AllianceYieldData::~AllianceYieldData() {
    /* XP2 assembly
    0x20e2b90: push   rbx
    0x20e2b91: mov    rbx,rdi
    0x20e2b94: call   1e40870 <GameCore::AI::GameEffectAnalysis::AnalysisData::~AnalysisData()@plt>
    0x20e2b99: mov    rdi,rbx
    0x20e2b9c: pop    rbx
    0x20e2b9d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x20e2b90";
}
#endif // XP2 scaffold
