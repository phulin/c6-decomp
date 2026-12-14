
#if 0 // XP2 scaffold
// GameCore::AI::GrantInfluenceTokenEffect
// XP2 pending 0x20d54f0
GameCore::AI::GameEffectAnalysis::AnalysisData * GameCore::AI::GrantInfluenceTokenEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    /* XP2 assembly
    0x20d54f0: push   rbp
    0x20d54f1: push   rbx
    0x20d54f2: sub    rsp,0x58
    0x20d54f6: xorps  xmm0,xmm0
    0x20d54f9: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x20d54fe: lea    rdi,[rsp+0x38]
    0x20d5503: lea    rdx,[rsp+0x10]
    0x20d5508: call   1f46870 <GameEffects::ArgumentProcessor::ArgumentProcessor(std::__1::vector<GameEffects::ArgumentDefinition, GameEffects::Memory::Allocator<GameEffects::ArgumentDefinition> > const&, std::__1::shared_ptr<GameEffects::IModifierObject> const&)@plt>
    0x20d550d: lea    rdi,[rsp+0x10]
    0x20d5512: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20d5517: lea    rsi,[rip+0xdc3698]        # 2e98bb6 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3486>
    0x20d551e: lea    rdi,[rsp+0x28]
    0x20d5523: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x20d5528: lea    rdi,[rsp+0x8]
    0x20d552d: xor    esi,esi
    0x20d552f: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20d5534: mov    rdx,QWORD PTR [rsp+0x28]
    0x20d5539: mov    rcx,QWORD PTR [rsp+0x30]
    0x20d553e: lea    rdi,[rsp+0x10]
    0x20d5543: lea    rsi,[rsp+0x38]
    0x20d5548: lea    r8,[rsp+0x8]
    0x20d554d: call   1ebcf80 <GameEffects::ArgumentProcessor::GetNumericValue(eastl::basic_string_view<char>, FixedPointT<8u> const&) const@plt>
    0x20d5552: lea    rdi,[rsp+0x10]
    0x20d5557: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x20d555c: mov    ebp,eax
    0x20d555e: test   ebp,ebp
    0x20d5560: je     20d5598
    0x20d5562: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x20d5567: lea    rdx,[rip+0xd3587a]        # 2e0ade8 <typeinfo name for GameCore::AI::GameCollectionAnalysis+0x48>
    0x20d556e: mov    edi,0x10
    0x20d5573: mov    ecx,0x1b29
    0x20d5578: mov    r8d,0x33
    0x20d557e: xor    r9d,r9d
    0x20d5581: mov    esi,eax
    0x20d5583: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x20d5588: mov    rbx,rax
    0x20d558b: mov    rdi,rbx
    0x20d558e: call   1f8a130 <GameCore::AI::GrantInfluenceTokenEffect::GrantInfluenceTokenData::GrantInfluenceTokenData()@plt>
    0x20d5593: mov    DWORD PTR [rbx+0x8],ebp
    0x20d5596: jmp    20d559a
    0x20d5598: xor    ebx,ebx
    0x20d559a: lea    rdi,[rsp+0x38]
    0x20d559f: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20d55a4: mov    rax,rbx
    0x20d55a7: add    rsp,0x58
    0x20d55ab: pop    rbx
    0x20d55ac: pop    rbp
    0x20d55ad: ret
    0x20d55ae: jmp    20d55c7
    0x20d55b0: mov    rbx,rax
    0x20d55b3: lea    rdi,[rsp+0x10]
    0x20d55b8: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20d55bd: mov    rdi,rbx
    0x20d55c0: call   1f76d40 <_Unwind_Resume@plt>
    0x20d55c5: jmp    20d55c7
    0x20d55c7: mov    rbx,rax
    0x20d55ca: lea    rdi,[rsp+0x38]
    0x20d55cf: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20d55d4: mov    rdi,rbx
    0x20d55d7: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x20d54f0";
}
// XP2 pending 0x20d55e0
bool GameCore::AI::GrantInfluenceTokenEffect::Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const {
    /* XP2 assembly
    0x20d55e0: push   r15
    0x20d55e2: push   r14
    0x20d55e4: push   r12
    0x20d55e6: push   rbx
    0x20d55e7: sub    rsp,0x28
    0x20d55eb: mov    rbx,rdx
    0x20d55ee: mov    r14,rsi
    0x20d55f1: test   rbx,rbx
    0x20d55f4: je     20d5613
    0x20d55f6: mov    rdi,QWORD PTR [r14+0x80]
    0x20d55fd: test   rdi,rdi
    0x20d5600: je     20d5617
    0x20d5602: call   1e05e60 <GameCore::Player::Instance::GetInfluence() const@plt>
    0x20d5607: mov    rdi,rax
    0x20d560a: call   1fb8b58 <GameCore::Player::Influence::GetPointsThreshold() const@plt>
    0x20d560f: mov    esi,eax
    0x20d5611: jmp    20d561c
    0x20d5613: xor    eax,eax
    0x20d5615: jmp    20d5694
    0x20d5617: mov    esi,0x1e
    0x20d561c: imul   esi,DWORD PTR [rbx+0x8]
    0x20d5620: lea    rbx,[rsp+0x10]
    0x20d5625: mov    rdi,rbx
    0x20d5628: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20d562d: mov    rax,QWORD PTR [rip+0x1a33b04]        # 3b09138 <GameCore::PSEUDOYIELD_INFLUENCE-0xf75c4>
    0x20d5634: mov    edx,DWORD PTR [rax]
    0x20d5636: mov    rcx,QWORD PTR [r14+0x80]
    0x20d563d: lea    r15,[rsp+0x18]
    0x20d5642: mov    r8d,0xffffffff
    0x20d5648: mov    rdi,r15
    0x20d564b: mov    rsi,rbx
    0x20d564e: call   1edd2c0 <GameCore::AI::ValueManager::NormalizePseudoYields(FixedPointT<8u>, GameCore::PseudoYieldTypes, GameCore::Player::Instance const*, GameCore::PlayerTypes)@plt>
    0x20d5653: movss  xmm0,DWORD PTR [r14+0xbc]
    0x20d565c: lea    r12,[rsp+0x8]
    0x20d5661: mov    rdi,r12
    0x20d5664: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x20d5669: mov    ecx,DWORD PTR [r14+0xb4]
    0x20d5670: lea    rbx,[rsp+0x20]
    0x20d5675: mov    rdi,rbx
    0x20d5678: mov    rsi,r15
    0x20d567b: mov    rdx,r12
    0x20d567e: call   1e6abf0 <GameCore::AI::ValueManager::DiscountFixedAmount(FixedPointT<8u>, FixedPointT<8u>, int)@plt>
    0x20d5683: mov    rdi,rbx
    0x20d5686: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x20d568b: add    DWORD PTR [r14+0xc0],eax
    0x20d5692: mov    al,0x1
    0x20d5694: add    rsp,0x28
    0x20d5698: pop    rbx
    0x20d5699: pop    r12
    0x20d569b: pop    r14
    0x20d569d: pop    r15
    0x20d569f: ret
    */
    throw "TODO: reconstruct 0x20d55e0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::GrantInfluenceTokenEffect::GrantInfluenceTokenData
// XP2 pending 0x20e0090
GameCore::AI::GrantInfluenceTokenEffect::GrantInfluenceTokenData::GrantInfluenceTokenData() {
    /* XP2 assembly
    0x20e0090: push   rbx
    0x20e0091: mov    rbx,rdi
    0x20e0094: call   1e100b0 <GameCore::AI::GameEffectAnalysis::AnalysisData::AnalysisData()@plt>
    0x20e0099: mov    rax,QWORD PTR [rip+0x1a3e9c8]        # 3b1ea68 <vtable for GameCore::AI::GrantInfluenceTokenEffect::GrantInfluenceTokenData+0x10b560>
    0x20e00a0: add    rax,0x10
    0x20e00a4: mov    QWORD PTR [rbx],rax
    0x20e00a7: pop    rbx
    0x20e00a8: ret
    */
    throw "TODO: reconstruct 0x20e0090";
}
// XP2 pending 0x20e2160
GameCore::AI::GrantInfluenceTokenEffect::GrantInfluenceTokenData::~GrantInfluenceTokenData() {
    /* XP2 assembly
    0x20e2160: push   rbx
    0x20e2161: mov    rbx,rdi
    0x20e2164: call   1e40870 <GameCore::AI::GameEffectAnalysis::AnalysisData::~AnalysisData()@plt>
    0x20e2169: mov    rdi,rbx
    0x20e216c: pop    rbx
    0x20e216d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x20e2160";
}
#endif // XP2 scaffold
