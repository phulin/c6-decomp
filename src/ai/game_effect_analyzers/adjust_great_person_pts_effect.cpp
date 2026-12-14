
#if 0 // XP2 scaffold
// GameCore::AI::AdjustGreatPersonPtsEffect
// XP2 pending 0x20c6260
GameCore::AI::GameEffectAnalysis::AnalysisData * GameCore::AI::AdjustGreatPersonPtsEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    /* XP2 assembly
    0x20c6260: push   rbp
    0x20c6261: push   r14
    0x20c6263: push   rbx
    0x20c6264: sub    rsp,0x60
    0x20c6268: xorps  xmm0,xmm0
    0x20c626b: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x20c6270: lea    rdi,[rsp+0x40]
    0x20c6275: lea    rdx,[rsp+0x10]
    0x20c627a: call   1f46870 <GameEffects::ArgumentProcessor::ArgumentProcessor(std::__1::vector<GameEffects::ArgumentDefinition, GameEffects::Memory::Allocator<GameEffects::ArgumentDefinition> > const&, std::__1::shared_ptr<GameEffects::IModifierObject> const&)@plt>
    0x20c627f: lea    rdi,[rsp+0x10]
    0x20c6284: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20c6289: lea    rsi,[rip+0xdd2926]        # 2e98bb6 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3486>
    0x20c6290: lea    rdi,[rsp+0x30]
    0x20c6295: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x20c629a: lea    rdi,[rsp+0x8]
    0x20c629f: xor    esi,esi
    0x20c62a1: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20c62a6: mov    rdx,QWORD PTR [rsp+0x30]
    0x20c62ab: mov    rcx,QWORD PTR [rsp+0x38]
    0x20c62b0: lea    rdi,[rsp+0x10]
    0x20c62b5: lea    rsi,[rsp+0x40]
    0x20c62ba: lea    r8,[rsp+0x8]
    0x20c62bf: call   1ebcf80 <GameEffects::ArgumentProcessor::GetNumericValue(eastl::basic_string_view<char>, FixedPointT<8u> const&) const@plt>
    0x20c62c4: lea    rdi,[rsp+0x10]
    0x20c62c9: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x20c62ce: mov    r14d,eax
    0x20c62d1: lea    rsi,[rip+0xd44bdc]        # 2e0aeb4 <typeinfo name for GameCore::AI::GameCollectionAnalysis+0x114>
    0x20c62d8: lea    rdi,[rsp+0x20]
    0x20c62dd: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x20c62e2: call   1f8abd0 <GameCore::Definitions::GetGreatPersonClassDefinitions()@plt>
    0x20c62e7: mov    rsi,QWORD PTR [rsp+0x20]
    0x20c62ec: mov    rdx,QWORD PTR [rsp+0x28]
    0x20c62f1: lea    rdi,[rsp+0x40]
    0x20c62f6: mov    r8d,0xffffffff
    0x20c62fc: mov    rcx,rax
    0x20c62ff: call   1e6ed90 <unsigned int GameEffects::ArgumentProcessor::GetDefinitionIndex<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatPersonClass> >(eastl::basic_string_view<char>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatPersonClass> const&, unsigned int) const@plt>
    0x20c6304: mov    ebp,eax
    0x20c6306: xor    ebx,ebx
    0x20c6308: test   r14d,r14d
    0x20c630b: je     20c634a
    0x20c630d: cmp    ebp,0xffffffff
    0x20c6310: je     20c634a
    0x20c6312: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x20c6317: lea    rdx,[rip+0xd44aca]        # 2e0ade8 <typeinfo name for GameCore::AI::GameCollectionAnalysis+0x48>
    0x20c631e: mov    edi,0x10
    0x20c6323: mov    ecx,0xb7c
    0x20c6328: mov    r8d,0x33
    0x20c632e: xor    r9d,r9d
    0x20c6331: mov    esi,eax
    0x20c6333: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x20c6338: mov    rbx,rax
    0x20c633b: mov    rdi,rbx
    0x20c633e: call   1ebb690 <GameCore::AI::AdjustGreatPersonPtsEffect::GreatPersonData::GreatPersonData()@plt>
    0x20c6343: mov    DWORD PTR [rbx+0xc],r14d
    0x20c6347: mov    DWORD PTR [rbx+0x8],ebp
    0x20c634a: lea    rdi,[rsp+0x40]
    0x20c634f: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20c6354: mov    rax,rbx
    0x20c6357: add    rsp,0x60
    0x20c635b: pop    rbx
    0x20c635c: pop    r14
    0x20c635e: pop    rbp
    0x20c635f: ret
    0x20c6360: jmp    20c6379
    0x20c6362: mov    rbx,rax
    0x20c6365: lea    rdi,[rsp+0x10]
    0x20c636a: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20c636f: mov    rdi,rbx
    0x20c6372: call   1f76d40 <_Unwind_Resume@plt>
    0x20c6377: jmp    20c6379
    0x20c6379: mov    rbx,rax
    0x20c637c: lea    rdi,[rsp+0x40]
    0x20c6381: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20c6386: mov    rdi,rbx
    0x20c6389: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x20c6260";
}
// XP2 pending 0x20c6390
bool GameCore::AI::AdjustGreatPersonPtsEffect::Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const {
    /* XP2 assembly
    0x20c6390: push   rbp
    0x20c6391: push   r15
    0x20c6393: push   r14
    0x20c6395: push   rbx
    0x20c6396: sub    rsp,0x28
    0x20c639a: mov    rbx,rdx
    0x20c639d: mov    r14,rsi
    0x20c63a0: test   rbx,rbx
    0x20c63a3: je     20c644b
    0x20c63a9: call   1f8abd0 <GameCore::Definitions::GetGreatPersonClassDefinitions()@plt>
    0x20c63ae: mov    esi,DWORD PTR [rbx+0x8]
    0x20c63b1: mov    rdi,rax
    0x20c63b4: call   1f60e30 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatPersonClass>::Find(unsigned int) const@plt>
    0x20c63b9: mov    rdi,rax
    0x20c63bc: call   1e81aa0 <GameCore::Definition::GreatPersonClass::GetPseudoYieldReference() const@plt>
    0x20c63c1: mov    rdi,rax
    0x20c63c4: call   1f413b0 <GameCore::Definition::PseudoYield::GetCollectionIndex() const@plt>
    0x20c63c9: mov    ebp,eax
    0x20c63cb: mov    esi,DWORD PTR [rbx+0xc]
    0x20c63ce: lea    r15,[rsp+0x18]
    0x20c63d3: mov    rdi,r15
    0x20c63d6: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20c63db: mov    rcx,QWORD PTR [r14+0x80]
    0x20c63e2: lea    rbx,[rsp+0x20]
    0x20c63e7: mov    r8d,0xffffffff
    0x20c63ed: mov    rdi,rbx
    0x20c63f0: mov    rsi,r15
    0x20c63f3: mov    edx,ebp
    0x20c63f5: call   1edd2c0 <GameCore::AI::ValueManager::NormalizePseudoYields(FixedPointT<8u>, GameCore::PseudoYieldTypes, GameCore::Player::Instance const*, GameCore::PlayerTypes)@plt>
    0x20c63fa: lea    r15,[rsp+0x8]
    0x20c63ff: mov    rdi,r15
    0x20c6402: mov    rsi,rbx
    0x20c6405: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x20c640a: movss  xmm0,DWORD PTR [r14+0xbc]
    0x20c6413: mov    rbx,rsp
    0x20c6416: mov    rdi,rbx
    0x20c6419: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x20c641e: mov    ecx,DWORD PTR [r14+0xb8]
    0x20c6425: lea    rbp,[rsp+0x10]
    0x20c642a: mov    rdi,rbp
    0x20c642d: mov    rsi,r15
    0x20c6430: mov    rdx,rbx
    0x20c6433: call   1f41710 <GameCore::AI::ValueManager::DiscountIncomeStream(FixedPointT<8u>, FixedPointT<8u>, int)@plt>
    0x20c6438: mov    rdi,rbp
    0x20c643b: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x20c6440: add    DWORD PTR [r14+0xc0],eax
    0x20c6447: mov    al,0x1
    0x20c6449: jmp    20c644d
    0x20c644b: xor    eax,eax
    0x20c644d: add    rsp,0x28
    0x20c6451: pop    rbx
    0x20c6452: pop    r14
    0x20c6454: pop    r15
    0x20c6456: pop    rbp
    0x20c6457: ret
    */
    throw "TODO: reconstruct 0x20c6390";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::AdjustGreatPersonPtsEffect::GreatPersonData
// XP2 pending 0x20de6b0
GameCore::AI::AdjustGreatPersonPtsEffect::GreatPersonData::GreatPersonData() {
    /* XP2 assembly
    0x20de6b0: push   rbx
    0x20de6b1: mov    rbx,rdi
    0x20de6b4: call   1e100b0 <GameCore::AI::GameEffectAnalysis::AnalysisData::AnalysisData()@plt>
    0x20de6b9: mov    rax,QWORD PTR [rip+0x1a32948]        # 3b11008 <vtable for GameCore::AI::AdjustGreatPersonPtsEffect::GreatPersonData+0xff180>
    0x20de6c0: add    rax,0x10
    0x20de6c4: mov    QWORD PTR [rbx],rax
    0x20de6c7: pop    rbx
    0x20de6c8: ret
    */
    throw "TODO: reconstruct 0x20de6b0";
}
// XP2 pending 0x20e14b0
GameCore::AI::AdjustGreatPersonPtsEffect::GreatPersonData::~GreatPersonData() {
    /* XP2 assembly
    0x20e14b0: push   rbx
    0x20e14b1: mov    rbx,rdi
    0x20e14b4: call   1e40870 <GameCore::AI::GameEffectAnalysis::AnalysisData::~AnalysisData()@plt>
    0x20e14b9: mov    rdi,rbx
    0x20e14bc: pop    rbx
    0x20e14bd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x20e14b0";
}
#endif // XP2 scaffold
