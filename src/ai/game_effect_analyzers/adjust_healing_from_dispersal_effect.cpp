
#if 0 // XP2 scaffold
// GameCore::AI::AdjustHealingFromDispersalEffect
// XP2 pending 0x20c9710
GameCore::AI::GameEffectAnalysis::AnalysisData * GameCore::AI::AdjustHealingFromDispersalEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    /* XP2 assembly
    0x20c9710: push   rbp
    0x20c9711: push   rbx
    0x20c9712: sub    rsp,0x58
    0x20c9716: xorps  xmm0,xmm0
    0x20c9719: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x20c971e: lea    rdi,[rsp+0x38]
    0x20c9723: lea    rdx,[rsp+0x10]
    0x20c9728: call   1f46870 <GameEffects::ArgumentProcessor::ArgumentProcessor(std::__1::vector<GameEffects::ArgumentDefinition, GameEffects::Memory::Allocator<GameEffects::ArgumentDefinition> > const&, std::__1::shared_ptr<GameEffects::IModifierObject> const&)@plt>
    0x20c972d: lea    rdi,[rsp+0x10]
    0x20c9732: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20c9737: lea    rsi,[rip+0xdcf478]        # 2e98bb6 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3486>
    0x20c973e: lea    rdi,[rsp+0x28]
    0x20c9743: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x20c9748: lea    rdi,[rsp+0x8]
    0x20c974d: xor    esi,esi
    0x20c974f: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20c9754: mov    rdx,QWORD PTR [rsp+0x28]
    0x20c9759: mov    rcx,QWORD PTR [rsp+0x30]
    0x20c975e: lea    rdi,[rsp+0x10]
    0x20c9763: lea    rsi,[rsp+0x38]
    0x20c9768: lea    r8,[rsp+0x8]
    0x20c976d: call   1ebcf80 <GameEffects::ArgumentProcessor::GetNumericValue(eastl::basic_string_view<char>, FixedPointT<8u> const&) const@plt>
    0x20c9772: lea    rdi,[rsp+0x10]
    0x20c9777: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x20c977c: mov    ebp,eax
    0x20c977e: test   ebp,ebp
    0x20c9780: je     20c97b8
    0x20c9782: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x20c9787: lea    rdx,[rip+0xd4165a]        # 2e0ade8 <typeinfo name for GameCore::AI::GameCollectionAnalysis+0x48>
    0x20c978e: mov    edi,0x10
    0x20c9793: mov    ecx,0xe8d
    0x20c9798: mov    r8d,0x33
    0x20c979e: xor    r9d,r9d
    0x20c97a1: mov    esi,eax
    0x20c97a3: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x20c97a8: mov    rbx,rax
    0x20c97ab: mov    rdi,rbx
    0x20c97ae: call   1e66830 <GameCore::AI::AdjustHealingFromDispersalEffect::DispersalHealingData::DispersalHealingData()@plt>
    0x20c97b3: mov    DWORD PTR [rbx+0x8],ebp
    0x20c97b6: jmp    20c97ba
    0x20c97b8: xor    ebx,ebx
    0x20c97ba: lea    rdi,[rsp+0x38]
    0x20c97bf: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20c97c4: mov    rax,rbx
    0x20c97c7: add    rsp,0x58
    0x20c97cb: pop    rbx
    0x20c97cc: pop    rbp
    0x20c97cd: ret
    0x20c97ce: jmp    20c97e7
    0x20c97d0: mov    rbx,rax
    0x20c97d3: lea    rdi,[rsp+0x10]
    0x20c97d8: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20c97dd: mov    rdi,rbx
    0x20c97e0: call   1f76d40 <_Unwind_Resume@plt>
    0x20c97e5: jmp    20c97e7
    0x20c97e7: mov    rbx,rax
    0x20c97ea: lea    rdi,[rsp+0x38]
    0x20c97ef: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20c97f4: mov    rdi,rbx
    0x20c97f7: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x20c9710";
}
// XP2 pending 0x20c9800
bool GameCore::AI::AdjustHealingFromDispersalEffect::Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const {
    /* XP2 assembly
    0x20c9800: push   rbp
    0x20c9801: push   r15
    0x20c9803: push   r14
    0x20c9805: push   r12
    0x20c9807: push   rbx
    0x20c9808: sub    rsp,0x50
    0x20c980c: mov    rbx,rsi
    0x20c980f: test   rdx,rdx
    0x20c9812: je     20c9955
    0x20c9818: mov    r14b,0x1
    0x20c981b: cmp    QWORD PTR [rbx+0x80],0x0
    0x20c9823: je     20c9958
    0x20c9829: mov    esi,DWORD PTR [rdx+0x8]
    0x20c982c: lea    r15,[rsp+0x38]
    0x20c9831: mov    rdi,r15
    0x20c9834: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20c9839: lea    r12,[rsp+0x10]
    0x20c983e: mov    esi,0xa
    0x20c9843: mov    rdi,r12
    0x20c9846: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20c984b: lea    rbp,[rsp+0x40]
    0x20c9850: mov    rdi,rbp
    0x20c9853: mov    rsi,r15
    0x20c9856: mov    rdx,r12
    0x20c9859: call   1dff260 <FixedPointT<8u>::operator/(FixedPointT<8u> const&) const@plt>
    0x20c985e: mov    rdi,rbp
    0x20c9861: call   1e8b4c0 <FixedPointT<8u>::Ceil() const@plt>
    0x20c9866: lea    r15,[rsp+0x48]
    0x20c986b: mov    rdi,r15
    0x20c986e: mov    esi,eax
    0x20c9870: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20c9875: mov    rdi,QWORD PTR [rbx+0x80]
    0x20c987c: call   1e1c4f0 <GameCore::Player::Instance::GetTargets() const@plt>
    0x20c9881: mov    rdi,rax
    0x20c9884: call   1ef03a0 <GameCore::AI::Targets::GetKnowledgeBase() const@plt>
    0x20c9889: mov    rdi,rax
    0x20c988c: call   1e731e0 <GameCore::AI::CivKnowledge::NumKnownCamps() const@plt>
    0x20c9891: mov    rdi,rbp
    0x20c9894: mov    esi,eax
    0x20c9896: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20c989b: lea    r12,[rsp+0x8]
    0x20c98a0: mov    esi,0x5
    0x20c98a5: mov    rdi,r12
    0x20c98a8: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20c98ad: mov    rdi,r12
    0x20c98b0: mov    rsi,rbp
    0x20c98b3: call   1e83b40 <FixedPointT<8u>::operator<(FixedPointT<8u> const&) const@plt>
    0x20c98b8: test   al,al
    0x20c98ba: cmovne rbp,r12
    0x20c98be: lea    r12,[rsp+0x10]
    0x20c98c3: mov    rdi,r12
    0x20c98c6: mov    rsi,rbp
    0x20c98c9: mov    rdx,r15
    0x20c98cc: call   1e67fc0 <FixedPointT<8u>::operator*(FixedPointT<8u> const&) const@plt>
    0x20c98d1: lea    r15,[rsp+0x30]
    0x20c98d6: mov    rdi,r15
    0x20c98d9: mov    rsi,r12
    0x20c98dc: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x20c98e1: mov    rax,QWORD PTR [rip+0x1a3f1e0]        # 3b08ac8 <GameCore::PSEUDOYIELD_UNIT_COMBAT-0xf7c48>
    0x20c98e8: mov    edx,DWORD PTR [rax]
    0x20c98ea: mov    rcx,QWORD PTR [rbx+0x80]
    0x20c98f1: lea    rbp,[rsp+0x8]
    0x20c98f6: mov    r8d,0xffffffff
    0x20c98fc: mov    rdi,rbp
    0x20c98ff: mov    rsi,r15
    0x20c9902: call   1edd2c0 <GameCore::AI::ValueManager::NormalizePseudoYields(FixedPointT<8u>, GameCore::PseudoYieldTypes, GameCore::Player::Instance const*, GameCore::PlayerTypes)@plt>
    0x20c9907: lea    r15,[rsp+0x20]
    0x20c990c: mov    rdi,r15
    0x20c990f: mov    rsi,rbp
    0x20c9912: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x20c9917: movss  xmm0,DWORD PTR [rbx+0xbc]
    0x20c991f: lea    r12,[rsp+0x18]
    0x20c9924: mov    rdi,r12
    0x20c9927: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x20c992c: mov    ecx,DWORD PTR [rbx+0xb4]
    0x20c9932: lea    rbp,[rsp+0x28]
    0x20c9937: mov    rdi,rbp
    0x20c993a: mov    rsi,r15
    0x20c993d: mov    rdx,r12
    0x20c9940: call   1e6abf0 <GameCore::AI::ValueManager::DiscountFixedAmount(FixedPointT<8u>, FixedPointT<8u>, int)@plt>
    0x20c9945: mov    rdi,rbp
    0x20c9948: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x20c994d: add    DWORD PTR [rbx+0xc0],eax
    0x20c9953: jmp    20c9958
    0x20c9955: xor    r14d,r14d
    0x20c9958: mov    eax,r14d
    0x20c995b: add    rsp,0x50
    0x20c995f: pop    rbx
    0x20c9960: pop    r12
    0x20c9962: pop    r14
    0x20c9964: pop    r15
    0x20c9966: pop    rbp
    0x20c9967: ret
    */
    throw "TODO: reconstruct 0x20c9800";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::AdjustHealingFromDispersalEffect::DispersalHealingData
// XP2 pending 0x20deae0
GameCore::AI::AdjustHealingFromDispersalEffect::DispersalHealingData::DispersalHealingData() {
    /* XP2 assembly
    0x20deae0: push   rbx
    0x20deae1: mov    rbx,rdi
    0x20deae4: call   1e100b0 <GameCore::AI::GameEffectAnalysis::AnalysisData::AnalysisData()@plt>
    0x20deae9: mov    rax,QWORD PTR [rip+0x1a2e5f8]        # 3b0d0e8 <vtable for GameCore::AI::AdjustHealingFromDispersalEffect::DispersalHealingData+0xfae60>
    0x20deaf0: add    rax,0x10
    0x20deaf4: mov    QWORD PTR [rbx],rax
    0x20deaf7: pop    rbx
    0x20deaf8: ret
    */
    throw "TODO: reconstruct 0x20deae0";
}
// XP2 pending 0x20e16b0
GameCore::AI::AdjustHealingFromDispersalEffect::DispersalHealingData::~DispersalHealingData() {
    /* XP2 assembly
    0x20e16b0: push   rbx
    0x20e16b1: mov    rbx,rdi
    0x20e16b4: call   1e40870 <GameCore::AI::GameEffectAnalysis::AnalysisData::~AnalysisData()@plt>
    0x20e16b9: mov    rdi,rbx
    0x20e16bc: pop    rbx
    0x20e16bd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x20e16b0";
}
#endif // XP2 scaffold
