
#if 0 // XP2 scaffold
// GameCore::AI::AdjustTradeRouteOriginAllyEffect
// XP2 pending 0x20d9b90
GameCore::AI::GameEffectAnalysis::AnalysisData * GameCore::AI::AdjustTradeRouteOriginAllyEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    /* XP2 assembly
    0x20d9b90: push   rbp
    0x20d9b91: push   r14
    0x20d9b93: push   rbx
    0x20d9b94: sub    rsp,0x60
    0x20d9b98: xorps  xmm0,xmm0
    0x20d9b9b: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x20d9ba0: lea    rdi,[rsp+0x40]
    0x20d9ba5: lea    rdx,[rsp+0x10]
    0x20d9baa: call   1f46870 <GameEffects::ArgumentProcessor::ArgumentProcessor(std::__1::vector<GameEffects::ArgumentDefinition, GameEffects::Memory::Allocator<GameEffects::ArgumentDefinition> > const&, std::__1::shared_ptr<GameEffects::IModifierObject> const&)@plt>
    0x20d9baf: lea    rdi,[rsp+0x10]
    0x20d9bb4: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20d9bb9: lea    rsi,[rip+0xdbeff6]        # 2e98bb6 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3486>
    0x20d9bc0: lea    rdi,[rsp+0x30]
    0x20d9bc5: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x20d9bca: lea    rdi,[rsp+0x8]
    0x20d9bcf: xor    esi,esi
    0x20d9bd1: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20d9bd6: mov    rdx,QWORD PTR [rsp+0x30]
    0x20d9bdb: mov    rcx,QWORD PTR [rsp+0x38]
    0x20d9be0: lea    rdi,[rsp+0x10]
    0x20d9be5: lea    rsi,[rsp+0x40]
    0x20d9bea: lea    r8,[rsp+0x8]
    0x20d9bef: call   1ebcf80 <GameEffects::ArgumentProcessor::GetNumericValue(eastl::basic_string_view<char>, FixedPointT<8u> const&) const@plt>
    0x20d9bf4: lea    rdi,[rsp+0x10]
    0x20d9bf9: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x20d9bfe: mov    r14d,eax
    0x20d9c01: lea    rsi,[rip+0xdbd50c]        # 2e97114 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x19e4>
    0x20d9c08: lea    rdi,[rsp+0x20]
    0x20d9c0d: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x20d9c12: call   1f5ee30 <GameCore::Definitions::GetYieldDefinitions()@plt>
    0x20d9c17: mov    rsi,QWORD PTR [rsp+0x20]
    0x20d9c1c: mov    rdx,QWORD PTR [rsp+0x28]
    0x20d9c21: lea    rdi,[rsp+0x40]
    0x20d9c26: mov    r8d,0xffffffff
    0x20d9c2c: mov    rcx,rax
    0x20d9c2f: call   1f04d70 <unsigned int GameEffects::ArgumentProcessor::GetDefinitionIndex<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> >(eastl::basic_string_view<char>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> const&, unsigned int) const@plt>
    0x20d9c34: mov    ebp,eax
    0x20d9c36: xor    ebx,ebx
    0x20d9c38: test   r14d,r14d
    0x20d9c3b: je     20d9c7a
    0x20d9c3d: cmp    ebp,0xffffffff
    0x20d9c40: je     20d9c7a
    0x20d9c42: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x20d9c47: lea    rdx,[rip+0xd3119a]        # 2e0ade8 <typeinfo name for GameCore::AI::GameCollectionAnalysis+0x48>
    0x20d9c4e: mov    edi,0x10
    0x20d9c53: mov    ecx,0x2003
    0x20d9c58: mov    r8d,0x33
    0x20d9c5e: xor    r9d,r9d
    0x20d9c61: mov    esi,eax
    0x20d9c63: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x20d9c68: mov    rbx,rax
    0x20d9c6b: mov    rdi,rbx
    0x20d9c6e: call   1e3bb20 <GameCore::AI::AdjustTradeRouteOriginAllyEffect::TradeData::TradeData()@plt>
    0x20d9c73: mov    DWORD PTR [rbx+0x8],r14d
    0x20d9c77: mov    DWORD PTR [rbx+0xc],ebp
    0x20d9c7a: lea    rdi,[rsp+0x40]
    0x20d9c7f: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20d9c84: mov    rax,rbx
    0x20d9c87: add    rsp,0x60
    0x20d9c8b: pop    rbx
    0x20d9c8c: pop    r14
    0x20d9c8e: pop    rbp
    0x20d9c8f: ret
    0x20d9c90: jmp    20d9ca9
    0x20d9c92: mov    rbx,rax
    0x20d9c95: lea    rdi,[rsp+0x10]
    0x20d9c9a: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20d9c9f: mov    rdi,rbx
    0x20d9ca2: call   1f76d40 <_Unwind_Resume@plt>
    0x20d9ca7: jmp    20d9ca9
    0x20d9ca9: mov    rbx,rax
    0x20d9cac: lea    rdi,[rsp+0x40]
    0x20d9cb1: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20d9cb6: mov    rdi,rbx
    0x20d9cb9: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x20d9b90";
}
// XP2 pending 0x20d9cc0
bool GameCore::AI::AdjustTradeRouteOriginAllyEffect::Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const {
    /* XP2 assembly
    0x20d9cc0: push   rbp
    0x20d9cc1: push   r15
    0x20d9cc3: push   r14
    0x20d9cc5: push   r13
    0x20d9cc7: push   r12
    0x20d9cc9: push   rbx
    0x20d9cca: sub    rsp,0x58
    0x20d9cce: mov    r15,rsi
    0x20d9cd1: test   rdx,rdx
    0x20d9cd4: je     20d9db2
    0x20d9cda: mov    QWORD PTR [rsp+0x10],rdx
    0x20d9cdf: cmp    QWORD PTR [r15+0x80],0x0
    0x20d9ce7: je     20d9dae
    0x20d9ced: mov    eax,DWORD PTR [r15+0x64]
    0x20d9cf1: cmp    eax,0xffffffff
    0x20d9cf4: je     20d9cff
    0x20d9cf6: cmp    eax,DWORD PTR [rdx+0xc]
    0x20d9cf9: jne    20d9dae
    0x20d9cff: call   1e8de30 <GameCore::Trade::Manager::Get()@plt>
    0x20d9d04: mov    r14,rax
    0x20d9d07: mov    rdi,QWORD PTR [r15+0x80]
    0x20d9d0e: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x20d9d13: mov    rbx,rax
    0x20d9d16: mov    rdi,rbx
    0x20d9d19: call   1f00c70 <GameCore::Player::Cities::begin() const@plt>
    0x20d9d1e: mov    QWORD PTR [rsp+0x8],rax
    0x20d9d23: mov    rdi,rbx
    0x20d9d26: call   1f27f60 <GameCore::Player::Cities::end() const@plt>
    0x20d9d2b: mov    QWORD PTR [rsp],rax
    0x20d9d2f: lea    rdi,[rsp+0x8]
    0x20d9d34: mov    rsi,rsp
    0x20d9d37: call   1e9e500 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x20d9d3c: test   al,al
    0x20d9d3e: je     20d9dae
    0x20d9d40: lea    r13,[rsp+0x8]
    0x20d9d45: lea    r12,[rsp+0x18]
    0x20d9d4a: lea    rbx,[rsp+0x20]
    0x20d9d4f: lea    rbp,[rsp+0x10]
    0x20d9d54: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x20d9d60: mov    rdi,r13
    0x20d9d63: call   1e8c370 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator*() const@plt>
    0x20d9d68: mov    rdi,r12
    0x20d9d6b: mov    rsi,rax
    0x20d9d6e: call   1fb23b0 <GameCore::City::IInstance::GetComponentID() const@plt>
    0x20d9d73: mov    rdi,rbx
    0x20d9d76: mov    rsi,r15
    0x20d9d79: mov    rdx,rbp
    0x20d9d7c: call   20d9de0 <std::__1::function<void (GameCore::Trade::Route const&)>::function<GameCore::AI::AdjustTradeRouteOriginAllyEffect::Analyze(GameCore::AI::GameModifierAnalysis&, GameCore::AI::GameEffectAnalysis::AnalysisData const*, Types::Vector<GameCore::AI::AiMapChange, Types::LinearAlloc::Default<1u, 0u> >&) const::$_9, void>(GameCore::AI::AdjustTradeRouteOriginAllyEffect::Analyze(GameCore::AI::GameModifierAnalysis&, GameCore::AI::GameEffectAnalysis::AnalysisData const*, Types::Vector<GameCore::AI::AiMapChange, Types::LinearAlloc::Default<1u, 0u> >&) const::$_9)>
    0x20d9d81: mov    rdi,r14
    0x20d9d84: mov    rsi,r12
    0x20d9d87: mov    rdx,rbx
    0x20d9d8a: call   1ed1cc0 <GameCore::Trade::Manager::IterateOutgoingRoutes(GameCore::Player::CityID, std::__1::function<void (GameCore::Trade::Route const&)> const&) const@plt>
    0x20d9d8f: mov    rdi,rbx
    0x20d9d92: call   1ecd360 <std::__1::function<void (GameCore::Trade::Route const&)>::~function()@plt>
    0x20d9d97: mov    rdi,r13
    0x20d9d9a: call   1f360a0 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator++()@plt>
    0x20d9d9f: mov    rdi,r13
    0x20d9da2: mov    rsi,rsp
    0x20d9da5: call   1e9e500 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x20d9daa: test   al,al
    0x20d9dac: jne    20d9d60
    0x20d9dae: mov    al,0x1
    0x20d9db0: jmp    20d9db4
    0x20d9db2: xor    eax,eax
    0x20d9db4: add    rsp,0x58
    0x20d9db8: pop    rbx
    0x20d9db9: pop    r12
    0x20d9dbb: pop    r13
    0x20d9dbd: pop    r14
    0x20d9dbf: pop    r15
    0x20d9dc1: pop    rbp
    0x20d9dc2: ret
    0x20d9dc3: mov    rbx,rax
    0x20d9dc6: lea    rdi,[rsp+0x20]
    0x20d9dcb: call   1ecd360 <std::__1::function<void (GameCore::Trade::Route const&)>::~function()@plt>
    0x20d9dd0: mov    rdi,rbx
    0x20d9dd3: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x20d9cc0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::AdjustTradeRouteOriginAllyEffect::TradeData
// XP2 pending 0x20e0800
GameCore::AI::AdjustTradeRouteOriginAllyEffect::TradeData::TradeData() {
    /* XP2 assembly
    0x20e0800: push   rbx
    0x20e0801: mov    rbx,rdi
    0x20e0804: call   1e100b0 <GameCore::AI::GameEffectAnalysis::AnalysisData::AnalysisData()@plt>
    0x20e0809: mov    rax,QWORD PTR [rip+0x1a330a8]        # 3b138b8 <vtable for GameCore::AI::AdjustTradeRouteOriginAllyEffect::TradeData+0xffcf0>
    0x20e0810: add    rax,0x10
    0x20e0814: mov    QWORD PTR [rbx],rax
    0x20e0817: pop    rbx
    0x20e0818: ret
    */
    throw "TODO: reconstruct 0x20e0800";
}
// XP2 pending 0x20e2970
GameCore::AI::AdjustTradeRouteOriginAllyEffect::TradeData::~TradeData() {
    /* XP2 assembly
    0x20e2970: push   rbx
    0x20e2971: mov    rbx,rdi
    0x20e2974: call   1e40870 <GameCore::AI::GameEffectAnalysis::AnalysisData::~AnalysisData()@plt>
    0x20e2979: mov    rdi,rbx
    0x20e297c: pop    rbx
    0x20e297d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x20e2970";
}
#endif // XP2 scaffold
