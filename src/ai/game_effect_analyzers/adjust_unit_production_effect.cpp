
#if 0 // XP2 scaffold
// GameCore::AI::AdjustUnitProductionEffect
// XP2 pending 0x20cf3a0
GameCore::AI::GameEffectAnalysis::AnalysisData * GameCore::AI::AdjustUnitProductionEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    /* XP2 assembly
    0x20cf3a0: push   rbp
    0x20cf3a1: push   r15
    0x20cf3a3: push   r14
    0x20cf3a5: push   rbx
    0x20cf3a6: sub    rsp,0x68
    0x20cf3aa: xorps  xmm0,xmm0
    0x20cf3ad: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x20cf3b2: lea    rdi,[rsp+0x48]
    0x20cf3b7: lea    rdx,[rsp+0x10]
    0x20cf3bc: call   1f46870 <GameEffects::ArgumentProcessor::ArgumentProcessor(std::__1::vector<GameEffects::ArgumentDefinition, GameEffects::Memory::Allocator<GameEffects::ArgumentDefinition> > const&, std::__1::shared_ptr<GameEffects::IModifierObject> const&)@plt>
    0x20cf3c1: lea    rdi,[rsp+0x10]
    0x20cf3c6: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20cf3cb: lea    rsi,[rip+0xe3a6a8]        # 2f09a7a <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x21a>
    0x20cf3d2: lea    rdi,[rsp+0x38]
    0x20cf3d7: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x20cf3dc: call   1e12df0 <GameCore::Definitions::GetUnitDefinitions()@plt>
    0x20cf3e1: mov    rsi,QWORD PTR [rsp+0x38]
    0x20cf3e6: mov    rdx,QWORD PTR [rsp+0x40]
    0x20cf3eb: lea    rdi,[rsp+0x48]
    0x20cf3f0: mov    r8d,0xffffffff
    0x20cf3f6: mov    rcx,rax
    0x20cf3f9: call   1eb2a90 <unsigned int GameEffects::ArgumentProcessor::GetDefinitionIndex<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit> >(eastl::basic_string_view<char>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit> const&, unsigned int) const@plt>
    0x20cf3fe: mov    r14d,eax
    0x20cf401: lea    rsi,[rip+0xdc97ae]        # 2e98bb6 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3486>
    0x20cf408: lea    rdi,[rsp+0x28]
    0x20cf40d: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x20cf412: lea    rdi,[rsp+0x8]
    0x20cf417: xor    esi,esi
    0x20cf419: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20cf41e: mov    rdx,QWORD PTR [rsp+0x28]
    0x20cf423: mov    rcx,QWORD PTR [rsp+0x30]
    0x20cf428: lea    rdi,[rsp+0x10]
    0x20cf42d: lea    rsi,[rsp+0x48]
    0x20cf432: lea    r8,[rsp+0x8]
    0x20cf437: call   1ebcf80 <GameEffects::ArgumentProcessor::GetNumericValue(eastl::basic_string_view<char>, FixedPointT<8u> const&) const@plt>
    0x20cf43c: lea    rdi,[rsp+0x10]
    0x20cf441: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x20cf446: mov    ebp,eax
    0x20cf448: xor    ebx,ebx
    0x20cf44a: cmp    r14d,0xffffffff
    0x20cf44e: je     20cf4e7
    0x20cf454: test   ebp,ebp
    0x20cf456: je     20cf4e7
    0x20cf45c: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x20cf461: mov    r15d,eax
    0x20cf464: lea    rdx,[rip+0xd3b97d]        # 2e0ade8 <typeinfo name for GameCore::AI::GameCollectionAnalysis+0x48>
    0x20cf46b: mov    edi,0x18
    0x20cf470: mov    ecx,0x149e
    0x20cf475: mov    r8d,0x33
    0x20cf47b: xor    r9d,r9d
    0x20cf47e: mov    esi,r15d
    0x20cf481: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x20cf486: mov    rbx,rax
    0x20cf489: mov    rdi,rbx
    0x20cf48c: call   1e96520 <GameCore::AI::AdjustUnitProductionEffect::UnitProductionData::UnitProductionData()@plt>
    0x20cf491: cvtsi2ss xmm0,ebp
    0x20cf495: mulss  xmm0,DWORD PTR [rip+0xd2e6e7]        # 2dfdb84 <typeinfo name for std::__1::__function::__base<GameCore::AI::OffTurnProcessingStatus ()>+0x54>
    0x20cf49d: mov    rdi,rbx
    0x20cf4a0: add    rdi,0x10
    0x20cf4a4: call   1f49130 <FixedPointT<8u>::operator=(float)@plt>
    0x20cf4a9: mov    DWORD PTR [rbx+0x8],r14d
    0x20cf4ad: call   1e12df0 <GameCore::Definitions::GetUnitDefinitions()@plt>
    0x20cf4b2: mov    rdi,rax
    0x20cf4b5: mov    esi,r14d
    0x20cf4b8: call   1f905f0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::At(unsigned int) const@plt>
    0x20cf4bd: mov    rbp,rax
    0x20cf4c0: mov    rdi,rbp
    0x20cf4c3: call   1eef460 <GameCore::Definition::Unit::GetPrereqTechReference() const@plt>
    0x20cf4c8: test   rax,rax
    0x20cf4cb: je     20cf4df
    0x20cf4cd: mov    rdi,rbp
    0x20cf4d0: call   1eef460 <GameCore::Definition::Unit::GetPrereqTechReference() const@plt>
    0x20cf4d5: mov    rdi,rax
    0x20cf4d8: call   1e61780 <GameCore::Definition::Technology::GetCollectionIndex() const@plt>
    0x20cf4dd: jmp    20cf4e4
    0x20cf4df: mov    eax,0xffffffff
    0x20cf4e4: mov    DWORD PTR [rbx+0xc],eax
    0x20cf4e7: lea    rdi,[rsp+0x48]
    0x20cf4ec: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20cf4f1: mov    rax,rbx
    0x20cf4f4: add    rsp,0x68
    0x20cf4f8: pop    rbx
    0x20cf4f9: pop    r14
    0x20cf4fb: pop    r15
    0x20cf4fd: pop    rbp
    0x20cf4fe: ret
    0x20cf4ff: jmp    20cf541
    0x20cf501: mov    rbp,rax
    0x20cf504: lea    rdx,[rip+0xd3b8dd]        # 2e0ade8 <typeinfo name for GameCore::AI::GameCollectionAnalysis+0x48>
    0x20cf50b: mov    ecx,0x149e
    0x20cf510: mov    r8d,0x33
    0x20cf516: xor    r9d,r9d
    0x20cf519: mov    rdi,rbx
    0x20cf51c: mov    esi,r15d
    0x20cf51f: call   1e29870 <operator delete(void*, int, char const*, int, int, int)@plt>
    0x20cf524: jmp    20cf544
    0x20cf526: jmp    20cf541
    0x20cf528: mov    rbp,rax
    0x20cf52b: lea    rdi,[rsp+0x10]
    0x20cf530: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20cf535: mov    rdi,rbp
    0x20cf538: call   1f76d40 <_Unwind_Resume@plt>
    0x20cf53d: jmp    20cf541
    0x20cf53f: jmp    20cf541
    0x20cf541: mov    rbp,rax
    0x20cf544: lea    rdi,[rsp+0x48]
    0x20cf549: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20cf54e: mov    rdi,rbp
    0x20cf551: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x20cf3a0";
}
// XP2 pending 0x20cf560
bool GameCore::AI::AdjustUnitProductionEffect::Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const {
    /* XP2 assembly
    0x20cf560: push   rbp
    0x20cf561: push   r15
    0x20cf563: push   r14
    0x20cf565: push   r13
    0x20cf567: push   r12
    0x20cf569: push   rbx
    0x20cf56a: sub    rsp,0x98
    0x20cf571: mov    rbp,rsi
    0x20cf574: mov    QWORD PTR [rsp+0x8],rdx
    0x20cf579: test   rdx,rdx
    0x20cf57c: je     20cf807
    0x20cf582: mov    rdi,QWORD PTR [rbp+0x80]
    0x20cf589: mov    al,0x1
    0x20cf58b: test   rdi,rdi
    0x20cf58e: je     20cf809
    0x20cf594: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x20cf599: mov    rcx,QWORD PTR [rsp+0x8]
    0x20cf59e: mov    esi,DWORD PTR [rcx+0x8]
    0x20cf5a1: mov    rdi,rax
    0x20cf5a4: call   1e30680 <GameCore::Player::Units::GetCost(GameCore::UnitTypes) const@plt>
    0x20cf5a9: mov    rdi,QWORD PTR [rbp+0x80]
    0x20cf5b0: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x20cf5b5: mov    rdi,rax
    0x20cf5b8: call   1e17130 <GameCore::Player::Cities::GetList() const@plt>
    0x20cf5bd: mov    rbx,rax
    0x20cf5c0: mov    rdi,rbx
    0x20cf5c3: call   1f56590 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::begin() const@plt>
    0x20cf5c8: mov    QWORD PTR [rsp+0x30],rax
    0x20cf5cd: mov    rdi,rbx
    0x20cf5d0: call   1f3a150 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::end() const@plt>
    0x20cf5d5: mov    QWORD PTR [rsp+0x28],rax
    0x20cf5da: lea    rdi,[rsp+0x30]
    0x20cf5df: lea    rsi,[rsp+0x28]
    0x20cf5e4: call   1e9e500 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x20cf5e9: test   al,al
    0x20cf5eb: je     20cf803
    0x20cf5f1: mov    rax,QWORD PTR [rsp+0x8]
    0x20cf5f6: lea    rax,[rax+0x10]
    0x20cf5fa: mov    QWORD PTR [rsp+0x40],rax
    0x20cf5ff: lea    rbx,[rsp+0x30]
    0x20cf604: lea    r14,[rsp+0x28]
    0x20cf609: mov    QWORD PTR [rsp+0x38],rbp
    0x20cf60e: xchg   ax,ax
    0x20cf610: mov    rdi,rbx
    0x20cf613: call   1e8c370 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator*() const@plt>
    0x20cf618: mov    r15,rax
    0x20cf61b: mov    rax,QWORD PTR [rbp+0x70]
    0x20cf61f: test   rax,rax
    0x20cf622: je     20cf62d
    0x20cf624: cmp    rax,r15
    0x20cf627: jne    20cf7e8
    0x20cf62d: mov    rdi,r15
    0x20cf630: call   1e894b0 <GameCore::City::Instance::GetBuildQueue() const@plt>
    0x20cf635: mov    rbx,rax
    0x20cf638: mov    r13,QWORD PTR [rsp+0x8]
    0x20cf63d: mov    ebp,DWORD PTR [r13+0x8]
    0x20cf641: xor    esi,esi
    0x20cf643: lea    r12,[rsp+0x90]
    0x20cf64b: mov    rdi,r12
    0x20cf64e: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20cf653: xor    edx,edx
    0x20cf655: mov    rdi,rbx
    0x20cf658: mov    esi,ebp
    0x20cf65a: mov    rcx,r12
    0x20cf65d: call   1e45b00 <GameCore::City::BuildQueue::GetTurnsLeft(GameCore::UnitTypes, GameCore::MilitaryFormationTypes, FixedPointT<8u>) const@plt>
    0x20cf662: mov    rdi,r15
    0x20cf665: call   1e894b0 <GameCore::City::Instance::GetBuildQueue() const@plt>
    0x20cf66a: mov    rbx,rax
    0x20cf66d: mov    ebp,DWORD PTR [r13+0x8]
    0x20cf671: lea    r14,[rsp+0x88]
    0x20cf679: mov    rdi,r14
    0x20cf67c: mov    r12,QWORD PTR [rsp+0x40]
    0x20cf681: mov    rsi,r12
    0x20cf684: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x20cf689: xor    edx,edx
    0x20cf68b: mov    rdi,rbx
    0x20cf68e: mov    esi,ebp
    0x20cf690: mov    rbp,QWORD PTR [rsp+0x38]
    0x20cf695: mov    rcx,r14
    0x20cf698: call   1e45b00 <GameCore::City::BuildQueue::GetTurnsLeft(GameCore::UnitTypes, GameCore::MilitaryFormationTypes, FixedPointT<8u>) const@plt>
    0x20cf69d: add    eax,DWORD PTR [rbp+0xb4]
    0x20cf6a3: mov    r14d,DWORD PTR [rbp+0xb8]
    0x20cf6aa: cmp    r14d,eax
    0x20cf6ad: cmovg  r14d,eax
    0x20cf6b1: mov    rdi,r15
    0x20cf6b4: call   1fb6920 <GameCore::City::Instance::GetCityBuildAI() const@plt>
    0x20cf6b9: mov    rbx,rax
    0x20cf6bc: mov    edx,DWORD PTR [r13+0x8]
    0x20cf6c0: mov    ecx,DWORD PTR [rbp+0xb8]
    0x20cf6c6: lea    r15,[rsp+0x20]
    0x20cf6cb: mov    rdi,r15
    0x20cf6ce: mov    rsi,rbx
    0x20cf6d1: call   1f65270 <GameCore::AI::CityBuild::OddsOfBuilding(GameCore::UnitTypes, int) const@plt>
    0x20cf6d6: mov    r13,QWORD PTR [rip+0x1a3d17b]        # 3b0c858 <GameCore::YIELD_PRODUCTION-0xfb0a8>
    0x20cf6dd: mov    edx,DWORD PTR [r13+0x0]
    0x20cf6e1: lea    r15,[rsp+0x18]
    0x20cf6e6: mov    rdi,r15
    0x20cf6e9: mov    rsi,rbx
    0x20cf6ec: lea    rbx,[rsp+0x30]
    0x20cf6f1: call   1e00840 <GameCore::AI::CityBuild::GetCityYield(GameCore::YieldTypes) const@plt>
    0x20cf6f6: lea    r13,[rsp+0x78]
    0x20cf6fb: mov    rdi,r13
    0x20cf6fe: lea    rsi,[rsp+0x20]
    0x20cf703: mov    rdx,r15
    0x20cf706: call   1e67fc0 <FixedPointT<8u>::operator*(FixedPointT<8u> const&) const@plt>
    0x20cf70b: lea    r15,[rsp+0x80]
    0x20cf713: mov    rdi,r15
    0x20cf716: mov    rsi,r13
    0x20cf719: mov    rdx,r12
    0x20cf71c: call   1e67fc0 <FixedPointT<8u>::operator*(FixedPointT<8u> const&) const@plt>
    0x20cf721: lea    r12,[rsp+0x70]
    0x20cf726: mov    rdi,r12
    0x20cf729: mov    rsi,r15
    0x20cf72c: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x20cf731: movss  xmm0,DWORD PTR [rbp+0xbc]
    0x20cf739: lea    r13,[rsp+0x68]
    0x20cf73e: mov    rdi,r13
    0x20cf741: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x20cf746: lea    rax,[rsp+0x10]
    0x20cf74b: mov    rdi,rax
    0x20cf74e: mov    rsi,r12
    0x20cf751: mov    rdx,r13
    0x20cf754: mov    ecx,r14d
    0x20cf757: call   1f41710 <GameCore::AI::ValueManager::DiscountIncomeStream(FixedPointT<8u>, FixedPointT<8u>, int)@plt>
    0x20cf75c: lea    r14,[rsp+0x58]
    0x20cf761: mov    rdi,r14
    0x20cf764: mov    rsi,r15
    0x20cf767: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x20cf76c: movss  xmm0,DWORD PTR [rbp+0xbc]
    0x20cf774: lea    r15,[rsp+0x50]
    0x20cf779: mov    rdi,r15
    0x20cf77c: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x20cf781: mov    ecx,DWORD PTR [rbp+0xb4]
    0x20cf787: lea    r12,[rsp+0x60]
    0x20cf78c: mov    rdi,r12
    0x20cf78f: mov    rsi,r14
    0x20cf792: mov    rdx,r15
    0x20cf795: call   1f41710 <GameCore::AI::ValueManager::DiscountIncomeStream(FixedPointT<8u>, FixedPointT<8u>, int)@plt>
    0x20cf79a: lea    r15,[rsp+0x18]
    0x20cf79f: mov    rdi,r15
    0x20cf7a2: lea    rsi,[rsp+0x10]
    0x20cf7a7: mov    rdx,r12
    0x20cf7aa: call   1f0ac40 <FixedPointT<8u>::operator-(FixedPointT<8u> const&) const@plt>
    0x20cf7af: lea    r14,[rsp+0x48]
    0x20cf7b4: mov    rdi,r14
    0x20cf7b7: mov    rsi,r15
    0x20cf7ba: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x20cf7bf: mov    rax,QWORD PTR [rip+0x1a3d092]        # 3b0c858 <GameCore::YIELD_PRODUCTION-0xfb0a8>
    0x20cf7c6: mov    edx,DWORD PTR [rax]
    0x20cf7c8: xor    ecx,ecx
    0x20cf7ca: mov    rdi,r12
    0x20cf7cd: mov    rsi,r14
    0x20cf7d0: lea    r14,[rsp+0x28]
    0x20cf7d5: call   1e09920 <GameCore::AI::ValueManager::NormalizeYields(FixedPointT<8u>, GameCore::YieldTypes, GameCore::Player::Instance const*)@plt>
    0x20cf7da: mov    rdi,r12
    0x20cf7dd: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x20cf7e2: add    DWORD PTR [rbp+0xc0],eax
    0x20cf7e8: mov    rdi,rbx
    0x20cf7eb: call   1f360a0 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator++()@plt>
    0x20cf7f0: mov    rdi,rbx
    0x20cf7f3: mov    rsi,r14
    0x20cf7f6: call   1e9e500 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x20cf7fb: test   al,al
    0x20cf7fd: jne    20cf610
    0x20cf803: mov    al,0x1
    0x20cf805: jmp    20cf809
    0x20cf807: xor    eax,eax
    0x20cf809: add    rsp,0x98
    0x20cf810: pop    rbx
    0x20cf811: pop    r12
    0x20cf813: pop    r13
    0x20cf815: pop    r14
    0x20cf817: pop    r15
    0x20cf819: pop    rbp
    0x20cf81a: ret
    */
    throw "TODO: reconstruct 0x20cf560";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::AdjustUnitProductionEffect::UnitProductionData
// XP2 pending 0x20df330
GameCore::AI::AdjustUnitProductionEffect::UnitProductionData::UnitProductionData() {
    /* XP2 assembly
    0x20df330: push   rbx
    0x20df331: mov    rbx,rdi
    0x20df334: call   1e100b0 <GameCore::AI::GameEffectAnalysis::AnalysisData::AnalysisData()@plt>
    0x20df339: mov    rax,QWORD PTR [rip+0x1a26bc0]        # 3b05f00 <vtable for GameCore::AI::AdjustUnitProductionEffect::UnitProductionData+0xf3378>
    0x20df340: add    rax,0x10
    0x20df344: mov    QWORD PTR [rbx],rax
    0x20df347: add    rbx,0x10
    0x20df34b: mov    rdi,rbx
    0x20df34e: pop    rbx
    0x20df34f: jmp    1e4f8f0 <FixedPointT<8u>::FixedPointT()@plt>
    */
    throw "TODO: reconstruct 0x20df330";
}
// XP2 pending 0x20e1b40
GameCore::AI::AdjustUnitProductionEffect::UnitProductionData::~UnitProductionData() {
    /* XP2 assembly
    0x20e1b40: push   rbx
    0x20e1b41: mov    rbx,rdi
    0x20e1b44: call   1e40870 <GameCore::AI::GameEffectAnalysis::AnalysisData::~AnalysisData()@plt>
    0x20e1b49: mov    rdi,rbx
    0x20e1b4c: pop    rbx
    0x20e1b4d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x20e1b40";
}
#endif // XP2 scaffold
