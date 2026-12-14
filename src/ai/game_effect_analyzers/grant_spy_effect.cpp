
#if 0 // XP2 scaffold
// GameCore::AI::GrantSpyEffect
// XP2 pending 0x20d6280
GameCore::AI::GameEffectAnalysis::AnalysisData * GameCore::AI::GrantSpyEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    /* XP2 assembly
    0x20d6280: push   rbp
    0x20d6281: push   rbx
    0x20d6282: sub    rsp,0x58
    0x20d6286: xorps  xmm0,xmm0
    0x20d6289: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x20d628e: lea    rdi,[rsp+0x38]
    0x20d6293: lea    rdx,[rsp+0x10]
    0x20d6298: call   1f46870 <GameEffects::ArgumentProcessor::ArgumentProcessor(std::__1::vector<GameEffects::ArgumentDefinition, GameEffects::Memory::Allocator<GameEffects::ArgumentDefinition> > const&, std::__1::shared_ptr<GameEffects::IModifierObject> const&)@plt>
    0x20d629d: lea    rdi,[rsp+0x10]
    0x20d62a2: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20d62a7: lea    rsi,[rip+0xdc2908]        # 2e98bb6 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3486>
    0x20d62ae: lea    rdi,[rsp+0x28]
    0x20d62b3: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x20d62b8: lea    rdi,[rsp+0x8]
    0x20d62bd: xor    esi,esi
    0x20d62bf: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20d62c4: mov    rdx,QWORD PTR [rsp+0x28]
    0x20d62c9: mov    rcx,QWORD PTR [rsp+0x30]
    0x20d62ce: lea    rdi,[rsp+0x10]
    0x20d62d3: lea    rsi,[rsp+0x38]
    0x20d62d8: lea    r8,[rsp+0x8]
    0x20d62dd: call   1ebcf80 <GameEffects::ArgumentProcessor::GetNumericValue(eastl::basic_string_view<char>, FixedPointT<8u> const&) const@plt>
    0x20d62e2: lea    rdi,[rsp+0x10]
    0x20d62e7: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x20d62ec: mov    ebp,eax
    0x20d62ee: test   ebp,ebp
    0x20d62f0: je     20d6328
    0x20d62f2: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x20d62f7: lea    rdx,[rip+0xd34aea]        # 2e0ade8 <typeinfo name for GameCore::AI::GameCollectionAnalysis+0x48>
    0x20d62fe: mov    edi,0x10
    0x20d6303: mov    ecx,0x1c2c
    0x20d6308: mov    r8d,0x33
    0x20d630e: xor    r9d,r9d
    0x20d6311: mov    esi,eax
    0x20d6313: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x20d6318: mov    rbx,rax
    0x20d631b: mov    rdi,rbx
    0x20d631e: call   1e6aa30 <GameCore::AI::GrantSpyEffect::SpyData::SpyData()@plt>
    0x20d6323: mov    DWORD PTR [rbx+0x8],ebp
    0x20d6326: jmp    20d632a
    0x20d6328: xor    ebx,ebx
    0x20d632a: lea    rdi,[rsp+0x38]
    0x20d632f: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20d6334: mov    rax,rbx
    0x20d6337: add    rsp,0x58
    0x20d633b: pop    rbx
    0x20d633c: pop    rbp
    0x20d633d: ret
    0x20d633e: jmp    20d6357
    0x20d6340: mov    rbx,rax
    0x20d6343: lea    rdi,[rsp+0x10]
    0x20d6348: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20d634d: mov    rdi,rbx
    0x20d6350: call   1f76d40 <_Unwind_Resume@plt>
    0x20d6355: jmp    20d6357
    0x20d6357: mov    rbx,rax
    0x20d635a: lea    rdi,[rsp+0x38]
    0x20d635f: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20d6364: mov    rdi,rbx
    0x20d6367: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x20d6280";
}
// XP2 pending 0x20d6370
bool GameCore::AI::GrantSpyEffect::Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const {
    /* XP2 assembly
    0x20d6370: push   rbp
    0x20d6371: push   r15
    0x20d6373: push   r14
    0x20d6375: push   r12
    0x20d6377: push   rbx
    0x20d6378: sub    rsp,0x20
    0x20d637c: mov    rbx,rsi
    0x20d637f: test   rdx,rdx
    0x20d6382: je     20d640e
    0x20d6388: mov    bpl,0x1
    0x20d638b: cmp    QWORD PTR [rbx+0x80],0x0
    0x20d6393: je     20d6410
    0x20d6395: mov    esi,DWORD PTR [rdx+0x8]
    0x20d6398: lea    r14,[rsp+0x8]
    0x20d639d: mov    rdi,r14
    0x20d63a0: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20d63a5: mov    rax,QWORD PTR [rip+0x1a3576c]        # 3b0bb18 <GameCore::PSEUDOYIELD_UNIT_SPY-0xf4c14>
    0x20d63ac: mov    edx,DWORD PTR [rax]
    0x20d63ae: mov    rcx,QWORD PTR [rbx+0x80]
    0x20d63b5: lea    r15,[rsp+0x10]
    0x20d63ba: mov    r8d,0xffffffff
    0x20d63c0: mov    rdi,r15
    0x20d63c3: mov    rsi,r14
    0x20d63c6: call   1edd2c0 <GameCore::AI::ValueManager::NormalizePseudoYields(FixedPointT<8u>, GameCore::PseudoYieldTypes, GameCore::Player::Instance const*, GameCore::PlayerTypes)@plt>
    0x20d63cb: movss  xmm0,DWORD PTR [rbx+0xbc]
    0x20d63d3: mov    r14,rsp
    0x20d63d6: mov    rdi,r14
    0x20d63d9: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x20d63de: mov    ecx,DWORD PTR [rbx+0xb4]
    0x20d63e4: mov    r8d,DWORD PTR [rbx+0xb8]
    0x20d63eb: lea    r12,[rsp+0x18]
    0x20d63f0: mov    rdi,r12
    0x20d63f3: mov    rsi,r15
    0x20d63f6: mov    rdx,r14
    0x20d63f9: call   1ea41f0 <GameCore::AI::ValueManager::DiscountTimedIncomeStream(FixedPointT<8u>, FixedPointT<8u>, int, int)@plt>
    0x20d63fe: mov    rdi,r12
    0x20d6401: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x20d6406: add    DWORD PTR [rbx+0xc0],eax
    0x20d640c: jmp    20d6410
    0x20d640e: xor    ebp,ebp
    0x20d6410: mov    eax,ebp
    0x20d6412: add    rsp,0x20
    0x20d6416: pop    rbx
    0x20d6417: pop    r12
    0x20d6419: pop    r14
    0x20d641b: pop    r15
    0x20d641d: pop    rbp
    0x20d641e: ret
    */
    throw "TODO: reconstruct 0x20d6370";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::GrantSpyEffect::SpyData
// XP2 pending 0x20e0160
GameCore::AI::GrantSpyEffect::SpyData::SpyData() {
    /* XP2 assembly
    0x20e0160: push   rbx
    0x20e0161: mov    rbx,rdi
    0x20e0164: call   1e100b0 <GameCore::AI::GameEffectAnalysis::AnalysisData::AnalysisData()@plt>
    0x20e0169: mov    rax,QWORD PTR [rip+0x1a3e7c8]        # 3b1e938 <vtable for GameCore::AI::GrantSpyEffect::SpyData+0x10b2f0>
    0x20e0170: add    rax,0x10
    0x20e0174: mov    QWORD PTR [rbx],rax
    0x20e0177: pop    rbx
    0x20e0178: ret
    */
    throw "TODO: reconstruct 0x20e0160";
}
// XP2 pending 0x20e2200
GameCore::AI::GrantSpyEffect::SpyData::~SpyData() {
    /* XP2 assembly
    0x20e2200: push   rbx
    0x20e2201: mov    rbx,rdi
    0x20e2204: call   1e40870 <GameCore::AI::GameEffectAnalysis::AnalysisData::~AnalysisData()@plt>
    0x20e2209: mov    rdi,rbx
    0x20e220c: pop    rbx
    0x20e220d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x20e2200";
}
#endif // XP2 scaffold
