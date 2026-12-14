
#if 0 // XP2 scaffold
// GameCore::AI::AdjustUnitBypassWallEffect
// XP2 pending 0x20cd2d0
GameCore::AI::GameEffectAnalysis::AnalysisData * GameCore::AI::AdjustUnitBypassWallEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    /* XP2 assembly
    0x20cd2d0: push   rbx
    0x20cd2d1: sub    rsp,0x40
    0x20cd2d5: xorps  xmm0,xmm0
    0x20cd2d8: movaps XMMWORD PTR [rsp],xmm0
    0x20cd2dc: lea    rdi,[rsp+0x20]
    0x20cd2e1: mov    rdx,rsp
    0x20cd2e4: call   1f46870 <GameEffects::ArgumentProcessor::ArgumentProcessor(std::__1::vector<GameEffects::ArgumentDefinition, GameEffects::Memory::Allocator<GameEffects::ArgumentDefinition> > const&, std::__1::shared_ptr<GameEffects::IModifierObject> const&)@plt>
    0x20cd2e9: mov    rdi,rsp
    0x20cd2ec: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20cd2f1: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x20cd2f6: lea    rdx,[rip+0xd3daeb]        # 2e0ade8 <typeinfo name for GameCore::AI::GameCollectionAnalysis+0x48>
    0x20cd2fd: mov    edi,0x10
    0x20cd302: mov    ecx,0x1281
    0x20cd307: mov    r8d,0x33
    0x20cd30d: xor    r9d,r9d
    0x20cd310: mov    esi,eax
    0x20cd312: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x20cd317: mov    rbx,rax
    0x20cd31a: mov    rdi,rbx
    0x20cd31d: call   1fa3060 <GameCore::AI::AdjustUnitBypassWallEffect::BypassData::BypassData()@plt>
    0x20cd322: lea    rsi,[rip+0xd3dbe5]        # 2e0af0e <typeinfo name for GameCore::AI::GameCollectionAnalysis+0x16e>
    0x20cd329: lea    rdi,[rsp+0x10]
    0x20cd32e: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x20cd333: mov    rsi,QWORD PTR [rsp+0x10]
    0x20cd338: mov    rdx,QWORD PTR [rsp+0x18]
    0x20cd33d: lea    rdi,[rsp+0x20]
    0x20cd342: mov    ecx,0x1
    0x20cd347: call   1f73f40 <GameEffects::ArgumentProcessor::GetBooleanValue(eastl::basic_string_view<char>, bool) const@plt>
    0x20cd34c: mov    BYTE PTR [rbx+0x8],al
    0x20cd34f: lea    rdi,[rsp+0x20]
    0x20cd354: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20cd359: mov    rax,rbx
    0x20cd35c: add    rsp,0x40
    0x20cd360: pop    rbx
    0x20cd361: ret
    0x20cd362: mov    rbx,rax
    0x20cd365: mov    rdi,rsp
    0x20cd368: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20cd36d: mov    rdi,rbx
    0x20cd370: call   1f76d40 <_Unwind_Resume@plt>
    0x20cd375: mov    rbx,rax
    0x20cd378: lea    rdi,[rsp+0x20]
    0x20cd37d: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20cd382: mov    rdi,rbx
    0x20cd385: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x20cd2d0";
}
// XP2 pending 0x20cd390
bool GameCore::AI::AdjustUnitBypassWallEffect::Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const {
    /* XP2 assembly
    0x20cd390: test   rdx,rdx
    0x20cd393: setne  al
    0x20cd396: ret
    */
    throw "TODO: reconstruct 0x20cd390";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::AdjustUnitBypassWallEffect::BypassData
// XP2 pending 0x20def00
GameCore::AI::AdjustUnitBypassWallEffect::BypassData::BypassData() {
    /* XP2 assembly
    0x20def00: push   rbx
    0x20def01: mov    rbx,rdi
    0x20def04: call   1e100b0 <GameCore::AI::GameEffectAnalysis::AnalysisData::AnalysisData()@plt>
    0x20def09: mov    rax,QWORD PTR [rip+0x1a401d8]        # 3b1f0e8 <vtable for GameCore::AI::AdjustUnitBypassWallEffect::BypassData+0x10c8a0>
    0x20def10: add    rax,0x10
    0x20def14: mov    QWORD PTR [rbx],rax
    0x20def17: pop    rbx
    0x20def18: ret
    */
    throw "TODO: reconstruct 0x20def00";
}
// XP2 pending 0x20e1990
GameCore::AI::AdjustUnitBypassWallEffect::BypassData::~BypassData() {
    /* XP2 assembly
    0x20e1990: push   rbx
    0x20e1991: mov    rbx,rdi
    0x20e1994: call   1e40870 <GameCore::AI::GameEffectAnalysis::AnalysisData::~AnalysisData()@plt>
    0x20e1999: mov    rdi,rbx
    0x20e199c: pop    rbx
    0x20e199d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x20e1990";
}
#endif // XP2 scaffold
