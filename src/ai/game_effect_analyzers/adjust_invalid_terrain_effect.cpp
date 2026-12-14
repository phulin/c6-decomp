
#if 0 // XP2 scaffold
// GameCore::AI::AdjustInvalidTerrainEffect
// XP2 pending 0x20cf2c0
GameCore::AI::GameEffectAnalysis::AnalysisData * GameCore::AI::AdjustInvalidTerrainEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    /* XP2 assembly
    0x20cf2c0: push   rbp
    0x20cf2c1: push   rbx
    0x20cf2c2: sub    rsp,0x48
    0x20cf2c6: xorps  xmm0,xmm0
    0x20cf2c9: movaps XMMWORD PTR [rsp],xmm0
    0x20cf2cd: lea    rdi,[rsp+0x28]
    0x20cf2d2: mov    rdx,rsp
    0x20cf2d5: call   1f46870 <GameEffects::ArgumentProcessor::ArgumentProcessor(std::__1::vector<GameEffects::ArgumentDefinition, GameEffects::Memory::Allocator<GameEffects::ArgumentDefinition> > const&, std::__1::shared_ptr<GameEffects::IModifierObject> const&)@plt>
    0x20cf2da: mov    rdi,rsp
    0x20cf2dd: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20cf2e2: lea    rsi,[rip+0xe53ed2]        # 2f231bb <typeinfo name for GameCore::City::Instance::SubscribeToSignals()::$_5+0x3ab>
    0x20cf2e9: lea    rdi,[rsp+0x18]
    0x20cf2ee: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x20cf2f3: call   1f96d00 <GameCore::Definitions::GetTerrainDefinitions()@plt>
    0x20cf2f8: mov    rsi,QWORD PTR [rsp+0x18]
    0x20cf2fd: mov    rdx,QWORD PTR [rsp+0x20]
    0x20cf302: lea    rdi,[rsp+0x28]
    0x20cf307: mov    r8d,0xffffffff
    0x20cf30d: mov    rcx,rax
    0x20cf310: call   1eea9c0 <unsigned int GameEffects::ArgumentProcessor::GetDefinitionIndex<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Terrain> >(eastl::basic_string_view<char>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Terrain> const&, unsigned int) const@plt>
    0x20cf315: mov    ebp,eax
    0x20cf317: cmp    ebp,0xffffffff
    0x20cf31a: je     20cf352
    0x20cf31c: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x20cf321: lea    rdx,[rip+0xd3bac0]        # 2e0ade8 <typeinfo name for GameCore::AI::GameCollectionAnalysis+0x48>
    0x20cf328: mov    edi,0x10
    0x20cf32d: mov    ecx,0x1482
    0x20cf332: mov    r8d,0x33
    0x20cf338: xor    r9d,r9d
    0x20cf33b: mov    esi,eax
    0x20cf33d: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x20cf342: mov    rbx,rax
    0x20cf345: mov    rdi,rbx
    0x20cf348: call   1ed6630 <GameCore::AI::AdjustInvalidTerrainEffect::TerrainData::TerrainData()@plt>
    0x20cf34d: mov    DWORD PTR [rbx+0x8],ebp
    0x20cf350: jmp    20cf354
    0x20cf352: xor    ebx,ebx
    0x20cf354: lea    rdi,[rsp+0x28]
    0x20cf359: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20cf35e: mov    rax,rbx
    0x20cf361: add    rsp,0x48
    0x20cf365: pop    rbx
    0x20cf366: pop    rbp
    0x20cf367: ret
    0x20cf368: mov    rbx,rax
    0x20cf36b: mov    rdi,rsp
    0x20cf36e: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20cf373: mov    rdi,rbx
    0x20cf376: call   1f76d40 <_Unwind_Resume@plt>
    0x20cf37b: mov    rbx,rax
    0x20cf37e: lea    rdi,[rsp+0x28]
    0x20cf383: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20cf388: mov    rdi,rbx
    0x20cf38b: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x20cf2c0";
}
// XP2 pending 0x20cf390
bool GameCore::AI::AdjustInvalidTerrainEffect::Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const {
    /* XP2 assembly
    0x20cf390: test   rdx,rdx
    0x20cf393: setne  al
    0x20cf396: ret
    */
    throw "TODO: reconstruct 0x20cf390";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::AdjustInvalidTerrainEffect::TerrainData
// XP2 pending 0x20df310
GameCore::AI::AdjustInvalidTerrainEffect::TerrainData::TerrainData() {
    /* XP2 assembly
    0x20df310: push   rbx
    0x20df311: mov    rbx,rdi
    0x20df314: call   1e100b0 <GameCore::AI::GameEffectAnalysis::AnalysisData::AnalysisData()@plt>
    0x20df319: mov    rax,QWORD PTR [rip+0x1a2f0f0]        # 3b0e410 <vtable for GameCore::AI::AdjustInvalidTerrainEffect::TerrainData+0xfb8c8>
    0x20df320: add    rax,0x10
    0x20df324: mov    QWORD PTR [rbx],rax
    0x20df327: pop    rbx
    0x20df328: ret
    */
    throw "TODO: reconstruct 0x20df310";
}
// XP2 pending 0x20e1b20
GameCore::AI::AdjustInvalidTerrainEffect::TerrainData::~TerrainData() {
    /* XP2 assembly
    0x20e1b20: push   rbx
    0x20e1b21: mov    rbx,rdi
    0x20e1b24: call   1e40870 <GameCore::AI::GameEffectAnalysis::AnalysisData::~AnalysisData()@plt>
    0x20e1b29: mov    rdi,rbx
    0x20e1b2c: pop    rbx
    0x20e1b2d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x20e1b20";
}
#endif // XP2 scaffold
