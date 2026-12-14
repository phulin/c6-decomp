
#if 0 // XP2 scaffold
// GameCore::AI::AdjustPillageImprovementModEffect
// XP2 pending 0x20dacf0
GameCore::AI::GameEffectAnalysis::AnalysisData * GameCore::AI::AdjustPillageImprovementModEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    /* XP2 assembly
    0x20dacf0: push   rbp
    0x20dacf1: push   rbx
    0x20dacf2: sub    rsp,0x58
    0x20dacf6: xorps  xmm0,xmm0
    0x20dacf9: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x20dacfe: lea    rdi,[rsp+0x38]
    0x20dad03: lea    rdx,[rsp+0x10]
    0x20dad08: call   1f46870 <GameEffects::ArgumentProcessor::ArgumentProcessor(std::__1::vector<GameEffects::ArgumentDefinition, GameEffects::Memory::Allocator<GameEffects::ArgumentDefinition> > const&, std::__1::shared_ptr<GameEffects::IModifierObject> const&)@plt>
    0x20dad0d: lea    rdi,[rsp+0x10]
    0x20dad12: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20dad17: lea    rsi,[rip+0xdbde98]        # 2e98bb6 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3486>
    0x20dad1e: lea    rdi,[rsp+0x28]
    0x20dad23: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x20dad28: lea    rdi,[rsp+0x8]
    0x20dad2d: xor    esi,esi
    0x20dad2f: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20dad34: mov    rdx,QWORD PTR [rsp+0x28]
    0x20dad39: mov    rcx,QWORD PTR [rsp+0x30]
    0x20dad3e: lea    rdi,[rsp+0x10]
    0x20dad43: lea    rsi,[rsp+0x38]
    0x20dad48: lea    r8,[rsp+0x8]
    0x20dad4d: call   1ebcf80 <GameEffects::ArgumentProcessor::GetNumericValue(eastl::basic_string_view<char>, FixedPointT<8u> const&) const@plt>
    0x20dad52: lea    rdi,[rsp+0x10]
    0x20dad57: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x20dad5c: mov    ebp,eax
    0x20dad5e: test   ebp,ebp
    0x20dad60: je     20dad98
    0x20dad62: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x20dad67: lea    rdx,[rip+0xd3007a]        # 2e0ade8 <typeinfo name for GameCore::AI::GameCollectionAnalysis+0x48>
    0x20dad6e: mov    edi,0x10
    0x20dad73: mov    ecx,0x212b
    0x20dad78: mov    r8d,0x33
    0x20dad7e: xor    r9d,r9d
    0x20dad81: mov    esi,eax
    0x20dad83: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x20dad88: mov    rbx,rax
    0x20dad8b: mov    rdi,rbx
    0x20dad8e: call   1e4b5e0 <GameCore::AI::AdjustPillageImprovementModEffect::PillageModData::PillageModData()@plt>
    0x20dad93: mov    DWORD PTR [rbx+0x8],ebp
    0x20dad96: jmp    20dad9a
    0x20dad98: xor    ebx,ebx
    0x20dad9a: lea    rdi,[rsp+0x38]
    0x20dad9f: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20dada4: mov    rax,rbx
    0x20dada7: add    rsp,0x58
    0x20dadab: pop    rbx
    0x20dadac: pop    rbp
    0x20dadad: ret
    0x20dadae: jmp    20dadc7
    0x20dadb0: mov    rbx,rax
    0x20dadb3: lea    rdi,[rsp+0x10]
    0x20dadb8: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20dadbd: mov    rdi,rbx
    0x20dadc0: call   1f76d40 <_Unwind_Resume@plt>
    0x20dadc5: jmp    20dadc7
    0x20dadc7: mov    rbx,rax
    0x20dadca: lea    rdi,[rsp+0x38]
    0x20dadcf: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20dadd4: mov    rdi,rbx
    0x20dadd7: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x20dacf0";
}
// XP2 pending 0x20dade0
bool GameCore::AI::AdjustPillageImprovementModEffect::Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const {
    /* XP2 assembly
    0x20dade0: push   rbp
    0x20dade1: push   r15
    0x20dade3: push   r14
    0x20dade5: push   r13
    0x20dade7: push   r12
    0x20dade9: push   rbx
    0x20dadea: sub    rsp,0x48
    0x20dadee: mov    rbx,rsi
    0x20dadf1: test   rdx,rdx
    0x20dadf4: je     20db034
    0x20dadfa: mov    rdi,QWORD PTR [rbx+0x80]
    0x20dae01: mov    al,0x1
    0x20dae03: test   rdi,rdi
    0x20dae06: je     20db036
    0x20dae0c: mov    QWORD PTR [rsp+0x10],rdx
    0x20dae11: call   1e1c4f0 <GameCore::Player::Instance::GetTargets() const@plt>
    0x20dae16: mov    rdi,rax
    0x20dae19: call   1ef03a0 <GameCore::AI::Targets::GetKnowledgeBase() const@plt>
    0x20dae1e: mov    rdi,rax
    0x20dae21: call   1e99320 <GameCore::AI::CivKnowledge::GetKnownCities() const@plt>
    0x20dae26: mov    r14,rax
    0x20dae29: mov    rdi,r14
    0x20dae2c: call   1f70f00 <Types::Vector<GameCore::AI::CityKnowledge, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x20dae31: mov    rbp,rax
    0x20dae34: mov    rdi,r14
    0x20dae37: call   1e71510 <Types::Vector<GameCore::AI::CityKnowledge, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x20dae3c: mov    QWORD PTR [rsp+0x20],rax
    0x20dae41: xor    r12d,r12d
    0x20dae44: cmp    rbp,rax
    0x20dae47: je     20daf77
    0x20dae4d: mov    QWORD PTR [rsp+0x18],rbx
    0x20dae52: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x20dae60: mov    rdi,QWORD PTR [rbx+0x80]
    0x20dae67: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x20dae6c: mov    rbx,rax
    0x20dae6f: mov    rdi,rbp
    0x20dae72: call   1ecc860 <GameCore::AI::CityKnowledge::GetOwner() const@plt>
    0x20dae77: mov    rdi,rbx
    0x20dae7a: mov    esi,eax
    0x20dae7c: call   1fb8b98 <GameCore::Player::Diplomacy::IsAtWarWith(GameCore::PlayerTypes) const@plt>
    0x20dae81: test   al,al
    0x20dae83: je     20daf60
    0x20dae89: lea    rbx,[rsp+0x40]
    0x20dae8e: mov    rdi,rbx
    0x20dae91: mov    rsi,rbp
    0x20dae94: call   1e5a5d0 <GameCore::AI::CityKnowledge::GetId() const@plt>
    0x20dae99: mov    rdi,rbx
    0x20dae9c: call   1f11e70 <GameCore::City::CManager::GetCity(GameCore::Player::ComponentID const&)@plt>
    0x20daea1: mov    rbx,rax
    0x20daea4: test   rbx,rbx
    0x20daea7: je     20daf60
    0x20daead: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x20daeb2: mov    r14,rax
    0x20daeb5: mov    rdi,rbx
    0x20daeb8: call   1ed4ef0 <GameCore::City::IInstance::GetOwner() const@plt>
    0x20daebd: mov    rdi,r14
    0x20daec0: mov    esi,eax
    0x20daec2: call   1e97ac0 <GameCore::Player::Manager::GetPlayer(GameCore::PlayerTypes)@plt>
    0x20daec7: mov    rdi,rax
    0x20daeca: call   1e3c3a0 <GameCore::Player::Instance::GetImprovements() const@plt>
    0x20daecf: mov    rdi,rax
    0x20daed2: call   1f11410 <GameCore::Player::Improvements::GetImprovementPlots() const@plt>
    0x20daed7: mov    rbx,rax
    0x20daeda: mov    rdi,rbx
    0x20daedd: call   1e8cec0 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x20daee2: mov    r14,rax
    0x20daee5: mov    rdi,rbx
    0x20daee8: call   1f69b40 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x20daeed: mov    r15,rax
    0x20daef0: cmp    r14,r15
    0x20daef3: je     20daf60
    0x20daef5: data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x20daf00: mov    ebx,DWORD PTR [r14]
    0x20daf03: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x20daf08: mov    rcx,QWORD PTR [rax]
    0x20daf0b: mov    rdi,rax
    0x20daf0e: mov    esi,ebx
    0x20daf10: call   QWORD PTR [rcx+0x48]
    0x20daf13: mov    r13,rax
    0x20daf16: test   r13,r13
    0x20daf19: je     20daf48
    0x20daf1b: mov    rdi,r13
    0x20daf1e: call   1fb8ff8 <GameCore::Map::Plot::Instance::GetImprovementType() const@plt>
    0x20daf23: call   1ef55e0 <GameCore::Definitions::GetImprovementDefinitions()@plt>
    0x20daf28: mov    rbx,rax
    0x20daf2b: mov    rdi,r13
    0x20daf2e: call   1fb8ff8 <GameCore::Map::Plot::Instance::GetImprovementType() const@plt>
    0x20daf33: mov    rdi,rbx
    0x20daf36: mov    esi,eax
    0x20daf38: call   1ea5480 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement>::At(unsigned int) const@plt>
    0x20daf3d: mov    rdi,rax
    0x20daf40: call   1e14b20 <GameCore::Definition::Improvement::GetPlunderAmount() const@plt>
    0x20daf45: add    r12d,eax
    0x20daf48: add    r14,0x4
    0x20daf4c: cmp    r15,r14
    0x20daf4f: jne    20daf00
    0x20daf51: data16 data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x20daf60: add    rbp,0xe0
    0x20daf67: cmp    rbp,QWORD PTR [rsp+0x20]
    0x20daf6c: mov    rbx,QWORD PTR [rsp+0x18]
    0x20daf71: jne    20dae60
    0x20daf77: cvtsi2ss xmm1,r12d
    0x20daf7c: mulss  xmm1,DWORD PTR [rip+0xd213d8]        # 2dfc35c <typeinfo name for GameCore::Message::Slot<GameCore::AI::CityManager, GameCore::AI::OffTurnProcessingStatus, std::__1::function<GameCore::AI::OffTurnProcessingStatus ()> >(GameCore::AI::CityManager*, GameCore::AI::OffTurnProcessingStatus (GameCore::AI::CityManager::*)(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>))::{lambda(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>)#1}+0xac>
    0x20daf84: mov    rax,QWORD PTR [rsp+0x10]
    0x20daf89: mov    eax,DWORD PTR [rax+0x8]
    0x20daf8c: cvtsi2ss xmm0,eax
    0x20daf90: mulss  xmm0,xmm1
    0x20daf94: mulss  xmm0,DWORD PTR [rip+0xd22be8]        # 2dfdb84 <typeinfo name for std::__1::__function::__base<GameCore::AI::OffTurnProcessingStatus ()>+0x54>
    0x20daf9c: lea    rbp,[rsp+0x40]
    0x20dafa1: mov    rdi,rbp
    0x20dafa4: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x20dafa9: lea    r14,[rsp+0x38]
    0x20dafae: mov    rdi,r14
    0x20dafb1: mov    rsi,rbp
    0x20dafb4: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x20dafb9: mov    rax,QWORD PTR [rip+0x1a31a40]        # 3b0ca00 <GameCore::YIELD_GOLD-0xfaefc>
    0x20dafc0: mov    edx,DWORD PTR [rax]
    0x20dafc2: mov    rcx,QWORD PTR [rbx+0x80]
    0x20dafc9: lea    r15,[rsp+0x8]
    0x20dafce: mov    rdi,r15
    0x20dafd1: mov    rsi,r14
    0x20dafd4: call   1e09920 <GameCore::AI::ValueManager::NormalizeYields(FixedPointT<8u>, GameCore::YieldTypes, GameCore::Player::Instance const*)@plt>
    0x20dafd9: mov    rdi,rbp
    0x20dafdc: mov    rsi,r15
    0x20dafdf: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x20dafe4: lea    r14,[rsp+0x30]
    0x20dafe9: mov    rdi,r14
    0x20dafec: mov    rsi,rbp
    0x20dafef: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x20daff4: movss  xmm0,DWORD PTR [rbx+0xbc]
    0x20daffc: lea    r15,[rsp+0x28]
    0x20db001: mov    rdi,r15
    0x20db004: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x20db009: mov    ecx,DWORD PTR [rbx+0xb4]
    0x20db00f: lea    rbp,[rsp+0x8]
    0x20db014: mov    rdi,rbp
    0x20db017: mov    rsi,r14
    0x20db01a: mov    rdx,r15
    0x20db01d: call   1e6abf0 <GameCore::AI::ValueManager::DiscountFixedAmount(FixedPointT<8u>, FixedPointT<8u>, int)@plt>
    0x20db022: mov    rdi,rbp
    0x20db025: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x20db02a: add    DWORD PTR [rbx+0xc0],eax
    0x20db030: mov    al,0x1
    0x20db032: jmp    20db036
    0x20db034: xor    eax,eax
    0x20db036: add    rsp,0x48
    0x20db03a: pop    rbx
    0x20db03b: pop    r12
    0x20db03d: pop    r13
    0x20db03f: pop    r14
    0x20db041: pop    r15
    0x20db043: pop    rbp
    0x20db044: ret
    */
    throw "TODO: reconstruct 0x20dade0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::AdjustPillageImprovementModEffect::PillageModData
// XP2 pending 0x20e0960
GameCore::AI::AdjustPillageImprovementModEffect::PillageModData::PillageModData() {
    /* XP2 assembly
    0x20e0960: push   rbx
    0x20e0961: mov    rbx,rdi
    0x20e0964: call   1e100b0 <GameCore::AI::GameEffectAnalysis::AnalysisData::AnalysisData()@plt>
    0x20e0969: mov    rax,QWORD PTR [rip+0x1a40b80]        # 3b214f0 <vtable for GameCore::AI::AdjustPillageImprovementModEffect::PillageModData+0x10d768>
    0x20e0970: add    rax,0x10
    0x20e0974: mov    QWORD PTR [rbx],rax
    0x20e0977: pop    rbx
    0x20e0978: ret
    */
    throw "TODO: reconstruct 0x20e0960";
}
// XP2 pending 0x20e2a50
GameCore::AI::AdjustPillageImprovementModEffect::PillageModData::~PillageModData() {
    /* XP2 assembly
    0x20e2a50: push   rbx
    0x20e2a51: mov    rbx,rdi
    0x20e2a54: call   1e40870 <GameCore::AI::GameEffectAnalysis::AnalysisData::~AnalysisData()@plt>
    0x20e2a59: mov    rdi,rbx
    0x20e2a5c: pop    rbx
    0x20e2a5d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x20e2a50";
}
#endif // XP2 scaffold
