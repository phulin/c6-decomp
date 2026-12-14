
#if 0 // XP2 scaffold
// GameCore::AI::AdjustUnitPurchaseCostEffect
// XP2 pending 0x20cf820
GameCore::AI::GameEffectAnalysis::AnalysisData * GameCore::AI::AdjustUnitPurchaseCostEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    /* XP2 assembly
    0x20cf820: push   rbp
    0x20cf821: push   rbx
    0x20cf822: sub    rsp,0x58
    0x20cf826: xorps  xmm0,xmm0
    0x20cf829: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x20cf82e: lea    rdi,[rsp+0x38]
    0x20cf833: lea    rdx,[rsp+0x10]
    0x20cf838: call   1f46870 <GameEffects::ArgumentProcessor::ArgumentProcessor(std::__1::vector<GameEffects::ArgumentDefinition, GameEffects::Memory::Allocator<GameEffects::ArgumentDefinition> > const&, std::__1::shared_ptr<GameEffects::IModifierObject> const&)@plt>
    0x20cf83d: lea    rdi,[rsp+0x10]
    0x20cf842: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20cf847: lea    rsi,[rip+0xdc9368]        # 2e98bb6 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3486>
    0x20cf84e: lea    rdi,[rsp+0x28]
    0x20cf853: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x20cf858: lea    rdi,[rsp+0x8]
    0x20cf85d: xor    esi,esi
    0x20cf85f: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20cf864: mov    rdx,QWORD PTR [rsp+0x28]
    0x20cf869: mov    rcx,QWORD PTR [rsp+0x30]
    0x20cf86e: lea    rdi,[rsp+0x10]
    0x20cf873: lea    rsi,[rsp+0x38]
    0x20cf878: lea    r8,[rsp+0x8]
    0x20cf87d: call   1ebcf80 <GameEffects::ArgumentProcessor::GetNumericValue(eastl::basic_string_view<char>, FixedPointT<8u> const&) const@plt>
    0x20cf882: lea    rdi,[rsp+0x10]
    0x20cf887: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x20cf88c: mov    ebp,eax
    0x20cf88e: test   ebp,ebp
    0x20cf890: je     20cf8c8
    0x20cf892: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x20cf897: lea    rdx,[rip+0xd3b54a]        # 2e0ade8 <typeinfo name for GameCore::AI::GameCollectionAnalysis+0x48>
    0x20cf89e: mov    edi,0x10
    0x20cf8a3: mov    ecx,0x14e1
    0x20cf8a8: mov    r8d,0x33
    0x20cf8ae: xor    r9d,r9d
    0x20cf8b1: mov    esi,eax
    0x20cf8b3: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x20cf8b8: mov    rbx,rax
    0x20cf8bb: mov    rdi,rbx
    0x20cf8be: call   1f4d770 <GameCore::AI::AdjustUnitPurchaseCostEffect::UnitPurchaseData::UnitPurchaseData()@plt>
    0x20cf8c3: mov    DWORD PTR [rbx+0x8],ebp
    0x20cf8c6: jmp    20cf8ca
    0x20cf8c8: xor    ebx,ebx
    0x20cf8ca: lea    rdi,[rsp+0x38]
    0x20cf8cf: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20cf8d4: mov    rax,rbx
    0x20cf8d7: add    rsp,0x58
    0x20cf8db: pop    rbx
    0x20cf8dc: pop    rbp
    0x20cf8dd: ret
    0x20cf8de: jmp    20cf8f7
    0x20cf8e0: mov    rbx,rax
    0x20cf8e3: lea    rdi,[rsp+0x10]
    0x20cf8e8: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20cf8ed: mov    rdi,rbx
    0x20cf8f0: call   1f76d40 <_Unwind_Resume@plt>
    0x20cf8f5: jmp    20cf8f7
    0x20cf8f7: mov    rbx,rax
    0x20cf8fa: lea    rdi,[rsp+0x38]
    0x20cf8ff: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20cf904: mov    rdi,rbx
    0x20cf907: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x20cf820";
}
// XP2 pending 0x20cf910
bool GameCore::AI::AdjustUnitPurchaseCostEffect::Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const {
    /* XP2 assembly
    0x20cf910: push   rbp
    0x20cf911: push   r15
    0x20cf913: push   r14
    0x20cf915: push   r13
    0x20cf917: push   r12
    0x20cf919: push   rbx
    0x20cf91a: sub    rsp,0x68
    0x20cf91e: mov    rbp,rdx
    0x20cf921: mov    rbx,rsi
    0x20cf924: test   rbp,rbp
    0x20cf927: je     20cfae1
    0x20cf92d: mov    r15b,0x1
    0x20cf930: cmp    QWORD PTR [rbx+0x80],0x0
    0x20cf938: je     20cfae4
    0x20cf93e: lea    rdi,[rsp+0x10]
    0x20cf943: xor    esi,esi
    0x20cf945: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20cf94a: mov    rdi,QWORD PTR [rbx+0x80]
    0x20cf951: call   1fb1030 <GameCore::Player::Instance::GetTreasury() const@plt>
    0x20cf956: lea    r12,[rsp+0x58]
    0x20cf95b: mov    rdi,r12
    0x20cf95e: mov    rsi,rax
    0x20cf961: call   1fb8cb0 <GameCore::Player::Treasury::GetGoldBalance() const@plt>
    0x20cf966: lea    r14,[rsp+0x8]
    0x20cf96b: movss  xmm0,DWORD PTR [rip+0xd2b2f1]        # 2dfac64 <_fini+0xc90>
    0x20cf973: mov    rdi,r14
    0x20cf976: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x20cf97b: lea    r13,[rsp+0x60]
    0x20cf980: mov    rdi,r13
    0x20cf983: mov    rsi,r12
    0x20cf986: mov    rdx,r14
    0x20cf989: call   1e67fc0 <FixedPointT<8u>::operator*(FixedPointT<8u> const&) const@plt>
    0x20cf98e: mov    rdi,QWORD PTR [rbx+0x80]
    0x20cf995: call   1fb1030 <GameCore::Player::Instance::GetTreasury() const@plt>
    0x20cf99a: lea    r14,[rsp+0x50]
    0x20cf99f: mov    rdi,r14
    0x20cf9a2: mov    rsi,rax
    0x20cf9a5: call   1fb95d0 <GameCore::Player::Treasury::GetGoldYield() const@plt>
    0x20cf9aa: mov    r12,rsp
    0x20cf9ad: mov    rdi,r12
    0x20cf9b0: movss  xmm0,DWORD PTR [rip+0xd2b2ac]        # 2dfac64 <_fini+0xc90>
    0x20cf9b8: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x20cf9bd: lea    rdi,[rsp+0x8]
    0x20cf9c2: mov    rsi,r14
    0x20cf9c5: mov    rdx,r12
    0x20cf9c8: call   1e67fc0 <FixedPointT<8u>::operator*(FixedPointT<8u> const&) const@plt>
    0x20cf9cd: mov    esi,DWORD PTR [rbp+0x8]
    0x20cf9d0: lea    r14,[rsp+0x18]
    0x20cf9d5: mov    rdi,r14
    0x20cf9d8: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20cf9dd: lea    r12,[rsp+0x40]
    0x20cf9e2: mov    rdi,r12
    0x20cf9e5: mov    rsi,r13
    0x20cf9e8: mov    rdx,r14
    0x20cf9eb: call   1e67fc0 <FixedPointT<8u>::operator*(FixedPointT<8u> const&) const@plt>
    0x20cf9f0: mov    rax,QWORD PTR [rip+0x1a3d009]        # 3b0ca00 <GameCore::YIELD_GOLD-0xfaefc>
    0x20cf9f7: mov    edx,DWORD PTR [rax]
    0x20cf9f9: mov    rcx,QWORD PTR [rbx+0x80]
    0x20cfa00: lea    r14,[rsp+0x48]
    0x20cfa05: mov    rdi,r14
    0x20cfa08: mov    rsi,r12
    0x20cfa0b: call   1e09920 <GameCore::AI::ValueManager::NormalizeYields(FixedPointT<8u>, GameCore::YieldTypes, GameCore::Player::Instance const*)@plt>
    0x20cfa10: movss  xmm0,DWORD PTR [rbx+0xbc]
    0x20cfa18: lea    r12,[rsp+0x38]
    0x20cfa1d: mov    rdi,r12
    0x20cfa20: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x20cfa25: mov    ecx,DWORD PTR [rbx+0xb4]
    0x20cfa2b: mov    r13,rsp
    0x20cfa2e: mov    rdi,r13
    0x20cfa31: mov    rsi,r14
    0x20cfa34: mov    rdx,r12
    0x20cfa37: call   1e6abf0 <GameCore::AI::ValueManager::DiscountFixedAmount(FixedPointT<8u>, FixedPointT<8u>, int)@plt>
    0x20cfa3c: lea    rdi,[rsp+0x10]
    0x20cfa41: mov    rsi,r13
    0x20cfa44: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x20cfa49: mov    esi,DWORD PTR [rbp+0x8]
    0x20cfa4c: lea    rbp,[rsp+0x18]
    0x20cfa51: mov    rdi,rbp
    0x20cfa54: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20cfa59: lea    r14,[rsp+0x28]
    0x20cfa5e: mov    rdi,r14
    0x20cfa61: lea    rsi,[rsp+0x8]
    0x20cfa66: mov    rdx,rbp
    0x20cfa69: call   1e67fc0 <FixedPointT<8u>::operator*(FixedPointT<8u> const&) const@plt>
    0x20cfa6e: mov    rax,QWORD PTR [rip+0x1a3cf8b]        # 3b0ca00 <GameCore::YIELD_GOLD-0xfaefc>
    0x20cfa75: mov    edx,DWORD PTR [rax]
    0x20cfa77: mov    rcx,QWORD PTR [rbx+0x80]
    0x20cfa7e: lea    r12,[rsp+0x30]
    0x20cfa83: mov    rdi,r12
    0x20cfa86: mov    rsi,r14
    0x20cfa89: call   1e09920 <GameCore::AI::ValueManager::NormalizeYields(FixedPointT<8u>, GameCore::YieldTypes, GameCore::Player::Instance const*)@plt>
    0x20cfa8e: movss  xmm0,DWORD PTR [rbx+0xbc]
    0x20cfa96: lea    r14,[rsp+0x20]
    0x20cfa9b: mov    rdi,r14
    0x20cfa9e: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x20cfaa3: mov    ecx,DWORD PTR [rbx+0xb4]
    0x20cfaa9: mov    r8d,DWORD PTR [rbx+0xb8]
    0x20cfab0: mov    r13,rsp
    0x20cfab3: mov    rdi,r13
    0x20cfab6: mov    rsi,r12
    0x20cfab9: mov    rdx,r14
    0x20cfabc: call   1ea41f0 <GameCore::AI::ValueManager::DiscountTimedIncomeStream(FixedPointT<8u>, FixedPointT<8u>, int, int)@plt>
    0x20cfac1: lea    rbp,[rsp+0x10]
    0x20cfac6: mov    rdi,rbp
    0x20cfac9: mov    rsi,r13
    0x20cfacc: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x20cfad1: mov    rdi,rbp
    0x20cfad4: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x20cfad9: add    DWORD PTR [rbx+0xc0],eax
    0x20cfadf: jmp    20cfae4
    0x20cfae1: xor    r15d,r15d
    0x20cfae4: mov    eax,r15d
    0x20cfae7: add    rsp,0x68
    0x20cfaeb: pop    rbx
    0x20cfaec: pop    r12
    0x20cfaee: pop    r13
    0x20cfaf0: pop    r14
    0x20cfaf2: pop    r15
    0x20cfaf4: pop    rbp
    0x20cfaf5: ret
    */
    throw "TODO: reconstruct 0x20cf910";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::AdjustUnitPurchaseCostEffect::UnitPurchaseData
// XP2 pending 0x20df360
GameCore::AI::AdjustUnitPurchaseCostEffect::UnitPurchaseData::UnitPurchaseData() {
    /* XP2 assembly
    0x20df360: push   rbx
    0x20df361: mov    rbx,rdi
    0x20df364: call   1e100b0 <GameCore::AI::GameEffectAnalysis::AnalysisData::AnalysisData()@plt>
    0x20df369: mov    rax,QWORD PTR [rip+0x1a33bc0]        # 3b12f30 <vtable for GameCore::AI::AdjustUnitPurchaseCostEffect::UnitPurchaseData+0x100368>
    0x20df370: add    rax,0x10
    0x20df374: mov    QWORD PTR [rbx],rax
    0x20df377: pop    rbx
    0x20df378: ret
    */
    throw "TODO: reconstruct 0x20df360";
}
// XP2 pending 0x20e1b60
GameCore::AI::AdjustUnitPurchaseCostEffect::UnitPurchaseData::~UnitPurchaseData() {
    /* XP2 assembly
    0x20e1b60: push   rbx
    0x20e1b61: mov    rbx,rdi
    0x20e1b64: call   1e40870 <GameCore::AI::GameEffectAnalysis::AnalysisData::~AnalysisData()@plt>
    0x20e1b69: mov    rdi,rbx
    0x20e1b6c: pop    rbx
    0x20e1b6d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x20e1b60";
}
#endif // XP2 scaffold
