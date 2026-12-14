
#if 0 // XP2 scaffold
// GameCore::AI::AdjustRiverDistrictEffect
// XP2 pending 0x20cbc10
GameCore::AI::GameEffectAnalysis::AnalysisData * GameCore::AI::AdjustRiverDistrictEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    /* XP2 assembly
    0x20cbc10: push   rbp
    0x20cbc11: push   r15
    0x20cbc13: push   r14
    0x20cbc15: push   rbx
    0x20cbc16: sub    rsp,0x58
    0x20cbc1a: xorps  xmm0,xmm0
    0x20cbc1d: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x20cbc22: lea    rdi,[rsp+0x38]
    0x20cbc27: lea    rdx,[rsp+0x10]
    0x20cbc2c: call   1f46870 <GameEffects::ArgumentProcessor::ArgumentProcessor(std::__1::vector<GameEffects::ArgumentDefinition, GameEffects::Memory::Allocator<GameEffects::ArgumentDefinition> > const&, std::__1::shared_ptr<GameEffects::IModifierObject> const&)@plt>
    0x20cbc31: lea    rdi,[rsp+0x10]
    0x20cbc36: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20cbc3b: lea    rsi,[rip+0xdccf74]        # 2e98bb6 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3486>
    0x20cbc42: lea    rdi,[rsp+0x28]
    0x20cbc47: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x20cbc4c: lea    rdi,[rsp+0x8]
    0x20cbc51: xor    esi,esi
    0x20cbc53: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20cbc58: mov    rdx,QWORD PTR [rsp+0x28]
    0x20cbc5d: mov    rcx,QWORD PTR [rsp+0x30]
    0x20cbc62: lea    rdi,[rsp+0x10]
    0x20cbc67: lea    rsi,[rsp+0x38]
    0x20cbc6c: lea    r8,[rsp+0x8]
    0x20cbc71: call   1ebcf80 <GameEffects::ArgumentProcessor::GetNumericValue(eastl::basic_string_view<char>, FixedPointT<8u> const&) const@plt>
    0x20cbc76: lea    rdi,[rsp+0x10]
    0x20cbc7b: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x20cbc80: mov    ebp,eax
    0x20cbc82: test   ebp,ebp
    0x20cbc84: je     20cbcd8
    0x20cbc86: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x20cbc8b: mov    r15d,eax
    0x20cbc8e: lea    rdx,[rip+0xd3f153]        # 2e0ade8 <typeinfo name for GameCore::AI::GameCollectionAnalysis+0x48>
    0x20cbc95: mov    edi,0x10
    0x20cbc9a: mov    ecx,0x10fe
    0x20cbc9f: mov    r8d,0x33
    0x20cbca5: xor    r9d,r9d
    0x20cbca8: mov    esi,r15d
    0x20cbcab: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x20cbcb0: mov    rbx,rax
    0x20cbcb3: mov    rdi,rbx
    0x20cbcb6: call   1faf810 <GameCore::AI::AdjustRiverDistrictEffect::AdjustCostData::AdjustCostData()@plt>
    0x20cbcbb: xorps  xmm0,xmm0
    0x20cbcbe: cvtsi2ss xmm0,ebp
    0x20cbcc2: mulss  xmm0,DWORD PTR [rip+0xd31eba]        # 2dfdb84 <typeinfo name for std::__1::__function::__base<GameCore::AI::OffTurnProcessingStatus ()>+0x54>
    0x20cbcca: mov    rdi,rbx
    0x20cbccd: add    rdi,0x8
    0x20cbcd1: call   1f49130 <FixedPointT<8u>::operator=(float)@plt>
    0x20cbcd6: jmp    20cbcda
    0x20cbcd8: xor    ebx,ebx
    0x20cbcda: lea    rdi,[rsp+0x38]
    0x20cbcdf: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20cbce4: mov    rax,rbx
    0x20cbce7: add    rsp,0x58
    0x20cbceb: pop    rbx
    0x20cbcec: pop    r14
    0x20cbcee: pop    r15
    0x20cbcf0: pop    rbp
    0x20cbcf1: ret
    0x20cbcf2: mov    r14,rax
    0x20cbcf5: lea    rdx,[rip+0xd3f0ec]        # 2e0ade8 <typeinfo name for GameCore::AI::GameCollectionAnalysis+0x48>
    0x20cbcfc: mov    ecx,0x10fe
    0x20cbd01: mov    r8d,0x33
    0x20cbd07: xor    r9d,r9d
    0x20cbd0a: mov    rdi,rbx
    0x20cbd0d: mov    esi,r15d
    0x20cbd10: call   1e29870 <operator delete(void*, int, char const*, int, int, int)@plt>
    0x20cbd15: jmp    20cbd33
    0x20cbd17: jmp    20cbd30
    0x20cbd19: mov    r14,rax
    0x20cbd1c: lea    rdi,[rsp+0x10]
    0x20cbd21: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20cbd26: mov    rdi,r14
    0x20cbd29: call   1f76d40 <_Unwind_Resume@plt>
    0x20cbd2e: jmp    20cbd30
    0x20cbd30: mov    r14,rax
    0x20cbd33: lea    rdi,[rsp+0x38]
    0x20cbd38: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20cbd3d: mov    rdi,r14
    0x20cbd40: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x20cbc10";
}
// XP2 pending 0x20cbd50
bool GameCore::AI::AdjustRiverDistrictEffect::Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const {
    /* XP2 assembly
    0x20cbd50: push   rbp
    0x20cbd51: push   r15
    0x20cbd53: push   r14
    0x20cbd55: push   r13
    0x20cbd57: push   r12
    0x20cbd59: push   rbx
    0x20cbd5a: sub    rsp,0x48
    0x20cbd5e: mov    QWORD PTR [rsp+0x10],rdx
    0x20cbd63: test   rdx,rdx
    0x20cbd66: je     20cbf0d
    0x20cbd6c: mov    rdi,QWORD PTR [rsi+0x70]
    0x20cbd70: mov    al,0x1
    0x20cbd72: test   rdi,rdi
    0x20cbd75: je     20cbf0f
    0x20cbd7b: cmp    QWORD PTR [rsi+0x80],0x0
    0x20cbd83: je     20cbf0f
    0x20cbd89: mov    QWORD PTR [rsp+0x18],rsi
    0x20cbd8e: call   1fb6920 <GameCore::City::Instance::GetCityBuildAI() const@plt>
    0x20cbd93: mov    r13,rax
    0x20cbd96: call   1f23800 <GameCore::Definitions::GetDistrictDefinitions()@plt>
    0x20cbd9b: mov    rbx,rax
    0x20cbd9e: mov    rdi,rsp
    0x20cbda1: xor    esi,esi
    0x20cbda3: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20cbda8: mov    rdi,rbx
    0x20cbdab: call   1f93850 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District>::begin() const@plt>
    0x20cbdb0: mov    rbp,rax
    0x20cbdb3: mov    rdi,rbx
    0x20cbdb6: call   1ea9e00 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District>::end() const@plt>
    0x20cbdbb: mov    r15,rax
    0x20cbdbe: cmp    rbp,r15
    0x20cbdc1: je     20cbe9d
    0x20cbdc7: add    QWORD PTR [rsp+0x10],0x8
    0x20cbdcd: nop    DWORD PTR [rax]
    0x20cbdd0: mov    rdi,QWORD PTR [rbp+0x0]
    0x20cbdd4: call   1f3df00 <GameCore::Definition::District::GetCollectionIndex() const@plt>
    0x20cbdd9: mov    r14d,eax
    0x20cbddc: xor    edx,edx
    0x20cbdde: mov    rdi,r13
    0x20cbde1: mov    esi,r14d
    0x20cbde4: call   1f9c410 <GameCore::AI::CityBuild::GetBestLocationFor(GameCore::DistrictTypes, bool) const@plt>
    0x20cbde9: test   rax,rax
    0x20cbdec: je     20cbe90
    0x20cbdf2: mov    rdi,rax
    0x20cbdf5: call   1fb8de0 <GameCore::Map::Plot::Instance::IsRiver() const@plt>
    0x20cbdfa: test   al,al
    0x20cbdfc: je     20cbe90
    0x20cbe02: mov    rax,QWORD PTR [rsp+0x18]
    0x20cbe07: mov    rdi,QWORD PTR [rax+0x80]
    0x20cbe0e: call   1e16f80 <GameCore::Player::Instance::GetDistricts() const@plt>
    0x20cbe13: mov    rdi,rax
    0x20cbe16: mov    esi,r14d
    0x20cbe19: call   1ea5230 <GameCore::Player::Districts::GetCost(GameCore::DistrictTypes) const@plt>
    0x20cbe1e: mov    ebx,eax
    0x20cbe20: lea    r14,[rsp+0x8]
    0x20cbe25: mov    rdi,r14
    0x20cbe28: mov    esi,ebx
    0x20cbe2a: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20cbe2f: lea    r12,[rsp+0x40]
    0x20cbe34: mov    rdi,r12
    0x20cbe37: mov    rsi,QWORD PTR [rsp+0x10]
    0x20cbe3c: mov    rdx,r14
    0x20cbe3f: call   1e67fc0 <FixedPointT<8u>::operator*(FixedPointT<8u> const&) const@plt>
    0x20cbe44: mov    rdi,r12
    0x20cbe47: mov    rsi,rsp
    0x20cbe4a: call   1e6bce0 <FixedPointT<8u>::operator>(FixedPointT<8u> const&) const@plt>
    0x20cbe4f: test   al,al
    0x20cbe51: je     20cbe90
    0x20cbe53: lea    r14,[rsp+0x38]
    0x20cbe58: mov    rdi,r14
    0x20cbe5b: mov    esi,ebx
    0x20cbe5d: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20cbe62: lea    rbx,[rsp+0x8]
    0x20cbe67: mov    rdi,rbx
    0x20cbe6a: mov    rsi,QWORD PTR [rsp+0x10]
    0x20cbe6f: mov    rdx,r14
    0x20cbe72: call   1e67fc0 <FixedPointT<8u>::operator*(FixedPointT<8u> const&) const@plt>
    0x20cbe77: mov    rdi,rsp
    0x20cbe7a: mov    rsi,rbx
    0x20cbe7d: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x20cbe82: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x20cbe90: add    rbp,0x8
    0x20cbe94: cmp    r15,rbp
    0x20cbe97: jne    20cbdd0
    0x20cbe9d: lea    rbx,[rsp+0x28]
    0x20cbea2: mov    rsi,rsp
    0x20cbea5: mov    rdi,rbx
    0x20cbea8: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x20cbead: mov    rax,QWORD PTR [rip+0x1a409a4]        # 3b0c858 <GameCore::YIELD_PRODUCTION-0xfb0a8>
    0x20cbeb4: mov    edx,DWORD PTR [rax]
    0x20cbeb6: lea    r14,[rsp+0x30]
    0x20cbebb: xor    ecx,ecx
    0x20cbebd: mov    rdi,r14
    0x20cbec0: mov    rsi,rbx
    0x20cbec3: call   1e09920 <GameCore::AI::ValueManager::NormalizeYields(FixedPointT<8u>, GameCore::YieldTypes, GameCore::Player::Instance const*)@plt>
    0x20cbec8: mov    rbx,QWORD PTR [rsp+0x18]
    0x20cbecd: movss  xmm0,DWORD PTR [rbx+0xbc]
    0x20cbed5: lea    r15,[rsp+0x20]
    0x20cbeda: mov    rdi,r15
    0x20cbedd: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x20cbee2: mov    ecx,DWORD PTR [rbx+0xb4]
    0x20cbee8: lea    rbp,[rsp+0x8]
    0x20cbeed: mov    rdi,rbp
    0x20cbef0: mov    rsi,r14
    0x20cbef3: mov    rdx,r15
    0x20cbef6: call   1e6abf0 <GameCore::AI::ValueManager::DiscountFixedAmount(FixedPointT<8u>, FixedPointT<8u>, int)@plt>
    0x20cbefb: mov    rdi,rbp
    0x20cbefe: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x20cbf03: add    DWORD PTR [rbx+0xc0],eax
    0x20cbf09: mov    al,0x1
    0x20cbf0b: jmp    20cbf0f
    0x20cbf0d: xor    eax,eax
    0x20cbf0f: add    rsp,0x48
    0x20cbf13: pop    rbx
    0x20cbf14: pop    r12
    0x20cbf16: pop    r13
    0x20cbf18: pop    r14
    0x20cbf1a: pop    r15
    0x20cbf1c: pop    rbp
    0x20cbf1d: ret
    */
    throw "TODO: reconstruct 0x20cbd50";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::AdjustRiverDistrictEffect::AdjustCostData
// XP2 pending 0x20ded60
GameCore::AI::AdjustRiverDistrictEffect::AdjustCostData::AdjustCostData() {
    /* XP2 assembly
    0x20ded60: push   rbx
    0x20ded61: mov    rbx,rdi
    0x20ded64: call   1e100b0 <GameCore::AI::GameEffectAnalysis::AnalysisData::AnalysisData()@plt>
    0x20ded69: mov    rax,QWORD PTR [rip+0x1a3c988]        # 3b1b6f8 <vtable for GameCore::AI::AdjustRiverDistrictEffect::AdjustCostData+0x1090b0>
    0x20ded70: add    rax,0x10
    0x20ded74: mov    QWORD PTR [rbx],rax
    0x20ded77: add    rbx,0x8
    0x20ded7b: mov    rdi,rbx
    0x20ded7e: pop    rbx
    0x20ded7f: jmp    1e4f8f0 <FixedPointT<8u>::FixedPointT()@plt>
    */
    throw "TODO: reconstruct 0x20ded60";
}
// XP2 pending 0x20e1890
GameCore::AI::AdjustRiverDistrictEffect::AdjustCostData::~AdjustCostData() {
    /* XP2 assembly
    0x20e1890: push   rbx
    0x20e1891: mov    rbx,rdi
    0x20e1894: call   1e40870 <GameCore::AI::GameEffectAnalysis::AnalysisData::~AnalysisData()@plt>
    0x20e1899: mov    rdi,rbx
    0x20e189c: pop    rbx
    0x20e189d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x20e1890";
}
#endif // XP2 scaffold
