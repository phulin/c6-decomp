
#if 0 // XP2 scaffold
// GameCore::AI::AdjustAllianceTourismEffect
// XP2 pending 0x20dc3a0
GameCore::AI::GameEffectAnalysis::AnalysisData * GameCore::AI::AdjustAllianceTourismEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    /* XP2 assembly
    0x20dc3a0: push   rbp
    0x20dc3a1: push   r14
    0x20dc3a3: push   rbx
    0x20dc3a4: sub    rsp,0x50
    0x20dc3a8: xorps  xmm0,xmm0
    0x20dc3ab: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x20dc3b0: lea    rdi,[rsp+0x30]
    0x20dc3b5: lea    rdx,[rsp+0x10]
    0x20dc3ba: call   1f46870 <GameEffects::ArgumentProcessor::ArgumentProcessor(std::__1::vector<GameEffects::ArgumentDefinition, GameEffects::Memory::Allocator<GameEffects::ArgumentDefinition> > const&, std::__1::shared_ptr<GameEffects::IModifierObject> const&)@plt>
    0x20dc3bf: lea    rdi,[rsp+0x10]
    0x20dc3c4: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20dc3c9: lea    rsi,[rip+0xdbc7e6]        # 2e98bb6 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3486>
    0x20dc3d0: lea    rdi,[rsp+0x20]
    0x20dc3d5: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x20dc3da: lea    rdi,[rsp+0x8]
    0x20dc3df: xor    esi,esi
    0x20dc3e1: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20dc3e6: mov    rdx,QWORD PTR [rsp+0x20]
    0x20dc3eb: mov    rcx,QWORD PTR [rsp+0x28]
    0x20dc3f0: lea    rdi,[rsp+0x10]
    0x20dc3f5: lea    rsi,[rsp+0x30]
    0x20dc3fa: lea    r8,[rsp+0x8]
    0x20dc3ff: call   1ebcf80 <GameEffects::ArgumentProcessor::GetNumericValue(eastl::basic_string_view<char>, FixedPointT<8u> const&) const@plt>
    0x20dc404: lea    rdi,[rsp+0x10]
    0x20dc409: call   1f44d60 <FixedPointT<8u>::AsFloat() const@plt>
    0x20dc40e: xorps  xmm1,xmm1
    0x20dc411: ucomiss xmm0,xmm1
    0x20dc414: jne    20dc418
    0x20dc416: jnp    20dc465
    0x20dc418: movss  DWORD PTR [rsp+0xc],xmm0
    0x20dc41e: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x20dc423: mov    ebp,eax
    0x20dc425: lea    rdx,[rip+0xd2e9bc]        # 2e0ade8 <typeinfo name for GameCore::AI::GameCollectionAnalysis+0x48>
    0x20dc42c: mov    edi,0x10
    0x20dc431: mov    ecx,0x22b5
    0x20dc436: mov    r8d,0x33
    0x20dc43c: xor    r9d,r9d
    0x20dc43f: mov    esi,ebp
    0x20dc441: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x20dc446: mov    rbx,rax
    0x20dc449: mov    rdi,rbx
    0x20dc44c: call   1ef9040 <GameCore::AI::AdjustAllianceTourismEffect::AllianceTourismData::AllianceTourismData()@plt>
    0x20dc451: mov    rdi,rbx
    0x20dc454: add    rdi,0x8
    0x20dc458: movss  xmm0,DWORD PTR [rsp+0xc]
    0x20dc45e: call   1f49130 <FixedPointT<8u>::operator=(float)@plt>
    0x20dc463: jmp    20dc467
    0x20dc465: xor    ebx,ebx
    0x20dc467: lea    rdi,[rsp+0x30]
    0x20dc46c: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20dc471: mov    rax,rbx
    0x20dc474: add    rsp,0x50
    0x20dc478: pop    rbx
    0x20dc479: pop    r14
    0x20dc47b: pop    rbp
    0x20dc47c: ret
    0x20dc47d: mov    r14,rax
    0x20dc480: lea    rdx,[rip+0xd2e961]        # 2e0ade8 <typeinfo name for GameCore::AI::GameCollectionAnalysis+0x48>
    0x20dc487: mov    ecx,0x22b5
    0x20dc48c: mov    r8d,0x33
    0x20dc492: xor    r9d,r9d
    0x20dc495: mov    rdi,rbx
    0x20dc498: mov    esi,ebp
    0x20dc49a: call   1e29870 <operator delete(void*, int, char const*, int, int, int)@plt>
    0x20dc49f: jmp    20dc4bd
    0x20dc4a1: jmp    20dc4ba
    0x20dc4a3: mov    r14,rax
    0x20dc4a6: lea    rdi,[rsp+0x10]
    0x20dc4ab: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20dc4b0: mov    rdi,r14
    0x20dc4b3: call   1f76d40 <_Unwind_Resume@plt>
    0x20dc4b8: jmp    20dc4ba
    0x20dc4ba: mov    r14,rax
    0x20dc4bd: lea    rdi,[rsp+0x30]
    0x20dc4c2: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20dc4c7: mov    rdi,r14
    0x20dc4ca: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x20dc3a0";
}
// XP2 pending 0x20dc4d0
bool GameCore::AI::AdjustAllianceTourismEffect::Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const {
    /* XP2 assembly
    0x20dc4d0: push   rbp
    0x20dc4d1: push   r15
    0x20dc4d3: push   r14
    0x20dc4d5: push   r12
    0x20dc4d7: push   rbx
    0x20dc4d8: sub    rsp,0x30
    0x20dc4dc: mov    rbp,rdx
    0x20dc4df: mov    rbx,rsi
    0x20dc4e2: test   rbp,rbp
    0x20dc4e5: je     20dc5be
    0x20dc4eb: mov    r14b,0x1
    0x20dc4ee: cmp    QWORD PTR [rbx+0x80],0x0
    0x20dc4f6: je     20dc5c1
    0x20dc4fc: cmp    DWORD PTR [rbx+0x40],0xffffffff
    0x20dc500: je     20dc5c1
    0x20dc506: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x20dc50b: mov    esi,DWORD PTR [rbx+0x40]
    0x20dc50e: mov    rdi,rax
    0x20dc511: call   1e97ac0 <GameCore::Player::Manager::GetPlayer(GameCore::PlayerTypes)@plt>
    0x20dc516: mov    rdi,rax
    0x20dc519: call   1f08f10 <GameCore::Player::Instance::GetStats() const@plt>
    0x20dc51e: lea    r15,[rsp+0x28]
    0x20dc523: mov    rdi,r15
    0x20dc526: mov    rsi,rax
    0x20dc529: call   1e450a0 <GameCore::Player::Stats::GetTourism() const@plt>
    0x20dc52e: add    rbp,0x8
    0x20dc532: lea    r12,[rsp+0x18]
    0x20dc537: mov    rdi,r12
    0x20dc53a: mov    rsi,r15
    0x20dc53d: mov    rdx,rbp
    0x20dc540: call   1e67fc0 <FixedPointT<8u>::operator*(FixedPointT<8u> const&) const@plt>
    0x20dc545: mov    rax,QWORD PTR [rip+0x1a4121c]        # 3b1d768 <GameCore::PSEUDOYIELD_TOURISM-0xe3010>
    0x20dc54c: mov    edx,DWORD PTR [rax]
    0x20dc54e: mov    rcx,QWORD PTR [rbx+0x80]
    0x20dc555: lea    rbp,[rsp+0x20]
    0x20dc55a: mov    r8d,0xffffffff
    0x20dc560: mov    rdi,rbp
    0x20dc563: mov    rsi,r12
    0x20dc566: call   1edd2c0 <GameCore::AI::ValueManager::NormalizePseudoYields(FixedPointT<8u>, GameCore::PseudoYieldTypes, GameCore::Player::Instance const*, GameCore::PlayerTypes)@plt>
    0x20dc56b: lea    r15,[rsp+0x8]
    0x20dc570: mov    rdi,r15
    0x20dc573: mov    rsi,rbp
    0x20dc576: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x20dc57b: movss  xmm0,DWORD PTR [rbx+0xbc]
    0x20dc583: mov    r12,rsp
    0x20dc586: mov    rdi,r12
    0x20dc589: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x20dc58e: mov    ecx,DWORD PTR [rbx+0xb4]
    0x20dc594: mov    r8d,DWORD PTR [rbx+0xb8]
    0x20dc59b: lea    rbp,[rsp+0x10]
    0x20dc5a0: mov    rdi,rbp
    0x20dc5a3: mov    rsi,r15
    0x20dc5a6: mov    rdx,r12
    0x20dc5a9: call   1ea41f0 <GameCore::AI::ValueManager::DiscountTimedIncomeStream(FixedPointT<8u>, FixedPointT<8u>, int, int)@plt>
    0x20dc5ae: mov    rdi,rbp
    0x20dc5b1: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x20dc5b6: add    DWORD PTR [rbx+0xc0],eax
    0x20dc5bc: jmp    20dc5c1
    0x20dc5be: xor    r14d,r14d
    0x20dc5c1: mov    eax,r14d
    0x20dc5c4: add    rsp,0x30
    0x20dc5c8: pop    rbx
    0x20dc5c9: pop    r12
    0x20dc5cb: pop    r14
    0x20dc5cd: pop    r15
    0x20dc5cf: pop    rbp
    0x20dc5d0: ret
    */
    throw "TODO: reconstruct 0x20dc4d0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::AdjustAllianceTourismEffect::AllianceTourismData
// XP2 pending 0x20e0ba0
GameCore::AI::AdjustAllianceTourismEffect::AllianceTourismData::AllianceTourismData() {
    /* XP2 assembly
    0x20e0ba0: push   rbx
    0x20e0ba1: mov    rbx,rdi
    0x20e0ba4: call   1e100b0 <GameCore::AI::GameEffectAnalysis::AnalysisData::AnalysisData()@plt>
    0x20e0ba9: mov    rax,QWORD PTR [rip+0x1a39430]        # 3b19fe0 <vtable for GameCore::AI::AdjustAllianceTourismEffect::AllianceTourismData+0x106018>
    0x20e0bb0: add    rax,0x10
    0x20e0bb4: mov    QWORD PTR [rbx],rax
    0x20e0bb7: add    rbx,0x8
    0x20e0bbb: mov    rdi,rbx
    0x20e0bbe: pop    rbx
    0x20e0bbf: jmp    1e4f8f0 <FixedPointT<8u>::FixedPointT()@plt>
    */
    throw "TODO: reconstruct 0x20e0ba0";
}
// XP2 pending 0x20e2b70
GameCore::AI::AdjustAllianceTourismEffect::AllianceTourismData::~AllianceTourismData() {
    /* XP2 assembly
    0x20e2b70: push   rbx
    0x20e2b71: mov    rbx,rdi
    0x20e2b74: call   1e40870 <GameCore::AI::GameEffectAnalysis::AnalysisData::~AnalysisData()@plt>
    0x20e2b79: mov    rdi,rbx
    0x20e2b7c: pop    rbx
    0x20e2b7d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x20e2b70";
}
#endif // XP2 scaffold
