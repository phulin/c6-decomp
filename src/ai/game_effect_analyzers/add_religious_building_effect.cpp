
#if 0 // XP2 scaffold
// GameCore::AI::AddReligiousBuildingEffect
// XP2 pending 0x20bd670
GameCore::AI::GameEffectAnalysis::AnalysisData * GameCore::AI::AddReligiousBuildingEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    /* XP2 assembly
    0x20bd670: push   rbp
    0x20bd671: push   rbx
    0x20bd672: sub    rsp,0x48
    0x20bd676: xorps  xmm0,xmm0
    0x20bd679: movaps XMMWORD PTR [rsp],xmm0
    0x20bd67d: lea    rdi,[rsp+0x28]
    0x20bd682: mov    rdx,rsp
    0x20bd685: call   1f46870 <GameEffects::ArgumentProcessor::ArgumentProcessor(std::__1::vector<GameEffects::ArgumentDefinition, GameEffects::Memory::Allocator<GameEffects::ArgumentDefinition> > const&, std::__1::shared_ptr<GameEffects::IModifierObject> const&)@plt>
    0x20bd68a: mov    rdi,rsp
    0x20bd68d: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20bd692: lea    rsi,[rip+0xe5118f]        # 2f0e828 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameGreatPeople, GameCore::Cache::Game::GreatPeople>+0x118>
    0x20bd699: lea    rdi,[rsp+0x18]
    0x20bd69e: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x20bd6a3: call   1e7c250 <GameCore::Definitions::GetBuildingDefinitions()@plt>
    0x20bd6a8: mov    rsi,QWORD PTR [rsp+0x18]
    0x20bd6ad: mov    rdx,QWORD PTR [rsp+0x20]
    0x20bd6b2: lea    rdi,[rsp+0x28]
    0x20bd6b7: mov    r8d,0xffffffff
    0x20bd6bd: mov    rcx,rax
    0x20bd6c0: call   1e3c300 <unsigned int GameEffects::ArgumentProcessor::GetDefinitionIndex<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building> >(eastl::basic_string_view<char>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building> const&, unsigned int) const@plt>
    0x20bd6c5: mov    ebp,eax
    0x20bd6c7: cmp    ebp,0xffffffff
    0x20bd6ca: je     20bd702
    0x20bd6cc: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x20bd6d1: lea    rdx,[rip+0xd4d710]        # 2e0ade8 <typeinfo name for GameCore::AI::GameCollectionAnalysis+0x48>
    0x20bd6d8: mov    edi,0x10
    0x20bd6dd: mov    ecx,0x188
    0x20bd6e2: mov    r8d,0x33
    0x20bd6e8: xor    r9d,r9d
    0x20bd6eb: mov    esi,eax
    0x20bd6ed: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x20bd6f2: mov    rbx,rax
    0x20bd6f5: mov    rdi,rbx
    0x20bd6f8: call   1e64280 <GameCore::AI::AddReligiousBuildingEffect::BuildingData::BuildingData()@plt>
    0x20bd6fd: mov    DWORD PTR [rbx+0x8],ebp
    0x20bd700: jmp    20bd704
    0x20bd702: xor    ebx,ebx
    0x20bd704: lea    rdi,[rsp+0x28]
    0x20bd709: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20bd70e: mov    rax,rbx
    0x20bd711: add    rsp,0x48
    0x20bd715: pop    rbx
    0x20bd716: pop    rbp
    0x20bd717: ret
    0x20bd718: mov    rbx,rax
    0x20bd71b: mov    rdi,rsp
    0x20bd71e: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20bd723: mov    rdi,rbx
    0x20bd726: call   1f76d40 <_Unwind_Resume@plt>
    0x20bd72b: mov    rbx,rax
    0x20bd72e: lea    rdi,[rsp+0x28]
    0x20bd733: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20bd738: mov    rdi,rbx
    0x20bd73b: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x20bd670";
}
// XP2 pending 0x20bd740
bool GameCore::AI::AddReligiousBuildingEffect::Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const {
    /* XP2 assembly
    0x20bd740: push   rbp
    0x20bd741: push   r15
    0x20bd743: push   r14
    0x20bd745: push   r13
    0x20bd747: push   r12
    0x20bd749: push   rbx
    0x20bd74a: sub    rsp,0x38
    0x20bd74e: mov    r13,rcx
    0x20bd751: mov    r14,rsi
    0x20bd754: mov    QWORD PTR [rsp+0x18],rdx
    0x20bd759: test   rdx,rdx
    0x20bd75c: je     20bd8a0
    0x20bd762: cmp    QWORD PTR [r14+0x80],0x0
    0x20bd76a: je     20bd8a0
    0x20bd770: mov    al,0x1
    0x20bd772: mov    rcx,QWORD PTR [rsp+0x18]
    0x20bd777: cmp    DWORD PTR [rcx+0x8],0xffffffff
    0x20bd77b: je     20bd8a2
    0x20bd781: mov    rdi,rsp
    0x20bd784: xor    esi,esi
    0x20bd786: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20bd78b: lea    rdi,[rsp+0x30]
    0x20bd790: call   1f09a00 <GameCore::PlotCoord::PlotCoord()@plt>
    0x20bd795: mov    rdi,QWORD PTR [r14+0x80]
    0x20bd79c: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x20bd7a1: mov    r15,rax
    0x20bd7a4: mov    rdi,r15
    0x20bd7a7: call   1f00c70 <GameCore::Player::Cities::begin() const@plt>
    0x20bd7ac: mov    QWORD PTR [rsp+0x10],rax
    0x20bd7b1: mov    rdi,r15
    0x20bd7b4: call   1f27f60 <GameCore::Player::Cities::end() const@plt>
    0x20bd7b9: mov    QWORD PTR [rsp+0x20],rax
    0x20bd7be: lea    rdi,[rsp+0x10]
    0x20bd7c3: jmp    20bd87b
    0x20bd7c8: nop    DWORD PTR [rax+rax*1+0x0]
    0x20bd7d0: lea    rax,[rsp+0x10]
    0x20bd7d5: mov    rdi,rax
    0x20bd7d8: call   1e8c370 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator*() const@plt>
    0x20bd7dd: mov    r12,rax
    0x20bd7e0: mov    rbp,r13
    0x20bd7e3: mov    rax,QWORD PTR [rsp+0x18]
    0x20bd7e8: mov    r13d,DWORD PTR [rax+0x8]
    0x20bd7ec: movss  xmm0,DWORD PTR [r14+0xbc]
    0x20bd7f5: mov    r15,r14
    0x20bd7f8: lea    r14,[rsp+0x28]
    0x20bd7fd: mov    rdi,r14
    0x20bd800: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x20bd805: mov    ecx,DWORD PTR [r15+0xb4]
    0x20bd80c: mov    r8d,DWORD PTR [r15+0xb8]
    0x20bd813: mov    r9,QWORD PTR [r15+0x80]
    0x20bd81a: sub    rsp,0x8
    0x20bd81e: lea    rax,[rsp+0x10]
    0x20bd823: mov    rdi,rax
    0x20bd826: mov    esi,r13d
    0x20bd829: mov    r13,rbp
    0x20bd82c: mov    rdx,r14
    0x20bd82f: mov    r14,r15
    0x20bd832: push   r13
    0x20bd834: lea    rax,[rsp+0x40]
    0x20bd839: push   rax
    0x20bd83a: push   r12
    0x20bd83c: lea    rbx,[rsp+0x20]
    0x20bd841: call   1e5cbd0 <GameCore::AI::ValueManager::Value(GameCore::BuildingTypes, FixedPointT<8u>, int, int, GameCore::Player::Instance const&, GameCore::City::Instance const&, GameCore::PlotCoord const&, Types::Vector<GameCore::AI::AiMapChange, Types::LinearAlloc::Default<1u, 0u> >&)@plt>
    0x20bd846: add    rsp,0x20
    0x20bd84a: mov    rdi,rbx
    0x20bd84d: lea    rbp,[rsp+0x8]
    0x20bd852: mov    rsi,rbp
    0x20bd855: call   1e83b40 <FixedPointT<8u>::operator<(FixedPointT<8u> const&) const@plt>
    0x20bd85a: test   al,al
    0x20bd85c: mov    rsi,rbx
    0x20bd85f: cmovne rsi,rbp
    0x20bd863: mov    rdi,rbx
    0x20bd866: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x20bd86b: lea    rbx,[rsp+0x10]
    0x20bd870: mov    rdi,rbx
    0x20bd873: call   1f360a0 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator++()@plt>
    0x20bd878: mov    rdi,rbx
    0x20bd87b: lea    rsi,[rsp+0x20]
    0x20bd880: call   1e9e500 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x20bd885: test   al,al
    0x20bd887: jne    20bd7d0
    0x20bd88d: mov    rdi,rsp
    0x20bd890: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x20bd895: add    DWORD PTR [r14+0xc0],eax
    0x20bd89c: mov    al,0x1
    0x20bd89e: jmp    20bd8a2
    0x20bd8a0: xor    eax,eax
    0x20bd8a2: add    rsp,0x38
    0x20bd8a6: pop    rbx
    0x20bd8a7: pop    r12
    0x20bd8a9: pop    r13
    0x20bd8ab: pop    r14
    0x20bd8ad: pop    r15
    0x20bd8af: pop    rbp
    0x20bd8b0: ret
    */
    throw "TODO: reconstruct 0x20bd740";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::AddReligiousBuildingEffect::BuildingData
// XP2 pending 0x20dd520
GameCore::AI::AddReligiousBuildingEffect::BuildingData::BuildingData() {
    /* XP2 assembly
    0x20dd520: push   rbx
    0x20dd521: mov    rbx,rdi
    0x20dd524: call   1e100b0 <GameCore::AI::GameEffectAnalysis::AnalysisData::AnalysisData()@plt>
    0x20dd529: mov    rax,QWORD PTR [rip+0x1a39768]        # 3b16c98 <vtable for GameCore::AI::AddReligiousBuildingEffect::BuildingData+0x105cd0>
    0x20dd530: add    rax,0x10
    0x20dd534: mov    QWORD PTR [rbx],rax
    0x20dd537: pop    rbx
    0x20dd538: ret
    */
    throw "TODO: reconstruct 0x20dd520";
}
// XP2 pending 0x20e0cd0
GameCore::AI::AddReligiousBuildingEffect::BuildingData::~BuildingData() {
    /* XP2 assembly
    0x20e0cd0: push   rbx
    0x20e0cd1: mov    rbx,rdi
    0x20e0cd4: call   1e40870 <GameCore::AI::GameEffectAnalysis::AnalysisData::~AnalysisData()@plt>
    0x20e0cd9: mov    rdi,rbx
    0x20e0cdc: pop    rbx
    0x20e0cdd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x20e0cd0";
}
#endif // XP2 scaffold
