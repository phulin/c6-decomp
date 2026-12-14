
#if 0 // XP2 scaffold
// GameCore::AI::AdjustPlotYieldEffect
// XP2 pending 0x20cb200
GameCore::AI::GameEffectAnalysis::AnalysisData * GameCore::AI::AdjustPlotYieldEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    /* XP2 assembly
    0x20cb200: push   rbp
    0x20cb201: push   r14
    0x20cb203: push   rbx
    0x20cb204: sub    rsp,0x60
    0x20cb208: xorps  xmm0,xmm0
    0x20cb20b: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x20cb210: lea    rdi,[rsp+0x40]
    0x20cb215: lea    rdx,[rsp+0x10]
    0x20cb21a: call   1f46870 <GameEffects::ArgumentProcessor::ArgumentProcessor(std::__1::vector<GameEffects::ArgumentDefinition, GameEffects::Memory::Allocator<GameEffects::ArgumentDefinition> > const&, std::__1::shared_ptr<GameEffects::IModifierObject> const&)@plt>
    0x20cb21f: lea    rdi,[rsp+0x10]
    0x20cb224: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20cb229: lea    rsi,[rip+0xdcd986]        # 2e98bb6 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3486>
    0x20cb230: lea    rdi,[rsp+0x30]
    0x20cb235: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x20cb23a: lea    rdi,[rsp+0x8]
    0x20cb23f: xor    esi,esi
    0x20cb241: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20cb246: mov    rdx,QWORD PTR [rsp+0x30]
    0x20cb24b: mov    rcx,QWORD PTR [rsp+0x38]
    0x20cb250: lea    rdi,[rsp+0x10]
    0x20cb255: lea    rsi,[rsp+0x40]
    0x20cb25a: lea    r8,[rsp+0x8]
    0x20cb25f: call   1ebcf80 <GameEffects::ArgumentProcessor::GetNumericValue(eastl::basic_string_view<char>, FixedPointT<8u> const&) const@plt>
    0x20cb264: lea    rdi,[rsp+0x10]
    0x20cb269: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x20cb26e: mov    r14d,eax
    0x20cb271: lea    rsi,[rip+0xdcbe9c]        # 2e97114 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x19e4>
    0x20cb278: lea    rdi,[rsp+0x20]
    0x20cb27d: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x20cb282: call   1f5ee30 <GameCore::Definitions::GetYieldDefinitions()@plt>
    0x20cb287: mov    rsi,QWORD PTR [rsp+0x20]
    0x20cb28c: mov    rdx,QWORD PTR [rsp+0x28]
    0x20cb291: lea    rdi,[rsp+0x40]
    0x20cb296: mov    r8d,0xffffffff
    0x20cb29c: mov    rcx,rax
    0x20cb29f: call   1f04d70 <unsigned int GameEffects::ArgumentProcessor::GetDefinitionIndex<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> >(eastl::basic_string_view<char>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> const&, unsigned int) const@plt>
    0x20cb2a4: mov    ebp,eax
    0x20cb2a6: xor    ebx,ebx
    0x20cb2a8: test   r14d,r14d
    0x20cb2ab: je     20cb2ea
    0x20cb2ad: cmp    ebp,0xffffffff
    0x20cb2b0: je     20cb2ea
    0x20cb2b2: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x20cb2b7: lea    rdx,[rip+0xd3fb2a]        # 2e0ade8 <typeinfo name for GameCore::AI::GameCollectionAnalysis+0x48>
    0x20cb2be: mov    edi,0x10
    0x20cb2c3: mov    ecx,0x106a
    0x20cb2c8: mov    r8d,0x33
    0x20cb2ce: xor    r9d,r9d
    0x20cb2d1: mov    esi,eax
    0x20cb2d3: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x20cb2d8: mov    rbx,rax
    0x20cb2db: mov    rdi,rbx
    0x20cb2de: call   1ebdf90 <GameCore::AI::AdjustPlotYieldEffect::AdjustYieldData::AdjustYieldData()@plt>
    0x20cb2e3: mov    DWORD PTR [rbx+0x8],r14d
    0x20cb2e7: mov    DWORD PTR [rbx+0xc],ebp
    0x20cb2ea: lea    rdi,[rsp+0x40]
    0x20cb2ef: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20cb2f4: mov    rax,rbx
    0x20cb2f7: add    rsp,0x60
    0x20cb2fb: pop    rbx
    0x20cb2fc: pop    r14
    0x20cb2fe: pop    rbp
    0x20cb2ff: ret
    0x20cb300: jmp    20cb319
    0x20cb302: mov    rbx,rax
    0x20cb305: lea    rdi,[rsp+0x10]
    0x20cb30a: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20cb30f: mov    rdi,rbx
    0x20cb312: call   1f76d40 <_Unwind_Resume@plt>
    0x20cb317: jmp    20cb319
    0x20cb319: mov    rbx,rax
    0x20cb31c: lea    rdi,[rsp+0x40]
    0x20cb321: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20cb326: mov    rdi,rbx
    0x20cb329: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x20cb200";
}
// XP2 pending 0x20cb330
bool GameCore::AI::AdjustPlotYieldEffect::Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const {
    /* XP2 assembly
    0x20cb330: push   rbp
    0x20cb331: push   r15
    0x20cb333: push   r14
    0x20cb335: push   r13
    0x20cb337: push   r12
    0x20cb339: push   rbx
    0x20cb33a: sub    rsp,0x48
    0x20cb33e: mov    rbp,rdx
    0x20cb341: mov    rbx,rsi
    0x20cb344: test   rbp,rbp
    0x20cb347: je     20cb444
    0x20cb34d: mov    rdi,QWORD PTR [rbx+0x88]
    0x20cb354: test   rdi,rdi
    0x20cb357: je     20cb444
    0x20cb35d: call   1fb9140 <GameCore::Map::Plot::Instance::IsImpassable() const@plt>
    0x20cb362: mov    r14b,0x1
    0x20cb365: test   al,al
    0x20cb367: jne    20cb447
    0x20cb36d: mov    esi,DWORD PTR [rbp+0x8]
    0x20cb370: lea    r15,[rsp+0x38]
    0x20cb375: mov    rdi,r15
    0x20cb378: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20cb37d: movss  xmm0,DWORD PTR [rbx+0xbc]
    0x20cb385: lea    r12,[rsp+0x30]
    0x20cb38a: mov    rdi,r12
    0x20cb38d: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x20cb392: mov    ecx,DWORD PTR [rbx+0xb8]
    0x20cb398: lea    rdi,[rsp+0x8]
    0x20cb39d: mov    rsi,r15
    0x20cb3a0: mov    rdx,r12
    0x20cb3a3: call   1f41710 <GameCore::AI::ValueManager::DiscountIncomeStream(FixedPointT<8u>, FixedPointT<8u>, int)@plt>
    0x20cb3a8: mov    esi,DWORD PTR [rbp+0x8]
    0x20cb3ab: lea    r15,[rsp+0x28]
    0x20cb3b0: mov    rdi,r15
    0x20cb3b3: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20cb3b8: movss  xmm0,DWORD PTR [rbx+0xbc]
    0x20cb3c0: lea    r12,[rsp+0x20]
    0x20cb3c5: mov    rdi,r12
    0x20cb3c8: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x20cb3cd: mov    ecx,DWORD PTR [rbx+0xb4]
    0x20cb3d3: mov    r13,rsp
    0x20cb3d6: mov    rdi,r13
    0x20cb3d9: mov    rsi,r15
    0x20cb3dc: mov    rdx,r12
    0x20cb3df: call   1f41710 <GameCore::AI::ValueManager::DiscountIncomeStream(FixedPointT<8u>, FixedPointT<8u>, int)@plt>
    0x20cb3e4: lea    r15,[rsp+0x40]
    0x20cb3e9: mov    rdi,r15
    0x20cb3ec: lea    rsi,[rsp+0x8]
    0x20cb3f1: mov    rdx,r13
    0x20cb3f4: call   1f0ac40 <FixedPointT<8u>::operator-(FixedPointT<8u> const&) const@plt>
    0x20cb3f9: lea    r12,[rsp+0x10]
    0x20cb3fe: movss  xmm0,DWORD PTR [rip+0xd30f4e]        # 2dfc354 <typeinfo name for GameCore::Message::Slot<GameCore::AI::CityManager, GameCore::AI::OffTurnProcessingStatus, std::__1::function<GameCore::AI::OffTurnProcessingStatus ()> >(GameCore::AI::CityManager*, GameCore::AI::OffTurnProcessingStatus (GameCore::AI::CityManager::*)(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>))::{lambda(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>)#1}+0xa4>
    0x20cb406: mov    rdi,r12
    0x20cb409: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x20cb40e: lea    r13,[rsp+0x18]
    0x20cb413: mov    rdi,r13
    0x20cb416: mov    rsi,r15
    0x20cb419: mov    rdx,r12
    0x20cb41c: call   1e67fc0 <FixedPointT<8u>::operator*(FixedPointT<8u> const&) const@plt>
    0x20cb421: mov    edx,DWORD PTR [rbp+0xc]
    0x20cb424: mov    rbp,rsp
    0x20cb427: xor    ecx,ecx
    0x20cb429: mov    rdi,rbp
    0x20cb42c: mov    rsi,r13
    0x20cb42f: call   1e09920 <GameCore::AI::ValueManager::NormalizeYields(FixedPointT<8u>, GameCore::YieldTypes, GameCore::Player::Instance const*)@plt>
    0x20cb434: mov    rdi,rbp
    0x20cb437: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x20cb43c: add    DWORD PTR [rbx+0xc0],eax
    0x20cb442: jmp    20cb447
    0x20cb444: xor    r14d,r14d
    0x20cb447: mov    eax,r14d
    0x20cb44a: add    rsp,0x48
    0x20cb44e: pop    rbx
    0x20cb44f: pop    r12
    0x20cb451: pop    r13
    0x20cb453: pop    r14
    0x20cb455: pop    r15
    0x20cb457: pop    rbp
    0x20cb458: ret
    */
    throw "TODO: reconstruct 0x20cb330";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::AdjustPlotYieldEffect::AdjustYieldData
// XP2 pending 0x20dec90
GameCore::AI::AdjustPlotYieldEffect::AdjustYieldData::AdjustYieldData() {
    /* XP2 assembly
    0x20dec90: push   rbx
    0x20dec91: mov    rbx,rdi
    0x20dec94: call   1e100b0 <GameCore::AI::GameEffectAnalysis::AnalysisData::AnalysisData()@plt>
    0x20dec99: mov    rax,QWORD PTR [rip+0x1a42b70]        # 3b21810 <vtable for GameCore::AI::AdjustPlotYieldEffect::AdjustYieldData+0x10f288>
    0x20deca0: add    rax,0x10
    0x20deca4: mov    QWORD PTR [rbx],rax
    0x20deca7: pop    rbx
    0x20deca8: ret
    */
    throw "TODO: reconstruct 0x20dec90";
}
// XP2 pending 0x20e1830
GameCore::AI::AdjustPlotYieldEffect::AdjustYieldData::~AdjustYieldData() {
    /* XP2 assembly
    0x20e1830: push   rbx
    0x20e1831: mov    rbx,rdi
    0x20e1834: call   1e40870 <GameCore::AI::GameEffectAnalysis::AnalysisData::~AnalysisData()@plt>
    0x20e1839: mov    rdi,rbx
    0x20e183c: pop    rbx
    0x20e183d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x20e1830";
}
#endif // XP2 scaffold
