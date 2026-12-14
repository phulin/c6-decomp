
#if 0 // XP2 scaffold
// GameCore::AI::AdjustProjectProductionEffect
// XP2 pending 0x20cb460
GameCore::AI::GameEffectAnalysis::AnalysisData * GameCore::AI::AdjustProjectProductionEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    /* XP2 assembly
    0x20cb460: push   rbp
    0x20cb461: push   r15
    0x20cb463: push   r14
    0x20cb465: push   rbx
    0x20cb466: sub    rsp,0x68
    0x20cb46a: xorps  xmm0,xmm0
    0x20cb46d: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x20cb472: lea    rdi,[rsp+0x48]
    0x20cb477: lea    rdx,[rsp+0x10]
    0x20cb47c: call   1f46870 <GameEffects::ArgumentProcessor::ArgumentProcessor(std::__1::vector<GameEffects::ArgumentDefinition, GameEffects::Memory::Allocator<GameEffects::ArgumentDefinition> > const&, std::__1::shared_ptr<GameEffects::IModifierObject> const&)@plt>
    0x20cb481: lea    rdi,[rsp+0x10]
    0x20cb486: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20cb48b: lea    rsi,[rip+0xdcd724]        # 2e98bb6 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3486>
    0x20cb492: lea    rdi,[rsp+0x38]
    0x20cb497: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x20cb49c: lea    rdi,[rsp+0x8]
    0x20cb4a1: xor    esi,esi
    0x20cb4a3: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20cb4a8: mov    rdx,QWORD PTR [rsp+0x38]
    0x20cb4ad: mov    rcx,QWORD PTR [rsp+0x40]
    0x20cb4b2: lea    rdi,[rsp+0x10]
    0x20cb4b7: lea    rsi,[rsp+0x48]
    0x20cb4bc: lea    r8,[rsp+0x8]
    0x20cb4c1: call   1ebcf80 <GameEffects::ArgumentProcessor::GetNumericValue(eastl::basic_string_view<char>, FixedPointT<8u> const&) const@plt>
    0x20cb4c6: lea    rdi,[rsp+0x10]
    0x20cb4cb: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x20cb4d0: mov    ebx,eax
    0x20cb4d2: lea    rsi,[rip+0xd3f9ab]        # 2e0ae84 <typeinfo name for GameCore::AI::GameCollectionAnalysis+0xe4>
    0x20cb4d9: lea    rdi,[rsp+0x28]
    0x20cb4de: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x20cb4e3: call   1fa6760 <GameCore::Definitions::GetProjectDefinitions()@plt>
    0x20cb4e8: mov    rsi,QWORD PTR [rsp+0x28]
    0x20cb4ed: mov    rdx,QWORD PTR [rsp+0x30]
    0x20cb4f2: lea    rdi,[rsp+0x48]
    0x20cb4f7: mov    r8d,0xffffffff
    0x20cb4fd: mov    rcx,rax
    0x20cb500: call   1ead5d0 <unsigned int GameEffects::ArgumentProcessor::GetDefinitionIndex<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project> >(eastl::basic_string_view<char>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project> const&, unsigned int) const@plt>
    0x20cb505: mov    r14d,eax
    0x20cb508: test   ebx,ebx
    0x20cb50a: je     20cb55f
    0x20cb50c: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x20cb511: mov    r15d,eax
    0x20cb514: lea    rdx,[rip+0xd3f8cd]        # 2e0ade8 <typeinfo name for GameCore::AI::GameCollectionAnalysis+0x48>
    0x20cb51b: mov    edi,0x10
    0x20cb520: mov    ecx,0x108f
    0x20cb525: mov    r8d,0x33
    0x20cb52b: xor    r9d,r9d
    0x20cb52e: mov    esi,r15d
    0x20cb531: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x20cb536: mov    rbp,rax
    0x20cb539: mov    rdi,rbp
    0x20cb53c: call   1e5f970 <GameCore::AI::AdjustProjectProductionEffect::ProjectProductionData::ProjectProductionData()@plt>
    0x20cb541: cvtsi2ss xmm0,ebx
    0x20cb545: mulss  xmm0,DWORD PTR [rip+0xd32637]        # 2dfdb84 <typeinfo name for std::__1::__function::__base<GameCore::AI::OffTurnProcessingStatus ()>+0x54>
    0x20cb54d: mov    rdi,rbp
    0x20cb550: add    rdi,0x8
    0x20cb554: call   1f49130 <FixedPointT<8u>::operator=(float)@plt>
    0x20cb559: mov    DWORD PTR [rbp+0xc],r14d
    0x20cb55d: jmp    20cb561
    0x20cb55f: xor    ebp,ebp
    0x20cb561: lea    rdi,[rsp+0x48]
    0x20cb566: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20cb56b: mov    rax,rbp
    0x20cb56e: add    rsp,0x68
    0x20cb572: pop    rbx
    0x20cb573: pop    r14
    0x20cb575: pop    r15
    0x20cb577: pop    rbp
    0x20cb578: ret
    0x20cb579: mov    rbx,rax
    0x20cb57c: lea    rdx,[rip+0xd3f865]        # 2e0ade8 <typeinfo name for GameCore::AI::GameCollectionAnalysis+0x48>
    0x20cb583: mov    ecx,0x108f
    0x20cb588: mov    r8d,0x33
    0x20cb58e: xor    r9d,r9d
    0x20cb591: mov    rdi,rbp
    0x20cb594: mov    esi,r15d
    0x20cb597: call   1e29870 <operator delete(void*, int, char const*, int, int, int)@plt>
    0x20cb59c: jmp    20cb5ba
    0x20cb59e: jmp    20cb5b7
    0x20cb5a0: mov    rbx,rax
    0x20cb5a3: lea    rdi,[rsp+0x10]
    0x20cb5a8: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20cb5ad: mov    rdi,rbx
    0x20cb5b0: call   1f76d40 <_Unwind_Resume@plt>
    0x20cb5b5: jmp    20cb5b7
    0x20cb5b7: mov    rbx,rax
    0x20cb5ba: lea    rdi,[rsp+0x48]
    0x20cb5bf: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20cb5c4: mov    rdi,rbx
    0x20cb5c7: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x20cb460";
}
// XP2 pending 0x20cb5d0
bool GameCore::AI::AdjustProjectProductionEffect::Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const {
    /* XP2 assembly
    0x20cb5d0: push   rbp
    0x20cb5d1: push   r15
    0x20cb5d3: push   r14
    0x20cb5d5: push   r13
    0x20cb5d7: push   r12
    0x20cb5d9: push   rbx
    0x20cb5da: sub    rsp,0x98
    0x20cb5e1: mov    rbx,rdx
    0x20cb5e4: mov    r12,rsi
    0x20cb5e7: test   rbx,rbx
    0x20cb5ea: je     20cb733
    0x20cb5f0: cmp    QWORD PTR [r12+0x80],0x0
    0x20cb5f9: je     20cb733
    0x20cb5ff: mov    eax,DWORD PTR [rbx+0xc]
    0x20cb602: cmp    eax,0xffffffff
    0x20cb605: jne    20cb615
    0x20cb607: mov    eax,DWORD PTR [r12+0x68]
    0x20cb60c: cmp    eax,0xffffffff
    0x20cb60f: je     20cb976
    0x20cb615: mov    DWORD PTR [rsp+0x14],eax
    0x20cb619: add    rbx,0x8
    0x20cb61d: lea    r14,[rsp+0x8]
    0x20cb622: xor    esi,esi
    0x20cb624: mov    rdi,r14
    0x20cb627: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20cb62c: mov    rdi,rbx
    0x20cb62f: mov    rsi,r14
    0x20cb632: call   1e6bce0 <FixedPointT<8u>::operator>(FixedPointT<8u> const&) const@plt>
    0x20cb637: test   al,al
    0x20cb639: je     20cb73a
    0x20cb63f: lea    rdi,[rsp+0x8]
    0x20cb644: xor    esi,esi
    0x20cb646: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20cb64b: mov    rdi,QWORD PTR [r12+0x70]
    0x20cb650: test   rdi,rdi
    0x20cb653: je     20cb6c6
    0x20cb655: call   1e894b0 <GameCore::City::Instance::GetBuildQueue() const@plt>
    0x20cb65a: mov    edx,0x1
    0x20cb65f: xor    ecx,ecx
    0x20cb661: xor    r8d,r8d
    0x20cb664: mov    rdi,rax
    0x20cb667: mov    esi,DWORD PTR [rsp+0x14]
    0x20cb66b: call   1f89ef0 <GameCore::City::BuildQueue::CanAdvance(GameCore::ProjectTypes, bool, Data::TypedVariantMap*, bool) const@plt>
    0x20cb670: test   al,al
    0x20cb672: je     20cb6c6
    0x20cb674: mov    rsi,QWORD PTR [r12+0x70]
    0x20cb679: mov    r14,QWORD PTR [rip+0x1a411d8]        # 3b0c858 <GameCore::YIELD_PRODUCTION-0xfb0a8>
    0x20cb680: mov    edx,DWORD PTR [r14]
    0x20cb683: lea    r15,[rsp+0x90]
    0x20cb68b: mov    rdi,r15
    0x20cb68e: call   1f88e80 <GameCore::City::Instance::GetYield(GameCore::YieldTypes) const@plt>
    0x20cb693: lea    rsi,[rsp+0x8]
    0x20cb698: mov    rdi,r15
    0x20cb69b: call   1e6bce0 <FixedPointT<8u>::operator>(FixedPointT<8u> const&) const@plt>
    0x20cb6a0: test   al,al
    0x20cb6a2: je     20cb6c6
    0x20cb6a4: mov    rsi,QWORD PTR [r12+0x70]
    0x20cb6a9: mov    edx,DWORD PTR [r14]
    0x20cb6ac: lea    r14,[rsp+0x18]
    0x20cb6b1: mov    rdi,r14
    0x20cb6b4: call   1f88e80 <GameCore::City::Instance::GetYield(GameCore::YieldTypes) const@plt>
    0x20cb6b9: lea    rdi,[rsp+0x8]
    0x20cb6be: mov    rsi,r14
    0x20cb6c1: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x20cb6c6: lea    r15,[rsp+0x80]
    0x20cb6ce: lea    rsi,[rsp+0x8]
    0x20cb6d3: mov    rdi,r15
    0x20cb6d6: mov    rdx,rbx
    0x20cb6d9: call   1e67fc0 <FixedPointT<8u>::operator*(FixedPointT<8u> const&) const@plt>
    0x20cb6de: mov    rax,QWORD PTR [rip+0x1a41173]        # 3b0c858 <GameCore::YIELD_PRODUCTION-0xfb0a8>
    0x20cb6e5: mov    edx,DWORD PTR [rax]
    0x20cb6e7: mov    rcx,QWORD PTR [r12+0x80]
    0x20cb6ef: lea    r14,[rsp+0x88]
    0x20cb6f7: mov    rdi,r14
    0x20cb6fa: mov    rsi,r15
    0x20cb6fd: call   1e09920 <GameCore::AI::ValueManager::NormalizeYields(FixedPointT<8u>, GameCore::YieldTypes, GameCore::Player::Instance const*)@plt>
    0x20cb702: movss  xmm0,DWORD PTR [r12+0xbc]
    0x20cb70c: lea    r15,[rsp+0x78]
    0x20cb711: mov    rdi,r15
    0x20cb714: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x20cb719: mov    ecx,DWORD PTR [r12+0xb4]
    0x20cb721: mov    r8d,DWORD PTR [r12+0xb8]
    0x20cb729: lea    rbx,[rsp+0x18]
    0x20cb72e: jmp    20cb958
    0x20cb733: xor    eax,eax
    0x20cb735: jmp    20cb978
    0x20cb73a: mov    QWORD PTR [rsp+0x28],rbx
    0x20cb73f: lea    rdi,[rsp+0x10]
    0x20cb744: xor    esi,esi
    0x20cb746: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20cb74b: mov    rdi,QWORD PTR [r12+0x80]
    0x20cb753: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x20cb758: mov    rdi,rax
    0x20cb75b: call   1eed140 <GameCore::Player::Cities::GetCount() const@plt>
    0x20cb760: mov    DWORD PTR [rsp+0x24],eax
    0x20cb764: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x20cb769: mov    rdi,rax
    0x20cb76c: call   1ee92e0 <GameCore::Player::Manager::GetAliveMajors() const@plt>
    0x20cb771: mov    r14,rax
    0x20cb774: mov    rdi,r14
    0x20cb777: call   1e21510 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::begin() const@plt>
    0x20cb77c: mov    rbp,rax
    0x20cb77f: mov    rdi,r14
    0x20cb782: call   1e08e80 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::end() const@plt>
    0x20cb787: mov    QWORD PTR [rsp+0x38],rax
    0x20cb78c: cmp    rbp,rax
    0x20cb78f: mov    r14d,DWORD PTR [rsp+0x14]
    0x20cb794: je     20cb8bb
    0x20cb79a: lea    r15,[rsp+0x8]
    0x20cb79f: lea    rbx,[rsp+0x18]
    0x20cb7a4: mov    QWORD PTR [rsp+0x30],r12
    0x20cb7a9: nop    DWORD PTR [rax+0x0]
    0x20cb7b0: mov    rdi,QWORD PTR [rbp+0x0]
    0x20cb7b4: cmp    rdi,QWORD PTR [r12+0x80]
    0x20cb7bc: je     20cb8ac
    0x20cb7c2: mov    QWORD PTR [rsp+0x40],rbp
    0x20cb7c7: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x20cb7cc: mov    rbp,rax
    0x20cb7cf: mov    rdi,rbp
    0x20cb7d2: call   1f00c70 <GameCore::Player::Cities::begin() const@plt>
    0x20cb7d7: mov    QWORD PTR [rsp+0x8],rax
    0x20cb7dc: mov    rdi,rbp
    0x20cb7df: call   1f27f60 <GameCore::Player::Cities::end() const@plt>
    0x20cb7e4: mov    QWORD PTR [rsp+0x18],rax
    0x20cb7e9: mov    rdi,r15
    0x20cb7ec: mov    rsi,rbx
    0x20cb7ef: call   1e9e500 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x20cb7f4: test   al,al
    0x20cb7f6: mov    r12,QWORD PTR [rip+0x1a4105b]        # 3b0c858 <GameCore::YIELD_PRODUCTION-0xfb0a8>
    0x20cb7fd: je     20cb8a2
    0x20cb803: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x20cb810: mov    rdi,r15
    0x20cb813: call   1e8c370 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator*() const@plt>
    0x20cb818: mov    r13,rax
    0x20cb81b: mov    rdi,r13
    0x20cb81e: call   1e894b0 <GameCore::City::Instance::GetBuildQueue() const@plt>
    0x20cb823: mov    edx,0x1
    0x20cb828: xor    ecx,ecx
    0x20cb82a: xor    r8d,r8d
    0x20cb82d: mov    rdi,rax
    0x20cb830: mov    esi,r14d
    0x20cb833: call   1f89ef0 <GameCore::City::BuildQueue::CanAdvance(GameCore::ProjectTypes, bool, Data::TypedVariantMap*, bool) const@plt>
    0x20cb838: test   al,al
    0x20cb83a: je     20cb887
    0x20cb83c: mov    edx,DWORD PTR [r12]
    0x20cb840: lea    r14,[rsp+0x70]
    0x20cb845: mov    rdi,r14
    0x20cb848: mov    rsi,r13
    0x20cb84b: call   1f88e80 <GameCore::City::Instance::GetYield(GameCore::YieldTypes) const@plt>
    0x20cb850: mov    rdi,r14
    0x20cb853: mov    r14d,DWORD PTR [rsp+0x14]
    0x20cb858: lea    rsi,[rsp+0x10]
    0x20cb85d: call   1e6bce0 <FixedPointT<8u>::operator>(FixedPointT<8u> const&) const@plt>
    0x20cb862: test   al,al
    0x20cb864: je     20cb887
    0x20cb866: mov    edx,DWORD PTR [r12]
    0x20cb86a: lea    rbp,[rsp+0x68]
    0x20cb86f: mov    rdi,rbp
    0x20cb872: mov    rsi,r13
    0x20cb875: call   1f88e80 <GameCore::City::Instance::GetYield(GameCore::YieldTypes) const@plt>
    0x20cb87a: lea    rdi,[rsp+0x10]
    0x20cb87f: mov    rsi,rbp
    0x20cb882: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x20cb887: mov    rdi,r15
    0x20cb88a: call   1f360a0 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator++()@plt>
    0x20cb88f: mov    rdi,r15
    0x20cb892: mov    rsi,rbx
    0x20cb895: call   1e9e500 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x20cb89a: test   al,al
    0x20cb89c: jne    20cb810
    0x20cb8a2: mov    r12,QWORD PTR [rsp+0x30]
    0x20cb8a7: mov    rbp,QWORD PTR [rsp+0x40]
    0x20cb8ac: add    rbp,0x8
    0x20cb8b0: cmp    rbp,QWORD PTR [rsp+0x38]
    0x20cb8b5: jne    20cb7b0
    0x20cb8bb: mov    eax,DWORD PTR [rsp+0x24]
    0x20cb8bf: test   eax,eax
    0x20cb8c1: mov    esi,0x1
    0x20cb8c6: cmovne esi,eax
    0x20cb8c9: lea    rbx,[rsp+0x8]
    0x20cb8ce: mov    rdi,rbx
    0x20cb8d1: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20cb8d6: lea    r14,[rsp+0x10]
    0x20cb8db: mov    rdi,r14
    0x20cb8de: mov    rsi,rbx
    0x20cb8e1: call   1eeff40 <FixedPointT<8u>::operator/=(FixedPointT<8u> const&)@plt>
    0x20cb8e6: lea    rbx,[rsp+0x50]
    0x20cb8eb: mov    rdi,rbx
    0x20cb8ee: mov    rsi,r14
    0x20cb8f1: call   1e27920 <FixedPointT<8u>::operator-() const@plt>
    0x20cb8f6: lea    r15,[rsp+0x58]
    0x20cb8fb: mov    rdi,r15
    0x20cb8fe: mov    rsi,rbx
    0x20cb901: mov    rdx,QWORD PTR [rsp+0x28]
    0x20cb906: call   1e67fc0 <FixedPointT<8u>::operator*(FixedPointT<8u> const&) const@plt>
    0x20cb90b: mov    rax,QWORD PTR [rip+0x1a40f46]        # 3b0c858 <GameCore::YIELD_PRODUCTION-0xfb0a8>
    0x20cb912: mov    edx,DWORD PTR [rax]
    0x20cb914: mov    rcx,QWORD PTR [r12+0x80]
    0x20cb91c: lea    r14,[rsp+0x60]
    0x20cb921: mov    rdi,r14
    0x20cb924: mov    rsi,r15
    0x20cb927: call   1e09920 <GameCore::AI::ValueManager::NormalizeYields(FixedPointT<8u>, GameCore::YieldTypes, GameCore::Player::Instance const*)@plt>
    0x20cb92c: movss  xmm0,DWORD PTR [r12+0xbc]
    0x20cb936: lea    r15,[rsp+0x48]
    0x20cb93b: mov    rdi,r15
    0x20cb93e: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x20cb943: mov    ecx,DWORD PTR [r12+0xb4]
    0x20cb94b: mov    r8d,DWORD PTR [r12+0xb8]
    0x20cb953: lea    rbx,[rsp+0x8]
    0x20cb958: mov    rdi,rbx
    0x20cb95b: mov    rsi,r14
    0x20cb95e: mov    rdx,r15
    0x20cb961: call   1ea41f0 <GameCore::AI::ValueManager::DiscountTimedIncomeStream(FixedPointT<8u>, FixedPointT<8u>, int, int)@plt>
    0x20cb966: mov    rdi,rbx
    0x20cb969: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x20cb96e: add    DWORD PTR [r12+0xc0],eax
    0x20cb976: mov    al,0x1
    0x20cb978: add    rsp,0x98
    0x20cb97f: pop    rbx
    0x20cb980: pop    r12
    0x20cb982: pop    r13
    0x20cb984: pop    r14
    0x20cb986: pop    r15
    0x20cb988: pop    rbp
    0x20cb989: ret
    */
    throw "TODO: reconstruct 0x20cb5d0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::AdjustProjectProductionEffect::ProjectProductionData
// XP2 pending 0x20decb0
GameCore::AI::AdjustProjectProductionEffect::ProjectProductionData::ProjectProductionData() {
    /* XP2 assembly
    0x20decb0: push   rbx
    0x20decb1: mov    rbx,rdi
    0x20decb4: call   1e100b0 <GameCore::AI::GameEffectAnalysis::AnalysisData::AnalysisData()@plt>
    0x20decb9: mov    rax,QWORD PTR [rip+0x1a423b8]        # 3b21078 <vtable for GameCore::AI::AdjustProjectProductionEffect::ProjectProductionData+0x10eab0>
    0x20decc0: add    rax,0x10
    0x20decc4: mov    QWORD PTR [rbx],rax
    0x20decc7: add    rbx,0x8
    0x20deccb: mov    rdi,rbx
    0x20decce: pop    rbx
    0x20deccf: jmp    1e4f8f0 <FixedPointT<8u>::FixedPointT()@plt>
    */
    throw "TODO: reconstruct 0x20decb0";
}
// XP2 pending 0x20e1850
GameCore::AI::AdjustProjectProductionEffect::ProjectProductionData::~ProjectProductionData() {
    /* XP2 assembly
    0x20e1850: push   rbx
    0x20e1851: mov    rbx,rdi
    0x20e1854: call   1e40870 <GameCore::AI::GameEffectAnalysis::AnalysisData::~AnalysisData()@plt>
    0x20e1859: mov    rdi,rbx
    0x20e185c: pop    rbx
    0x20e185d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x20e1850";
}
#endif // XP2 scaffold
