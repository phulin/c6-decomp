
#if 0 // XP2 scaffold
// GameCore::AI::GrantHeroEffect
// XP2 pending 0x20d1590
GameCore::AI::GameEffectAnalysis::AnalysisData * GameCore::AI::GrantHeroEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    /* XP2 assembly
    0x20d1590: push   rbp
    0x20d1591: push   r14
    0x20d1593: push   rbx
    0x20d1594: sub    rsp,0x50
    0x20d1598: xorps  xmm0,xmm0
    0x20d159b: movaps XMMWORD PTR [rsp],xmm0
    0x20d159f: lea    rdi,[rsp+0x30]
    0x20d15a4: mov    rdx,rsp
    0x20d15a7: call   1f46870 <GameEffects::ArgumentProcessor::ArgumentProcessor(std::__1::vector<GameEffects::ArgumentDefinition, GameEffects::Memory::Allocator<GameEffects::ArgumentDefinition> > const&, std::__1::shared_ptr<GameEffects::IModifierObject> const&)@plt>
    0x20d15ac: mov    rdi,rsp
    0x20d15af: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20d15b4: lea    rsi,[rip+0xe42348]        # 2f13903 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ITradeManager, GameCore::Cache::Trade::Manager>+0x353>
    0x20d15bb: lea    rdi,[rsp+0x20]
    0x20d15c0: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x20d15c5: call   1ec1aa0 <GameCore::Definitions::GetHeroClassDefinitions()@plt>
    0x20d15ca: mov    rsi,QWORD PTR [rsp+0x20]
    0x20d15cf: mov    rdx,QWORD PTR [rsp+0x28]
    0x20d15d4: lea    rdi,[rsp+0x30]
    0x20d15d9: mov    r8d,0xffffffff
    0x20d15df: mov    rcx,rax
    0x20d15e2: call   1e77e30 <unsigned int GameEffects::ArgumentProcessor::GetDefinitionIndex<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::HeroClass> >(eastl::basic_string_view<char>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::HeroClass> const&, unsigned int) const@plt>
    0x20d15e7: mov    ebx,eax
    0x20d15e9: lea    rsi,[rip+0xd39958]        # 2e0af48 <typeinfo name for GameCore::AI::GameCollectionAnalysis+0x1a8>
    0x20d15f0: lea    rdi,[rsp+0x10]
    0x20d15f5: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x20d15fa: call   1e7c250 <GameCore::Definitions::GetBuildingDefinitions()@plt>
    0x20d15ff: mov    rsi,QWORD PTR [rsp+0x10]
    0x20d1604: mov    rdx,QWORD PTR [rsp+0x18]
    0x20d1609: lea    rdi,[rsp+0x30]
    0x20d160e: mov    r8d,0xffffffff
    0x20d1614: mov    rcx,rax
    0x20d1617: call   1e3c300 <unsigned int GameEffects::ArgumentProcessor::GetDefinitionIndex<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building> >(eastl::basic_string_view<char>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building> const&, unsigned int) const@plt>
    0x20d161c: mov    r14d,eax
    0x20d161f: cmp    ebx,0xffffffff
    0x20d1622: je     20d165e
    0x20d1624: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x20d1629: lea    rdx,[rip+0xd397b8]        # 2e0ade8 <typeinfo name for GameCore::AI::GameCollectionAnalysis+0x48>
    0x20d1630: mov    edi,0x10
    0x20d1635: mov    ecx,0x16bd
    0x20d163a: mov    r8d,0x33
    0x20d1640: xor    r9d,r9d
    0x20d1643: mov    esi,eax
    0x20d1645: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x20d164a: mov    rbp,rax
    0x20d164d: mov    rdi,rbp
    0x20d1650: call   1e967a0 <GameCore::AI::GrantHeroEffect::HeroData::HeroData()@plt>
    0x20d1655: mov    DWORD PTR [rbp+0x8],ebx
    0x20d1658: mov    DWORD PTR [rbp+0xc],r14d
    0x20d165c: jmp    20d1660
    0x20d165e: xor    ebp,ebp
    0x20d1660: lea    rdi,[rsp+0x30]
    0x20d1665: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20d166a: mov    rax,rbp
    0x20d166d: add    rsp,0x50
    0x20d1671: pop    rbx
    0x20d1672: pop    r14
    0x20d1674: pop    rbp
    0x20d1675: ret
    0x20d1676: mov    rbx,rax
    0x20d1679: mov    rdi,rsp
    0x20d167c: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20d1681: mov    rdi,rbx
    0x20d1684: call   1f76d40 <_Unwind_Resume@plt>
    0x20d1689: jmp    20d168b
    0x20d168b: mov    rbx,rax
    0x20d168e: lea    rdi,[rsp+0x30]
    0x20d1693: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20d1698: mov    rdi,rbx
    0x20d169b: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x20d1590";
}
// XP2 pending 0x20d16a0
bool GameCore::AI::GrantHeroEffect::Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const {
    /* XP2 assembly
    0x20d16a0: test   rdx,rdx
    0x20d16a3: je     20d16b2
    0x20d16a5: add    DWORD PTR [rsi+0xc0],0x3e8
    0x20d16af: mov    al,0x1
    0x20d16b1: ret
    0x20d16b2: xor    eax,eax
    0x20d16b4: ret
    */
    throw "TODO: reconstruct 0x20d16a0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::GrantHeroEffect::HeroData
// XP2 pending 0x20df950
GameCore::AI::GrantHeroEffect::HeroData::HeroData() {
    /* XP2 assembly
    0x20df950: push   rbx
    0x20df951: mov    rbx,rdi
    0x20df954: call   1e100b0 <GameCore::AI::GameEffectAnalysis::AnalysisData::AnalysisData()@plt>
    0x20df959: mov    rax,QWORD PTR [rip+0x1a3dcc0]        # 3b1d620 <vtable for GameCore::AI::GrantHeroEffect::HeroData+0x10a718>
    0x20df960: add    rax,0x10
    0x20df964: mov    QWORD PTR [rbx],rax
    0x20df967: pop    rbx
    0x20df968: ret
    */
    throw "TODO: reconstruct 0x20df950";
}
// XP2 pending 0x20e1e00
GameCore::AI::GrantHeroEffect::HeroData::~HeroData() {
    /* XP2 assembly
    0x20e1e00: push   rbx
    0x20e1e01: mov    rbx,rdi
    0x20e1e04: call   1e40870 <GameCore::AI::GameEffectAnalysis::AnalysisData::~AnalysisData()@plt>
    0x20e1e09: mov    rdi,rbx
    0x20e1e0c: pop    rbx
    0x20e1e0d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x20e1e00";
}
#endif // XP2 scaffold
