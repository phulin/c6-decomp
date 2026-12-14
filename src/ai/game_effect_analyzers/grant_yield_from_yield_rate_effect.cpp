
#if 0 // XP2 scaffold
// GameCore::AI::GrantYieldFromYieldRateEffect
// XP2 pending 0x20d6800
GameCore::AI::GameEffectAnalysis::AnalysisData * GameCore::AI::GrantYieldFromYieldRateEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    /* XP2 assembly
    0x20d6800: push   rbp
    0x20d6801: push   r15
    0x20d6803: push   r14
    0x20d6805: push   rbx
    0x20d6806: sub    rsp,0x78
    0x20d680a: xorps  xmm0,xmm0
    0x20d680d: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x20d6812: lea    rdi,[rsp+0x58]
    0x20d6817: lea    rdx,[rsp+0x10]
    0x20d681c: call   1f46870 <GameEffects::ArgumentProcessor::ArgumentProcessor(std::__1::vector<GameEffects::ArgumentDefinition, GameEffects::Memory::Allocator<GameEffects::ArgumentDefinition> > const&, std::__1::shared_ptr<GameEffects::IModifierObject> const&)@plt>
    0x20d6821: lea    rdi,[rsp+0x10]
    0x20d6826: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20d682b: lea    rsi,[rip+0xe8ffcf]        # 2f66801 <Serialization::CurrentVersion+0x19d>
    0x20d6832: lea    rdi,[rsp+0x48]
    0x20d6837: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x20d683c: lea    rdi,[rsp+0x8]
    0x20d6841: xor    esi,esi
    0x20d6843: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20d6848: mov    rdx,QWORD PTR [rsp+0x48]
    0x20d684d: mov    rcx,QWORD PTR [rsp+0x50]
    0x20d6852: lea    rdi,[rsp+0x10]
    0x20d6857: lea    rsi,[rsp+0x58]
    0x20d685c: lea    r8,[rsp+0x8]
    0x20d6861: call   1ebcf80 <GameEffects::ArgumentProcessor::GetNumericValue(eastl::basic_string_view<char>, FixedPointT<8u> const&) const@plt>
    0x20d6866: lea    rdi,[rsp+0x10]
    0x20d686b: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x20d6870: mov    r14d,eax
    0x20d6873: lea    rsi,[rip+0xd34719]        # 2e0af93 <typeinfo name for GameCore::AI::GameCollectionAnalysis+0x1f3>
    0x20d687a: lea    rdi,[rsp+0x38]
    0x20d687f: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x20d6884: call   1f5ee30 <GameCore::Definitions::GetYieldDefinitions()@plt>
    0x20d6889: mov    rsi,QWORD PTR [rsp+0x38]
    0x20d688e: mov    rdx,QWORD PTR [rsp+0x40]
    0x20d6893: lea    rdi,[rsp+0x58]
    0x20d6898: mov    r8d,0xffffffff
    0x20d689e: mov    rcx,rax
    0x20d68a1: call   1f04d70 <unsigned int GameEffects::ArgumentProcessor::GetDefinitionIndex<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> >(eastl::basic_string_view<char>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> const&, unsigned int) const@plt>
    0x20d68a6: mov    r15d,eax
    0x20d68a9: lea    rsi,[rip+0xd346f0]        # 2e0afa0 <typeinfo name for GameCore::AI::GameCollectionAnalysis+0x200>
    0x20d68b0: lea    rdi,[rsp+0x28]
    0x20d68b5: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x20d68ba: call   1f5ee30 <GameCore::Definitions::GetYieldDefinitions()@plt>
    0x20d68bf: mov    rsi,QWORD PTR [rsp+0x28]
    0x20d68c4: mov    rdx,QWORD PTR [rsp+0x30]
    0x20d68c9: lea    rdi,[rsp+0x58]
    0x20d68ce: mov    r8d,0xffffffff
    0x20d68d4: mov    rcx,rax
    0x20d68d7: call   1f04d70 <unsigned int GameEffects::ArgumentProcessor::GetDefinitionIndex<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> >(eastl::basic_string_view<char>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> const&, unsigned int) const@plt>
    0x20d68dc: mov    ebx,eax
    0x20d68de: xor    ebp,ebp
    0x20d68e0: test   r14d,r14d
    0x20d68e3: je     20d692c
    0x20d68e5: cmp    r15d,0xffffffff
    0x20d68e9: je     20d692c
    0x20d68eb: cmp    ebx,0xffffffff
    0x20d68ee: je     20d692c
    0x20d68f0: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x20d68f5: lea    rdx,[rip+0xd344ec]        # 2e0ade8 <typeinfo name for GameCore::AI::GameCollectionAnalysis+0x48>
    0x20d68fc: mov    edi,0x18
    0x20d6901: mov    ecx,0x1c90
    0x20d6906: mov    r8d,0x33
    0x20d690c: xor    r9d,r9d
    0x20d690f: mov    esi,eax
    0x20d6911: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x20d6916: mov    rbp,rax
    0x20d6919: mov    rdi,rbp
    0x20d691c: call   1f39860 <GameCore::AI::GrantYieldFromYieldRateEffect::GrantYieldData::GrantYieldData()@plt>
    0x20d6921: mov    DWORD PTR [rbp+0x8],r14d
    0x20d6925: mov    DWORD PTR [rbp+0xc],r15d
    0x20d6929: mov    DWORD PTR [rbp+0x10],ebx
    0x20d692c: lea    rdi,[rsp+0x58]
    0x20d6931: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20d6936: mov    rax,rbp
    0x20d6939: add    rsp,0x78
    0x20d693d: pop    rbx
    0x20d693e: pop    r14
    0x20d6940: pop    r15
    0x20d6942: pop    rbp
    0x20d6943: ret
    0x20d6944: jmp    20d695f
    0x20d6946: mov    rbx,rax
    0x20d6949: lea    rdi,[rsp+0x10]
    0x20d694e: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20d6953: mov    rdi,rbx
    0x20d6956: call   1f76d40 <_Unwind_Resume@plt>
    0x20d695b: jmp    20d695f
    0x20d695d: jmp    20d695f
    0x20d695f: mov    rbx,rax
    0x20d6962: lea    rdi,[rsp+0x58]
    0x20d6967: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20d696c: mov    rdi,rbx
    0x20d696f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x20d6800";
}
// XP2 pending 0x20d6980
bool GameCore::AI::GrantYieldFromYieldRateEffect::Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const {
    /* XP2 assembly
    0x20d6980: push   rbp
    0x20d6981: push   r15
    0x20d6983: push   r14
    0x20d6985: push   r13
    0x20d6987: push   r12
    0x20d6989: push   rbx
    0x20d698a: sub    rsp,0x38
    0x20d698e: mov    rbp,rdx
    0x20d6991: mov    rbx,rsi
    0x20d6994: test   rbp,rbp
    0x20d6997: je     20d6a4b
    0x20d699d: mov    rsi,QWORD PTR [rbx+0x80]
    0x20d69a4: mov    r14b,0x1
    0x20d69a7: test   rsi,rsi
    0x20d69aa: je     20d6a4e
    0x20d69b0: mov    edx,DWORD PTR [rbp+0x10]
    0x20d69b3: lea    r15,[rsp+0x28]
    0x20d69b8: mov    rdi,r15
    0x20d69bb: call   1f16aa0 <GameCore::Player::Instance::GetYieldRate(GameCore::YieldTypes) const@plt>
    0x20d69c0: mov    esi,DWORD PTR [rbp+0x8]
    0x20d69c3: lea    r12,[rsp+0x8]
    0x20d69c8: mov    rdi,r12
    0x20d69cb: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20d69d0: lea    r13,[rsp+0x30]
    0x20d69d5: mov    rdi,r13
    0x20d69d8: mov    rsi,r15
    0x20d69db: mov    rdx,r12
    0x20d69de: call   1e67fc0 <FixedPointT<8u>::operator*(FixedPointT<8u> const&) const@plt>
    0x20d69e3: lea    r15,[rsp+0x18]
    0x20d69e8: mov    rdi,r15
    0x20d69eb: mov    rsi,r13
    0x20d69ee: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x20d69f3: mov    edx,DWORD PTR [rbp+0xc]
    0x20d69f6: mov    rcx,QWORD PTR [rbx+0x80]
    0x20d69fd: lea    r12,[rsp+0x20]
    0x20d6a02: mov    rdi,r12
    0x20d6a05: mov    rsi,r15
    0x20d6a08: call   1e09920 <GameCore::AI::ValueManager::NormalizeYields(FixedPointT<8u>, GameCore::YieldTypes, GameCore::Player::Instance const*)@plt>
    0x20d6a0d: movss  xmm0,DWORD PTR [rbx+0xbc]
    0x20d6a15: lea    r15,[rsp+0x10]
    0x20d6a1a: mov    rdi,r15
    0x20d6a1d: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x20d6a22: mov    ecx,DWORD PTR [rbx+0xb4]
    0x20d6a28: lea    rbp,[rsp+0x8]
    0x20d6a2d: mov    rdi,rbp
    0x20d6a30: mov    rsi,r12
    0x20d6a33: mov    rdx,r15
    0x20d6a36: call   1e6abf0 <GameCore::AI::ValueManager::DiscountFixedAmount(FixedPointT<8u>, FixedPointT<8u>, int)@plt>
    0x20d6a3b: mov    rdi,rbp
    0x20d6a3e: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x20d6a43: add    DWORD PTR [rbx+0xc0],eax
    0x20d6a49: jmp    20d6a4e
    0x20d6a4b: xor    r14d,r14d
    0x20d6a4e: mov    eax,r14d
    0x20d6a51: add    rsp,0x38
    0x20d6a55: pop    rbx
    0x20d6a56: pop    r12
    0x20d6a58: pop    r13
    0x20d6a5a: pop    r14
    0x20d6a5c: pop    r15
    0x20d6a5e: pop    rbp
    0x20d6a5f: ret
    */
    throw "TODO: reconstruct 0x20d6980";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::GrantYieldFromYieldRateEffect::GrantYieldData
// XP2 pending 0x20e01c0
GameCore::AI::GrantYieldFromYieldRateEffect::GrantYieldData::GrantYieldData() {
    /* XP2 assembly
    0x20e01c0: push   rbx
    0x20e01c1: mov    rbx,rdi
    0x20e01c4: call   1e100b0 <GameCore::AI::GameEffectAnalysis::AnalysisData::AnalysisData()@plt>
    0x20e01c9: mov    rax,QWORD PTR [rip+0x1a270f8]        # 3b072c8 <vtable for GameCore::AI::GrantYieldFromYieldRateEffect::GrantYieldData+0xf3bc0>
    0x20e01d0: add    rax,0x10
    0x20e01d4: mov    QWORD PTR [rbx],rax
    0x20e01d7: pop    rbx
    0x20e01d8: ret
    */
    throw "TODO: reconstruct 0x20e01c0";
}
// XP2 pending 0x20e2260
GameCore::AI::GrantYieldFromYieldRateEffect::GrantYieldData::~GrantYieldData() {
    /* XP2 assembly
    0x20e2260: push   rbx
    0x20e2261: mov    rbx,rdi
    0x20e2264: call   1e40870 <GameCore::AI::GameEffectAnalysis::AnalysisData::~AnalysisData()@plt>
    0x20e2269: mov    rdi,rbx
    0x20e226c: pop    rbx
    0x20e226d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x20e2260";
}
#endif // XP2 scaffold
