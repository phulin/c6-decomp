
#if 0 // XP2 scaffold
// GameCore::AI::AdjustTradeRouteDestinationAllyEffect
// XP2 pending 0x20d9920
GameCore::AI::GameEffectAnalysis::AnalysisData * GameCore::AI::AdjustTradeRouteDestinationAllyEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    /* XP2 assembly
    0x20d9920: push   rbp
    0x20d9921: push   r14
    0x20d9923: push   rbx
    0x20d9924: sub    rsp,0x60
    0x20d9928: xorps  xmm0,xmm0
    0x20d992b: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x20d9930: lea    rdi,[rsp+0x40]
    0x20d9935: lea    rdx,[rsp+0x10]
    0x20d993a: call   1f46870 <GameEffects::ArgumentProcessor::ArgumentProcessor(std::__1::vector<GameEffects::ArgumentDefinition, GameEffects::Memory::Allocator<GameEffects::ArgumentDefinition> > const&, std::__1::shared_ptr<GameEffects::IModifierObject> const&)@plt>
    0x20d993f: lea    rdi,[rsp+0x10]
    0x20d9944: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20d9949: lea    rsi,[rip+0xdbf266]        # 2e98bb6 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3486>
    0x20d9950: lea    rdi,[rsp+0x30]
    0x20d9955: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x20d995a: lea    rdi,[rsp+0x8]
    0x20d995f: xor    esi,esi
    0x20d9961: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20d9966: mov    rdx,QWORD PTR [rsp+0x30]
    0x20d996b: mov    rcx,QWORD PTR [rsp+0x38]
    0x20d9970: lea    rdi,[rsp+0x10]
    0x20d9975: lea    rsi,[rsp+0x40]
    0x20d997a: lea    r8,[rsp+0x8]
    0x20d997f: call   1ebcf80 <GameEffects::ArgumentProcessor::GetNumericValue(eastl::basic_string_view<char>, FixedPointT<8u> const&) const@plt>
    0x20d9984: lea    rdi,[rsp+0x10]
    0x20d9989: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x20d998e: mov    r14d,eax
    0x20d9991: lea    rsi,[rip+0xdbd77c]        # 2e97114 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x19e4>
    0x20d9998: lea    rdi,[rsp+0x20]
    0x20d999d: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x20d99a2: call   1f5ee30 <GameCore::Definitions::GetYieldDefinitions()@plt>
    0x20d99a7: mov    rsi,QWORD PTR [rsp+0x20]
    0x20d99ac: mov    rdx,QWORD PTR [rsp+0x28]
    0x20d99b1: lea    rdi,[rsp+0x40]
    0x20d99b6: mov    r8d,0xffffffff
    0x20d99bc: mov    rcx,rax
    0x20d99bf: call   1f04d70 <unsigned int GameEffects::ArgumentProcessor::GetDefinitionIndex<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> >(eastl::basic_string_view<char>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> const&, unsigned int) const@plt>
    0x20d99c4: mov    ebp,eax
    0x20d99c6: xor    ebx,ebx
    0x20d99c8: test   r14d,r14d
    0x20d99cb: je     20d9a0a
    0x20d99cd: cmp    ebp,0xffffffff
    0x20d99d0: je     20d9a0a
    0x20d99d2: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x20d99d7: lea    rdx,[rip+0xd3140a]        # 2e0ade8 <typeinfo name for GameCore::AI::GameCollectionAnalysis+0x48>
    0x20d99de: mov    edi,0x10
    0x20d99e3: mov    ecx,0x1fd4
    0x20d99e8: mov    r8d,0x33
    0x20d99ee: xor    r9d,r9d
    0x20d99f1: mov    esi,eax
    0x20d99f3: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x20d99f8: mov    rbx,rax
    0x20d99fb: mov    rdi,rbx
    0x20d99fe: call   1ec35b0 <GameCore::AI::AdjustTradeRouteDestinationAllyEffect::TradeData::TradeData()@plt>
    0x20d9a03: mov    DWORD PTR [rbx+0x8],r14d
    0x20d9a07: mov    DWORD PTR [rbx+0xc],ebp
    0x20d9a0a: lea    rdi,[rsp+0x40]
    0x20d9a0f: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20d9a14: mov    rax,rbx
    0x20d9a17: add    rsp,0x60
    0x20d9a1b: pop    rbx
    0x20d9a1c: pop    r14
    0x20d9a1e: pop    rbp
    0x20d9a1f: ret
    0x20d9a20: jmp    20d9a39
    0x20d9a22: mov    rbx,rax
    0x20d9a25: lea    rdi,[rsp+0x10]
    0x20d9a2a: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20d9a2f: mov    rdi,rbx
    0x20d9a32: call   1f76d40 <_Unwind_Resume@plt>
    0x20d9a37: jmp    20d9a39
    0x20d9a39: mov    rbx,rax
    0x20d9a3c: lea    rdi,[rsp+0x40]
    0x20d9a41: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20d9a46: mov    rdi,rbx
    0x20d9a49: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x20d9920";
}
// XP2 pending 0x20d9a50
bool GameCore::AI::AdjustTradeRouteDestinationAllyEffect::Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const {
    /* XP2 assembly
    0x20d9a50: push   rbp
    0x20d9a51: push   r15
    0x20d9a53: push   r14
    0x20d9a55: push   r13
    0x20d9a57: push   r12
    0x20d9a59: push   rbx
    0x20d9a5a: sub    rsp,0x58
    0x20d9a5e: mov    r15,rsi
    0x20d9a61: test   rdx,rdx
    0x20d9a64: je     20d9b42
    0x20d9a6a: mov    QWORD PTR [rsp+0x10],rdx
    0x20d9a6f: cmp    QWORD PTR [r15+0x80],0x0
    0x20d9a77: je     20d9b3e
    0x20d9a7d: mov    eax,DWORD PTR [r15+0x64]
    0x20d9a81: cmp    eax,0xffffffff
    0x20d9a84: je     20d9a8f
    0x20d9a86: cmp    eax,DWORD PTR [rdx+0xc]
    0x20d9a89: jne    20d9b3e
    0x20d9a8f: call   1e8de30 <GameCore::Trade::Manager::Get()@plt>
    0x20d9a94: mov    r14,rax
    0x20d9a97: mov    rdi,QWORD PTR [r15+0x80]
    0x20d9a9e: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x20d9aa3: mov    rbx,rax
    0x20d9aa6: mov    rdi,rbx
    0x20d9aa9: call   1f00c70 <GameCore::Player::Cities::begin() const@plt>
    0x20d9aae: mov    QWORD PTR [rsp+0x8],rax
    0x20d9ab3: mov    rdi,rbx
    0x20d9ab6: call   1f27f60 <GameCore::Player::Cities::end() const@plt>
    0x20d9abb: mov    QWORD PTR [rsp],rax
    0x20d9abf: lea    rdi,[rsp+0x8]
    0x20d9ac4: mov    rsi,rsp
    0x20d9ac7: call   1e9e500 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x20d9acc: test   al,al
    0x20d9ace: je     20d9b3e
    0x20d9ad0: lea    r13,[rsp+0x8]
    0x20d9ad5: lea    r12,[rsp+0x18]
    0x20d9ada: lea    rbx,[rsp+0x20]
    0x20d9adf: lea    rbp,[rsp+0x10]
    0x20d9ae4: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x20d9af0: mov    rdi,r13
    0x20d9af3: call   1e8c370 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator*() const@plt>
    0x20d9af8: mov    rdi,r12
    0x20d9afb: mov    rsi,rax
    0x20d9afe: call   1fb23b0 <GameCore::City::IInstance::GetComponentID() const@plt>
    0x20d9b03: mov    rdi,rbx
    0x20d9b06: mov    rsi,r15
    0x20d9b09: mov    rdx,rbp
    0x20d9b0c: call   20d9b70 <std::__1::function<void (GameCore::Trade::Route const&)>::function<GameCore::AI::AdjustTradeRouteDestinationAllyEffect::Analyze(GameCore::AI::GameModifierAnalysis&, GameCore::AI::GameEffectAnalysis::AnalysisData const*, Types::Vector<GameCore::AI::AiMapChange, Types::LinearAlloc::Default<1u, 0u> >&) const::$_8, void>(GameCore::AI::AdjustTradeRouteDestinationAllyEffect::Analyze(GameCore::AI::GameModifierAnalysis&, GameCore::AI::GameEffectAnalysis::AnalysisData const*, Types::Vector<GameCore::AI::AiMapChange, Types::LinearAlloc::Default<1u, 0u> >&) const::$_8)>
    0x20d9b11: mov    rdi,r14
    0x20d9b14: mov    rsi,r12
    0x20d9b17: mov    rdx,rbx
    0x20d9b1a: call   1fb7400 <GameCore::Trade::Manager::IterateIncomingRoutes(GameCore::Player::CityID, std::__1::function<void (GameCore::Trade::Route const&)> const&) const@plt>
    0x20d9b1f: mov    rdi,rbx
    0x20d9b22: call   1ecd360 <std::__1::function<void (GameCore::Trade::Route const&)>::~function()@plt>
    0x20d9b27: mov    rdi,r13
    0x20d9b2a: call   1f360a0 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator++()@plt>
    0x20d9b2f: mov    rdi,r13
    0x20d9b32: mov    rsi,rsp
    0x20d9b35: call   1e9e500 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x20d9b3a: test   al,al
    0x20d9b3c: jne    20d9af0
    0x20d9b3e: mov    al,0x1
    0x20d9b40: jmp    20d9b44
    0x20d9b42: xor    eax,eax
    0x20d9b44: add    rsp,0x58
    0x20d9b48: pop    rbx
    0x20d9b49: pop    r12
    0x20d9b4b: pop    r13
    0x20d9b4d: pop    r14
    0x20d9b4f: pop    r15
    0x20d9b51: pop    rbp
    0x20d9b52: ret
    0x20d9b53: mov    rbx,rax
    0x20d9b56: lea    rdi,[rsp+0x20]
    0x20d9b5b: call   1ecd360 <std::__1::function<void (GameCore::Trade::Route const&)>::~function()@plt>
    0x20d9b60: mov    rdi,rbx
    0x20d9b63: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x20d9a50";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::AdjustTradeRouteDestinationAllyEffect::TradeData
// XP2 pending 0x20e07a0
GameCore::AI::AdjustTradeRouteDestinationAllyEffect::TradeData::TradeData() {
    /* XP2 assembly
    0x20e07a0: push   rbx
    0x20e07a1: mov    rbx,rdi
    0x20e07a4: call   1e100b0 <GameCore::AI::GameEffectAnalysis::AnalysisData::AnalysisData()@plt>
    0x20e07a9: mov    rax,QWORD PTR [rip+0x1a2d548]        # 3b0dcf8 <vtable for GameCore::AI::AdjustTradeRouteDestinationAllyEffect::TradeData+0xfa170>
    0x20e07b0: add    rax,0x10
    0x20e07b4: mov    QWORD PTR [rbx],rax
    0x20e07b7: pop    rbx
    0x20e07b8: ret
    */
    throw "TODO: reconstruct 0x20e07a0";
}
// XP2 pending 0x20e2950
GameCore::AI::AdjustTradeRouteDestinationAllyEffect::TradeData::~TradeData() {
    /* XP2 assembly
    0x20e2950: push   rbx
    0x20e2951: mov    rbx,rdi
    0x20e2954: call   1e40870 <GameCore::AI::GameEffectAnalysis::AnalysisData::~AnalysisData()@plt>
    0x20e2959: mov    rdi,rbx
    0x20e295c: pop    rbx
    0x20e295d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x20e2950";
}
#endif // XP2 scaffold
