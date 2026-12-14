
#if 0 // XP2 scaffold
// GameCore::AI::AdjustPurchasePlotEffect
// XP2 pending 0x20d6a60
GameCore::AI::GameEffectAnalysis::AnalysisData * GameCore::AI::AdjustPurchasePlotEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    /* XP2 assembly
    0x20d6a60: push   rbp
    0x20d6a61: push   rbx
    0x20d6a62: sub    rsp,0x58
    0x20d6a66: xorps  xmm0,xmm0
    0x20d6a69: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x20d6a6e: lea    rdi,[rsp+0x38]
    0x20d6a73: lea    rdx,[rsp+0x10]
    0x20d6a78: call   1f46870 <GameEffects::ArgumentProcessor::ArgumentProcessor(std::__1::vector<GameEffects::ArgumentDefinition, GameEffects::Memory::Allocator<GameEffects::ArgumentDefinition> > const&, std::__1::shared_ptr<GameEffects::IModifierObject> const&)@plt>
    0x20d6a7d: lea    rdi,[rsp+0x10]
    0x20d6a82: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20d6a87: lea    rsi,[rip+0xdc2128]        # 2e98bb6 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3486>
    0x20d6a8e: lea    rdi,[rsp+0x28]
    0x20d6a93: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x20d6a98: lea    rdi,[rsp+0x8]
    0x20d6a9d: xor    esi,esi
    0x20d6a9f: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20d6aa4: mov    rdx,QWORD PTR [rsp+0x28]
    0x20d6aa9: mov    rcx,QWORD PTR [rsp+0x30]
    0x20d6aae: lea    rdi,[rsp+0x10]
    0x20d6ab3: lea    rsi,[rsp+0x38]
    0x20d6ab8: lea    r8,[rsp+0x8]
    0x20d6abd: call   1ebcf80 <GameEffects::ArgumentProcessor::GetNumericValue(eastl::basic_string_view<char>, FixedPointT<8u> const&) const@plt>
    0x20d6ac2: lea    rdi,[rsp+0x10]
    0x20d6ac7: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x20d6acc: mov    ebp,eax
    0x20d6ace: test   ebp,ebp
    0x20d6ad0: je     20d6b08
    0x20d6ad2: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x20d6ad7: lea    rdx,[rip+0xd3430a]        # 2e0ade8 <typeinfo name for GameCore::AI::GameCollectionAnalysis+0x48>
    0x20d6ade: mov    edi,0x10
    0x20d6ae3: mov    ecx,0x1cb3
    0x20d6ae8: mov    r8d,0x33
    0x20d6aee: xor    r9d,r9d
    0x20d6af1: mov    esi,eax
    0x20d6af3: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x20d6af8: mov    rbx,rax
    0x20d6afb: mov    rdi,rbx
    0x20d6afe: call   1f89f20 <GameCore::AI::AdjustPurchasePlotEffect::PurchasePlotData::PurchasePlotData()@plt>
    0x20d6b03: mov    DWORD PTR [rbx+0x8],ebp
    0x20d6b06: jmp    20d6b0a
    0x20d6b08: xor    ebx,ebx
    0x20d6b0a: lea    rdi,[rsp+0x38]
    0x20d6b0f: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20d6b14: mov    rax,rbx
    0x20d6b17: add    rsp,0x58
    0x20d6b1b: pop    rbx
    0x20d6b1c: pop    rbp
    0x20d6b1d: ret
    0x20d6b1e: jmp    20d6b37
    0x20d6b20: mov    rbx,rax
    0x20d6b23: lea    rdi,[rsp+0x10]
    0x20d6b28: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20d6b2d: mov    rdi,rbx
    0x20d6b30: call   1f76d40 <_Unwind_Resume@plt>
    0x20d6b35: jmp    20d6b37
    0x20d6b37: mov    rbx,rax
    0x20d6b3a: lea    rdi,[rsp+0x38]
    0x20d6b3f: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20d6b44: mov    rdi,rbx
    0x20d6b47: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x20d6a60";
}
// XP2 pending 0x20d6b50
bool GameCore::AI::AdjustPurchasePlotEffect::Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const {
    /* XP2 assembly
    0x20d6b50: push   rbp
    0x20d6b51: push   r15
    0x20d6b53: push   r14
    0x20d6b55: push   rbx
    0x20d6b56: sub    rsp,0x18
    0x20d6b5a: mov    rbx,rsi
    0x20d6b5d: test   rdx,rdx
    0x20d6b60: je     20d6c51
    0x20d6b66: mov    rax,QWORD PTR [rip+0x1a35e93]        # 3b0ca00 <GameCore::YIELD_GOLD-0xfaefc>
    0x20d6b6d: mov    eax,DWORD PTR [rax]
    0x20d6b6f: mov    DWORD PTR [rbx+0x64],eax
    0x20d6b72: mov    rdi,QWORD PTR [rbx+0x70]
    0x20d6b76: mov    bpl,0x1
    0x20d6b79: test   rdi,rdi
    0x20d6b7c: je     20d6c53
    0x20d6b82: call   1fb6920 <GameCore::City::Instance::GetCityBuildAI() const@plt>
    0x20d6b87: mov    rdi,rax
    0x20d6b8a: call   1f1e560 <GameCore::AI::CityBuild::GetBestPlotToBuy() const@plt>
    0x20d6b8f: mov    rdi,rax
    0x20d6b92: call   1f8db50 <GameCore::PlotCoord::IsValid() const@plt>
    0x20d6b97: test   al,al
    0x20d6b99: je     20d6c53
    0x20d6b9f: mov    rdi,QWORD PTR [rbx+0x70]
    0x20d6ba3: call   1e8c9b0 <GameCore::City::Instance::GetGold() const@plt>
    0x20d6ba8: mov    r14,rax
    0x20d6bab: mov    rdi,QWORD PTR [rbx+0x70]
    0x20d6baf: call   1fb6920 <GameCore::City::Instance::GetCityBuildAI() const@plt>
    0x20d6bb4: mov    rdi,rax
    0x20d6bb7: call   1f1e560 <GameCore::AI::CityBuild::GetBestPlotToBuy() const@plt>
    0x20d6bbc: lea    r15,[rsp+0x10]
    0x20d6bc1: mov    rdi,r15
    0x20d6bc4: mov    rsi,rax
    0x20d6bc7: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x20d6bcc: xor    edx,edx
    0x20d6bce: mov    rdi,r14
    0x20d6bd1: mov    rsi,r15
    0x20d6bd4: call   1fb1780 <GameCore::City::Gold::GetPlotPurchaseCost(GameCore::PlotCoord, bool) const@plt>
    0x20d6bd9: mov    r14d,eax
    0x20d6bdc: mov    rdi,QWORD PTR [rbx+0x80]
    0x20d6be3: call   1fb1030 <GameCore::Player::Instance::GetTreasury() const@plt>
    0x20d6be8: lea    r15,[rsp+0x8]
    0x20d6bed: mov    rdi,r15
    0x20d6bf0: mov    rsi,rax
    0x20d6bf3: call   1fb95d0 <GameCore::Player::Treasury::GetGoldYield() const@plt>
    0x20d6bf8: mov    rdi,r15
    0x20d6bfb: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x20d6c00: test   eax,eax
    0x20d6c02: jle    20d6c53
    0x20d6c04: lea    rdi,[rsp+0x8]
    0x20d6c09: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x20d6c0e: mov    ecx,eax
    0x20d6c10: mov    eax,r14d
    0x20d6c13: cdq
    0x20d6c14: idiv   ecx
    0x20d6c16: movss  xmm0,DWORD PTR [rbx+0xbc]
    0x20d6c1e: addss  xmm0,DWORD PTR [rip+0xd24046]        # 2dfac6c <_fini+0xc98>
    0x20d6c26: cvtsi2ss xmm1,eax
    0x20d6c2a: call   1eb3400 <powf@plt>
    0x20d6c2f: xorps  xmm1,xmm1
    0x20d6c32: ucomiss xmm0,xmm1
    0x20d6c35: jne    20d6c39
    0x20d6c37: jnp    20d6c53
    0x20d6c39: xorps  xmm1,xmm1
    0x20d6c3c: cvtsi2ss xmm1,r14d
    0x20d6c41: divss  xmm1,xmm0
    0x20d6c45: cvttss2si eax,xmm1
    0x20d6c49: add    DWORD PTR [rbx+0xc0],eax
    0x20d6c4f: jmp    20d6c53
    0x20d6c51: xor    ebp,ebp
    0x20d6c53: mov    eax,ebp
    0x20d6c55: add    rsp,0x18
    0x20d6c59: pop    rbx
    0x20d6c5a: pop    r14
    0x20d6c5c: pop    r15
    0x20d6c5e: pop    rbp
    0x20d6c5f: ret
    */
    throw "TODO: reconstruct 0x20d6b50";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::AdjustPurchasePlotEffect::PurchasePlotData
// XP2 pending 0x20e01e0
GameCore::AI::AdjustPurchasePlotEffect::PurchasePlotData::PurchasePlotData() {
    /* XP2 assembly
    0x20e01e0: push   rbx
    0x20e01e1: mov    rbx,rdi
    0x20e01e4: call   1e100b0 <GameCore::AI::GameEffectAnalysis::AnalysisData::AnalysisData()@plt>
    0x20e01e9: mov    rax,QWORD PTR [rip+0x1a2de40]        # 3b0e030 <vtable for GameCore::AI::AdjustPurchasePlotEffect::PurchasePlotData+0xfa8e8>
    0x20e01f0: add    rax,0x10
    0x20e01f4: mov    QWORD PTR [rbx],rax
    0x20e01f7: pop    rbx
    0x20e01f8: ret
    */
    throw "TODO: reconstruct 0x20e01e0";
}
// XP2 pending 0x20e2280
GameCore::AI::AdjustPurchasePlotEffect::PurchasePlotData::~PurchasePlotData() {
    /* XP2 assembly
    0x20e2280: push   rbx
    0x20e2281: mov    rbx,rdi
    0x20e2284: call   1e40870 <GameCore::AI::GameEffectAnalysis::AnalysisData::~AnalysisData()@plt>
    0x20e2289: mov    rdi,rbx
    0x20e228c: pop    rbx
    0x20e228d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x20e2280";
}
#endif // XP2 scaffold
