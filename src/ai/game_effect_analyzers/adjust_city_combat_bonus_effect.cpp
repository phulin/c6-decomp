
#if 0 // XP2 scaffold
// GameCore::AI::AdjustCityCombatBonusEffect
// XP2 pending 0x20bff30
GameCore::AI::GameEffectAnalysis::AnalysisData * GameCore::AI::AdjustCityCombatBonusEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    /* XP2 assembly
    0x20bff30: push   rbp
    0x20bff31: push   rbx
    0x20bff32: sub    rsp,0x58
    0x20bff36: xorps  xmm0,xmm0
    0x20bff39: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x20bff3e: lea    rdi,[rsp+0x38]
    0x20bff43: lea    rdx,[rsp+0x10]
    0x20bff48: call   1f46870 <GameEffects::ArgumentProcessor::ArgumentProcessor(std::__1::vector<GameEffects::ArgumentDefinition, GameEffects::Memory::Allocator<GameEffects::ArgumentDefinition> > const&, std::__1::shared_ptr<GameEffects::IModifierObject> const&)@plt>
    0x20bff4d: lea    rdi,[rsp+0x10]
    0x20bff52: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20bff57: lea    rsi,[rip+0xdd8c58]        # 2e98bb6 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3486>
    0x20bff5e: lea    rdi,[rsp+0x28]
    0x20bff63: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x20bff68: lea    rdi,[rsp+0x8]
    0x20bff6d: xor    esi,esi
    0x20bff6f: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20bff74: mov    rdx,QWORD PTR [rsp+0x28]
    0x20bff79: mov    rcx,QWORD PTR [rsp+0x30]
    0x20bff7e: lea    rdi,[rsp+0x10]
    0x20bff83: lea    rsi,[rsp+0x38]
    0x20bff88: lea    r8,[rsp+0x8]
    0x20bff8d: call   1ebcf80 <GameEffects::ArgumentProcessor::GetNumericValue(eastl::basic_string_view<char>, FixedPointT<8u> const&) const@plt>
    0x20bff92: lea    rdi,[rsp+0x10]
    0x20bff97: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x20bff9c: mov    ebp,eax
    0x20bff9e: test   ebp,ebp
    0x20bffa0: je     20bffd8
    0x20bffa2: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x20bffa7: lea    rdx,[rip+0xd4ae3a]        # 2e0ade8 <typeinfo name for GameCore::AI::GameCollectionAnalysis+0x48>
    0x20bffae: mov    edi,0x10
    0x20bffb3: mov    ecx,0x450
    0x20bffb8: mov    r8d,0x33
    0x20bffbe: xor    r9d,r9d
    0x20bffc1: mov    esi,eax
    0x20bffc3: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x20bffc8: mov    rbx,rax
    0x20bffcb: mov    rdi,rbx
    0x20bffce: call   1f372b0 <GameCore::AI::AdjustCityCombatBonusEffect::CityCombatData::CityCombatData()@plt>
    0x20bffd3: mov    DWORD PTR [rbx+0x8],ebp
    0x20bffd6: jmp    20bffda
    0x20bffd8: xor    ebx,ebx
    0x20bffda: lea    rdi,[rsp+0x38]
    0x20bffdf: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20bffe4: mov    rax,rbx
    0x20bffe7: add    rsp,0x58
    0x20bffeb: pop    rbx
    0x20bffec: pop    rbp
    0x20bffed: ret
    0x20bffee: jmp    20c0007
    0x20bfff0: mov    rbx,rax
    0x20bfff3: lea    rdi,[rsp+0x10]
    0x20bfff8: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20bfffd: mov    rdi,rbx
    0x20c0000: call   1f76d40 <_Unwind_Resume@plt>
    0x20c0005: jmp    20c0007
    0x20c0007: mov    rbx,rax
    0x20c000a: lea    rdi,[rsp+0x38]
    0x20c000f: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20c0014: mov    rdi,rbx
    0x20c0017: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x20bff30";
}
// XP2 pending 0x20c0020
bool GameCore::AI::AdjustCityCombatBonusEffect::Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const {
    /* XP2 assembly
    0x20c0020: push   rbp
    0x20c0021: push   r15
    0x20c0023: push   r14
    0x20c0025: push   r13
    0x20c0027: push   r12
    0x20c0029: push   rbx
    0x20c002a: sub    rsp,0x28
    0x20c002e: mov    rbp,rdx
    0x20c0031: mov    rbx,rsi
    0x20c0034: test   rbp,rbp
    0x20c0037: je     20c010f
    0x20c003d: mov    rdi,QWORD PTR [rbx+0x80]
    0x20c0044: test   rdi,rdi
    0x20c0047: je     20c010f
    0x20c004d: mov    r14b,0x1
    0x20c0050: cmp    QWORD PTR [rbx+0x70],0x0
    0x20c0055: je     20c0112
    0x20c005b: call   1e1c4f0 <GameCore::Player::Instance::GetTargets() const@plt>
    0x20c0060: mov    rdi,rax
    0x20c0063: call   1ef03a0 <GameCore::AI::Targets::GetKnowledgeBase() const@plt>
    0x20c0068: mov    r15,rax
    0x20c006b: mov    rsi,QWORD PTR [rbx+0x70]
    0x20c006f: lea    r12,[rsp+0x20]
    0x20c0074: mov    rdi,r12
    0x20c0077: call   1fb23b0 <GameCore::City::IInstance::GetComponentID() const@plt>
    0x20c007c: mov    rdi,r15
    0x20c007f: mov    rsi,r12
    0x20c0082: call   1f2e2e0 <GameCore::AI::CivKnowledge::GetKnownCity(GameCore::Player::CityID) const@plt>
    0x20c0087: test   rax,rax
    0x20c008a: je     20c0112
    0x20c0090: mov    rdx,QWORD PTR [rbx+0x80]
    0x20c0097: lea    r15,[rsp+0x10]
    0x20c009c: mov    rdi,r15
    0x20c009f: mov    rsi,rax
    0x20c00a2: call   1e08a70 <GameCore::AI::ValueManager::CityValue(GameCore::AI::CityKnowledge const&, GameCore::Player::Instance const*)@plt>
    0x20c00a7: lea    r12,[rsp+0x8]
    0x20c00ac: movss  xmm0,DWORD PTR [rip+0xd3dad0]        # 2dfdb84 <typeinfo name for std::__1::__function::__base<GameCore::AI::OffTurnProcessingStatus ()>+0x54>
    0x20c00b4: mov    rdi,r12
    0x20c00b7: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x20c00bc: lea    r13,[rsp+0x18]
    0x20c00c1: mov    rdi,r13
    0x20c00c4: mov    rsi,r15
    0x20c00c7: mov    rdx,r12
    0x20c00ca: call   1e67fc0 <FixedPointT<8u>::operator*(FixedPointT<8u> const&) const@plt>
    0x20c00cf: movsxd rax,DWORD PTR [rbp+0x8]
    0x20c00d3: imul   rsi,rax,0x66666667
    0x20c00da: mov    rax,rsi
    0x20c00dd: shr    rax,0x3f
    0x20c00e1: sar    rsi,0x22
    0x20c00e5: add    esi,eax
    0x20c00e7: lea    rbp,[rsp+0x8]
    0x20c00ec: mov    rdi,rbp
    0x20c00ef: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20c00f4: mov    rdi,r13
    0x20c00f7: mov    rsi,rbp
    0x20c00fa: call   1f43590 <FixedPointT<8u>::operator*=(FixedPointT<8u> const&)@plt>
    0x20c00ff: mov    rdi,r13
    0x20c0102: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x20c0107: add    DWORD PTR [rbx+0xc0],eax
    0x20c010d: jmp    20c0112
    0x20c010f: xor    r14d,r14d
    0x20c0112: mov    eax,r14d
    0x20c0115: add    rsp,0x28
    0x20c0119: pop    rbx
    0x20c011a: pop    r12
    0x20c011c: pop    r13
    0x20c011e: pop    r14
    0x20c0120: pop    r15
    0x20c0122: pop    rbp
    0x20c0123: ret
    */
    throw "TODO: reconstruct 0x20c0020";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::AdjustCityCombatBonusEffect::CityCombatData
// XP2 pending 0x20ddba0
GameCore::AI::AdjustCityCombatBonusEffect::CityCombatData::CityCombatData() {
    /* XP2 assembly
    0x20ddba0: push   rbx
    0x20ddba1: mov    rbx,rdi
    0x20ddba4: call   1e100b0 <GameCore::AI::GameEffectAnalysis::AnalysisData::AnalysisData()@plt>
    0x20ddba9: mov    rax,QWORD PTR [rip+0x1a29d90]        # 3b07940 <vtable for GameCore::AI::AdjustCityCombatBonusEffect::CityCombatData+0xf65f8>
    0x20ddbb0: add    rax,0x10
    0x20ddbb4: mov    QWORD PTR [rbx],rax
    0x20ddbb7: pop    rbx
    0x20ddbb8: ret
    */
    throw "TODO: reconstruct 0x20ddba0";
}
// XP2 pending 0x20e0e90
GameCore::AI::AdjustCityCombatBonusEffect::CityCombatData::~CityCombatData() {
    /* XP2 assembly
    0x20e0e90: push   rbx
    0x20e0e91: mov    rbx,rdi
    0x20e0e94: call   1e40870 <GameCore::AI::GameEffectAnalysis::AnalysisData::~AnalysisData()@plt>
    0x20e0e99: mov    rdi,rbx
    0x20e0e9c: pop    rbx
    0x20e0e9d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x20e0e90";
}
#endif // XP2 scaffold
