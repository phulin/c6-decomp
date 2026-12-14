
#if 0 // XP2 scaffold
// GameCore::AI::AdjustCityGrowthEffect
// XP2 pending 0x20c10a0
GameCore::AI::GameEffectAnalysis::AnalysisData * GameCore::AI::AdjustCityGrowthEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    /* XP2 assembly
    0x20c10a0: push   rbp
    0x20c10a1: push   r15
    0x20c10a3: push   r14
    0x20c10a5: push   rbx
    0x20c10a6: sub    rsp,0x58
    0x20c10aa: xorps  xmm0,xmm0
    0x20c10ad: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x20c10b2: lea    rdi,[rsp+0x38]
    0x20c10b7: lea    rdx,[rsp+0x10]
    0x20c10bc: call   1f46870 <GameEffects::ArgumentProcessor::ArgumentProcessor(std::__1::vector<GameEffects::ArgumentDefinition, GameEffects::Memory::Allocator<GameEffects::ArgumentDefinition> > const&, std::__1::shared_ptr<GameEffects::IModifierObject> const&)@plt>
    0x20c10c1: lea    rdi,[rsp+0x10]
    0x20c10c6: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20c10cb: lea    rsi,[rip+0xdd7ae4]        # 2e98bb6 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3486>
    0x20c10d2: lea    rdi,[rsp+0x28]
    0x20c10d7: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x20c10dc: lea    rdi,[rsp+0x8]
    0x20c10e1: xor    esi,esi
    0x20c10e3: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20c10e8: mov    rdx,QWORD PTR [rsp+0x28]
    0x20c10ed: mov    rcx,QWORD PTR [rsp+0x30]
    0x20c10f2: lea    rdi,[rsp+0x10]
    0x20c10f7: lea    rsi,[rsp+0x38]
    0x20c10fc: lea    r8,[rsp+0x8]
    0x20c1101: call   1ebcf80 <GameEffects::ArgumentProcessor::GetNumericValue(eastl::basic_string_view<char>, FixedPointT<8u> const&) const@plt>
    0x20c1106: lea    rdi,[rsp+0x10]
    0x20c110b: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x20c1110: mov    ebp,eax
    0x20c1112: test   ebp,ebp
    0x20c1114: je     20c1168
    0x20c1116: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x20c111b: mov    r15d,eax
    0x20c111e: lea    rdx,[rip+0xd49cc3]        # 2e0ade8 <typeinfo name for GameCore::AI::GameCollectionAnalysis+0x48>
    0x20c1125: mov    edi,0x10
    0x20c112a: mov    ecx,0x577
    0x20c112f: mov    r8d,0x33
    0x20c1135: xor    r9d,r9d
    0x20c1138: mov    esi,r15d
    0x20c113b: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x20c1140: mov    rbx,rax
    0x20c1143: mov    rdi,rbx
    0x20c1146: call   1e55950 <GameCore::AI::AdjustCityGrowthEffect::CityGrowthData::CityGrowthData()@plt>
    0x20c114b: xorps  xmm0,xmm0
    0x20c114e: cvtsi2ss xmm0,ebp
    0x20c1152: mulss  xmm0,DWORD PTR [rip+0xd3ca2a]        # 2dfdb84 <typeinfo name for std::__1::__function::__base<GameCore::AI::OffTurnProcessingStatus ()>+0x54>
    0x20c115a: mov    rdi,rbx
    0x20c115d: add    rdi,0x8
    0x20c1161: call   1f49130 <FixedPointT<8u>::operator=(float)@plt>
    0x20c1166: jmp    20c116a
    0x20c1168: xor    ebx,ebx
    0x20c116a: lea    rdi,[rsp+0x38]
    0x20c116f: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20c1174: mov    rax,rbx
    0x20c1177: add    rsp,0x58
    0x20c117b: pop    rbx
    0x20c117c: pop    r14
    0x20c117e: pop    r15
    0x20c1180: pop    rbp
    0x20c1181: ret
    0x20c1182: mov    r14,rax
    0x20c1185: lea    rdx,[rip+0xd49c5c]        # 2e0ade8 <typeinfo name for GameCore::AI::GameCollectionAnalysis+0x48>
    0x20c118c: mov    ecx,0x577
    0x20c1191: mov    r8d,0x33
    0x20c1197: xor    r9d,r9d
    0x20c119a: mov    rdi,rbx
    0x20c119d: mov    esi,r15d
    0x20c11a0: call   1e29870 <operator delete(void*, int, char const*, int, int, int)@plt>
    0x20c11a5: jmp    20c11c3
    0x20c11a7: jmp    20c11c0
    0x20c11a9: mov    r14,rax
    0x20c11ac: lea    rdi,[rsp+0x10]
    0x20c11b1: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20c11b6: mov    rdi,r14
    0x20c11b9: call   1f76d40 <_Unwind_Resume@plt>
    0x20c11be: jmp    20c11c0
    0x20c11c0: mov    r14,rax
    0x20c11c3: lea    rdi,[rsp+0x38]
    0x20c11c8: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20c11cd: mov    rdi,r14
    0x20c11d0: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x20c10a0";
}
// XP2 pending 0x20c11e0
bool GameCore::AI::AdjustCityGrowthEffect::Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const {
    /* XP2 assembly
    0x20c11e0: push   r15
    0x20c11e2: push   r14
    0x20c11e4: push   r12
    0x20c11e6: push   rbx
    0x20c11e7: sub    rsp,0x48
    0x20c11eb: mov    rbx,rdx
    0x20c11ee: mov    r14,rsi
    0x20c11f1: test   rbx,rbx
    0x20c11f4: je     20c125e
    0x20c11f6: mov    rdi,QWORD PTR [r14+0x70]
    0x20c11fa: test   rdi,rdi
    0x20c11fd: je     20c1265
    0x20c11ff: mov    DWORD PTR [r14+0x64],0xffffffff
    0x20c1207: call   1e792a0 <GameCore::City::Instance::GetGrowth() const@plt>
    0x20c120c: lea    r15,[rsp+0x30]
    0x20c1211: mov    rdi,r15
    0x20c1214: mov    rsi,rax
    0x20c1217: call   1fb97c8 <GameCore::City::Growth::GetFoodSurplus() const@plt>
    0x20c121c: add    rbx,0x8
    0x20c1220: lea    r12,[rsp+0x38]
    0x20c1225: mov    rdi,r12
    0x20c1228: mov    rsi,r15
    0x20c122b: mov    rdx,rbx
    0x20c122e: call   1e67fc0 <FixedPointT<8u>::operator*(FixedPointT<8u> const&) const@plt>
    0x20c1233: mov    rax,QWORD PTR [rip+0x1a55576]        # 3b167b0 <GameCore::YIELD_FOOD-0xf1148>
    0x20c123a: mov    edx,DWORD PTR [rax]
    0x20c123c: lea    r15,[rsp+0x40]
    0x20c1241: xor    ecx,ecx
    0x20c1243: mov    rdi,r15
    0x20c1246: mov    rsi,r12
    0x20c1249: call   1e09920 <GameCore::AI::ValueManager::NormalizeYields(FixedPointT<8u>, GameCore::YieldTypes, GameCore::Player::Instance const*)@plt>
    0x20c124e: movss  xmm0,DWORD PTR [r14+0xbc]
    0x20c1257: lea    r12,[rsp+0x28]
    0x20c125c: jmp    20c12b7
    0x20c125e: xor    eax,eax
    0x20c1260: jmp    20c12ef
    0x20c1265: add    rbx,0x8
    0x20c1269: lea    r15,[rsp+0x10]
    0x20c126e: mov    esi,0x2
    0x20c1273: mov    rdi,r15
    0x20c1276: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20c127b: lea    r12,[rsp+0x18]
    0x20c1280: mov    rdi,r12
    0x20c1283: mov    rsi,rbx
    0x20c1286: mov    rdx,r15
    0x20c1289: call   1e67fc0 <FixedPointT<8u>::operator*(FixedPointT<8u> const&) const@plt>
    0x20c128e: mov    rax,QWORD PTR [rip+0x1a5551b]        # 3b167b0 <GameCore::YIELD_FOOD-0xf1148>
    0x20c1295: mov    edx,DWORD PTR [rax]
    0x20c1297: lea    r15,[rsp+0x20]
    0x20c129c: xor    ecx,ecx
    0x20c129e: mov    rdi,r15
    0x20c12a1: mov    rsi,r12
    0x20c12a4: call   1e09920 <GameCore::AI::ValueManager::NormalizeYields(FixedPointT<8u>, GameCore::YieldTypes, GameCore::Player::Instance const*)@plt>
    0x20c12a9: movss  xmm0,DWORD PTR [r14+0xbc]
    0x20c12b2: lea    r12,[rsp+0x8]
    0x20c12b7: mov    rdi,r12
    0x20c12ba: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x20c12bf: mov    ecx,DWORD PTR [r14+0xb4]
    0x20c12c6: mov    r8d,DWORD PTR [r14+0xb8]
    0x20c12cd: mov    rbx,rsp
    0x20c12d0: mov    rdi,rbx
    0x20c12d3: mov    rsi,r15
    0x20c12d6: mov    rdx,r12
    0x20c12d9: call   1ea41f0 <GameCore::AI::ValueManager::DiscountTimedIncomeStream(FixedPointT<8u>, FixedPointT<8u>, int, int)@plt>
    0x20c12de: mov    rdi,rbx
    0x20c12e1: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x20c12e6: add    DWORD PTR [r14+0xc0],eax
    0x20c12ed: mov    al,0x1
    0x20c12ef: add    rsp,0x48
    0x20c12f3: pop    rbx
    0x20c12f4: pop    r12
    0x20c12f6: pop    r14
    0x20c12f8: pop    r15
    0x20c12fa: ret
    */
    throw "TODO: reconstruct 0x20c11e0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::AdjustCityGrowthEffect::CityGrowthData
// XP2 pending 0x20ddd10
GameCore::AI::AdjustCityGrowthEffect::CityGrowthData::CityGrowthData() {
    /* XP2 assembly
    0x20ddd10: push   rbx
    0x20ddd11: mov    rbx,rdi
    0x20ddd14: call   1e100b0 <GameCore::AI::GameEffectAnalysis::AnalysisData::AnalysisData()@plt>
    0x20ddd19: mov    rax,QWORD PTR [rip+0x1a382e8]        # 3b16008 <vtable for GameCore::AI::AdjustCityGrowthEffect::CityGrowthData+0x104ac0>
    0x20ddd20: add    rax,0x10
    0x20ddd24: mov    QWORD PTR [rbx],rax
    0x20ddd27: add    rbx,0x8
    0x20ddd2b: mov    rdi,rbx
    0x20ddd2e: pop    rbx
    0x20ddd2f: jmp    1e4f8f0 <FixedPointT<8u>::FixedPointT()@plt>
    */
    throw "TODO: reconstruct 0x20ddd10";
}
// XP2 pending 0x20e0fd0
GameCore::AI::AdjustCityGrowthEffect::CityGrowthData::~CityGrowthData() {
    /* XP2 assembly
    0x20e0fd0: push   rbx
    0x20e0fd1: mov    rbx,rdi
    0x20e0fd4: call   1e40870 <GameCore::AI::GameEffectAnalysis::AnalysisData::~AnalysisData()@plt>
    0x20e0fd9: mov    rdi,rbx
    0x20e0fdc: pop    rbx
    0x20e0fdd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x20e0fd0";
}
#endif // XP2 scaffold
