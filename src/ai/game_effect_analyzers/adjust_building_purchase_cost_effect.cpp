
#if 0 // XP2 scaffold
// GameCore::AI::AdjustBuildingPurchaseCostEffect
// XP2 pending 0x20be480
GameCore::AI::GameEffectAnalysis::AnalysisData * GameCore::AI::AdjustBuildingPurchaseCostEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    /* XP2 assembly
    0x20be480: push   rbp
    0x20be481: push   rbx
    0x20be482: sub    rsp,0x58
    0x20be486: xorps  xmm0,xmm0
    0x20be489: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x20be48e: lea    rdi,[rsp+0x38]
    0x20be493: lea    rdx,[rsp+0x10]
    0x20be498: call   1f46870 <GameEffects::ArgumentProcessor::ArgumentProcessor(std::__1::vector<GameEffects::ArgumentDefinition, GameEffects::Memory::Allocator<GameEffects::ArgumentDefinition> > const&, std::__1::shared_ptr<GameEffects::IModifierObject> const&)@plt>
    0x20be49d: lea    rdi,[rsp+0x10]
    0x20be4a2: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20be4a7: lea    rsi,[rip+0xdda708]        # 2e98bb6 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3486>
    0x20be4ae: lea    rdi,[rsp+0x28]
    0x20be4b3: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x20be4b8: lea    rdi,[rsp+0x8]
    0x20be4bd: xor    esi,esi
    0x20be4bf: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20be4c4: mov    rdx,QWORD PTR [rsp+0x28]
    0x20be4c9: mov    rcx,QWORD PTR [rsp+0x30]
    0x20be4ce: lea    rdi,[rsp+0x10]
    0x20be4d3: lea    rsi,[rsp+0x38]
    0x20be4d8: lea    r8,[rsp+0x8]
    0x20be4dd: call   1ebcf80 <GameEffects::ArgumentProcessor::GetNumericValue(eastl::basic_string_view<char>, FixedPointT<8u> const&) const@plt>
    0x20be4e2: lea    rdi,[rsp+0x10]
    0x20be4e7: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x20be4ec: mov    ebp,eax
    0x20be4ee: test   ebp,ebp
    0x20be4f0: je     20be528
    0x20be4f2: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x20be4f7: lea    rdx,[rip+0xd4c8ea]        # 2e0ade8 <typeinfo name for GameCore::AI::GameCollectionAnalysis+0x48>
    0x20be4fe: mov    edi,0x10
    0x20be503: mov    ecx,0x281
    0x20be508: mov    r8d,0x33
    0x20be50e: xor    r9d,r9d
    0x20be511: mov    esi,eax
    0x20be513: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x20be518: mov    rbx,rax
    0x20be51b: mov    rdi,rbx
    0x20be51e: call   1f5edc0 <GameCore::AI::AdjustBuildingPurchaseCostEffect::BuildingPurchaseData::BuildingPurchaseData()@plt>
    0x20be523: mov    DWORD PTR [rbx+0x8],ebp
    0x20be526: jmp    20be52a
    0x20be528: xor    ebx,ebx
    0x20be52a: lea    rdi,[rsp+0x38]
    0x20be52f: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20be534: mov    rax,rbx
    0x20be537: add    rsp,0x58
    0x20be53b: pop    rbx
    0x20be53c: pop    rbp
    0x20be53d: ret
    0x20be53e: jmp    20be557
    0x20be540: mov    rbx,rax
    0x20be543: lea    rdi,[rsp+0x10]
    0x20be548: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20be54d: mov    rdi,rbx
    0x20be550: call   1f76d40 <_Unwind_Resume@plt>
    0x20be555: jmp    20be557
    0x20be557: mov    rbx,rax
    0x20be55a: lea    rdi,[rsp+0x38]
    0x20be55f: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20be564: mov    rdi,rbx
    0x20be567: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x20be480";
}
// XP2 pending 0x20be570
bool GameCore::AI::AdjustBuildingPurchaseCostEffect::Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const {
    /* XP2 assembly
    0x20be570: push   rbp
    0x20be571: push   r15
    0x20be573: push   r14
    0x20be575: push   r13
    0x20be577: push   r12
    0x20be579: push   rbx
    0x20be57a: sub    rsp,0x68
    0x20be57e: mov    rbp,rdx
    0x20be581: mov    rbx,rsi
    0x20be584: test   rbp,rbp
    0x20be587: je     20be74c
    0x20be58d: mov    r15b,0x1
    0x20be590: cmp    QWORD PTR [rbx+0x70],0x0
    0x20be595: je     20be75d
    0x20be59b: cmp    QWORD PTR [rbx+0x80],0x0
    0x20be5a3: je     20be75d
    0x20be5a9: lea    rdi,[rsp+0x10]
    0x20be5ae: xor    esi,esi
    0x20be5b0: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20be5b5: mov    rdi,QWORD PTR [rbx+0x80]
    0x20be5bc: call   1fb1030 <GameCore::Player::Instance::GetTreasury() const@plt>
    0x20be5c1: lea    r12,[rsp+0x58]
    0x20be5c6: mov    rdi,r12
    0x20be5c9: mov    rsi,rax
    0x20be5cc: call   1fb8cb0 <GameCore::Player::Treasury::GetGoldBalance() const@plt>
    0x20be5d1: lea    r14,[rsp+0x8]
    0x20be5d6: movss  xmm0,DWORD PTR [rip+0xd3c686]        # 2dfac64 <_fini+0xc90>
    0x20be5de: mov    rdi,r14
    0x20be5e1: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x20be5e6: lea    r13,[rsp+0x60]
    0x20be5eb: mov    rdi,r13
    0x20be5ee: mov    rsi,r12
    0x20be5f1: mov    rdx,r14
    0x20be5f4: call   1e67fc0 <FixedPointT<8u>::operator*(FixedPointT<8u> const&) const@plt>
    0x20be5f9: mov    rdi,QWORD PTR [rbx+0x80]
    0x20be600: call   1fb1030 <GameCore::Player::Instance::GetTreasury() const@plt>
    0x20be605: lea    r14,[rsp+0x50]
    0x20be60a: mov    rdi,r14
    0x20be60d: mov    rsi,rax
    0x20be610: call   1fb95d0 <GameCore::Player::Treasury::GetGoldYield() const@plt>
    0x20be615: mov    r12,rsp
    0x20be618: mov    rdi,r12
    0x20be61b: movss  xmm0,DWORD PTR [rip+0xd3c641]        # 2dfac64 <_fini+0xc90>
    0x20be623: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x20be628: lea    rdi,[rsp+0x8]
    0x20be62d: mov    rsi,r14
    0x20be630: mov    rdx,r12
    0x20be633: call   1e67fc0 <FixedPointT<8u>::operator*(FixedPointT<8u> const&) const@plt>
    0x20be638: mov    esi,DWORD PTR [rbp+0x8]
    0x20be63b: lea    r14,[rsp+0x18]
    0x20be640: mov    rdi,r14
    0x20be643: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20be648: lea    r12,[rsp+0x40]
    0x20be64d: mov    rdi,r12
    0x20be650: mov    rsi,r13
    0x20be653: mov    rdx,r14
    0x20be656: call   1e67fc0 <FixedPointT<8u>::operator*(FixedPointT<8u> const&) const@plt>
    0x20be65b: mov    rax,QWORD PTR [rip+0x1a4e39e]        # 3b0ca00 <GameCore::YIELD_GOLD-0xfaefc>
    0x20be662: mov    edx,DWORD PTR [rax]
    0x20be664: mov    rcx,QWORD PTR [rbx+0x80]
    0x20be66b: lea    r14,[rsp+0x48]
    0x20be670: mov    rdi,r14
    0x20be673: mov    rsi,r12
    0x20be676: call   1e09920 <GameCore::AI::ValueManager::NormalizeYields(FixedPointT<8u>, GameCore::YieldTypes, GameCore::Player::Instance const*)@plt>
    0x20be67b: movss  xmm0,DWORD PTR [rbx+0xbc]
    0x20be683: lea    r12,[rsp+0x38]
    0x20be688: mov    rdi,r12
    0x20be68b: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x20be690: mov    ecx,DWORD PTR [rbx+0xb4]
    0x20be696: mov    r13,rsp
    0x20be699: mov    rdi,r13
    0x20be69c: mov    rsi,r14
    0x20be69f: mov    rdx,r12
    0x20be6a2: call   1e6abf0 <GameCore::AI::ValueManager::DiscountFixedAmount(FixedPointT<8u>, FixedPointT<8u>, int)@plt>
    0x20be6a7: lea    rdi,[rsp+0x10]
    0x20be6ac: mov    rsi,r13
    0x20be6af: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x20be6b4: mov    esi,DWORD PTR [rbp+0x8]
    0x20be6b7: lea    rbp,[rsp+0x18]
    0x20be6bc: mov    rdi,rbp
    0x20be6bf: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20be6c4: lea    r14,[rsp+0x28]
    0x20be6c9: mov    rdi,r14
    0x20be6cc: lea    rsi,[rsp+0x8]
    0x20be6d1: mov    rdx,rbp
    0x20be6d4: call   1e67fc0 <FixedPointT<8u>::operator*(FixedPointT<8u> const&) const@plt>
    0x20be6d9: mov    rax,QWORD PTR [rip+0x1a4e320]        # 3b0ca00 <GameCore::YIELD_GOLD-0xfaefc>
    0x20be6e0: mov    edx,DWORD PTR [rax]
    0x20be6e2: mov    rcx,QWORD PTR [rbx+0x80]
    0x20be6e9: lea    r12,[rsp+0x30]
    0x20be6ee: mov    rdi,r12
    0x20be6f1: mov    rsi,r14
    0x20be6f4: call   1e09920 <GameCore::AI::ValueManager::NormalizeYields(FixedPointT<8u>, GameCore::YieldTypes, GameCore::Player::Instance const*)@plt>
    0x20be6f9: movss  xmm0,DWORD PTR [rbx+0xbc]
    0x20be701: lea    r14,[rsp+0x20]
    0x20be706: mov    rdi,r14
    0x20be709: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x20be70e: mov    ecx,DWORD PTR [rbx+0xb4]
    0x20be714: mov    r8d,DWORD PTR [rbx+0xb8]
    0x20be71b: mov    r13,rsp
    0x20be71e: mov    rdi,r13
    0x20be721: mov    rsi,r12
    0x20be724: mov    rdx,r14
    0x20be727: call   1ea41f0 <GameCore::AI::ValueManager::DiscountTimedIncomeStream(FixedPointT<8u>, FixedPointT<8u>, int, int)@plt>
    0x20be72c: lea    rbp,[rsp+0x10]
    0x20be731: mov    rdi,rbp
    0x20be734: mov    rsi,r13
    0x20be737: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x20be73c: mov    rdi,rbp
    0x20be73f: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x20be744: add    DWORD PTR [rbx+0xc0],eax
    0x20be74a: jmp    20be75d
    0x20be74c: cmp    QWORD PTR [rbx+0x80],0x0
    0x20be754: je     20be58d
    0x20be75a: xor    r15d,r15d
    0x20be75d: mov    eax,r15d
    0x20be760: add    rsp,0x68
    0x20be764: pop    rbx
    0x20be765: pop    r12
    0x20be767: pop    r13
    0x20be769: pop    r14
    0x20be76b: pop    r15
    0x20be76d: pop    rbp
    0x20be76e: ret
    */
    throw "TODO: reconstruct 0x20be570";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::AdjustBuildingPurchaseCostEffect::BuildingPurchaseData
// XP2 pending 0x20dd880
GameCore::AI::AdjustBuildingPurchaseCostEffect::BuildingPurchaseData::BuildingPurchaseData() {
    /* XP2 assembly
    0x20dd880: push   rbx
    0x20dd881: mov    rbx,rdi
    0x20dd884: call   1e100b0 <GameCore::AI::GameEffectAnalysis::AnalysisData::AnalysisData()@plt>
    0x20dd889: mov    rax,QWORD PTR [rip+0x1a334a0]        # 3b10d30 <vtable for GameCore::AI::AdjustBuildingPurchaseCostEffect::BuildingPurchaseData+0xffc68>
    0x20dd890: add    rax,0x10
    0x20dd894: mov    QWORD PTR [rbx],rax
    0x20dd897: pop    rbx
    0x20dd898: ret
    */
    throw "TODO: reconstruct 0x20dd880";
}
// XP2 pending 0x20e0d50
GameCore::AI::AdjustBuildingPurchaseCostEffect::BuildingPurchaseData::~BuildingPurchaseData() {
    /* XP2 assembly
    0x20e0d50: push   rbx
    0x20e0d51: mov    rbx,rdi
    0x20e0d54: call   1e40870 <GameCore::AI::GameEffectAnalysis::AnalysisData::~AnalysisData()@plt>
    0x20e0d59: mov    rdi,rbx
    0x20e0d5c: pop    rbx
    0x20e0d5d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x20e0d50";
}
#endif // XP2 scaffold
