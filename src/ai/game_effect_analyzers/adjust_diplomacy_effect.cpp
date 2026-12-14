
#if 0 // XP2 scaffold
// GameCore::AI::AdjustDiplomacyEffect
// XP2 pending 0x20c4f20
GameCore::AI::GameEffectAnalysis::AnalysisData * GameCore::AI::AdjustDiplomacyEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    /* XP2 assembly
    0x20c4f20: push   rbp
    0x20c4f21: push   rbx
    0x20c4f22: sub    rsp,0x58
    0x20c4f26: xorps  xmm0,xmm0
    0x20c4f29: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x20c4f2e: lea    rdi,[rsp+0x38]
    0x20c4f33: lea    rdx,[rsp+0x10]
    0x20c4f38: call   1f46870 <GameEffects::ArgumentProcessor::ArgumentProcessor(std::__1::vector<GameEffects::ArgumentDefinition, GameEffects::Memory::Allocator<GameEffects::ArgumentDefinition> > const&, std::__1::shared_ptr<GameEffects::IModifierObject> const&)@plt>
    0x20c4f3d: lea    rdi,[rsp+0x10]
    0x20c4f42: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20c4f47: lea    rsi,[rip+0xdd3c68]        # 2e98bb6 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3486>
    0x20c4f4e: lea    rdi,[rsp+0x28]
    0x20c4f53: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x20c4f58: lea    rdi,[rsp+0x8]
    0x20c4f5d: xor    esi,esi
    0x20c4f5f: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20c4f64: mov    rdx,QWORD PTR [rsp+0x28]
    0x20c4f69: mov    rcx,QWORD PTR [rsp+0x30]
    0x20c4f6e: lea    rdi,[rsp+0x10]
    0x20c4f73: lea    rsi,[rsp+0x38]
    0x20c4f78: lea    r8,[rsp+0x8]
    0x20c4f7d: call   1ebcf80 <GameEffects::ArgumentProcessor::GetNumericValue(eastl::basic_string_view<char>, FixedPointT<8u> const&) const@plt>
    0x20c4f82: lea    rdi,[rsp+0x10]
    0x20c4f87: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x20c4f8c: mov    ebp,eax
    0x20c4f8e: test   ebp,ebp
    0x20c4f90: je     20c4fc8
    0x20c4f92: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x20c4f97: lea    rdx,[rip+0xd45e4a]        # 2e0ade8 <typeinfo name for GameCore::AI::GameCollectionAnalysis+0x48>
    0x20c4f9e: mov    edi,0x10
    0x20c4fa3: mov    ecx,0xa29
    0x20c4fa8: mov    r8d,0x33
    0x20c4fae: xor    r9d,r9d
    0x20c4fb1: mov    esi,eax
    0x20c4fb3: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x20c4fb8: mov    rbx,rax
    0x20c4fbb: mov    rdi,rbx
    0x20c4fbe: call   1e5bfa0 <GameCore::AI::AdjustDiplomacyEffect::DiplomacyData::DiplomacyData()@plt>
    0x20c4fc3: mov    DWORD PTR [rbx+0x8],ebp
    0x20c4fc6: jmp    20c4fca
    0x20c4fc8: xor    ebx,ebx
    0x20c4fca: lea    rdi,[rsp+0x38]
    0x20c4fcf: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20c4fd4: mov    rax,rbx
    0x20c4fd7: add    rsp,0x58
    0x20c4fdb: pop    rbx
    0x20c4fdc: pop    rbp
    0x20c4fdd: ret
    0x20c4fde: jmp    20c4ff7
    0x20c4fe0: mov    rbx,rax
    0x20c4fe3: lea    rdi,[rsp+0x10]
    0x20c4fe8: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20c4fed: mov    rdi,rbx
    0x20c4ff0: call   1f76d40 <_Unwind_Resume@plt>
    0x20c4ff5: jmp    20c4ff7
    0x20c4ff7: mov    rbx,rax
    0x20c4ffa: lea    rdi,[rsp+0x38]
    0x20c4fff: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20c5004: mov    rdi,rbx
    0x20c5007: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x20c4f20";
}
// XP2 pending 0x20c5010
bool GameCore::AI::AdjustDiplomacyEffect::Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const {
    /* XP2 assembly
    0x20c5010: test   rdx,rdx
    0x20c5013: setne  al
    0x20c5016: ret
    */
    throw "TODO: reconstruct 0x20c5010";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::AdjustDiplomacyEffect::DiplomacyData
// XP2 pending 0x20de460
GameCore::AI::AdjustDiplomacyEffect::DiplomacyData::DiplomacyData() {
    /* XP2 assembly
    0x20de460: push   rbx
    0x20de461: mov    rbx,rdi
    0x20de464: call   1e100b0 <GameCore::AI::GameEffectAnalysis::AnalysisData::AnalysisData()@plt>
    0x20de469: mov    rax,QWORD PTR [rip+0x1a3a3e8]        # 3b18858 <vtable for GameCore::AI::AdjustDiplomacyEffect::DiplomacyData+0x106c50>
    0x20de470: add    rax,0x10
    0x20de474: mov    QWORD PTR [rbx],rax
    0x20de477: pop    rbx
    0x20de478: ret
    */
    throw "TODO: reconstruct 0x20de460";
}
// XP2 pending 0x20e1370
GameCore::AI::AdjustDiplomacyEffect::DiplomacyData::~DiplomacyData() {
    /* XP2 assembly
    0x20e1370: push   rbx
    0x20e1371: mov    rbx,rdi
    0x20e1374: call   1e40870 <GameCore::AI::GameEffectAnalysis::AnalysisData::~AnalysisData()@plt>
    0x20e1379: mov    rdi,rbx
    0x20e137c: pop    rbx
    0x20e137d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x20e1370";
}
#endif // XP2 scaffold
