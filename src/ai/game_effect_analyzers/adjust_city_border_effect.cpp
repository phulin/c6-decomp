
#if 0 // XP2 scaffold
// GameCore::AI::AdjustCityBorderEffect
// XP2 pending 0x20c0410
GameCore::AI::GameEffectAnalysis::AnalysisData * GameCore::AI::AdjustCityBorderEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    /* XP2 assembly
    0x20c0410: push   rbp
    0x20c0411: push   r15
    0x20c0413: push   r14
    0x20c0415: push   rbx
    0x20c0416: sub    rsp,0x58
    0x20c041a: xorps  xmm0,xmm0
    0x20c041d: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x20c0422: lea    rdi,[rsp+0x38]
    0x20c0427: lea    rdx,[rsp+0x10]
    0x20c042c: call   1f46870 <GameEffects::ArgumentProcessor::ArgumentProcessor(std::__1::vector<GameEffects::ArgumentDefinition, GameEffects::Memory::Allocator<GameEffects::ArgumentDefinition> > const&, std::__1::shared_ptr<GameEffects::IModifierObject> const&)@plt>
    0x20c0431: lea    rdi,[rsp+0x10]
    0x20c0436: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20c043b: lea    rsi,[rip+0xdd8774]        # 2e98bb6 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3486>
    0x20c0442: lea    rdi,[rsp+0x28]
    0x20c0447: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x20c044c: lea    rdi,[rsp+0x8]
    0x20c0451: xor    esi,esi
    0x20c0453: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20c0458: mov    rdx,QWORD PTR [rsp+0x28]
    0x20c045d: mov    rcx,QWORD PTR [rsp+0x30]
    0x20c0462: lea    rdi,[rsp+0x10]
    0x20c0467: lea    rsi,[rsp+0x38]
    0x20c046c: lea    r8,[rsp+0x8]
    0x20c0471: call   1ebcf80 <GameEffects::ArgumentProcessor::GetNumericValue(eastl::basic_string_view<char>, FixedPointT<8u> const&) const@plt>
    0x20c0476: lea    rdi,[rsp+0x10]
    0x20c047b: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x20c0480: mov    ebp,eax
    0x20c0482: test   ebp,ebp
    0x20c0484: je     20c04d8
    0x20c0486: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x20c048b: mov    r15d,eax
    0x20c048e: lea    rdx,[rip+0xd4a953]        # 2e0ade8 <typeinfo name for GameCore::AI::GameCollectionAnalysis+0x48>
    0x20c0495: mov    edi,0x10
    0x20c049a: mov    ecx,0x4a8
    0x20c049f: mov    r8d,0x33
    0x20c04a5: xor    r9d,r9d
    0x20c04a8: mov    esi,r15d
    0x20c04ab: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x20c04b0: mov    rbx,rax
    0x20c04b3: mov    rdi,rbx
    0x20c04b6: call   1ecac30 <GameCore::AI::AdjustCityBorderEffect::CultureYieldData::CultureYieldData()@plt>
    0x20c04bb: xorps  xmm0,xmm0
    0x20c04be: cvtsi2ss xmm0,ebp
    0x20c04c2: mulss  xmm0,DWORD PTR [rip+0xd3d6ba]        # 2dfdb84 <typeinfo name for std::__1::__function::__base<GameCore::AI::OffTurnProcessingStatus ()>+0x54>
    0x20c04ca: mov    rdi,rbx
    0x20c04cd: add    rdi,0x8
    0x20c04d1: call   1f49130 <FixedPointT<8u>::operator=(float)@plt>
    0x20c04d6: jmp    20c04da
    0x20c04d8: xor    ebx,ebx
    0x20c04da: lea    rdi,[rsp+0x38]
    0x20c04df: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20c04e4: mov    rax,rbx
    0x20c04e7: add    rsp,0x58
    0x20c04eb: pop    rbx
    0x20c04ec: pop    r14
    0x20c04ee: pop    r15
    0x20c04f0: pop    rbp
    0x20c04f1: ret
    0x20c04f2: mov    r14,rax
    0x20c04f5: lea    rdx,[rip+0xd4a8ec]        # 2e0ade8 <typeinfo name for GameCore::AI::GameCollectionAnalysis+0x48>
    0x20c04fc: mov    ecx,0x4a8
    0x20c0501: mov    r8d,0x33
    0x20c0507: xor    r9d,r9d
    0x20c050a: mov    rdi,rbx
    0x20c050d: mov    esi,r15d
    0x20c0510: call   1e29870 <operator delete(void*, int, char const*, int, int, int)@plt>
    0x20c0515: jmp    20c0533
    0x20c0517: jmp    20c0530
    0x20c0519: mov    r14,rax
    0x20c051c: lea    rdi,[rsp+0x10]
    0x20c0521: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20c0526: mov    rdi,r14
    0x20c0529: call   1f76d40 <_Unwind_Resume@plt>
    0x20c052e: jmp    20c0530
    0x20c0530: mov    r14,rax
    0x20c0533: lea    rdi,[rsp+0x38]
    0x20c0538: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20c053d: mov    rdi,r14
    0x20c0540: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x20c0410";
}
// XP2 pending 0x20c0550
bool GameCore::AI::AdjustCityBorderEffect::Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const {
    /* XP2 assembly
    0x20c0550: push   rbp
    0x20c0551: push   r15
    0x20c0553: push   r14
    0x20c0555: push   r13
    0x20c0557: push   r12
    0x20c0559: push   rbx
    0x20c055a: sub    rsp,0x48
    0x20c055e: mov    rbp,rdx
    0x20c0561: mov    rbx,rsi
    0x20c0564: test   rbp,rbp
    0x20c0567: je     20c068e
    0x20c056d: cmp    QWORD PTR [rbx+0x80],0x0
    0x20c0575: je     20c068e
    0x20c057b: mov    rsi,QWORD PTR [rbx+0x70]
    0x20c057f: mov    r15b,0x1
    0x20c0582: test   rsi,rsi
    0x20c0585: je     20c0691
    0x20c058b: add    rbp,0x8
    0x20c058f: mov    r13,QWORD PTR [rip+0x1a5c95a]        # 3b1cef0 <GameCore::YIELD_CULTURE-0xeaa00>
    0x20c0596: mov    edx,DWORD PTR [r13+0x0]
    0x20c059a: mov    r14,rsp
    0x20c059d: mov    rdi,r14
    0x20c05a0: call   1f88e80 <GameCore::City::Instance::GetYield(GameCore::YieldTypes) const@plt>
    0x20c05a5: lea    r12,[rsp+0x38]
    0x20c05aa: mov    rdi,r12
    0x20c05ad: mov    rsi,rbp
    0x20c05b0: mov    rdx,r14
    0x20c05b3: call   1e67fc0 <FixedPointT<8u>::operator*(FixedPointT<8u> const&) const@plt>
    0x20c05b8: mov    edx,DWORD PTR [r13+0x0]
    0x20c05bc: mov    rcx,QWORD PTR [rbx+0x80]
    0x20c05c3: lea    r14,[rsp+0x40]
    0x20c05c8: mov    rdi,r14
    0x20c05cb: mov    rsi,r12
    0x20c05ce: call   1e09920 <GameCore::AI::ValueManager::NormalizeYields(FixedPointT<8u>, GameCore::YieldTypes, GameCore::Player::Instance const*)@plt>
    0x20c05d3: mov    rbp,rsp
    0x20c05d6: movss  xmm0,DWORD PTR [rip+0xd3bd76]        # 2dfc354 <typeinfo name for GameCore::Message::Slot<GameCore::AI::CityManager, GameCore::AI::OffTurnProcessingStatus, std::__1::function<GameCore::AI::OffTurnProcessingStatus ()> >(GameCore::AI::CityManager*, GameCore::AI::OffTurnProcessingStatus (GameCore::AI::CityManager::*)(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>))::{lambda(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>)#1}+0xa4>
    0x20c05de: mov    rdi,rbp
    0x20c05e1: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x20c05e6: mov    rdi,r14
    0x20c05e9: mov    rsi,rbp
    0x20c05ec: call   1f43590 <FixedPointT<8u>::operator*=(FixedPointT<8u> const&)@plt>
    0x20c05f1: lea    r12,[rsp+0x30]
    0x20c05f6: mov    rdi,r12
    0x20c05f9: mov    rsi,r14
    0x20c05fc: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x20c0601: movss  xmm0,DWORD PTR [rbx+0xbc]
    0x20c0609: lea    rbp,[rsp+0x28]
    0x20c060e: mov    rdi,rbp
    0x20c0611: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x20c0616: mov    ecx,DWORD PTR [rbx+0xb8]
    0x20c061c: lea    r13,[rsp+0x20]
    0x20c0621: mov    rdi,r13
    0x20c0624: mov    rsi,r12
    0x20c0627: mov    rdx,rbp
    0x20c062a: call   1f41710 <GameCore::AI::ValueManager::DiscountIncomeStream(FixedPointT<8u>, FixedPointT<8u>, int)@plt>
    0x20c062f: lea    r12,[rsp+0x10]
    0x20c0634: mov    rdi,r12
    0x20c0637: mov    rsi,r14
    0x20c063a: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x20c063f: movss  xmm0,DWORD PTR [rbx+0xbc]
    0x20c0647: lea    rbp,[rsp+0x8]
    0x20c064c: mov    rdi,rbp
    0x20c064f: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x20c0654: mov    ecx,DWORD PTR [rbx+0xb4]
    0x20c065a: lea    r14,[rsp+0x18]
    0x20c065f: mov    rdi,r14
    0x20c0662: mov    rsi,r12
    0x20c0665: mov    rdx,rbp
    0x20c0668: call   1f41710 <GameCore::AI::ValueManager::DiscountIncomeStream(FixedPointT<8u>, FixedPointT<8u>, int)@plt>
    0x20c066d: mov    rbp,rsp
    0x20c0670: mov    rdi,rbp
    0x20c0673: mov    rsi,r13
    0x20c0676: mov    rdx,r14
    0x20c0679: call   1f0ac40 <FixedPointT<8u>::operator-(FixedPointT<8u> const&) const@plt>
    0x20c067e: mov    rdi,rbp
    0x20c0681: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x20c0686: add    DWORD PTR [rbx+0xc0],eax
    0x20c068c: jmp    20c0691
    0x20c068e: xor    r15d,r15d
    0x20c0691: mov    eax,r15d
    0x20c0694: add    rsp,0x48
    0x20c0698: pop    rbx
    0x20c0699: pop    r12
    0x20c069b: pop    r13
    0x20c069d: pop    r14
    0x20c069f: pop    r15
    0x20c06a1: pop    rbp
    0x20c06a2: ret
    */
    throw "TODO: reconstruct 0x20c0550";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::AdjustCityBorderEffect::CultureYieldData
// XP2 pending 0x20ddbf0
GameCore::AI::AdjustCityBorderEffect::CultureYieldData::CultureYieldData() {
    /* XP2 assembly
    0x20ddbf0: push   rbx
    0x20ddbf1: mov    rbx,rdi
    0x20ddbf4: call   1e100b0 <GameCore::AI::GameEffectAnalysis::AnalysisData::AnalysisData()@plt>
    0x20ddbf9: mov    rax,QWORD PTR [rip+0x1a39308]        # 3b16f08 <vtable for GameCore::AI::AdjustCityBorderEffect::CultureYieldData+0x105b40>
    0x20ddc00: add    rax,0x10
    0x20ddc04: mov    QWORD PTR [rbx],rax
    0x20ddc07: add    rbx,0x8
    0x20ddc0b: mov    rdi,rbx
    0x20ddc0e: pop    rbx
    0x20ddc0f: jmp    1e4f8f0 <FixedPointT<8u>::FixedPointT()@plt>
    */
    throw "TODO: reconstruct 0x20ddbf0";
}
// XP2 pending 0x20e0ed0
GameCore::AI::AdjustCityBorderEffect::CultureYieldData::~CultureYieldData() {
    /* XP2 assembly
    0x20e0ed0: push   rbx
    0x20e0ed1: mov    rbx,rdi
    0x20e0ed4: call   1e40870 <GameCore::AI::GameEffectAnalysis::AnalysisData::~AnalysisData()@plt>
    0x20e0ed9: mov    rdi,rbx
    0x20e0edc: pop    rbx
    0x20e0edd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x20e0ed0";
}
#endif // XP2 scaffold
