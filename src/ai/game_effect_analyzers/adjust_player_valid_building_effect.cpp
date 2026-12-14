
#if 0 // XP2 scaffold
// GameCore::AI::AdjustPlayerValidBuildingEffect
// XP2 pending 0x20d4420
GameCore::AI::GameEffectAnalysis::AnalysisData * GameCore::AI::AdjustPlayerValidBuildingEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    /* XP2 assembly
    0x20d4420: push   rbp
    0x20d4421: push   rbx
    0x20d4422: sub    rsp,0x48
    0x20d4426: xorps  xmm0,xmm0
    0x20d4429: movaps XMMWORD PTR [rsp],xmm0
    0x20d442d: lea    rdi,[rsp+0x28]
    0x20d4432: mov    rdx,rsp
    0x20d4435: call   1f46870 <GameEffects::ArgumentProcessor::ArgumentProcessor(std::__1::vector<GameEffects::ArgumentDefinition, GameEffects::Memory::Allocator<GameEffects::ArgumentDefinition> > const&, std::__1::shared_ptr<GameEffects::IModifierObject> const&)@plt>
    0x20d443a: mov    rdi,rsp
    0x20d443d: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20d4442: lea    rsi,[rip+0xe3a3df]        # 2f0e828 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameGreatPeople, GameCore::Cache::Game::GreatPeople>+0x118>
    0x20d4449: lea    rdi,[rsp+0x18]
    0x20d444e: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x20d4453: call   1e7c250 <GameCore::Definitions::GetBuildingDefinitions()@plt>
    0x20d4458: mov    rsi,QWORD PTR [rsp+0x18]
    0x20d445d: mov    rdx,QWORD PTR [rsp+0x20]
    0x20d4462: lea    rdi,[rsp+0x28]
    0x20d4467: mov    r8d,0xffffffff
    0x20d446d: mov    rcx,rax
    0x20d4470: call   1e3c300 <unsigned int GameEffects::ArgumentProcessor::GetDefinitionIndex<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building> >(eastl::basic_string_view<char>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building> const&, unsigned int) const@plt>
    0x20d4475: mov    ebp,eax
    0x20d4477: cmp    ebp,0xffffffff
    0x20d447a: je     20d44b2
    0x20d447c: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x20d4481: lea    rdx,[rip+0xd36960]        # 2e0ade8 <typeinfo name for GameCore::AI::GameCollectionAnalysis+0x48>
    0x20d4488: mov    edi,0x10
    0x20d448d: mov    ecx,0x19d8
    0x20d4492: mov    r8d,0x33
    0x20d4498: xor    r9d,r9d
    0x20d449b: mov    esi,eax
    0x20d449d: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x20d44a2: mov    rbx,rax
    0x20d44a5: mov    rdi,rbx
    0x20d44a8: call   1e07670 <GameCore::AI::AdjustPlayerValidBuildingEffect::ValidBuildingData::ValidBuildingData()@plt>
    0x20d44ad: mov    DWORD PTR [rbx+0x8],ebp
    0x20d44b0: jmp    20d44b4
    0x20d44b2: xor    ebx,ebx
    0x20d44b4: lea    rdi,[rsp+0x28]
    0x20d44b9: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20d44be: mov    rax,rbx
    0x20d44c1: add    rsp,0x48
    0x20d44c5: pop    rbx
    0x20d44c6: pop    rbp
    0x20d44c7: ret
    0x20d44c8: mov    rbx,rax
    0x20d44cb: mov    rdi,rsp
    0x20d44ce: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20d44d3: mov    rdi,rbx
    0x20d44d6: call   1f76d40 <_Unwind_Resume@plt>
    0x20d44db: mov    rbx,rax
    0x20d44de: lea    rdi,[rsp+0x28]
    0x20d44e3: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20d44e8: mov    rdi,rbx
    0x20d44eb: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x20d4420";
}
// XP2 pending 0x20d44f0
bool GameCore::AI::AdjustPlayerValidBuildingEffect::Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const {
    /* XP2 assembly
    0x20d44f0: push   rbp
    0x20d44f1: push   r15
    0x20d44f3: push   r14
    0x20d44f5: push   r13
    0x20d44f7: push   r12
    0x20d44f9: push   rbx
    0x20d44fa: sub    rsp,0x38
    0x20d44fe: mov    r13,rcx
    0x20d4501: mov    r12,rdx
    0x20d4504: mov    rbp,rsi
    0x20d4507: test   r12,r12
    0x20d450a: je     20d465e
    0x20d4510: mov    rdi,rsp
    0x20d4513: xor    esi,esi
    0x20d4515: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20d451a: mov    rdi,QWORD PTR [rbp+0x80]
    0x20d4521: test   rdi,rdi
    0x20d4524: je     20d4639
    0x20d452a: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x20d452f: mov    r14,rax
    0x20d4532: mov    rdi,r14
    0x20d4535: call   1f00c70 <GameCore::Player::Cities::begin() const@plt>
    0x20d453a: mov    QWORD PTR [rsp+0x18],rax
    0x20d453f: mov    rdi,r14
    0x20d4542: call   1f27f60 <GameCore::Player::Cities::end() const@plt>
    0x20d4547: mov    QWORD PTR [rsp+0x28],rax
    0x20d454c: lea    rdi,[rsp+0x18]
    0x20d4551: lea    rsi,[rsp+0x28]
    0x20d4556: call   1e9e500 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x20d455b: test   al,al
    0x20d455d: je     20d4639
    0x20d4563: mov    QWORD PTR [rsp+0x30],r13
    0x20d4568: nop    DWORD PTR [rax+rax*1+0x0]
    0x20d4570: lea    rax,[rsp+0x18]
    0x20d4575: mov    rdi,rax
    0x20d4578: call   1e8c370 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator*() const@plt>
    0x20d457d: mov    r15,rax
    0x20d4580: mov    eax,DWORD PTR [r12+0x8]
    0x20d4585: mov    DWORD PTR [rsp+0x24],eax
    0x20d4589: movss  xmm0,DWORD PTR [rbp+0xbc]
    0x20d4591: lea    rax,[rsp+0x8]
    0x20d4596: mov    rdi,rax
    0x20d4599: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x20d459e: mov    rbx,r12
    0x20d45a1: mov    r12d,DWORD PTR [rbp+0xb4]
    0x20d45a8: mov    r13d,DWORD PTR [rbp+0xb8]
    0x20d45af: mov    r14,QWORD PTR [rbp+0x80]
    0x20d45b6: mov    rdi,r15
    0x20d45b9: call   1eb8090 <GameCore::City::IInstance::GetLocation() const@plt>
    0x20d45be: sub    rsp,0x8
    0x20d45c2: lea    rcx,[rsp+0x18]
    0x20d45c7: mov    rdi,rcx
    0x20d45ca: mov    esi,DWORD PTR [rsp+0x2c]
    0x20d45ce: lea    rdx,[rsp+0x10]
    0x20d45d3: mov    ecx,r12d
    0x20d45d6: mov    r12,rbx
    0x20d45d9: mov    rbx,QWORD PTR [rsp+0x38]
    0x20d45de: mov    r8d,r13d
    0x20d45e1: mov    r9,r14
    0x20d45e4: push   rbx
    0x20d45e5: push   rax
    0x20d45e6: push   r15
    0x20d45e8: lea    rbx,[rsp+0x20]
    0x20d45ed: call   1e5cbd0 <GameCore::AI::ValueManager::Value(GameCore::BuildingTypes, FixedPointT<8u>, int, int, GameCore::Player::Instance const&, GameCore::City::Instance const&, GameCore::PlotCoord const&, Types::Vector<GameCore::AI::AiMapChange, Types::LinearAlloc::Default<1u, 0u> >&)@plt>
    0x20d45f2: add    rsp,0x20
    0x20d45f6: mov    rdi,rbx
    0x20d45f9: lea    r14,[rsp+0x10]
    0x20d45fe: mov    rsi,r14
    0x20d4601: call   1e83b40 <FixedPointT<8u>::operator<(FixedPointT<8u> const&) const@plt>
    0x20d4606: test   al,al
    0x20d4608: mov    rsi,rbx
    0x20d460b: cmovne rsi,r14
    0x20d460f: mov    rdi,rbx
    0x20d4612: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x20d4617: lea    rbx,[rsp+0x18]
    0x20d461c: mov    rdi,rbx
    0x20d461f: call   1f360a0 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator++()@plt>
    0x20d4624: mov    rdi,rbx
    0x20d4627: lea    rsi,[rsp+0x28]
    0x20d462c: call   1e9e500 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x20d4631: test   al,al
    0x20d4633: jne    20d4570
    0x20d4639: mov    rdi,rsp
    0x20d463c: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x20d4641: xorps  xmm0,xmm0
    0x20d4644: cvtsi2ss xmm0,eax
    0x20d4648: mulss  xmm0,DWORD PTR [rip+0xd27cf8]        # 2dfc348 <typeinfo name for GameCore::Message::Slot<GameCore::AI::CityManager, GameCore::AI::OffTurnProcessingStatus, std::__1::function<GameCore::AI::OffTurnProcessingStatus ()> >(GameCore::AI::CityManager*, GameCore::AI::OffTurnProcessingStatus (GameCore::AI::CityManager::*)(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>))::{lambda(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>)#1}+0x98>
    0x20d4650: cvttss2si eax,xmm0
    0x20d4654: add    DWORD PTR [rbp+0xc0],eax
    0x20d465a: mov    al,0x1
    0x20d465c: jmp    20d4660
    0x20d465e: xor    eax,eax
    0x20d4660: add    rsp,0x38
    0x20d4664: pop    rbx
    0x20d4665: pop    r12
    0x20d4667: pop    r13
    0x20d4669: pop    r14
    0x20d466b: pop    r15
    0x20d466d: pop    rbp
    0x20d466e: ret
    */
    throw "TODO: reconstruct 0x20d44f0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::AdjustPlayerValidBuildingEffect::ValidBuildingData
// XP2 pending 0x20dff40
GameCore::AI::AdjustPlayerValidBuildingEffect::ValidBuildingData::ValidBuildingData() {
    /* XP2 assembly
    0x20dff40: push   rbx
    0x20dff41: mov    rbx,rdi
    0x20dff44: call   1e100b0 <GameCore::AI::GameEffectAnalysis::AnalysisData::AnalysisData()@plt>
    0x20dff49: mov    rax,QWORD PTR [rip+0x1a2ad20]        # 3b0ac70 <vtable for GameCore::AI::AdjustPlayerValidBuildingEffect::ValidBuildingData+0xf79a8>
    0x20dff50: add    rax,0x10
    0x20dff54: mov    QWORD PTR [rbx],rax
    0x20dff57: pop    rbx
    0x20dff58: ret
    */
    throw "TODO: reconstruct 0x20dff40";
}
// XP2 pending 0x20e2040
GameCore::AI::AdjustPlayerValidBuildingEffect::ValidBuildingData::~ValidBuildingData() {
    /* XP2 assembly
    0x20e2040: push   rbx
    0x20e2041: mov    rbx,rdi
    0x20e2044: call   1e40870 <GameCore::AI::GameEffectAnalysis::AnalysisData::~AnalysisData()@plt>
    0x20e2049: mov    rdi,rbx
    0x20e204c: pop    rbx
    0x20e204d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x20e2040";
}
#endif // XP2 scaffold
