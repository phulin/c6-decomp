
#if 0 // XP2 scaffold
// GameCore::AI::AdjustCityTradeYieldPerDestLuxuryInternational
// XP2 pending 0x20d81d0
GameCore::AI::GameEffectAnalysis::AnalysisData * GameCore::AI::AdjustCityTradeYieldPerDestLuxuryInternational::InitializeData(const GameEffects::ArgumentList & arguments) const {
    /* XP2 assembly
    0x20d81d0: push   rbp
    0x20d81d1: push   r14
    0x20d81d3: push   rbx
    0x20d81d4: sub    rsp,0x60
    0x20d81d8: xorps  xmm0,xmm0
    0x20d81db: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x20d81e0: lea    rdi,[rsp+0x40]
    0x20d81e5: lea    rdx,[rsp+0x10]
    0x20d81ea: call   1f46870 <GameEffects::ArgumentProcessor::ArgumentProcessor(std::__1::vector<GameEffects::ArgumentDefinition, GameEffects::Memory::Allocator<GameEffects::ArgumentDefinition> > const&, std::__1::shared_ptr<GameEffects::IModifierObject> const&)@plt>
    0x20d81ef: lea    rdi,[rsp+0x10]
    0x20d81f4: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20d81f9: lea    rsi,[rip+0xdc09b6]        # 2e98bb6 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3486>
    0x20d8200: lea    rdi,[rsp+0x30]
    0x20d8205: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x20d820a: lea    rdi,[rsp+0x8]
    0x20d820f: xor    esi,esi
    0x20d8211: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20d8216: mov    rdx,QWORD PTR [rsp+0x30]
    0x20d821b: mov    rcx,QWORD PTR [rsp+0x38]
    0x20d8220: lea    rdi,[rsp+0x10]
    0x20d8225: lea    rsi,[rsp+0x40]
    0x20d822a: lea    r8,[rsp+0x8]
    0x20d822f: call   1ebcf80 <GameEffects::ArgumentProcessor::GetNumericValue(eastl::basic_string_view<char>, FixedPointT<8u> const&) const@plt>
    0x20d8234: lea    rdi,[rsp+0x10]
    0x20d8239: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x20d823e: mov    r14d,eax
    0x20d8241: lea    rsi,[rip+0xdbeecc]        # 2e97114 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x19e4>
    0x20d8248: lea    rdi,[rsp+0x20]
    0x20d824d: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x20d8252: call   1f5ee30 <GameCore::Definitions::GetYieldDefinitions()@plt>
    0x20d8257: mov    rsi,QWORD PTR [rsp+0x20]
    0x20d825c: mov    rdx,QWORD PTR [rsp+0x28]
    0x20d8261: lea    rdi,[rsp+0x40]
    0x20d8266: mov    r8d,0xffffffff
    0x20d826c: mov    rcx,rax
    0x20d826f: call   1f04d70 <unsigned int GameEffects::ArgumentProcessor::GetDefinitionIndex<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> >(eastl::basic_string_view<char>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> const&, unsigned int) const@plt>
    0x20d8274: mov    ebp,eax
    0x20d8276: xor    ebx,ebx
    0x20d8278: test   r14d,r14d
    0x20d827b: je     20d82ba
    0x20d827d: cmp    ebp,0xffffffff
    0x20d8280: je     20d82ba
    0x20d8282: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x20d8287: lea    rdx,[rip+0xd32b5a]        # 2e0ade8 <typeinfo name for GameCore::AI::GameCollectionAnalysis+0x48>
    0x20d828e: mov    edi,0x10
    0x20d8293: mov    ecx,0x1e21
    0x20d8298: mov    r8d,0x33
    0x20d829e: xor    r9d,r9d
    0x20d82a1: mov    esi,eax
    0x20d82a3: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x20d82a8: mov    rbx,rax
    0x20d82ab: mov    rdi,rbx
    0x20d82ae: call   1e23180 <GameCore::AI::AdjustCityTradeYieldPerDestLuxuryInternational::CityTradeYieldChangeData::CityTradeYieldChangeData()@plt>
    0x20d82b3: mov    DWORD PTR [rbx+0xc],r14d
    0x20d82b7: mov    DWORD PTR [rbx+0x8],ebp
    0x20d82ba: lea    rdi,[rsp+0x40]
    0x20d82bf: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20d82c4: mov    rax,rbx
    0x20d82c7: add    rsp,0x60
    0x20d82cb: pop    rbx
    0x20d82cc: pop    r14
    0x20d82ce: pop    rbp
    0x20d82cf: ret
    0x20d82d0: jmp    20d82e9
    0x20d82d2: mov    rbx,rax
    0x20d82d5: lea    rdi,[rsp+0x10]
    0x20d82da: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20d82df: mov    rdi,rbx
    0x20d82e2: call   1f76d40 <_Unwind_Resume@plt>
    0x20d82e7: jmp    20d82e9
    0x20d82e9: mov    rbx,rax
    0x20d82ec: lea    rdi,[rsp+0x40]
    0x20d82f1: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20d82f6: mov    rdi,rbx
    0x20d82f9: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x20d81d0";
}
// XP2 pending 0x20d8300
bool GameCore::AI::AdjustCityTradeYieldPerDestLuxuryInternational::Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const {
    /* XP2 assembly
    0x20d8300: push   r15
    0x20d8302: push   r14
    0x20d8304: push   rbx
    0x20d8305: sub    rsp,0x280
    0x20d830c: mov    rbx,rsi
    0x20d830f: test   rdx,rdx
    0x20d8312: je     20d837c
    0x20d8314: mov    QWORD PTR [rsp+0x8],rdx
    0x20d8319: mov    rdi,QWORD PTR [rbx+0x70]
    0x20d831d: test   rdi,rdi
    0x20d8320: je     20d8378
    0x20d8322: mov    eax,DWORD PTR [rbx+0x64]
    0x20d8325: cmp    eax,0xffffffff
    0x20d8328: je     20d832f
    0x20d832a: cmp    eax,DWORD PTR [rdx+0x8]
    0x20d832d: jne    20d8378
    0x20d832f: call   1f19420 <GameCore::City::Instance::GetTrade() const@plt>
    0x20d8334: lea    r14,[rsp+0x48]
    0x20d8339: mov    rdi,r14
    0x20d833c: mov    rsi,rax
    0x20d833f: call   1f98580 <GameCore::City::Trade::Trade(GameCore::City::Trade const&)@plt>
    0x20d8344: lea    r15,[rsp+0x10]
    0x20d8349: lea    rsi,[rsp+0x8]
    0x20d834e: mov    rdi,r15
    0x20d8351: mov    rdx,rbx
    0x20d8354: call   20d83b0 <std::__1::function<void (GameCore::Trade::Route const&)>::function<GameCore::AI::AdjustCityTradeYieldPerDestLuxuryInternational::Analyze(GameCore::AI::GameModifierAnalysis&, GameCore::AI::GameEffectAnalysis::AnalysisData const*, Types::Vector<GameCore::AI::AiMapChange, Types::LinearAlloc::Default<1u, 0u> >&) const::$_6, void>(GameCore::AI::AdjustCityTradeYieldPerDestLuxuryInternational::Analyze(GameCore::AI::GameModifierAnalysis&, GameCore::AI::GameEffectAnalysis::AnalysisData const*, Types::Vector<GameCore::AI::AiMapChange, Types::LinearAlloc::Default<1u, 0u> >&) const::$_6)>
    0x20d8359: mov    rdi,r14
    0x20d835c: mov    rsi,r15
    0x20d835f: call   1f04520 <GameCore::City::Trade::IterateOutgoingRoutes(std::__1::function<void (GameCore::Trade::Route const&)> const&) const@plt>
    0x20d8364: lea    rdi,[rsp+0x10]
    0x20d8369: call   1ecd360 <std::__1::function<void (GameCore::Trade::Route const&)>::~function()@plt>
    0x20d836e: lea    rdi,[rsp+0x48]
    0x20d8373: call   1e18040 <GameCore::City::Trade::~Trade()@plt>
    0x20d8378: mov    al,0x1
    0x20d837a: jmp    20d837e
    0x20d837c: xor    eax,eax
    0x20d837e: add    rsp,0x280
    0x20d8385: pop    rbx
    0x20d8386: pop    r14
    0x20d8388: pop    r15
    0x20d838a: ret
    0x20d838b: mov    rbx,rax
    0x20d838e: lea    rdi,[rsp+0x10]
    0x20d8393: call   1ecd360 <std::__1::function<void (GameCore::Trade::Route const&)>::~function()@plt>
    0x20d8398: lea    rdi,[rsp+0x48]
    0x20d839d: call   1e18040 <GameCore::City::Trade::~Trade()@plt>
    0x20d83a2: mov    rdi,rbx
    0x20d83a5: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x20d8300";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::AdjustCityTradeYieldPerDestLuxuryInternational::CityTradeYieldChangeData
// XP2 pending 0x20e0340
GameCore::AI::AdjustCityTradeYieldPerDestLuxuryInternational::CityTradeYieldChangeData::CityTradeYieldChangeData() {
    /* XP2 assembly
    0x20e0340: push   rbx
    0x20e0341: mov    rbx,rdi
    0x20e0344: call   1e100b0 <GameCore::AI::GameEffectAnalysis::AnalysisData::AnalysisData()@plt>
    0x20e0349: mov    rax,QWORD PTR [rip+0x1a28c88]        # 3b08fd8 <vtable for GameCore::AI::AdjustCityTradeYieldPerDestLuxuryInternational::CityTradeYieldChangeData+0xf56d0>
    0x20e0350: add    rax,0x10
    0x20e0354: mov    QWORD PTR [rbx],rax
    0x20e0357: pop    rbx
    0x20e0358: ret
    */
    throw "TODO: reconstruct 0x20e0340";
}
// XP2 pending 0x20e2370
GameCore::AI::AdjustCityTradeYieldPerDestLuxuryInternational::CityTradeYieldChangeData::~CityTradeYieldChangeData() {
    /* XP2 assembly
    0x20e2370: push   rbx
    0x20e2371: mov    rbx,rdi
    0x20e2374: call   1e40870 <GameCore::AI::GameEffectAnalysis::AnalysisData::~AnalysisData()@plt>
    0x20e2379: mov    rdi,rbx
    0x20e237c: pop    rbx
    0x20e237d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x20e2370";
}
#endif // XP2 scaffold
