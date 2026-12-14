
#if 0 // XP2 scaffold
// GameCore::AI::AdjustUnitUpgradeDiscountEffect
// XP2 pending 0x20ce640
GameCore::AI::GameEffectAnalysis::AnalysisData * GameCore::AI::AdjustUnitUpgradeDiscountEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    /* XP2 assembly
    0x20ce640: push   rbp
    0x20ce641: push   r14
    0x20ce643: push   rbx
    0x20ce644: sub    rsp,0x50
    0x20ce648: xorps  xmm0,xmm0
    0x20ce64b: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x20ce650: lea    rdi,[rsp+0x30]
    0x20ce655: lea    rdx,[rsp+0x10]
    0x20ce65a: call   1f46870 <GameEffects::ArgumentProcessor::ArgumentProcessor(std::__1::vector<GameEffects::ArgumentDefinition, GameEffects::Memory::Allocator<GameEffects::ArgumentDefinition> > const&, std::__1::shared_ptr<GameEffects::IModifierObject> const&)@plt>
    0x20ce65f: lea    rdi,[rsp+0x10]
    0x20ce664: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20ce669: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x20ce66e: mov    ebp,eax
    0x20ce670: lea    rdx,[rip+0xd3c771]        # 2e0ade8 <typeinfo name for GameCore::AI::GameCollectionAnalysis+0x48>
    0x20ce677: mov    edi,0x10
    0x20ce67c: mov    ecx,0x13ba
    0x20ce681: mov    r8d,0x33
    0x20ce687: xor    r9d,r9d
    0x20ce68a: mov    esi,ebp
    0x20ce68c: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x20ce691: mov    rbx,rax
    0x20ce694: mov    rdi,rbx
    0x20ce697: call   1e1dfd0 <GameCore::AI::AdjustUnitUpgradeDiscountEffect::DiscountData::DiscountData()@plt>
    0x20ce69c: lea    rsi,[rip+0xdca513]        # 2e98bb6 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3486>
    0x20ce6a3: lea    rdi,[rsp+0x20]
    0x20ce6a8: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x20ce6ad: lea    rdi,[rsp+0x8]
    0x20ce6b2: xor    esi,esi
    0x20ce6b4: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20ce6b9: mov    rdx,QWORD PTR [rsp+0x20]
    0x20ce6be: mov    rcx,QWORD PTR [rsp+0x28]
    0x20ce6c3: lea    rdi,[rsp+0x10]
    0x20ce6c8: lea    rsi,[rsp+0x30]
    0x20ce6cd: lea    r8,[rsp+0x8]
    0x20ce6d2: call   1ebcf80 <GameEffects::ArgumentProcessor::GetNumericValue(eastl::basic_string_view<char>, FixedPointT<8u> const&) const@plt>
    0x20ce6d7: lea    rdi,[rsp+0x10]
    0x20ce6dc: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x20ce6e1: xorps  xmm0,xmm0
    0x20ce6e4: cvtsi2ss xmm0,eax
    0x20ce6e8: mulss  xmm0,DWORD PTR [rip+0xd2f494]        # 2dfdb84 <typeinfo name for std::__1::__function::__base<GameCore::AI::OffTurnProcessingStatus ()>+0x54>
    0x20ce6f0: mov    rdi,rbx
    0x20ce6f3: add    rdi,0x8
    0x20ce6f7: call   1f49130 <FixedPointT<8u>::operator=(float)@plt>
    0x20ce6fc: lea    rdi,[rsp+0x30]
    0x20ce701: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20ce706: mov    rax,rbx
    0x20ce709: add    rsp,0x50
    0x20ce70d: pop    rbx
    0x20ce70e: pop    r14
    0x20ce710: pop    rbp
    0x20ce711: ret
    0x20ce712: jmp    20ce74f
    0x20ce714: mov    r14,rax
    0x20ce717: lea    rdx,[rip+0xd3c6ca]        # 2e0ade8 <typeinfo name for GameCore::AI::GameCollectionAnalysis+0x48>
    0x20ce71e: mov    ecx,0x13ba
    0x20ce723: mov    r8d,0x33
    0x20ce729: xor    r9d,r9d
    0x20ce72c: mov    rdi,rbx
    0x20ce72f: mov    esi,ebp
    0x20ce731: call   1e29870 <operator delete(void*, int, char const*, int, int, int)@plt>
    0x20ce736: jmp    20ce752
    0x20ce738: mov    r14,rax
    0x20ce73b: lea    rdi,[rsp+0x10]
    0x20ce740: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20ce745: mov    rdi,r14
    0x20ce748: call   1f76d40 <_Unwind_Resume@plt>
    0x20ce74d: jmp    20ce74f
    0x20ce74f: mov    r14,rax
    0x20ce752: lea    rdi,[rsp+0x30]
    0x20ce757: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20ce75c: mov    rdi,r14
    0x20ce75f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x20ce640";
}
// XP2 pending 0x20ce770
bool GameCore::AI::AdjustUnitUpgradeDiscountEffect::Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const {
    /* XP2 assembly
    0x20ce770: push   rbp
    0x20ce771: push   r15
    0x20ce773: push   r14
    0x20ce775: push   r13
    0x20ce777: push   r12
    0x20ce779: push   rbx
    0x20ce77a: sub    rsp,0x48
    0x20ce77e: mov    r12,rsi
    0x20ce781: mov    QWORD PTR [rsp+0x8],rdx
    0x20ce786: test   rdx,rdx
    0x20ce789: je     20ce8d2
    0x20ce78f: mov    rdi,QWORD PTR [r12+0x80]
    0x20ce797: mov    al,0x1
    0x20ce799: test   rdi,rdi
    0x20ce79c: je     20ce8d4
    0x20ce7a2: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x20ce7a7: mov    rbx,rax
    0x20ce7aa: mov    rdi,rbx
    0x20ce7ad: call   1f61d00 <GameCore::Player::Units::begin() const@plt>
    0x20ce7b2: mov    QWORD PTR [rsp+0x18],rax
    0x20ce7b7: mov    rdi,rbx
    0x20ce7ba: call   1edecd0 <GameCore::Player::Units::end() const@plt>
    0x20ce7bf: mov    QWORD PTR [rsp+0x10],rax
    0x20ce7c4: lea    rdi,[rsp+0x18]
    0x20ce7c9: lea    rsi,[rsp+0x10]
    0x20ce7ce: call   1f5b630 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x20ce7d3: test   al,al
    0x20ce7d5: je     20ce8ce
    0x20ce7db: add    QWORD PTR [rsp+0x8],0x8
    0x20ce7e1: lea    r15,[rsp+0x18]
    0x20ce7e6: lea    r13,[rsp+0x38]
    0x20ce7eb: lea    rbx,[rsp+0x10]
    0x20ce7f0: mov    rdi,r15
    0x20ce7f3: call   1ee3800 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::const_iterator::operator*() const@plt>
    0x20ce7f8: mov    r14,rax
    0x20ce7fb: call   1fb2320 <GameCore::Unit::Upgrade::Manager::Get()@plt>
    0x20ce800: mov    edx,0x1
    0x20ce805: xor    ecx,ecx
    0x20ce807: mov    rdi,rax
    0x20ce80a: mov    rsi,r14
    0x20ce80d: call   1f716d0 <GameCore::Unit::Upgrade::Manager::CanUpgrade(GameCore::Unit::Instance const*, bool, Data::TypedVariantMap*) const@plt>
    0x20ce812: test   al,al
    0x20ce814: je     20ce8b3
    0x20ce81a: call   1fb2320 <GameCore::Unit::Upgrade::Manager::Get()@plt>
    0x20ce81f: mov    rdi,rax
    0x20ce822: mov    rsi,r14
    0x20ce825: call   1ea9580 <GameCore::Unit::Upgrade::Manager::GetUpgradeCost(GameCore::Unit::Instance const*) const@plt>
    0x20ce82a: mov    rdi,r13
    0x20ce82d: mov    esi,eax
    0x20ce82f: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20ce834: lea    rbp,[rsp+0x40]
    0x20ce839: mov    rdi,rbp
    0x20ce83c: mov    rsi,QWORD PTR [rsp+0x8]
    0x20ce841: mov    rdx,r13
    0x20ce844: call   1e67fc0 <FixedPointT<8u>::operator*(FixedPointT<8u> const&) const@plt>
    0x20ce849: mov    r14,rbx
    0x20ce84c: lea    rbx,[rsp+0x30]
    0x20ce851: mov    rdi,rbx
    0x20ce854: mov    rsi,rbp
    0x20ce857: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x20ce85c: mov    rax,QWORD PTR [rip+0x1a3e19d]        # 3b0ca00 <GameCore::YIELD_GOLD-0xfaefc>
    0x20ce863: mov    edx,DWORD PTR [rax]
    0x20ce865: mov    rcx,QWORD PTR [r12+0x80]
    0x20ce86d: lea    rbp,[rsp+0x28]
    0x20ce872: mov    rdi,rbp
    0x20ce875: mov    rsi,rbx
    0x20ce878: call   1e09920 <GameCore::AI::ValueManager::NormalizeYields(FixedPointT<8u>, GameCore::YieldTypes, GameCore::Player::Instance const*)@plt>
    0x20ce87d: lea    rbx,[rsp+0x20]
    0x20ce882: mov    rdi,rbx
    0x20ce885: movss  xmm0,DWORD PTR [rip+0xd3c54b]        # 2e0add8 <typeinfo name for GameCore::AI::GameCollectionAnalysis+0x38>
    0x20ce88d: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x20ce892: mov    rdi,r13
    0x20ce895: mov    rsi,rbp
    0x20ce898: mov    rdx,rbx
    0x20ce89b: mov    rbx,r14
    0x20ce89e: call   1e67fc0 <FixedPointT<8u>::operator*(FixedPointT<8u> const&) const@plt>
    0x20ce8a3: mov    rdi,r13
    0x20ce8a6: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x20ce8ab: add    DWORD PTR [r12+0xc0],eax
    0x20ce8b3: mov    rdi,r15
    0x20ce8b6: call   1f4f740 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::const_iterator::operator++()@plt>
    0x20ce8bb: mov    rdi,r15
    0x20ce8be: mov    rsi,rbx
    0x20ce8c1: call   1f5b630 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x20ce8c6: test   al,al
    0x20ce8c8: jne    20ce7f0
    0x20ce8ce: mov    al,0x1
    0x20ce8d0: jmp    20ce8d4
    0x20ce8d2: xor    eax,eax
    0x20ce8d4: add    rsp,0x48
    0x20ce8d8: pop    rbx
    0x20ce8d9: pop    r12
    0x20ce8db: pop    r13
    0x20ce8dd: pop    r14
    0x20ce8df: pop    r15
    0x20ce8e1: pop    rbp
    0x20ce8e2: ret
    */
    throw "TODO: reconstruct 0x20ce770";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::AdjustUnitUpgradeDiscountEffect::DiscountData
// XP2 pending 0x20df140
GameCore::AI::AdjustUnitUpgradeDiscountEffect::DiscountData::DiscountData() {
    /* XP2 assembly
    0x20df140: push   rbx
    0x20df141: mov    rbx,rdi
    0x20df144: call   1e100b0 <GameCore::AI::GameEffectAnalysis::AnalysisData::AnalysisData()@plt>
    0x20df149: mov    rax,QWORD PTR [rip+0x1a31c58]        # 3b10da8 <vtable for GameCore::AI::AdjustUnitUpgradeDiscountEffect::DiscountData+0xfe3a0>
    0x20df150: add    rax,0x10
    0x20df154: mov    QWORD PTR [rbx],rax
    0x20df157: add    rbx,0x8
    0x20df15b: mov    rdi,rbx
    0x20df15e: pop    rbx
    0x20df15f: jmp    1e4f8f0 <FixedPointT<8u>::FixedPointT()@plt>
    */
    throw "TODO: reconstruct 0x20df140";
}
// XP2 pending 0x20e1a80
GameCore::AI::AdjustUnitUpgradeDiscountEffect::DiscountData::~DiscountData() {
    /* XP2 assembly
    0x20e1a80: push   rbx
    0x20e1a81: mov    rbx,rdi
    0x20e1a84: call   1e40870 <GameCore::AI::GameEffectAnalysis::AnalysisData::~AnalysisData()@plt>
    0x20e1a89: mov    rdi,rbx
    0x20e1a8c: pop    rbx
    0x20e1a8d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x20e1a80";
}
#endif // XP2 scaffold
