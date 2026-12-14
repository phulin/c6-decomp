
#if 0 // XP2 scaffold
// GameCore::AI::AdjustRiverWonderEffect
// XP2 pending 0x20cbf20
GameCore::AI::GameEffectAnalysis::AnalysisData * GameCore::AI::AdjustRiverWonderEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    /* XP2 assembly
    0x20cbf20: push   rbp
    0x20cbf21: push   r15
    0x20cbf23: push   r14
    0x20cbf25: push   rbx
    0x20cbf26: sub    rsp,0x58
    0x20cbf2a: xorps  xmm0,xmm0
    0x20cbf2d: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x20cbf32: lea    rdi,[rsp+0x38]
    0x20cbf37: lea    rdx,[rsp+0x10]
    0x20cbf3c: call   1f46870 <GameEffects::ArgumentProcessor::ArgumentProcessor(std::__1::vector<GameEffects::ArgumentDefinition, GameEffects::Memory::Allocator<GameEffects::ArgumentDefinition> > const&, std::__1::shared_ptr<GameEffects::IModifierObject> const&)@plt>
    0x20cbf41: lea    rdi,[rsp+0x10]
    0x20cbf46: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20cbf4b: lea    rsi,[rip+0xdccc64]        # 2e98bb6 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3486>
    0x20cbf52: lea    rdi,[rsp+0x28]
    0x20cbf57: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x20cbf5c: lea    rdi,[rsp+0x8]
    0x20cbf61: xor    esi,esi
    0x20cbf63: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20cbf68: mov    rdx,QWORD PTR [rsp+0x28]
    0x20cbf6d: mov    rcx,QWORD PTR [rsp+0x30]
    0x20cbf72: lea    rdi,[rsp+0x10]
    0x20cbf77: lea    rsi,[rsp+0x38]
    0x20cbf7c: lea    r8,[rsp+0x8]
    0x20cbf81: call   1ebcf80 <GameEffects::ArgumentProcessor::GetNumericValue(eastl::basic_string_view<char>, FixedPointT<8u> const&) const@plt>
    0x20cbf86: lea    rdi,[rsp+0x10]
    0x20cbf8b: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x20cbf90: mov    ebp,eax
    0x20cbf92: test   ebp,ebp
    0x20cbf94: je     20cbfe8
    0x20cbf96: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x20cbf9b: mov    r15d,eax
    0x20cbf9e: lea    rdx,[rip+0xd3ee43]        # 2e0ade8 <typeinfo name for GameCore::AI::GameCollectionAnalysis+0x48>
    0x20cbfa5: mov    edi,0x10
    0x20cbfaa: mov    ecx,0x112f
    0x20cbfaf: mov    r8d,0x33
    0x20cbfb5: xor    r9d,r9d
    0x20cbfb8: mov    esi,r15d
    0x20cbfbb: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x20cbfc0: mov    rbx,rax
    0x20cbfc3: mov    rdi,rbx
    0x20cbfc6: call   1ee60e0 <GameCore::AI::AdjustRiverWonderEffect::AdjustCostData::AdjustCostData()@plt>
    0x20cbfcb: xorps  xmm0,xmm0
    0x20cbfce: cvtsi2ss xmm0,ebp
    0x20cbfd2: mulss  xmm0,DWORD PTR [rip+0xd31baa]        # 2dfdb84 <typeinfo name for std::__1::__function::__base<GameCore::AI::OffTurnProcessingStatus ()>+0x54>
    0x20cbfda: mov    rdi,rbx
    0x20cbfdd: add    rdi,0x8
    0x20cbfe1: call   1f49130 <FixedPointT<8u>::operator=(float)@plt>
    0x20cbfe6: jmp    20cbfea
    0x20cbfe8: xor    ebx,ebx
    0x20cbfea: lea    rdi,[rsp+0x38]
    0x20cbfef: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20cbff4: mov    rax,rbx
    0x20cbff7: add    rsp,0x58
    0x20cbffb: pop    rbx
    0x20cbffc: pop    r14
    0x20cbffe: pop    r15
    0x20cc000: pop    rbp
    0x20cc001: ret
    0x20cc002: mov    r14,rax
    0x20cc005: lea    rdx,[rip+0xd3eddc]        # 2e0ade8 <typeinfo name for GameCore::AI::GameCollectionAnalysis+0x48>
    0x20cc00c: mov    ecx,0x112f
    0x20cc011: mov    r8d,0x33
    0x20cc017: xor    r9d,r9d
    0x20cc01a: mov    rdi,rbx
    0x20cc01d: mov    esi,r15d
    0x20cc020: call   1e29870 <operator delete(void*, int, char const*, int, int, int)@plt>
    0x20cc025: jmp    20cc043
    0x20cc027: jmp    20cc040
    0x20cc029: mov    r14,rax
    0x20cc02c: lea    rdi,[rsp+0x10]
    0x20cc031: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20cc036: mov    rdi,r14
    0x20cc039: call   1f76d40 <_Unwind_Resume@plt>
    0x20cc03e: jmp    20cc040
    0x20cc040: mov    r14,rax
    0x20cc043: lea    rdi,[rsp+0x38]
    0x20cc048: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20cc04d: mov    rdi,r14
    0x20cc050: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x20cbf20";
}
// XP2 pending 0x20cc060
bool GameCore::AI::AdjustRiverWonderEffect::Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const {
    /* XP2 assembly
    0x20cc060: push   rbp
    0x20cc061: push   r15
    0x20cc063: push   r14
    0x20cc065: push   r13
    0x20cc067: push   r12
    0x20cc069: push   rbx
    0x20cc06a: sub    rsp,0x48
    0x20cc06e: mov    QWORD PTR [rsp+0x10],rdx
    0x20cc073: test   rdx,rdx
    0x20cc076: je     20cc20d
    0x20cc07c: mov    rdi,QWORD PTR [rsi+0x70]
    0x20cc080: mov    al,0x1
    0x20cc082: test   rdi,rdi
    0x20cc085: je     20cc20f
    0x20cc08b: cmp    QWORD PTR [rsi+0x80],0x0
    0x20cc093: je     20cc20f
    0x20cc099: mov    QWORD PTR [rsp+0x18],rsi
    0x20cc09e: call   1fb6920 <GameCore::City::Instance::GetCityBuildAI() const@plt>
    0x20cc0a3: mov    r13,rax
    0x20cc0a6: call   1e7c250 <GameCore::Definitions::GetBuildingDefinitions()@plt>
    0x20cc0ab: mov    rbx,rax
    0x20cc0ae: mov    rdi,rsp
    0x20cc0b1: xor    esi,esi
    0x20cc0b3: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20cc0b8: mov    rdi,rbx
    0x20cc0bb: call   1eceb00 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>::begin() const@plt>
    0x20cc0c0: mov    rbp,rax
    0x20cc0c3: mov    rdi,rbx
    0x20cc0c6: call   1e09660 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>::end() const@plt>
    0x20cc0cb: mov    r14,rax
    0x20cc0ce: cmp    rbp,r14
    0x20cc0d1: je     20cc19d
    0x20cc0d7: add    QWORD PTR [rsp+0x10],0x8
    0x20cc0dd: nop    DWORD PTR [rax]
    0x20cc0e0: mov    rdi,QWORD PTR [rbp+0x0]
    0x20cc0e4: call   1e58e50 <GameCore::Definition::Building::GetCollectionIndex() const@plt>
    0x20cc0e9: xor    edx,edx
    0x20cc0eb: xor    ecx,ecx
    0x20cc0ed: mov    rdi,r13
    0x20cc0f0: mov    esi,eax
    0x20cc0f2: call   1efeff0 <GameCore::AI::CityBuild::GetBestLocationFor(GameCore::BuildingTypes, GameCore::PlotCoord*, FixedPointT<8u>*) const@plt>
    0x20cc0f7: mov    rbx,rax
    0x20cc0fa: mov    rdi,QWORD PTR [rbp+0x0]
    0x20cc0fe: call   1eb3090 <GameCore::Definition::Building::IsRequiresPlacement() const@plt>
    0x20cc103: test   rbx,rbx
    0x20cc106: je     20cc190
    0x20cc10c: test   al,al
    0x20cc10e: je     20cc190
    0x20cc114: mov    rdi,rbx
    0x20cc117: call   1fb8de0 <GameCore::Map::Plot::Instance::IsRiver() const@plt>
    0x20cc11c: test   al,al
    0x20cc11e: je     20cc190
    0x20cc120: mov    rdi,QWORD PTR [rbp+0x0]
    0x20cc124: call   1e94130 <GameCore::Definition::Building::GetCost() const@plt>
    0x20cc129: mov    r15d,eax
    0x20cc12c: lea    rbx,[rsp+0x8]
    0x20cc131: mov    rdi,rbx
    0x20cc134: mov    esi,r15d
    0x20cc137: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20cc13c: lea    r12,[rsp+0x40]
    0x20cc141: mov    rdi,r12
    0x20cc144: mov    rsi,QWORD PTR [rsp+0x10]
    0x20cc149: mov    rdx,rbx
    0x20cc14c: call   1e67fc0 <FixedPointT<8u>::operator*(FixedPointT<8u> const&) const@plt>
    0x20cc151: mov    rdi,r12
    0x20cc154: mov    rsi,rsp
    0x20cc157: call   1e6bce0 <FixedPointT<8u>::operator>(FixedPointT<8u> const&) const@plt>
    0x20cc15c: test   al,al
    0x20cc15e: je     20cc190
    0x20cc160: lea    r12,[rsp+0x38]
    0x20cc165: mov    rdi,r12
    0x20cc168: mov    esi,r15d
    0x20cc16b: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20cc170: lea    rbx,[rsp+0x8]
    0x20cc175: mov    rdi,rbx
    0x20cc178: mov    rsi,QWORD PTR [rsp+0x10]
    0x20cc17d: mov    rdx,r12
    0x20cc180: call   1e67fc0 <FixedPointT<8u>::operator*(FixedPointT<8u> const&) const@plt>
    0x20cc185: mov    rdi,rsp
    0x20cc188: mov    rsi,rbx
    0x20cc18b: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x20cc190: add    rbp,0x8
    0x20cc194: cmp    r14,rbp
    0x20cc197: jne    20cc0e0
    0x20cc19d: lea    rbx,[rsp+0x28]
    0x20cc1a2: mov    rsi,rsp
    0x20cc1a5: mov    rdi,rbx
    0x20cc1a8: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x20cc1ad: mov    rax,QWORD PTR [rip+0x1a406a4]        # 3b0c858 <GameCore::YIELD_PRODUCTION-0xfb0a8>
    0x20cc1b4: mov    edx,DWORD PTR [rax]
    0x20cc1b6: lea    r14,[rsp+0x30]
    0x20cc1bb: xor    ecx,ecx
    0x20cc1bd: mov    rdi,r14
    0x20cc1c0: mov    rsi,rbx
    0x20cc1c3: call   1e09920 <GameCore::AI::ValueManager::NormalizeYields(FixedPointT<8u>, GameCore::YieldTypes, GameCore::Player::Instance const*)@plt>
    0x20cc1c8: mov    rbx,QWORD PTR [rsp+0x18]
    0x20cc1cd: movss  xmm0,DWORD PTR [rbx+0xbc]
    0x20cc1d5: lea    r15,[rsp+0x20]
    0x20cc1da: mov    rdi,r15
    0x20cc1dd: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x20cc1e2: mov    ecx,DWORD PTR [rbx+0xb4]
    0x20cc1e8: lea    rbp,[rsp+0x8]
    0x20cc1ed: mov    rdi,rbp
    0x20cc1f0: mov    rsi,r14
    0x20cc1f3: mov    rdx,r15
    0x20cc1f6: call   1e6abf0 <GameCore::AI::ValueManager::DiscountFixedAmount(FixedPointT<8u>, FixedPointT<8u>, int)@plt>
    0x20cc1fb: mov    rdi,rbp
    0x20cc1fe: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x20cc203: add    DWORD PTR [rbx+0xc0],eax
    0x20cc209: mov    al,0x1
    0x20cc20b: jmp    20cc20f
    0x20cc20d: xor    eax,eax
    0x20cc20f: add    rsp,0x48
    0x20cc213: pop    rbx
    0x20cc214: pop    r12
    0x20cc216: pop    r13
    0x20cc218: pop    r14
    0x20cc21a: pop    r15
    0x20cc21c: pop    rbp
    0x20cc21d: ret
    */
    throw "TODO: reconstruct 0x20cc060";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::AdjustRiverWonderEffect::AdjustCostData
// XP2 pending 0x20deda0
GameCore::AI::AdjustRiverWonderEffect::AdjustCostData::AdjustCostData() {
    /* XP2 assembly
    0x20deda0: push   rbx
    0x20deda1: mov    rbx,rdi
    0x20deda4: call   1e100b0 <GameCore::AI::GameEffectAnalysis::AnalysisData::AnalysisData()@plt>
    0x20deda9: mov    rax,QWORD PTR [rip+0x1a2b798]        # 3b0a548 <vtable for GameCore::AI::AdjustRiverWonderEffect::AdjustCostData+0xf7ec0>
    0x20dedb0: add    rax,0x10
    0x20dedb4: mov    QWORD PTR [rbx],rax
    0x20dedb7: add    rbx,0x8
    0x20dedbb: mov    rdi,rbx
    0x20dedbe: pop    rbx
    0x20dedbf: jmp    1e4f8f0 <FixedPointT<8u>::FixedPointT()@plt>
    */
    throw "TODO: reconstruct 0x20deda0";
}
// XP2 pending 0x20e18b0
GameCore::AI::AdjustRiverWonderEffect::AdjustCostData::~AdjustCostData() {
    /* XP2 assembly
    0x20e18b0: push   rbx
    0x20e18b1: mov    rbx,rdi
    0x20e18b4: call   1e40870 <GameCore::AI::GameEffectAnalysis::AnalysisData::~AnalysisData()@plt>
    0x20e18b9: mov    rdi,rbx
    0x20e18bc: pop    rbx
    0x20e18bd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x20e18b0";
}
#endif // XP2 scaffold
