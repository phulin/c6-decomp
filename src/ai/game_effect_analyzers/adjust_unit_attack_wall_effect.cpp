
#if 0 // XP2 scaffold
// GameCore::AI::AdjustUnitAttackWallEffect
// XP2 pending 0x20cdaa0
GameCore::AI::GameEffectAnalysis::AnalysisData * GameCore::AI::AdjustUnitAttackWallEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    /* XP2 assembly
    0x20cdaa0: push   rbx
    0x20cdaa1: sub    rsp,0x40
    0x20cdaa5: xorps  xmm0,xmm0
    0x20cdaa8: movaps XMMWORD PTR [rsp],xmm0
    0x20cdaac: lea    rdi,[rsp+0x20]
    0x20cdab1: mov    rdx,rsp
    0x20cdab4: call   1f46870 <GameEffects::ArgumentProcessor::ArgumentProcessor(std::__1::vector<GameEffects::ArgumentDefinition, GameEffects::Memory::Allocator<GameEffects::ArgumentDefinition> > const&, std::__1::shared_ptr<GameEffects::IModifierObject> const&)@plt>
    0x20cdab9: mov    rdi,rsp
    0x20cdabc: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20cdac1: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x20cdac6: lea    rdx,[rip+0xd3d31b]        # 2e0ade8 <typeinfo name for GameCore::AI::GameCollectionAnalysis+0x48>
    0x20cdacd: mov    edi,0x10
    0x20cdad2: mov    ecx,0x130e
    0x20cdad7: mov    r8d,0x33
    0x20cdadd: xor    r9d,r9d
    0x20cdae0: mov    esi,eax
    0x20cdae2: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x20cdae7: mov    rbx,rax
    0x20cdaea: mov    rdi,rbx
    0x20cdaed: call   1e40b40 <GameCore::AI::AdjustUnitAttackWallEffect::AttackData::AttackData()@plt>
    0x20cdaf2: lea    rsi,[rip+0xd3d415]        # 2e0af0e <typeinfo name for GameCore::AI::GameCollectionAnalysis+0x16e>
    0x20cdaf9: lea    rdi,[rsp+0x10]
    0x20cdafe: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x20cdb03: mov    rsi,QWORD PTR [rsp+0x10]
    0x20cdb08: mov    rdx,QWORD PTR [rsp+0x18]
    0x20cdb0d: lea    rdi,[rsp+0x20]
    0x20cdb12: mov    ecx,0x1
    0x20cdb17: call   1f73f40 <GameEffects::ArgumentProcessor::GetBooleanValue(eastl::basic_string_view<char>, bool) const@plt>
    0x20cdb1c: mov    BYTE PTR [rbx+0x8],al
    0x20cdb1f: lea    rdi,[rsp+0x20]
    0x20cdb24: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20cdb29: mov    rax,rbx
    0x20cdb2c: add    rsp,0x40
    0x20cdb30: pop    rbx
    0x20cdb31: ret
    0x20cdb32: mov    rbx,rax
    0x20cdb35: mov    rdi,rsp
    0x20cdb38: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20cdb3d: mov    rdi,rbx
    0x20cdb40: call   1f76d40 <_Unwind_Resume@plt>
    0x20cdb45: mov    rbx,rax
    0x20cdb48: lea    rdi,[rsp+0x20]
    0x20cdb4d: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20cdb52: mov    rdi,rbx
    0x20cdb55: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x20cdaa0";
}
// XP2 pending 0x20cdb60
bool GameCore::AI::AdjustUnitAttackWallEffect::Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const {
    /* XP2 assembly
    0x20cdb60: test   rdx,rdx
    0x20cdb63: setne  al
    0x20cdb66: ret
    */
    throw "TODO: reconstruct 0x20cdb60";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::AdjustUnitAttackWallEffect::AttackData
// XP2 pending 0x20defb0
GameCore::AI::AdjustUnitAttackWallEffect::AttackData::AttackData() {
    /* XP2 assembly
    0x20defb0: push   rbx
    0x20defb1: mov    rbx,rdi
    0x20defb4: call   1e100b0 <GameCore::AI::GameEffectAnalysis::AnalysisData::AnalysisData()@plt>
    0x20defb9: mov    rax,QWORD PTR [rip+0x1a3edd8]        # 3b1dd98 <vtable for GameCore::AI::AdjustUnitAttackWallEffect::AttackData+0x10b490>
    0x20defc0: add    rax,0x10
    0x20defc4: mov    QWORD PTR [rbx],rax
    0x20defc7: pop    rbx
    0x20defc8: ret
    */
    throw "TODO: reconstruct 0x20defb0";
}
// XP2 pending 0x20e1a00
GameCore::AI::AdjustUnitAttackWallEffect::AttackData::~AttackData() {
    /* XP2 assembly
    0x20e1a00: push   rbx
    0x20e1a01: mov    rbx,rdi
    0x20e1a04: call   1e40870 <GameCore::AI::GameEffectAnalysis::AnalysisData::~AnalysisData()@plt>
    0x20e1a09: mov    rdi,rbx
    0x20e1a0c: pop    rbx
    0x20e1a0d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x20e1a00";
}
#endif // XP2 scaffold
