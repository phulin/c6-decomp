
#if 0 // XP2 scaffold
// GameCore::AI::AdjustDistrictPropertyEffect
// XP2 pending 0x20c5450
GameCore::AI::GameEffectAnalysis::AnalysisData * GameCore::AI::AdjustDistrictPropertyEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    /* XP2 assembly
    0x20c5450: push   rbp
    0x20c5451: push   rbx
    0x20c5452: sub    rsp,0x68
    0x20c5456: xorps  xmm0,xmm0
    0x20c5459: movaps XMMWORD PTR [rsp],xmm0
    0x20c545d: lea    rdi,[rsp+0x48]
    0x20c5462: mov    rdx,rsp
    0x20c5465: call   1f46870 <GameEffects::ArgumentProcessor::ArgumentProcessor(std::__1::vector<GameEffects::ArgumentDefinition, GameEffects::Memory::Allocator<GameEffects::ArgumentDefinition> > const&, std::__1::shared_ptr<GameEffects::IModifierObject> const&)@plt>
    0x20c546a: mov    rdi,rsp
    0x20c546d: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20c5472: lea    rsi,[rip+0xdd373d]        # 2e98bb6 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3486>
    0x20c5479: lea    rdi,[rsp+0x38]
    0x20c547e: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x20c5483: lea    rdi,[rsp+0x20]
    0x20c5488: xor    esi,esi
    0x20c548a: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20c548f: mov    rdx,QWORD PTR [rsp+0x38]
    0x20c5494: mov    rcx,QWORD PTR [rsp+0x40]
    0x20c5499: mov    rdi,rsp
    0x20c549c: lea    rsi,[rsp+0x48]
    0x20c54a1: lea    r8,[rsp+0x20]
    0x20c54a6: call   1ebcf80 <GameEffects::ArgumentProcessor::GetNumericValue(eastl::basic_string_view<char>, FixedPointT<8u> const&) const@plt>
    0x20c54ab: mov    rdi,rsp
    0x20c54ae: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x20c54b3: mov    ebp,eax
    0x20c54b5: lea    rsi,[rip+0xdd55f3]        # 2e9aaaf <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x537f>
    0x20c54bc: lea    rdi,[rsp+0x28]
    0x20c54c1: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x20c54c6: mov    rdx,QWORD PTR [rsp+0x28]
    0x20c54cb: mov    rcx,QWORD PTR [rsp+0x30]
    0x20c54d0: mov    rdi,rsp
    0x20c54d3: lea    rsi,[rsp+0x48]
    0x20c54d8: xor    r8d,r8d
    0x20c54db: call   1e1f8d0 <GameEffects::ArgumentProcessor::GetStringValue(eastl::basic_string_view<char>, char const*) const@plt>
    0x20c54e0: test   ebp,ebp
    0x20c54e2: je     20c554c
    0x20c54e4: mov    al,BYTE PTR [rsp]
    0x20c54e7: test   al,0x1
    0x20c54e9: je     20c5542
    0x20c54eb: mov    rax,QWORD PTR [rsp+0x8]
    0x20c54f0: test   rax,rax
    0x20c54f3: je     20c554c
    0x20c54f5: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x20c54fa: lea    rdx,[rip+0xd458e7]        # 2e0ade8 <typeinfo name for GameCore::AI::GameCollectionAnalysis+0x48>
    0x20c5501: mov    edi,0x10
    0x20c5506: mov    ecx,0xa8e
    0x20c550b: mov    r8d,0x33
    0x20c5511: xor    r9d,r9d
    0x20c5514: mov    esi,eax
    0x20c5516: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x20c551b: mov    rbx,rax
    0x20c551e: mov    rdi,rbx
    0x20c5521: call   1f417c0 <GameCore::AI::AdjustDistrictPropertyEffect::DistrictPropertyData::DistrictPropertyData()@plt>
    0x20c5526: mov    DWORD PTR [rbx+0xc],ebp
    0x20c5529: test   BYTE PTR [rsp],0x1
    0x20c552d: lea    rdi,[rsp+0x1]
    0x20c5532: cmovne rdi,QWORD PTR [rsp+0x10]
    0x20c5538: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x20c553d: mov    DWORD PTR [rbx+0x8],eax
    0x20c5540: jmp    20c554e
    0x20c5542: shr    al,1
    0x20c5544: movzx  eax,al
    0x20c5547: test   rax,rax
    0x20c554a: jne    20c54f5
    0x20c554c: xor    ebx,ebx
    0x20c554e: mov    rdi,rsp
    0x20c5551: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x20c5556: lea    rdi,[rsp+0x48]
    0x20c555b: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20c5560: mov    rax,rbx
    0x20c5563: add    rsp,0x68
    0x20c5567: pop    rbx
    0x20c5568: pop    rbp
    0x20c5569: ret
    0x20c556a: jmp    20c558e
    0x20c556c: mov    rbx,rax
    0x20c556f: mov    rdi,rsp
    0x20c5572: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20c5577: mov    rdi,rbx
    0x20c557a: call   1f76d40 <_Unwind_Resume@plt>
    0x20c557f: mov    rbx,rax
    0x20c5582: mov    rdi,rsp
    0x20c5585: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x20c558a: jmp    20c5591
    0x20c558c: jmp    20c558e
    0x20c558e: mov    rbx,rax
    0x20c5591: lea    rdi,[rsp+0x48]
    0x20c5596: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20c559b: mov    rdi,rbx
    0x20c559e: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x20c5450";
}
// XP2 pending 0x20c5760
bool GameCore::AI::AdjustDistrictPropertyEffect::Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const {
    /* XP2 assembly
    0x20c5760: test   rdx,rdx
    0x20c5763: setne  al
    0x20c5766: ret
    */
    throw "TODO: reconstruct 0x20c5760";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::AdjustDistrictPropertyEffect::DistrictPropertyData
// XP2 pending 0x20de5d0
GameCore::AI::AdjustDistrictPropertyEffect::DistrictPropertyData::DistrictPropertyData() {
    /* XP2 assembly
    0x20de5d0: push   rbx
    0x20de5d1: mov    rbx,rdi
    0x20de5d4: call   1e100b0 <GameCore::AI::GameEffectAnalysis::AnalysisData::AnalysisData()@plt>
    0x20de5d9: mov    rax,QWORD PTR [rip+0x1a32538]        # 3b10b18 <vtable for GameCore::AI::AdjustDistrictPropertyEffect::DistrictPropertyData+0xfee50>
    0x20de5e0: add    rax,0x10
    0x20de5e4: mov    QWORD PTR [rbx],rax
    0x20de5e7: pop    rbx
    0x20de5e8: ret
    */
    throw "TODO: reconstruct 0x20de5d0";
}
// XP2 pending 0x20e13d0
GameCore::AI::AdjustDistrictPropertyEffect::DistrictPropertyData::~DistrictPropertyData() {
    /* XP2 assembly
    0x20e13d0: push   rbx
    0x20e13d1: mov    rbx,rdi
    0x20e13d4: call   1e40870 <GameCore::AI::GameEffectAnalysis::AnalysisData::~AnalysisData()@plt>
    0x20e13d9: mov    rdi,rbx
    0x20e13dc: pop    rbx
    0x20e13dd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x20e13d0";
}
#endif // XP2 scaffold
