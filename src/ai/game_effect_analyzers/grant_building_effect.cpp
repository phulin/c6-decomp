
#if 0 // XP2 scaffold
// GameCore::AI::GrantBuildingEffect
// XP2 pending 0x20d4840
GameCore::AI::GameEffectAnalysis::AnalysisData * GameCore::AI::GrantBuildingEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    /* XP2 assembly
    0x20d4840: push   rbp
    0x20d4841: push   rbx
    0x20d4842: sub    rsp,0x48
    0x20d4846: xorps  xmm0,xmm0
    0x20d4849: movaps XMMWORD PTR [rsp],xmm0
    0x20d484d: lea    rdi,[rsp+0x28]
    0x20d4852: mov    rdx,rsp
    0x20d4855: call   1f46870 <GameEffects::ArgumentProcessor::ArgumentProcessor(std::__1::vector<GameEffects::ArgumentDefinition, GameEffects::Memory::Allocator<GameEffects::ArgumentDefinition> > const&, std::__1::shared_ptr<GameEffects::IModifierObject> const&)@plt>
    0x20d485a: mov    rdi,rsp
    0x20d485d: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20d4862: lea    rsi,[rip+0xe39fbf]        # 2f0e828 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameGreatPeople, GameCore::Cache::Game::GreatPeople>+0x118>
    0x20d4869: lea    rdi,[rsp+0x18]
    0x20d486e: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x20d4873: call   1e7c250 <GameCore::Definitions::GetBuildingDefinitions()@plt>
    0x20d4878: mov    rsi,QWORD PTR [rsp+0x18]
    0x20d487d: mov    rdx,QWORD PTR [rsp+0x20]
    0x20d4882: lea    rdi,[rsp+0x28]
    0x20d4887: mov    r8d,0xffffffff
    0x20d488d: mov    rcx,rax
    0x20d4890: call   1e3c300 <unsigned int GameEffects::ArgumentProcessor::GetDefinitionIndex<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building> >(eastl::basic_string_view<char>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building> const&, unsigned int) const@plt>
    0x20d4895: mov    ebp,eax
    0x20d4897: cmp    ebp,0xffffffff
    0x20d489a: je     20d48d2
    0x20d489c: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x20d48a1: lea    rdx,[rip+0xd36540]        # 2e0ade8 <typeinfo name for GameCore::AI::GameCollectionAnalysis+0x48>
    0x20d48a8: mov    edi,0x10
    0x20d48ad: mov    ecx,0x1a26
    0x20d48b2: mov    r8d,0x33
    0x20d48b8: xor    r9d,r9d
    0x20d48bb: mov    esi,eax
    0x20d48bd: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x20d48c2: mov    rbx,rax
    0x20d48c5: mov    rdi,rbx
    0x20d48c8: call   1f2e930 <GameCore::AI::GrantBuildingEffect::GrantBuildingData::GrantBuildingData()@plt>
    0x20d48cd: mov    DWORD PTR [rbx+0x8],ebp
    0x20d48d0: jmp    20d48d4
    0x20d48d2: xor    ebx,ebx
    0x20d48d4: lea    rdi,[rsp+0x28]
    0x20d48d9: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20d48de: mov    rax,rbx
    0x20d48e1: add    rsp,0x48
    0x20d48e5: pop    rbx
    0x20d48e6: pop    rbp
    0x20d48e7: ret
    0x20d48e8: mov    rbx,rax
    0x20d48eb: mov    rdi,rsp
    0x20d48ee: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20d48f3: mov    rdi,rbx
    0x20d48f6: call   1f76d40 <_Unwind_Resume@plt>
    0x20d48fb: mov    rbx,rax
    0x20d48fe: lea    rdi,[rsp+0x28]
    0x20d4903: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20d4908: mov    rdi,rbx
    0x20d490b: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x20d4840";
}
// XP2 pending 0x20d4910
bool GameCore::AI::GrantBuildingEffect::Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const {
    /* XP2 assembly
    0x20d4910: push   rbp
    0x20d4911: push   r15
    0x20d4913: push   r14
    0x20d4915: push   r13
    0x20d4917: push   r12
    0x20d4919: push   rbx
    0x20d491a: push   rax
    0x20d491b: mov    rbp,rdx
    0x20d491e: mov    rbx,rsi
    0x20d4921: test   rbp,rbp
    0x20d4924: je     20d49ab
    0x20d492a: mov    rdi,QWORD PTR [rbx+0x70]
    0x20d492e: mov    r14b,0x1
    0x20d4931: test   rdi,rdi
    0x20d4934: je     20d49ae
    0x20d4936: call   1f64d60 <GameCore::City::Instance::GetBuildings() const@plt>
    0x20d493b: mov    esi,DWORD PTR [rbp+0x8]
    0x20d493e: mov    rdi,rax
    0x20d4941: call   1fb8bc0 <GameCore::City::Buildings::HasBuilding(GameCore::BuildingTypes) const@plt>
    0x20d4946: test   al,al
    0x20d4948: jne    20d49ae
    0x20d494a: mov    rdi,QWORD PTR [rbx+0x70]
    0x20d494e: call   1e894b0 <GameCore::City::Instance::GetBuildQueue() const@plt>
    0x20d4953: mov    r15,rax
    0x20d4956: mov    r12d,DWORD PTR [rbp+0x8]
    0x20d495a: mov    r13,rsp
    0x20d495d: mov    rdi,r13
    0x20d4960: call   1f09a00 <GameCore::PlotCoord::PlotCoord()@plt>
    0x20d4965: xor    edx,edx
    0x20d4967: xor    r8d,r8d
    0x20d496a: xor    r9d,r9d
    0x20d496d: mov    rdi,r15
    0x20d4970: mov    esi,r12d
    0x20d4973: mov    rcx,r13
    0x20d4976: push   0x0
    0x20d4978: push   0x0
    0x20d497a: push   0x0
    0x20d497c: push   0x0
    0x20d497e: call   1e6fea0 <GameCore::City::BuildQueue::CanConstruct(GameCore::BuildingTypes, bool, GameCore::PlotCoord const&, Data::TypedVariantMap*, bool, bool, bool, bool, bool) const@plt>
    0x20d4983: add    rsp,0x20
    0x20d4987: test   al,al
    0x20d4989: je     20d49ae
    0x20d498b: call   1e7c250 <GameCore::Definitions::GetBuildingDefinitions()@plt>
    0x20d4990: mov    esi,DWORD PTR [rbp+0x8]
    0x20d4993: mov    rdi,rax
    0x20d4996: call   1e931b0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>::At(unsigned int) const@plt>
    0x20d499b: mov    rdi,rax
    0x20d499e: call   1e94130 <GameCore::Definition::Building::GetCost() const@plt>
    0x20d49a3: add    DWORD PTR [rbx+0xc0],eax
    0x20d49a9: jmp    20d49ae
    0x20d49ab: xor    r14d,r14d
    0x20d49ae: mov    eax,r14d
    0x20d49b1: add    rsp,0x8
    0x20d49b5: pop    rbx
    0x20d49b6: pop    r12
    0x20d49b8: pop    r13
    0x20d49ba: pop    r14
    0x20d49bc: pop    r15
    0x20d49be: pop    rbp
    0x20d49bf: ret
    */
    throw "TODO: reconstruct 0x20d4910";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::GrantBuildingEffect::GrantBuildingData
// XP2 pending 0x20dff80
GameCore::AI::GrantBuildingEffect::GrantBuildingData::GrantBuildingData() {
    /* XP2 assembly
    0x20dff80: push   rbx
    0x20dff81: mov    rbx,rdi
    0x20dff84: call   1e100b0 <GameCore::AI::GameEffectAnalysis::AnalysisData::AnalysisData()@plt>
    0x20dff89: mov    rax,QWORD PTR [rip+0x1a36050]        # 3b15fe0 <vtable for GameCore::AI::GrantBuildingEffect::GrantBuildingData+0x102c98>
    0x20dff90: add    rax,0x10
    0x20dff94: mov    QWORD PTR [rbx],rax
    0x20dff97: pop    rbx
    0x20dff98: ret
    */
    throw "TODO: reconstruct 0x20dff80";
}
// XP2 pending 0x20e2080
GameCore::AI::GrantBuildingEffect::GrantBuildingData::~GrantBuildingData() {
    /* XP2 assembly
    0x20e2080: push   rbx
    0x20e2081: mov    rbx,rdi
    0x20e2084: call   1e40870 <GameCore::AI::GameEffectAnalysis::AnalysisData::~AnalysisData()@plt>
    0x20e2089: mov    rdi,rbx
    0x20e208c: pop    rbx
    0x20e208d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x20e2080";
}
#endif // XP2 scaffold
