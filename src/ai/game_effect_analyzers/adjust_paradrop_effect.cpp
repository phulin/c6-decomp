
#if 0 // XP2 scaffold
// GameCore::AI::AdjustParadropEffect
// XP2 pending 0x20cec00
GameCore::AI::GameEffectAnalysis::AnalysisData * GameCore::AI::AdjustParadropEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    /* XP2 assembly
    0x20cec00: push   rbx
    0x20cec01: sub    rsp,0x40
    0x20cec05: xorps  xmm0,xmm0
    0x20cec08: movaps XMMWORD PTR [rsp],xmm0
    0x20cec0c: lea    rdi,[rsp+0x20]
    0x20cec11: mov    rdx,rsp
    0x20cec14: call   1f46870 <GameEffects::ArgumentProcessor::ArgumentProcessor(std::__1::vector<GameEffects::ArgumentDefinition, GameEffects::Memory::Allocator<GameEffects::ArgumentDefinition> > const&, std::__1::shared_ptr<GameEffects::IModifierObject> const&)@plt>
    0x20cec19: mov    rdi,rsp
    0x20cec1c: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20cec21: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x20cec26: lea    rdx,[rip+0xd3c1bb]        # 2e0ade8 <typeinfo name for GameCore::AI::GameCollectionAnalysis+0x48>
    0x20cec2d: mov    edi,0x10
    0x20cec32: mov    ecx,0x1418
    0x20cec37: mov    r8d,0x33
    0x20cec3d: xor    r9d,r9d
    0x20cec40: mov    esi,eax
    0x20cec42: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x20cec47: mov    rbx,rax
    0x20cec4a: mov    rdi,rbx
    0x20cec4d: call   1f1c7f0 <GameCore::AI::AdjustParadropEffect::ParadropData::ParadropData()@plt>
    0x20cec52: lea    rsi,[rip+0xd3c2db]        # 2e0af34 <typeinfo name for GameCore::AI::GameCollectionAnalysis+0x194>
    0x20cec59: lea    rdi,[rsp+0x10]
    0x20cec5e: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x20cec63: mov    rsi,QWORD PTR [rsp+0x10]
    0x20cec68: mov    rdx,QWORD PTR [rsp+0x18]
    0x20cec6d: lea    rdi,[rsp+0x20]
    0x20cec72: xor    ecx,ecx
    0x20cec74: call   1f73f40 <GameEffects::ArgumentProcessor::GetBooleanValue(eastl::basic_string_view<char>, bool) const@plt>
    0x20cec79: mov    BYTE PTR [rbx+0x8],al
    0x20cec7c: lea    rdi,[rsp+0x20]
    0x20cec81: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20cec86: mov    rax,rbx
    0x20cec89: add    rsp,0x40
    0x20cec8d: pop    rbx
    0x20cec8e: ret
    0x20cec8f: mov    rbx,rax
    0x20cec92: mov    rdi,rsp
    0x20cec95: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20cec9a: mov    rdi,rbx
    0x20cec9d: call   1f76d40 <_Unwind_Resume@plt>
    0x20ceca2: mov    rbx,rax
    0x20ceca5: lea    rdi,[rsp+0x20]
    0x20cecaa: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20cecaf: mov    rdi,rbx
    0x20cecb2: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x20cec00";
}
// XP2 pending 0x20cecc0
bool GameCore::AI::AdjustParadropEffect::Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const {
    /* XP2 assembly
    0x20cecc0: push   rbp
    0x20cecc1: push   r15
    0x20cecc3: push   r14
    0x20cecc5: push   rbx
    0x20cecc6: sub    rsp,0x28
    0x20cecca: mov    rbx,rsi
    0x20ceccd: test   rdx,rdx
    0x20cecd0: je     20cedba
    0x20cecd6: mov    bpl,0x1
    0x20cecd9: cmp    DWORD PTR [rbx+0x5c],0xffffffff
    0x20cecdd: je     20cedbc
    0x20cece3: cmp    QWORD PTR [rbx+0x80],0x0
    0x20ceceb: je     20cedbc
    0x20cecf1: cmp    BYTE PTR [rdx+0x8],0x0
    0x20cecf5: je     20cedbc
    0x20cecfb: cmp    QWORD PTR [rbx+0x90],0x0
    0x20ced03: je     20cedbc
    0x20ced09: call   1e12df0 <GameCore::Definitions::GetUnitDefinitions()@plt>
    0x20ced0e: mov    esi,DWORD PTR [rbx+0x5c]
    0x20ced11: mov    rdi,rax
    0x20ced14: call   1f905f0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::At(unsigned int) const@plt>
    0x20ced19: mov    rdi,rax
    0x20ced1c: call   1f994f0 <GameCore::Definition::Unit::GetBaseMoves() const@plt>
    0x20ced21: mov    ecx,0x9
    0x20ced26: sub    ecx,eax
    0x20ced28: cvtsi2ss xmm0,ecx
    0x20ced2c: mulss  xmm0,DWORD PTR [rip+0xd3c0a0]        # 2e0add4 <typeinfo name for GameCore::AI::GameCollectionAnalysis+0x34>
    0x20ced34: movss  DWORD PTR [rsp+0xc],xmm0
    0x20ced3a: mov    rdi,QWORD PTR [rbx+0x80]
    0x20ced41: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x20ced46: mov    r14,rax
    0x20ced49: mov    rdi,QWORD PTR [rbx+0x90]
    0x20ced50: call   1e0fc50 <GameCore::Unit::IInstance::GetType() const@plt>
    0x20ced55: mov    rdi,r14
    0x20ced58: mov    esi,eax
    0x20ced5a: call   1e30680 <GameCore::Player::Units::GetCost(GameCore::UnitTypes) const@plt>
    0x20ced5f: xorps  xmm0,xmm0
    0x20ced62: cvtsi2ss xmm0,eax
    0x20ced66: mulss  xmm0,DWORD PTR [rsp+0xc]
    0x20ced6c: lea    r14,[rsp+0x20]
    0x20ced71: mov    rdi,r14
    0x20ced74: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x20ced79: lea    r15,[rsp+0x10]
    0x20ced7e: mov    rdi,r15
    0x20ced81: mov    rsi,r14
    0x20ced84: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x20ced89: mov    rax,QWORD PTR [rip+0x1a39d38]        # 3b08ac8 <GameCore::PSEUDOYIELD_UNIT_COMBAT-0xf7c48>
    0x20ced90: mov    edx,DWORD PTR [rax]
    0x20ced92: lea    r14,[rsp+0x18]
    0x20ced97: xor    ecx,ecx
    0x20ced99: mov    r8d,0xffffffff
    0x20ced9f: mov    rdi,r14
    0x20ceda2: mov    rsi,r15
    0x20ceda5: call   1edd2c0 <GameCore::AI::ValueManager::NormalizePseudoYields(FixedPointT<8u>, GameCore::PseudoYieldTypes, GameCore::Player::Instance const*, GameCore::PlayerTypes)@plt>
    0x20cedaa: mov    rdi,r14
    0x20cedad: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x20cedb2: add    DWORD PTR [rbx+0xc0],eax
    0x20cedb8: jmp    20cedbc
    0x20cedba: xor    ebp,ebp
    0x20cedbc: mov    eax,ebp
    0x20cedbe: add    rsp,0x28
    0x20cedc2: pop    rbx
    0x20cedc3: pop    r14
    0x20cedc5: pop    r15
    0x20cedc7: pop    rbp
    0x20cedc8: ret
    */
    throw "TODO: reconstruct 0x20cecc0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::AdjustParadropEffect::ParadropData
// XP2 pending 0x20df1b0
GameCore::AI::AdjustParadropEffect::ParadropData::ParadropData() {
    /* XP2 assembly
    0x20df1b0: push   rbx
    0x20df1b1: mov    rbx,rdi
    0x20df1b4: call   1e100b0 <GameCore::AI::GameEffectAnalysis::AnalysisData::AnalysisData()@plt>
    0x20df1b9: mov    rax,QWORD PTR [rip+0x1a3ba10]        # 3b1abd0 <vtable for GameCore::AI::AdjustParadropEffect::ParadropData+0x108148>
    0x20df1c0: add    rax,0x10
    0x20df1c4: mov    QWORD PTR [rbx],rax
    0x20df1c7: pop    rbx
    0x20df1c8: ret
    */
    throw "TODO: reconstruct 0x20df1b0";
}
// XP2 pending 0x20e1ac0
GameCore::AI::AdjustParadropEffect::ParadropData::~ParadropData() {
    /* XP2 assembly
    0x20e1ac0: push   rbx
    0x20e1ac1: mov    rbx,rdi
    0x20e1ac4: call   1e40870 <GameCore::AI::GameEffectAnalysis::AnalysisData::~AnalysisData()@plt>
    0x20e1ac9: mov    rdi,rbx
    0x20e1acc: pop    rbx
    0x20e1acd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x20e1ac0";
}
#endif // XP2 scaffold
