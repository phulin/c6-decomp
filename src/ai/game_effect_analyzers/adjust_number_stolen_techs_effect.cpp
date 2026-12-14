
#if 0 // XP2 scaffold
// GameCore::AI::AdjustNumberStolenTechsEffect
// XP2 pending 0x20d91d0
GameCore::AI::GameEffectAnalysis::AnalysisData * GameCore::AI::AdjustNumberStolenTechsEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    /* XP2 assembly
    0x20d91d0: push   rbp
    0x20d91d1: push   rbx
    0x20d91d2: sub    rsp,0x58
    0x20d91d6: xorps  xmm0,xmm0
    0x20d91d9: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x20d91de: lea    rdi,[rsp+0x38]
    0x20d91e3: lea    rdx,[rsp+0x10]
    0x20d91e8: call   1f46870 <GameEffects::ArgumentProcessor::ArgumentProcessor(std::__1::vector<GameEffects::ArgumentDefinition, GameEffects::Memory::Allocator<GameEffects::ArgumentDefinition> > const&, std::__1::shared_ptr<GameEffects::IModifierObject> const&)@plt>
    0x20d91ed: lea    rdi,[rsp+0x10]
    0x20d91f2: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20d91f7: lea    rsi,[rip+0xdbf9b8]        # 2e98bb6 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3486>
    0x20d91fe: lea    rdi,[rsp+0x28]
    0x20d9203: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x20d9208: lea    rdi,[rsp+0x8]
    0x20d920d: xor    esi,esi
    0x20d920f: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20d9214: mov    rdx,QWORD PTR [rsp+0x28]
    0x20d9219: mov    rcx,QWORD PTR [rsp+0x30]
    0x20d921e: lea    rdi,[rsp+0x10]
    0x20d9223: lea    rsi,[rsp+0x38]
    0x20d9228: lea    r8,[rsp+0x8]
    0x20d922d: call   1ebcf80 <GameEffects::ArgumentProcessor::GetNumericValue(eastl::basic_string_view<char>, FixedPointT<8u> const&) const@plt>
    0x20d9232: lea    rdi,[rsp+0x10]
    0x20d9237: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x20d923c: mov    ebp,eax
    0x20d923e: test   ebp,ebp
    0x20d9240: je     20d9278
    0x20d9242: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x20d9247: lea    rdx,[rip+0xd31b9a]        # 2e0ade8 <typeinfo name for GameCore::AI::GameCollectionAnalysis+0x48>
    0x20d924e: mov    edi,0x10
    0x20d9253: mov    ecx,0x1f5f
    0x20d9258: mov    r8d,0x33
    0x20d925e: xor    r9d,r9d
    0x20d9261: mov    esi,eax
    0x20d9263: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x20d9268: mov    rbx,rax
    0x20d926b: mov    rdi,rbx
    0x20d926e: call   1f3f2b0 <GameCore::AI::AdjustNumberStolenTechsEffect::SpyBonusData::SpyBonusData()@plt>
    0x20d9273: mov    DWORD PTR [rbx+0x8],ebp
    0x20d9276: jmp    20d927a
    0x20d9278: xor    ebx,ebx
    0x20d927a: lea    rdi,[rsp+0x38]
    0x20d927f: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20d9284: mov    rax,rbx
    0x20d9287: add    rsp,0x58
    0x20d928b: pop    rbx
    0x20d928c: pop    rbp
    0x20d928d: ret
    0x20d928e: jmp    20d92a7
    0x20d9290: mov    rbx,rax
    0x20d9293: lea    rdi,[rsp+0x10]
    0x20d9298: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20d929d: mov    rdi,rbx
    0x20d92a0: call   1f76d40 <_Unwind_Resume@plt>
    0x20d92a5: jmp    20d92a7
    0x20d92a7: mov    rbx,rax
    0x20d92aa: lea    rdi,[rsp+0x38]
    0x20d92af: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20d92b4: mov    rdi,rbx
    0x20d92b7: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x20d91d0";
}
// XP2 pending 0x20d92c0
bool GameCore::AI::AdjustNumberStolenTechsEffect::Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const {
    /* XP2 assembly
    0x20d92c0: push   rbp
    0x20d92c1: push   r15
    0x20d92c3: push   r14
    0x20d92c5: push   r13
    0x20d92c7: push   r12
    0x20d92c9: push   rbx
    0x20d92ca: sub    rsp,0x38
    0x20d92ce: mov    rbp,rsi
    0x20d92d1: mov    QWORD PTR [rsp+0x18],rdx
    0x20d92d6: test   rdx,rdx
    0x20d92d9: je     20d9451
    0x20d92df: mov    rdi,QWORD PTR [rbp+0x80]
    0x20d92e6: mov    al,0x1
    0x20d92e8: test   rdi,rdi
    0x20d92eb: je     20d9453
    0x20d92f1: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x20d92f6: mov    rdi,rax
    0x20d92f9: call   1e0ea10 <GameCore::Player::Units::Begin() const@plt>
    0x20d92fe: mov    QWORD PTR [rsp+0x10],rax
    0x20d9303: mov    rdi,QWORD PTR [rbp+0x80]
    0x20d930a: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x20d930f: mov    rdi,rax
    0x20d9312: call   1f92020 <GameCore::Player::Units::End() const@plt>
    0x20d9317: mov    QWORD PTR [rsp+0x8],rax
    0x20d931c: lea    rdi,[rsp+0x10]
    0x20d9321: lea    rsi,[rsp+0x8]
    0x20d9326: call   1f5b630 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x20d932b: test   al,al
    0x20d932d: je     20d944d
    0x20d9333: lea    rbx,[rsp+0x10]
    0x20d9338: nop    DWORD PTR [rax+rax*1+0x0]
    0x20d9340: mov    rdi,rbx
    0x20d9343: call   1ee3800 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::const_iterator::operator*() const@plt>
    0x20d9348: mov    rdi,rax
    0x20d934b: call   1e43a20 <GameCore::Unit::Instance::GetOperationQueue() const@plt>
    0x20d9350: mov    r12,rax
    0x20d9353: mov    rdi,r12
    0x20d9356: call   1ee89d0 <GameCore::Utilities::Queue<GameCore::Unit::Operations::Node, 4>::Begin() const@plt>
    0x20d935b: mov    r13,rax
    0x20d935e: jmp    20d9364
    0x20d9360: add    r13,0x28
    0x20d9364: mov    rdi,r12
    0x20d9367: call   1f24720 <GameCore::Utilities::Queue<GameCore::Unit::Operations::Node, 4>::End() const@plt>
    0x20d936c: cmp    r13,rax
    0x20d936f: je     20d9410
    0x20d9375: mov    edi,DWORD PTR [r13+0x0]
    0x20d9379: call   1e30480 <GameCore::Types::GetHash(GameCore::UnitOperationTypes)@plt>
    0x20d937e: cmp    eax,0xd8687469
    0x20d9383: jne    20d9360
    0x20d9385: mov    rax,QWORD PTR [rsp+0x18]
    0x20d938a: mov    esi,DWORD PTR [rax+0x8]
    0x20d938d: lea    rbx,[rsp+0x28]
    0x20d9392: mov    rdi,rbx
    0x20d9395: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20d939a: mov    rax,QWORD PTR [rip+0x1a32777]        # 3b0bb18 <GameCore::PSEUDOYIELD_UNIT_SPY-0xf4c14>
    0x20d93a1: mov    edx,DWORD PTR [rax]
    0x20d93a3: mov    rcx,QWORD PTR [rbp+0x80]
    0x20d93aa: mov    r8d,0xffffffff
    0x20d93b0: lea    r15,[rsp+0x30]
    0x20d93b5: mov    rdi,r15
    0x20d93b8: mov    rsi,rbx
    0x20d93bb: call   1edd2c0 <GameCore::AI::ValueManager::NormalizePseudoYields(FixedPointT<8u>, GameCore::PseudoYieldTypes, GameCore::Player::Instance const*, GameCore::PlayerTypes)@plt>
    0x20d93c0: movss  xmm0,DWORD PTR [rbp+0xbc]
    0x20d93c8: lea    r14,[rsp+0x20]
    0x20d93cd: mov    rdi,r14
    0x20d93d0: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x20d93d5: mov    ecx,DWORD PTR [rbp+0xb4]
    0x20d93db: lea    rbx,[rsp+0x8]
    0x20d93e0: mov    rdi,rbx
    0x20d93e3: mov    rsi,r15
    0x20d93e6: mov    rdx,r14
    0x20d93e9: call   1e6abf0 <GameCore::AI::ValueManager::DiscountFixedAmount(FixedPointT<8u>, FixedPointT<8u>, int)@plt>
    0x20d93ee: mov    rdi,rbx
    0x20d93f1: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x20d93f6: add    DWORD PTR [rbp+0xc0],eax
    0x20d93fc: jmp    20d9360
    0x20d9401: data16 data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x20d9410: xor    esi,esi
    0x20d9412: lea    rbx,[rsp+0x10]
    0x20d9417: mov    rdi,rbx
    0x20d941a: call   1f78e90 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::const_iterator::operator++(int)@plt>
    0x20d941f: mov    rdi,QWORD PTR [rbp+0x80]
    0x20d9426: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x20d942b: mov    rdi,rax
    0x20d942e: call   1f92020 <GameCore::Player::Units::End() const@plt>
    0x20d9433: mov    QWORD PTR [rsp+0x8],rax
    0x20d9438: mov    rdi,rbx
    0x20d943b: lea    rsi,[rsp+0x8]
    0x20d9440: call   1f5b630 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x20d9445: test   al,al
    0x20d9447: jne    20d9340
    0x20d944d: mov    al,0x1
    0x20d944f: jmp    20d9453
    0x20d9451: xor    eax,eax
    0x20d9453: add    rsp,0x38
    0x20d9457: pop    rbx
    0x20d9458: pop    r12
    0x20d945a: pop    r13
    0x20d945c: pop    r14
    0x20d945e: pop    r15
    0x20d9460: pop    rbp
    0x20d9461: ret
    */
    throw "TODO: reconstruct 0x20d92c0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::AdjustNumberStolenTechsEffect::SpyBonusData
// XP2 pending 0x20e06f0
GameCore::AI::AdjustNumberStolenTechsEffect::SpyBonusData::SpyBonusData() {
    /* XP2 assembly
    0x20e06f0: push   rbx
    0x20e06f1: mov    rbx,rdi
    0x20e06f4: call   1e100b0 <GameCore::AI::GameEffectAnalysis::AnalysisData::AnalysisData()@plt>
    0x20e06f9: mov    rax,QWORD PTR [rip+0x1a26f08]        # 3b07608 <vtable for GameCore::AI::AdjustNumberStolenTechsEffect::SpyBonusData+0xf3b40>
    0x20e0700: add    rax,0x10
    0x20e0704: mov    QWORD PTR [rbx],rax
    0x20e0707: pop    rbx
    0x20e0708: ret
    */
    throw "TODO: reconstruct 0x20e06f0";
}
// XP2 pending 0x20e28f0
GameCore::AI::AdjustNumberStolenTechsEffect::SpyBonusData::~SpyBonusData() {
    /* XP2 assembly
    0x20e28f0: push   rbx
    0x20e28f1: mov    rbx,rdi
    0x20e28f4: call   1e40870 <GameCore::AI::GameEffectAnalysis::AnalysisData::~AnalysisData()@plt>
    0x20e28f9: mov    rdi,rbx
    0x20e28fc: pop    rbx
    0x20e28fd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x20e28f0";
}
#endif // XP2 scaffold
