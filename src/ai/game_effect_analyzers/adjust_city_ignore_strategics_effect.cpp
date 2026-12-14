
#if 0 // XP2 scaffold
// GameCore::AI::AdjustCityIgnoreStrategicsEffect
// XP2 pending 0x20c1300
GameCore::AI::GameEffectAnalysis::AnalysisData * GameCore::AI::AdjustCityIgnoreStrategicsEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    /* XP2 assembly
    0x20c1300: push   rbp
    0x20c1301: push   rbx
    0x20c1302: sub    rsp,0x48
    0x20c1306: xorps  xmm0,xmm0
    0x20c1309: movaps XMMWORD PTR [rsp],xmm0
    0x20c130d: lea    rdi,[rsp+0x28]
    0x20c1312: mov    rdx,rsp
    0x20c1315: call   1f46870 <GameEffects::ArgumentProcessor::ArgumentProcessor(std::__1::vector<GameEffects::ArgumentDefinition, GameEffects::Memory::Allocator<GameEffects::ArgumentDefinition> > const&, std::__1::shared_ptr<GameEffects::IModifierObject> const&)@plt>
    0x20c131a: mov    rdi,rsp
    0x20c131d: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20c1322: lea    rsi,[rip+0xd49b2d]        # 2e0ae56 <typeinfo name for GameCore::AI::GameCollectionAnalysis+0xb6>
    0x20c1329: lea    rdi,[rsp+0x18]
    0x20c132e: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x20c1333: mov    rsi,QWORD PTR [rsp+0x18]
    0x20c1338: mov    rdx,QWORD PTR [rsp+0x20]
    0x20c133d: lea    rdi,[rsp+0x28]
    0x20c1342: xor    ecx,ecx
    0x20c1344: call   1f73f40 <GameEffects::ArgumentProcessor::GetBooleanValue(eastl::basic_string_view<char>, bool) const@plt>
    0x20c1349: mov    ebp,eax
    0x20c134b: test   bpl,bpl
    0x20c134e: je     20c1387
    0x20c1350: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x20c1355: lea    rdx,[rip+0xd49a8c]        # 2e0ade8 <typeinfo name for GameCore::AI::GameCollectionAnalysis+0x48>
    0x20c135c: mov    edi,0x10
    0x20c1361: mov    ecx,0x5a1
    0x20c1366: mov    r8d,0x33
    0x20c136c: xor    r9d,r9d
    0x20c136f: mov    esi,eax
    0x20c1371: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x20c1376: mov    rbx,rax
    0x20c1379: mov    rdi,rbx
    0x20c137c: call   1e61300 <GameCore::AI::AdjustCityIgnoreStrategicsEffect::IgnoreData::IgnoreData()@plt>
    0x20c1381: mov    BYTE PTR [rbx+0x8],bpl
    0x20c1385: jmp    20c1389
    0x20c1387: xor    ebx,ebx
    0x20c1389: lea    rdi,[rsp+0x28]
    0x20c138e: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20c1393: mov    rax,rbx
    0x20c1396: add    rsp,0x48
    0x20c139a: pop    rbx
    0x20c139b: pop    rbp
    0x20c139c: ret
    0x20c139d: mov    rbx,rax
    0x20c13a0: mov    rdi,rsp
    0x20c13a3: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20c13a8: mov    rdi,rbx
    0x20c13ab: call   1f76d40 <_Unwind_Resume@plt>
    0x20c13b0: mov    rbx,rax
    0x20c13b3: lea    rdi,[rsp+0x28]
    0x20c13b8: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20c13bd: mov    rdi,rbx
    0x20c13c0: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x20c1300";
}
// XP2 pending 0x20c13d0
bool GameCore::AI::AdjustCityIgnoreStrategicsEffect::Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const {
    /* XP2 assembly
    0x20c13d0: push   rbp
    0x20c13d1: push   r15
    0x20c13d3: push   r14
    0x20c13d5: push   r13
    0x20c13d7: push   r12
    0x20c13d9: push   rbx
    0x20c13da: sub    rsp,0x48
    0x20c13de: mov    r15,rsi
    0x20c13e1: test   rdx,rdx
    0x20c13e4: je     20c1573
    0x20c13ea: mov    al,0x1
    0x20c13ec: cmp    QWORD PTR [r15+0x70],0x0
    0x20c13f1: je     20c1575
    0x20c13f7: cmp    QWORD PTR [r15+0x80],0x0
    0x20c13ff: je     20c1575
    0x20c1405: call   1e4bf70 <GameCore::Definitions::GetResourceDefinitions()@plt>
    0x20c140a: mov    r14,rax
    0x20c140d: mov    rdi,r14
    0x20c1410: call   1e03ba0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>::begin() const@plt>
    0x20c1415: mov    rbp,rax
    0x20c1418: mov    rdi,r14
    0x20c141b: call   1e2dd70 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>::end() const@plt>
    0x20c1420: mov    r12,rax
    0x20c1423: cmp    rbp,r12
    0x20c1426: je     20c156f
    0x20c142c: nop    DWORD PTR [rax+0x0]
    0x20c1430: mov    rdi,QWORD PTR [rbp+0x0]
    0x20c1434: call   1f90ed0 <GameCore::Definition::Resource::GetCollectionIndex() const@plt>
    0x20c1439: mov    edi,eax
    0x20c143b: call   1e2c590 <GameCore::Definition::Utility::IsResourceStrategic(GameCore::ResourceTypes)@plt>
    0x20c1440: test   al,al
    0x20c1442: je     20c1562
    0x20c1448: mov    rax,QWORD PTR [r15+0x80]
    0x20c144f: mov    QWORD PTR [rsp+0x10],rax
    0x20c1454: mov    rdi,QWORD PTR [rbp+0x0]
    0x20c1458: call   1f90ed0 <GameCore::Definition::Resource::GetCollectionIndex() const@plt>
    0x20c145d: mov    r13d,eax
    0x20c1460: movss  xmm0,DWORD PTR [r15+0xbc]
    0x20c1469: lea    rbx,[rsp+0x40]
    0x20c146e: mov    rdi,rbx
    0x20c1471: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x20c1476: mov    r9d,DWORD PTR [r15+0xb4]
    0x20c147d: mov    eax,DWORD PTR [r15+0xb8]
    0x20c1484: mov    DWORD PTR [rsp],eax
    0x20c1487: mov    ecx,0x1
    0x20c148c: mov    r14,r15
    0x20c148f: lea    r15,[rsp+0x38]
    0x20c1494: mov    rdi,r15
    0x20c1497: mov    rsi,QWORD PTR [rsp+0x10]
    0x20c149c: mov    edx,r13d
    0x20c149f: mov    r8,rbx
    0x20c14a2: call   1ea13b0 <GameCore::AI::ValueManager::GainResourceValue(GameCore::Player::Instance const&, GameCore::ResourceTypes, int, FixedPointT<8u>, int, int)@plt>
    0x20c14a7: xor    esi,esi
    0x20c14a9: lea    rbx,[rsp+0x8]
    0x20c14ae: mov    rdi,rbx
    0x20c14b1: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20c14b6: mov    rdi,r15
    0x20c14b9: mov    r15,r14
    0x20c14bc: mov    rsi,rbx
    0x20c14bf: call   1e6bce0 <FixedPointT<8u>::operator>(FixedPointT<8u> const&) const@plt>
    0x20c14c4: test   al,al
    0x20c14c6: je     20c1562
    0x20c14cc: mov    rdi,QWORD PTR [r15+0x70]
    0x20c14d0: call   1fb6920 <GameCore::City::Instance::GetCityBuildAI() const@plt>
    0x20c14d5: mov    rcx,QWORD PTR [rip+0x1a4b37c]        # 3b0c858 <GameCore::YIELD_PRODUCTION-0xfb0a8>
    0x20c14dc: mov    r14,rcx
    0x20c14df: mov    edx,DWORD PTR [r14]
    0x20c14e2: lea    rbx,[rsp+0x8]
    0x20c14e7: mov    rdi,rbx
    0x20c14ea: mov    rsi,rax
    0x20c14ed: call   1e00840 <GameCore::AI::CityBuild::GetCityYield(GameCore::YieldTypes) const@plt>
    0x20c14f2: lea    r13,[rsp+0x20]
    0x20c14f7: mov    rdi,r13
    0x20c14fa: mov    rsi,rbx
    0x20c14fd: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x20c1502: mov    edx,DWORD PTR [r14]
    0x20c1505: mov    rcx,QWORD PTR [r15+0x80]
    0x20c150c: lea    r14,[rsp+0x28]
    0x20c1511: mov    rdi,r14
    0x20c1514: mov    rsi,r13
    0x20c1517: call   1e09920 <GameCore::AI::ValueManager::NormalizeYields(FixedPointT<8u>, GameCore::YieldTypes, GameCore::Player::Instance const*)@plt>
    0x20c151c: movss  xmm0,DWORD PTR [r15+0xbc]
    0x20c1525: lea    r13,[rsp+0x18]
    0x20c152a: mov    rdi,r13
    0x20c152d: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x20c1532: mov    ecx,DWORD PTR [r15+0xb4]
    0x20c1539: mov    r8d,DWORD PTR [r15+0xb8]
    0x20c1540: lea    rbx,[rsp+0x30]
    0x20c1545: mov    rdi,rbx
    0x20c1548: mov    rsi,r14
    0x20c154b: mov    rdx,r13
    0x20c154e: call   1ea41f0 <GameCore::AI::ValueManager::DiscountTimedIncomeStream(FixedPointT<8u>, FixedPointT<8u>, int, int)@plt>
    0x20c1553: mov    rdi,rbx
    0x20c1556: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x20c155b: add    DWORD PTR [r15+0xc0],eax
    0x20c1562: add    rbp,0x8
    0x20c1566: cmp    r12,rbp
    0x20c1569: jne    20c1430
    0x20c156f: mov    al,0x1
    0x20c1571: jmp    20c1575
    0x20c1573: xor    eax,eax
    0x20c1575: add    rsp,0x48
    0x20c1579: pop    rbx
    0x20c157a: pop    r12
    0x20c157c: pop    r13
    0x20c157e: pop    r14
    0x20c1580: pop    r15
    0x20c1582: pop    rbp
    0x20c1583: ret
    */
    throw "TODO: reconstruct 0x20c13d0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::AdjustCityIgnoreStrategicsEffect::IgnoreData
// XP2 pending 0x20ddd40
GameCore::AI::AdjustCityIgnoreStrategicsEffect::IgnoreData::IgnoreData() {
    /* XP2 assembly
    0x20ddd40: push   rbx
    0x20ddd41: mov    rbx,rdi
    0x20ddd44: call   1e100b0 <GameCore::AI::GameEffectAnalysis::AnalysisData::AnalysisData()@plt>
    0x20ddd49: mov    rax,QWORD PTR [rip+0x1a39580]        # 3b172d0 <vtable for GameCore::AI::AdjustCityIgnoreStrategicsEffect::IgnoreData+0x105d48>
    0x20ddd50: add    rax,0x10
    0x20ddd54: mov    QWORD PTR [rbx],rax
    0x20ddd57: pop    rbx
    0x20ddd58: ret
    */
    throw "TODO: reconstruct 0x20ddd40";
}
// XP2 pending 0x20e0ff0
GameCore::AI::AdjustCityIgnoreStrategicsEffect::IgnoreData::~IgnoreData() {
    /* XP2 assembly
    0x20e0ff0: push   rbx
    0x20e0ff1: mov    rbx,rdi
    0x20e0ff4: call   1e40870 <GameCore::AI::GameEffectAnalysis::AnalysisData::~AnalysisData()@plt>
    0x20e0ff9: mov    rdi,rbx
    0x20e0ffc: pop    rbx
    0x20e0ffd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x20e0ff0";
}
#endif // XP2 scaffold
