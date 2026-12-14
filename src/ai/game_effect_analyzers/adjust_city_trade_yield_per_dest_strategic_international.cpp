
#if 0 // XP2 scaffold
// GameCore::AI::AdjustCityTradeYieldPerDestStrategicInternational
// XP2 pending 0x20d83d0
GameCore::AI::GameEffectAnalysis::AnalysisData * GameCore::AI::AdjustCityTradeYieldPerDestStrategicInternational::InitializeData(const GameEffects::ArgumentList & arguments) const {
    /* XP2 assembly
    0x20d83d0: push   rbp
    0x20d83d1: push   r14
    0x20d83d3: push   rbx
    0x20d83d4: sub    rsp,0x60
    0x20d83d8: xorps  xmm0,xmm0
    0x20d83db: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x20d83e0: lea    rdi,[rsp+0x40]
    0x20d83e5: lea    rdx,[rsp+0x10]
    0x20d83ea: call   1f46870 <GameEffects::ArgumentProcessor::ArgumentProcessor(std::__1::vector<GameEffects::ArgumentDefinition, GameEffects::Memory::Allocator<GameEffects::ArgumentDefinition> > const&, std::__1::shared_ptr<GameEffects::IModifierObject> const&)@plt>
    0x20d83ef: lea    rdi,[rsp+0x10]
    0x20d83f4: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20d83f9: lea    rsi,[rip+0xdc07b6]        # 2e98bb6 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3486>
    0x20d8400: lea    rdi,[rsp+0x30]
    0x20d8405: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x20d840a: lea    rdi,[rsp+0x8]
    0x20d840f: xor    esi,esi
    0x20d8411: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20d8416: mov    rdx,QWORD PTR [rsp+0x30]
    0x20d841b: mov    rcx,QWORD PTR [rsp+0x38]
    0x20d8420: lea    rdi,[rsp+0x10]
    0x20d8425: lea    rsi,[rsp+0x40]
    0x20d842a: lea    r8,[rsp+0x8]
    0x20d842f: call   1ebcf80 <GameEffects::ArgumentProcessor::GetNumericValue(eastl::basic_string_view<char>, FixedPointT<8u> const&) const@plt>
    0x20d8434: lea    rdi,[rsp+0x10]
    0x20d8439: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x20d843e: mov    r14d,eax
    0x20d8441: lea    rsi,[rip+0xdbeccc]        # 2e97114 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x19e4>
    0x20d8448: lea    rdi,[rsp+0x20]
    0x20d844d: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x20d8452: call   1f5ee30 <GameCore::Definitions::GetYieldDefinitions()@plt>
    0x20d8457: mov    rsi,QWORD PTR [rsp+0x20]
    0x20d845c: mov    rdx,QWORD PTR [rsp+0x28]
    0x20d8461: lea    rdi,[rsp+0x40]
    0x20d8466: mov    r8d,0xffffffff
    0x20d846c: mov    rcx,rax
    0x20d846f: call   1f04d70 <unsigned int GameEffects::ArgumentProcessor::GetDefinitionIndex<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> >(eastl::basic_string_view<char>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> const&, unsigned int) const@plt>
    0x20d8474: mov    ebp,eax
    0x20d8476: xor    ebx,ebx
    0x20d8478: test   r14d,r14d
    0x20d847b: je     20d84ba
    0x20d847d: cmp    ebp,0xffffffff
    0x20d8480: je     20d84ba
    0x20d8482: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x20d8487: lea    rdx,[rip+0xd3295a]        # 2e0ade8 <typeinfo name for GameCore::AI::GameCollectionAnalysis+0x48>
    0x20d848e: mov    edi,0x10
    0x20d8493: mov    ecx,0x1e4d
    0x20d8498: mov    r8d,0x33
    0x20d849e: xor    r9d,r9d
    0x20d84a1: mov    esi,eax
    0x20d84a3: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x20d84a8: mov    rbx,rax
    0x20d84ab: mov    rdi,rbx
    0x20d84ae: call   1e8d2c0 <GameCore::AI::AdjustCityTradeYieldPerDestStrategicInternational::CityTradeYieldChangeData::CityTradeYieldChangeData()@plt>
    0x20d84b3: mov    DWORD PTR [rbx+0xc],r14d
    0x20d84b7: mov    DWORD PTR [rbx+0x8],ebp
    0x20d84ba: lea    rdi,[rsp+0x40]
    0x20d84bf: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20d84c4: mov    rax,rbx
    0x20d84c7: add    rsp,0x60
    0x20d84cb: pop    rbx
    0x20d84cc: pop    r14
    0x20d84ce: pop    rbp
    0x20d84cf: ret
    0x20d84d0: jmp    20d84e9
    0x20d84d2: mov    rbx,rax
    0x20d84d5: lea    rdi,[rsp+0x10]
    0x20d84da: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20d84df: mov    rdi,rbx
    0x20d84e2: call   1f76d40 <_Unwind_Resume@plt>
    0x20d84e7: jmp    20d84e9
    0x20d84e9: mov    rbx,rax
    0x20d84ec: lea    rdi,[rsp+0x40]
    0x20d84f1: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20d84f6: mov    rdi,rbx
    0x20d84f9: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x20d83d0";
}
// XP2 pending 0x20d8500
bool GameCore::AI::AdjustCityTradeYieldPerDestStrategicInternational::Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const {
    /* XP2 assembly
    0x20d8500: push   r15
    0x20d8502: push   r14
    0x20d8504: push   rbx
    0x20d8505: sub    rsp,0x280
    0x20d850c: mov    rbx,rsi
    0x20d850f: test   rdx,rdx
    0x20d8512: je     20d857c
    0x20d8514: mov    QWORD PTR [rsp+0x8],rdx
    0x20d8519: mov    rdi,QWORD PTR [rbx+0x70]
    0x20d851d: test   rdi,rdi
    0x20d8520: je     20d8578
    0x20d8522: mov    eax,DWORD PTR [rbx+0x64]
    0x20d8525: cmp    eax,0xffffffff
    0x20d8528: je     20d852f
    0x20d852a: cmp    eax,DWORD PTR [rdx+0x8]
    0x20d852d: jne    20d8578
    0x20d852f: call   1f19420 <GameCore::City::Instance::GetTrade() const@plt>
    0x20d8534: lea    r14,[rsp+0x48]
    0x20d8539: mov    rdi,r14
    0x20d853c: mov    rsi,rax
    0x20d853f: call   1f98580 <GameCore::City::Trade::Trade(GameCore::City::Trade const&)@plt>
    0x20d8544: lea    r15,[rsp+0x10]
    0x20d8549: lea    rsi,[rsp+0x8]
    0x20d854e: mov    rdi,r15
    0x20d8551: mov    rdx,rbx
    0x20d8554: call   20d85b0 <std::__1::function<void (GameCore::Trade::Route const&)>::function<GameCore::AI::AdjustCityTradeYieldPerDestStrategicInternational::Analyze(GameCore::AI::GameModifierAnalysis&, GameCore::AI::GameEffectAnalysis::AnalysisData const*, Types::Vector<GameCore::AI::AiMapChange, Types::LinearAlloc::Default<1u, 0u> >&) const::$_7, void>(GameCore::AI::AdjustCityTradeYieldPerDestStrategicInternational::Analyze(GameCore::AI::GameModifierAnalysis&, GameCore::AI::GameEffectAnalysis::AnalysisData const*, Types::Vector<GameCore::AI::AiMapChange, Types::LinearAlloc::Default<1u, 0u> >&) const::$_7)>
    0x20d8559: mov    rdi,r14
    0x20d855c: mov    rsi,r15
    0x20d855f: call   1f04520 <GameCore::City::Trade::IterateOutgoingRoutes(std::__1::function<void (GameCore::Trade::Route const&)> const&) const@plt>
    0x20d8564: lea    rdi,[rsp+0x10]
    0x20d8569: call   1ecd360 <std::__1::function<void (GameCore::Trade::Route const&)>::~function()@plt>
    0x20d856e: lea    rdi,[rsp+0x48]
    0x20d8573: call   1e18040 <GameCore::City::Trade::~Trade()@plt>
    0x20d8578: mov    al,0x1
    0x20d857a: jmp    20d857e
    0x20d857c: xor    eax,eax
    0x20d857e: add    rsp,0x280
    0x20d8585: pop    rbx
    0x20d8586: pop    r14
    0x20d8588: pop    r15
    0x20d858a: ret
    0x20d858b: mov    rbx,rax
    0x20d858e: lea    rdi,[rsp+0x10]
    0x20d8593: call   1ecd360 <std::__1::function<void (GameCore::Trade::Route const&)>::~function()@plt>
    0x20d8598: lea    rdi,[rsp+0x48]
    0x20d859d: call   1e18040 <GameCore::City::Trade::~Trade()@plt>
    0x20d85a2: mov    rdi,rbx
    0x20d85a5: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x20d8500";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::AdjustCityTradeYieldPerDestStrategicInternational::CityTradeYieldChangeData
// XP2 pending 0x20e0610
GameCore::AI::AdjustCityTradeYieldPerDestStrategicInternational::CityTradeYieldChangeData::CityTradeYieldChangeData() {
    /* XP2 assembly
    0x20e0610: push   rbx
    0x20e0611: mov    rbx,rdi
    0x20e0614: call   1e100b0 <GameCore::AI::GameEffectAnalysis::AnalysisData::AnalysisData()@plt>
    0x20e0619: mov    rax,QWORD PTR [rip+0x1a2d1a0]        # 3b0d7c0 <vtable for GameCore::AI::AdjustCityTradeYieldPerDestStrategicInternational::CityTradeYieldChangeData+0xf9e78>
    0x20e0620: add    rax,0x10
    0x20e0624: mov    QWORD PTR [rbx],rax
    0x20e0627: pop    rbx
    0x20e0628: ret
    */
    throw "TODO: reconstruct 0x20e0610";
}
// XP2 pending 0x20e2830
GameCore::AI::AdjustCityTradeYieldPerDestStrategicInternational::CityTradeYieldChangeData::~CityTradeYieldChangeData() {
    /* XP2 assembly
    0x20e2830: push   rbx
    0x20e2831: mov    rbx,rdi
    0x20e2834: call   1e40870 <GameCore::AI::GameEffectAnalysis::AnalysisData::~AnalysisData()@plt>
    0x20e2839: mov    rdi,rbx
    0x20e283c: pop    rbx
    0x20e283d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x20e2830";
}
#endif // XP2 scaffold
