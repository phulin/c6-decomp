
#if 0 // XP2 scaffold
// GameCore::AI::AdjustDistrictAmenityEffect
// XP2 pending 0x20c5020
GameCore::AI::GameEffectAnalysis::AnalysisData * GameCore::AI::AdjustDistrictAmenityEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    /* XP2 assembly
    0x20c5020: push   rbp
    0x20c5021: push   rbx
    0x20c5022: sub    rsp,0x58
    0x20c5026: xorps  xmm0,xmm0
    0x20c5029: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x20c502e: lea    rdi,[rsp+0x38]
    0x20c5033: lea    rdx,[rsp+0x10]
    0x20c5038: call   1f46870 <GameEffects::ArgumentProcessor::ArgumentProcessor(std::__1::vector<GameEffects::ArgumentDefinition, GameEffects::Memory::Allocator<GameEffects::ArgumentDefinition> > const&, std::__1::shared_ptr<GameEffects::IModifierObject> const&)@plt>
    0x20c503d: lea    rdi,[rsp+0x10]
    0x20c5042: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20c5047: lea    rsi,[rip+0xdd3b68]        # 2e98bb6 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3486>
    0x20c504e: lea    rdi,[rsp+0x28]
    0x20c5053: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x20c5058: lea    rdi,[rsp+0x8]
    0x20c505d: xor    esi,esi
    0x20c505f: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20c5064: mov    rdx,QWORD PTR [rsp+0x28]
    0x20c5069: mov    rcx,QWORD PTR [rsp+0x30]
    0x20c506e: lea    rdi,[rsp+0x10]
    0x20c5073: lea    rsi,[rsp+0x38]
    0x20c5078: lea    r8,[rsp+0x8]
    0x20c507d: call   1ebcf80 <GameEffects::ArgumentProcessor::GetNumericValue(eastl::basic_string_view<char>, FixedPointT<8u> const&) const@plt>
    0x20c5082: lea    rdi,[rsp+0x10]
    0x20c5087: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x20c508c: mov    ebp,eax
    0x20c508e: test   ebp,ebp
    0x20c5090: je     20c50c8
    0x20c5092: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x20c5097: lea    rdx,[rip+0xd45d4a]        # 2e0ade8 <typeinfo name for GameCore::AI::GameCollectionAnalysis+0x48>
    0x20c509e: mov    edi,0x10
    0x20c50a3: mov    ecx,0xa43
    0x20c50a8: mov    r8d,0x33
    0x20c50ae: xor    r9d,r9d
    0x20c50b1: mov    esi,eax
    0x20c50b3: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x20c50b8: mov    rbx,rax
    0x20c50bb: mov    rdi,rbx
    0x20c50be: call   1ee0ce0 <GameCore::AI::AdjustDistrictAmenityEffect::DistrictAmenityData::DistrictAmenityData()@plt>
    0x20c50c3: mov    DWORD PTR [rbx+0x8],ebp
    0x20c50c6: jmp    20c50ca
    0x20c50c8: xor    ebx,ebx
    0x20c50ca: lea    rdi,[rsp+0x38]
    0x20c50cf: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20c50d4: mov    rax,rbx
    0x20c50d7: add    rsp,0x58
    0x20c50db: pop    rbx
    0x20c50dc: pop    rbp
    0x20c50dd: ret
    0x20c50de: jmp    20c50f7
    0x20c50e0: mov    rbx,rax
    0x20c50e3: lea    rdi,[rsp+0x10]
    0x20c50e8: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20c50ed: mov    rdi,rbx
    0x20c50f0: call   1f76d40 <_Unwind_Resume@plt>
    0x20c50f5: jmp    20c50f7
    0x20c50f7: mov    rbx,rax
    0x20c50fa: lea    rdi,[rsp+0x38]
    0x20c50ff: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20c5104: mov    rdi,rbx
    0x20c5107: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x20c5020";
}
// XP2 pending 0x20c5110
bool GameCore::AI::AdjustDistrictAmenityEffect::Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const {
    /* XP2 assembly
    0x20c5110: push   rbp
    0x20c5111: push   r15
    0x20c5113: push   r14
    0x20c5115: push   r13
    0x20c5117: push   r12
    0x20c5119: push   rbx
    0x20c511a: sub    rsp,0x18
    0x20c511e: mov    rbx,rsi
    0x20c5121: test   rdx,rdx
    0x20c5124: je     20c518d
    0x20c5126: mov    r14,QWORD PTR [rbx+0x70]
    0x20c512a: test   r14,r14
    0x20c512d: je     20c518d
    0x20c512f: mov    r15,QWORD PTR [rbx+0x80]
    0x20c5136: test   r15,r15
    0x20c5139: je     20c518d
    0x20c513b: mov    ebp,DWORD PTR [rdx+0x8]
    0x20c513e: movss  xmm0,DWORD PTR [rbx+0xbc]
    0x20c5146: lea    r12,[rsp+0x8]
    0x20c514b: mov    rdi,r12
    0x20c514e: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x20c5153: mov    r9d,DWORD PTR [rbx+0xb4]
    0x20c515a: mov    eax,DWORD PTR [rbx+0xb8]
    0x20c5160: mov    DWORD PTR [rsp],eax
    0x20c5163: lea    r13,[rsp+0x10]
    0x20c5168: mov    rdi,r13
    0x20c516b: mov    rsi,r15
    0x20c516e: mov    rdx,r14
    0x20c5171: mov    ecx,ebp
    0x20c5173: mov    r8,r12
    0x20c5176: call   1f55800 <GameCore::AI::ValueManager::AmenityValue(GameCore::Player::Instance const&, GameCore::City::Instance const&, int, FixedPointT<8u>, int, int)@plt>
    0x20c517b: mov    rdi,r13
    0x20c517e: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x20c5183: add    DWORD PTR [rbx+0xc0],eax
    0x20c5189: mov    al,0x1
    0x20c518b: jmp    20c518f
    0x20c518d: xor    eax,eax
    0x20c518f: add    rsp,0x18
    0x20c5193: pop    rbx
    0x20c5194: pop    r12
    0x20c5196: pop    r13
    0x20c5198: pop    r14
    0x20c519a: pop    r15
    0x20c519c: pop    rbp
    0x20c519d: ret
    */
    throw "TODO: reconstruct 0x20c5110";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::AdjustDistrictAmenityEffect::DistrictAmenityData
// XP2 pending 0x20de480
GameCore::AI::AdjustDistrictAmenityEffect::DistrictAmenityData::DistrictAmenityData() {
    /* XP2 assembly
    0x20de480: push   rbx
    0x20de481: mov    rbx,rdi
    0x20de484: call   1e100b0 <GameCore::AI::GameEffectAnalysis::AnalysisData::AnalysisData()@plt>
    0x20de489: mov    rax,QWORD PTR [rip+0x1a36c78]        # 3b15108 <vtable for GameCore::AI::AdjustDistrictAmenityEffect::DistrictAmenityData+0x1034c0>
    0x20de490: add    rax,0x10
    0x20de494: mov    QWORD PTR [rbx],rax
    0x20de497: pop    rbx
    0x20de498: ret
    */
    throw "TODO: reconstruct 0x20de480";
}
// XP2 pending 0x20e1390
GameCore::AI::AdjustDistrictAmenityEffect::DistrictAmenityData::~DistrictAmenityData() {
    /* XP2 assembly
    0x20e1390: push   rbx
    0x20e1391: mov    rbx,rdi
    0x20e1394: call   1e40870 <GameCore::AI::GameEffectAnalysis::AnalysisData::~AnalysisData()@plt>
    0x20e1399: mov    rdi,rbx
    0x20e139c: pop    rbx
    0x20e139d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x20e1390";
}
#endif // XP2 scaffold
