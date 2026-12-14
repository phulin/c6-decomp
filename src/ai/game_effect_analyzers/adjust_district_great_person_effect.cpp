
#if 0 // XP2 scaffold
// GameCore::AI::AdjustDistrictGreatPersonEffect
// XP2 pending 0x20c51a0
GameCore::AI::GameEffectAnalysis::AnalysisData * GameCore::AI::AdjustDistrictGreatPersonEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    /* XP2 assembly
    0x20c51a0: push   rbp
    0x20c51a1: push   r14
    0x20c51a3: push   rbx
    0x20c51a4: sub    rsp,0x60
    0x20c51a8: xorps  xmm0,xmm0
    0x20c51ab: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x20c51b0: lea    rdi,[rsp+0x40]
    0x20c51b5: lea    rdx,[rsp+0x10]
    0x20c51ba: call   1f46870 <GameEffects::ArgumentProcessor::ArgumentProcessor(std::__1::vector<GameEffects::ArgumentDefinition, GameEffects::Memory::Allocator<GameEffects::ArgumentDefinition> > const&, std::__1::shared_ptr<GameEffects::IModifierObject> const&)@plt>
    0x20c51bf: lea    rdi,[rsp+0x10]
    0x20c51c4: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20c51c9: lea    rsi,[rip+0xdd39e6]        # 2e98bb6 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3486>
    0x20c51d0: lea    rdi,[rsp+0x30]
    0x20c51d5: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x20c51da: lea    rdi,[rsp+0x8]
    0x20c51df: xor    esi,esi
    0x20c51e1: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20c51e6: mov    rdx,QWORD PTR [rsp+0x30]
    0x20c51eb: mov    rcx,QWORD PTR [rsp+0x38]
    0x20c51f0: lea    rdi,[rsp+0x10]
    0x20c51f5: lea    rsi,[rsp+0x40]
    0x20c51fa: lea    r8,[rsp+0x8]
    0x20c51ff: call   1ebcf80 <GameEffects::ArgumentProcessor::GetNumericValue(eastl::basic_string_view<char>, FixedPointT<8u> const&) const@plt>
    0x20c5204: lea    rdi,[rsp+0x10]
    0x20c5209: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x20c520e: mov    r14d,eax
    0x20c5211: lea    rsi,[rip+0xd45c9c]        # 2e0aeb4 <typeinfo name for GameCore::AI::GameCollectionAnalysis+0x114>
    0x20c5218: lea    rdi,[rsp+0x20]
    0x20c521d: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x20c5222: call   1f8abd0 <GameCore::Definitions::GetGreatPersonClassDefinitions()@plt>
    0x20c5227: mov    rsi,QWORD PTR [rsp+0x20]
    0x20c522c: mov    rdx,QWORD PTR [rsp+0x28]
    0x20c5231: lea    rdi,[rsp+0x40]
    0x20c5236: mov    r8d,0xffffffff
    0x20c523c: mov    rcx,rax
    0x20c523f: call   1e6ed90 <unsigned int GameEffects::ArgumentProcessor::GetDefinitionIndex<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatPersonClass> >(eastl::basic_string_view<char>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatPersonClass> const&, unsigned int) const@plt>
    0x20c5244: mov    ebp,eax
    0x20c5246: xor    ebx,ebx
    0x20c5248: test   r14d,r14d
    0x20c524b: je     20c52ac
    0x20c524d: cmp    ebp,0xffffffff
    0x20c5250: je     20c52ac
    0x20c5252: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x20c5257: lea    rdx,[rip+0xd45b8a]        # 2e0ade8 <typeinfo name for GameCore::AI::GameCollectionAnalysis+0x48>
    0x20c525e: mov    edi,0x18
    0x20c5263: mov    ecx,0xa60
    0x20c5268: mov    r8d,0x33
    0x20c526e: xor    r9d,r9d
    0x20c5271: mov    esi,eax
    0x20c5273: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x20c5278: mov    rbx,rax
    0x20c527b: mov    rdi,rbx
    0x20c527e: call   1f86f20 <GameCore::AI::AdjustDistrictGreatPersonEffect::DistrictGppData::DistrictGppData()@plt>
    0x20c5283: mov    DWORD PTR [rbx+0x10],r14d
    0x20c5287: mov    DWORD PTR [rbx+0x8],ebp
    0x20c528a: call   1f8abd0 <GameCore::Definitions::GetGreatPersonClassDefinitions()@plt>
    0x20c528f: mov    rdi,rax
    0x20c5292: mov    esi,ebp
    0x20c5294: call   1f58250 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatPersonClass>::At(unsigned int) const@plt>
    0x20c5299: mov    rdi,rax
    0x20c529c: call   1e81aa0 <GameCore::Definition::GreatPersonClass::GetPseudoYieldReference() const@plt>
    0x20c52a1: mov    rdi,rax
    0x20c52a4: call   1f413b0 <GameCore::Definition::PseudoYield::GetCollectionIndex() const@plt>
    0x20c52a9: mov    DWORD PTR [rbx+0xc],eax
    0x20c52ac: lea    rdi,[rsp+0x40]
    0x20c52b1: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20c52b6: mov    rax,rbx
    0x20c52b9: add    rsp,0x60
    0x20c52bd: pop    rbx
    0x20c52be: pop    r14
    0x20c52c0: pop    rbp
    0x20c52c1: ret
    0x20c52c2: jmp    20c52db
    0x20c52c4: mov    rbx,rax
    0x20c52c7: lea    rdi,[rsp+0x10]
    0x20c52cc: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20c52d1: mov    rdi,rbx
    0x20c52d4: call   1f76d40 <_Unwind_Resume@plt>
    0x20c52d9: jmp    20c52db
    0x20c52db: mov    rbx,rax
    0x20c52de: lea    rdi,[rsp+0x40]
    0x20c52e3: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20c52e8: mov    rdi,rbx
    0x20c52eb: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x20c51a0";
}
// XP2 pending 0x20c52f0
bool GameCore::AI::AdjustDistrictGreatPersonEffect::Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const {
    /* XP2 assembly
    0x20c52f0: push   rbp
    0x20c52f1: push   r15
    0x20c52f3: push   r14
    0x20c52f5: push   r12
    0x20c52f7: push   rbx
    0x20c52f8: sub    rsp,0x20
    0x20c52fc: mov    rbp,rdx
    0x20c52ff: mov    rbx,rsi
    0x20c5302: test   rbp,rbp
    0x20c5305: je     20c5383
    0x20c5307: mov    r14b,0x1
    0x20c530a: cmp    DWORD PTR [rbp+0x8],0xffffffff
    0x20c530e: je     20c5386
    0x20c5310: mov    esi,DWORD PTR [rbp+0x10]
    0x20c5313: lea    r15,[rsp+0x8]
    0x20c5318: mov    rdi,r15
    0x20c531b: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20c5320: mov    edx,DWORD PTR [rbp+0xc]
    0x20c5323: mov    rcx,QWORD PTR [rbx+0x80]
    0x20c532a: lea    r12,[rsp+0x10]
    0x20c532f: mov    r8d,0xffffffff
    0x20c5335: mov    rdi,r12
    0x20c5338: mov    rsi,r15
    0x20c533b: call   1edd2c0 <GameCore::AI::ValueManager::NormalizePseudoYields(FixedPointT<8u>, GameCore::PseudoYieldTypes, GameCore::Player::Instance const*, GameCore::PlayerTypes)@plt>
    0x20c5340: movss  xmm0,DWORD PTR [rbx+0xbc]
    0x20c5348: mov    r15,rsp
    0x20c534b: mov    rdi,r15
    0x20c534e: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x20c5353: mov    ecx,DWORD PTR [rbx+0xb4]
    0x20c5359: mov    r8d,DWORD PTR [rbx+0xb8]
    0x20c5360: lea    rbp,[rsp+0x18]
    0x20c5365: mov    rdi,rbp
    0x20c5368: mov    rsi,r12
    0x20c536b: mov    rdx,r15
    0x20c536e: call   1ea41f0 <GameCore::AI::ValueManager::DiscountTimedIncomeStream(FixedPointT<8u>, FixedPointT<8u>, int, int)@plt>
    0x20c5373: mov    rdi,rbp
    0x20c5376: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x20c537b: add    DWORD PTR [rbx+0xc0],eax
    0x20c5381: jmp    20c5386
    0x20c5383: xor    r14d,r14d
    0x20c5386: mov    eax,r14d
    0x20c5389: add    rsp,0x20
    0x20c538d: pop    rbx
    0x20c538e: pop    r12
    0x20c5390: pop    r14
    0x20c5392: pop    r15
    0x20c5394: pop    rbp
    0x20c5395: ret
    */
    throw "TODO: reconstruct 0x20c52f0";
}
// XP2 pending 0x20c53a0
bool GameCore::AI::AdjustDistrictGreatPersonEffect::AnalyzeDefault(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData) const {
    /* XP2 assembly
    0x20c53a0: push   r15
    0x20c53a2: push   r14
    0x20c53a4: push   r12
    0x20c53a6: push   rbx
    0x20c53a7: sub    rsp,0x28
    0x20c53ab: mov    rbx,rdx
    0x20c53ae: mov    r14,rsi
    0x20c53b1: test   rbx,rbx
    0x20c53b4: je     20c5440
    0x20c53ba: mov    eax,DWORD PTR [rbx+0x10]
    0x20c53bd: cvtsi2ss xmm0,eax
    0x20c53c1: mulss  xmm0,DWORD PTR [rip+0xd36f8b]        # 2dfc354 <typeinfo name for GameCore::Message::Slot<GameCore::AI::CityManager, GameCore::AI::OffTurnProcessingStatus, std::__1::function<GameCore::AI::OffTurnProcessingStatus ()> >(GameCore::AI::CityManager*, GameCore::AI::OffTurnProcessingStatus (GameCore::AI::CityManager::*)(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>))::{lambda(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>)#1}+0xa4>
    0x20c53c9: lea    r15,[rsp+0x10]
    0x20c53ce: mov    rdi,r15
    0x20c53d1: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x20c53d6: mov    edx,DWORD PTR [rbx+0xc]
    0x20c53d9: mov    rcx,QWORD PTR [r14+0x80]
    0x20c53e0: lea    r12,[rsp+0x18]
    0x20c53e5: mov    r8d,0xffffffff
    0x20c53eb: mov    rdi,r12
    0x20c53ee: mov    rsi,r15
    0x20c53f1: call   1edd2c0 <GameCore::AI::ValueManager::NormalizePseudoYields(FixedPointT<8u>, GameCore::PseudoYieldTypes, GameCore::Player::Instance const*, GameCore::PlayerTypes)@plt>
    0x20c53f6: movss  xmm0,DWORD PTR [r14+0xbc]
    0x20c53ff: lea    r15,[rsp+0x8]
    0x20c5404: mov    rdi,r15
    0x20c5407: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x20c540c: mov    ecx,DWORD PTR [r14+0xb4]
    0x20c5413: mov    r8d,DWORD PTR [r14+0xb8]
    0x20c541a: lea    rbx,[rsp+0x20]
    0x20c541f: mov    rdi,rbx
    0x20c5422: mov    rsi,r12
    0x20c5425: mov    rdx,r15
    0x20c5428: call   1ea41f0 <GameCore::AI::ValueManager::DiscountTimedIncomeStream(FixedPointT<8u>, FixedPointT<8u>, int, int)@plt>
    0x20c542d: mov    rdi,rbx
    0x20c5430: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x20c5435: add    DWORD PTR [r14+0xc0],eax
    0x20c543c: mov    al,0x1
    0x20c543e: jmp    20c5442
    0x20c5440: xor    eax,eax
    0x20c5442: add    rsp,0x28
    0x20c5446: pop    rbx
    0x20c5447: pop    r12
    0x20c5449: pop    r14
    0x20c544b: pop    r15
    0x20c544d: ret
    */
    throw "TODO: reconstruct 0x20c53a0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::AdjustDistrictGreatPersonEffect::DistrictGppData
// XP2 pending 0x20de590
GameCore::AI::AdjustDistrictGreatPersonEffect::DistrictGppData::DistrictGppData() {
    /* XP2 assembly
    0x20de590: push   rbx
    0x20de591: mov    rbx,rdi
    0x20de594: call   1e100b0 <GameCore::AI::GameEffectAnalysis::AnalysisData::AnalysisData()@plt>
    0x20de599: mov    rax,QWORD PTR [rip+0x1a2e060]        # 3b0c600 <vtable for GameCore::AI::AdjustDistrictGreatPersonEffect::DistrictGppData+0xfa978>
    0x20de5a0: add    rax,0x10
    0x20de5a4: mov    QWORD PTR [rbx],rax
    0x20de5a7: pop    rbx
    0x20de5a8: ret
    */
    throw "TODO: reconstruct 0x20de590";
}
// XP2 pending 0x20e13b0
GameCore::AI::AdjustDistrictGreatPersonEffect::DistrictGppData::~DistrictGppData() {
    /* XP2 assembly
    0x20e13b0: push   rbx
    0x20e13b1: mov    rbx,rdi
    0x20e13b4: call   1e40870 <GameCore::AI::GameEffectAnalysis::AnalysisData::~AnalysisData()@plt>
    0x20e13b9: mov    rdi,rbx
    0x20e13bc: pop    rbx
    0x20e13bd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x20e13b0";
}
#endif // XP2 scaffold
