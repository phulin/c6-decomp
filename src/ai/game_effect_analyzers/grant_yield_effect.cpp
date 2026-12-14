
#if 0 // XP2 scaffold
// GameCore::AI::GrantYieldEffect
// XP2 pending 0x20d6630
GameCore::AI::GameEffectAnalysis::AnalysisData * GameCore::AI::GrantYieldEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    /* XP2 assembly
    0x20d6630: push   rbp
    0x20d6631: push   r14
    0x20d6633: push   rbx
    0x20d6634: sub    rsp,0x60
    0x20d6638: xorps  xmm0,xmm0
    0x20d663b: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x20d6640: lea    rdi,[rsp+0x40]
    0x20d6645: lea    rdx,[rsp+0x10]
    0x20d664a: call   1f46870 <GameEffects::ArgumentProcessor::ArgumentProcessor(std::__1::vector<GameEffects::ArgumentDefinition, GameEffects::Memory::Allocator<GameEffects::ArgumentDefinition> > const&, std::__1::shared_ptr<GameEffects::IModifierObject> const&)@plt>
    0x20d664f: lea    rdi,[rsp+0x10]
    0x20d6654: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20d6659: lea    rsi,[rip+0xdc2556]        # 2e98bb6 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3486>
    0x20d6660: lea    rdi,[rsp+0x30]
    0x20d6665: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x20d666a: lea    rdi,[rsp+0x8]
    0x20d666f: xor    esi,esi
    0x20d6671: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20d6676: mov    rdx,QWORD PTR [rsp+0x30]
    0x20d667b: mov    rcx,QWORD PTR [rsp+0x38]
    0x20d6680: lea    rdi,[rsp+0x10]
    0x20d6685: lea    rsi,[rsp+0x40]
    0x20d668a: lea    r8,[rsp+0x8]
    0x20d668f: call   1ebcf80 <GameEffects::ArgumentProcessor::GetNumericValue(eastl::basic_string_view<char>, FixedPointT<8u> const&) const@plt>
    0x20d6694: lea    rdi,[rsp+0x10]
    0x20d6699: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x20d669e: mov    r14d,eax
    0x20d66a1: lea    rsi,[rip+0xdc0a6c]        # 2e97114 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x19e4>
    0x20d66a8: lea    rdi,[rsp+0x20]
    0x20d66ad: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x20d66b2: call   1f5ee30 <GameCore::Definitions::GetYieldDefinitions()@plt>
    0x20d66b7: mov    rsi,QWORD PTR [rsp+0x20]
    0x20d66bc: mov    rdx,QWORD PTR [rsp+0x28]
    0x20d66c1: lea    rdi,[rsp+0x40]
    0x20d66c6: mov    r8d,0xffffffff
    0x20d66cc: mov    rcx,rax
    0x20d66cf: call   1f04d70 <unsigned int GameEffects::ArgumentProcessor::GetDefinitionIndex<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> >(eastl::basic_string_view<char>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> const&, unsigned int) const@plt>
    0x20d66d4: mov    ebp,eax
    0x20d66d6: xor    ebx,ebx
    0x20d66d8: test   r14d,r14d
    0x20d66db: je     20d671a
    0x20d66dd: cmp    ebp,0xffffffff
    0x20d66e0: je     20d671a
    0x20d66e2: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x20d66e7: lea    rdx,[rip+0xd346fa]        # 2e0ade8 <typeinfo name for GameCore::AI::GameCollectionAnalysis+0x48>
    0x20d66ee: mov    edi,0x10
    0x20d66f3: mov    ecx,0x1c71
    0x20d66f8: mov    r8d,0x33
    0x20d66fe: xor    r9d,r9d
    0x20d6701: mov    esi,eax
    0x20d6703: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x20d6708: mov    rbx,rax
    0x20d670b: mov    rdi,rbx
    0x20d670e: call   1e19db0 <GameCore::AI::GrantYieldEffect::GrantYieldData::GrantYieldData()@plt>
    0x20d6713: mov    DWORD PTR [rbx+0x8],r14d
    0x20d6717: mov    DWORD PTR [rbx+0xc],ebp
    0x20d671a: lea    rdi,[rsp+0x40]
    0x20d671f: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20d6724: mov    rax,rbx
    0x20d6727: add    rsp,0x60
    0x20d672b: pop    rbx
    0x20d672c: pop    r14
    0x20d672e: pop    rbp
    0x20d672f: ret
    0x20d6730: jmp    20d6749
    0x20d6732: mov    rbx,rax
    0x20d6735: lea    rdi,[rsp+0x10]
    0x20d673a: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20d673f: mov    rdi,rbx
    0x20d6742: call   1f76d40 <_Unwind_Resume@plt>
    0x20d6747: jmp    20d6749
    0x20d6749: mov    rbx,rax
    0x20d674c: lea    rdi,[rsp+0x40]
    0x20d6751: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20d6756: mov    rdi,rbx
    0x20d6759: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x20d6630";
}
// XP2 pending 0x20d6760
bool GameCore::AI::GrantYieldEffect::Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const {
    /* XP2 assembly
    0x20d6760: push   r15
    0x20d6762: push   r14
    0x20d6764: push   r12
    0x20d6766: push   rbx
    0x20d6767: sub    rsp,0x28
    0x20d676b: mov    rbx,rdx
    0x20d676e: mov    r14,rsi
    0x20d6771: test   rbx,rbx
    0x20d6774: je     20d67e3
    0x20d6776: mov    esi,DWORD PTR [rbx+0x8]
    0x20d6779: lea    r15,[rsp+0x10]
    0x20d677e: mov    rdi,r15
    0x20d6781: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20d6786: mov    edx,DWORD PTR [rbx+0xc]
    0x20d6789: mov    rcx,QWORD PTR [r14+0x80]
    0x20d6790: lea    r12,[rsp+0x18]
    0x20d6795: mov    rdi,r12
    0x20d6798: mov    rsi,r15
    0x20d679b: call   1e09920 <GameCore::AI::ValueManager::NormalizeYields(FixedPointT<8u>, GameCore::YieldTypes, GameCore::Player::Instance const*)@plt>
    0x20d67a0: movss  xmm0,DWORD PTR [r14+0xbc]
    0x20d67a9: lea    r15,[rsp+0x8]
    0x20d67ae: mov    rdi,r15
    0x20d67b1: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x20d67b6: mov    ecx,DWORD PTR [r14+0xb4]
    0x20d67bd: lea    rbx,[rsp+0x20]
    0x20d67c2: mov    rdi,rbx
    0x20d67c5: mov    rsi,r12
    0x20d67c8: mov    rdx,r15
    0x20d67cb: call   1e6abf0 <GameCore::AI::ValueManager::DiscountFixedAmount(FixedPointT<8u>, FixedPointT<8u>, int)@plt>
    0x20d67d0: mov    rdi,rbx
    0x20d67d3: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x20d67d8: add    DWORD PTR [r14+0xc0],eax
    0x20d67df: mov    al,0x1
    0x20d67e1: jmp    20d67e5
    0x20d67e3: xor    eax,eax
    0x20d67e5: add    rsp,0x28
    0x20d67e9: pop    rbx
    0x20d67ea: pop    r12
    0x20d67ec: pop    r14
    0x20d67ee: pop    r15
    0x20d67f0: ret
    */
    throw "TODO: reconstruct 0x20d6760";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::GrantYieldEffect::GrantYieldData
// XP2 pending 0x20e01a0
GameCore::AI::GrantYieldEffect::GrantYieldData::GrantYieldData() {
    /* XP2 assembly
    0x20e01a0: push   rbx
    0x20e01a1: mov    rbx,rdi
    0x20e01a4: call   1e100b0 <GameCore::AI::GameEffectAnalysis::AnalysisData::AnalysisData()@plt>
    0x20e01a9: mov    rax,QWORD PTR [rip+0x1a27690]        # 3b07840 <vtable for GameCore::AI::GrantYieldEffect::GrantYieldData+0xf4178>
    0x20e01b0: add    rax,0x10
    0x20e01b4: mov    QWORD PTR [rbx],rax
    0x20e01b7: pop    rbx
    0x20e01b8: ret
    */
    throw "TODO: reconstruct 0x20e01a0";
}
// XP2 pending 0x20e2240
GameCore::AI::GrantYieldEffect::GrantYieldData::~GrantYieldData() {
    /* XP2 assembly
    0x20e2240: push   rbx
    0x20e2241: mov    rbx,rdi
    0x20e2244: call   1e40870 <GameCore::AI::GameEffectAnalysis::AnalysisData::~AnalysisData()@plt>
    0x20e2249: mov    rdi,rbx
    0x20e224c: pop    rbx
    0x20e224d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x20e2240";
}
#endif // XP2 scaffold
