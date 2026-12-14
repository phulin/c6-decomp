
#if 0 // XP2 scaffold
// GameCore::AI::AdjustCityAirDefenseEffect
// XP2 pending 0x20bf170
GameCore::AI::GameEffectAnalysis::AnalysisData * GameCore::AI::AdjustCityAirDefenseEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    /* XP2 assembly
    0x20bf170: push   rbp
    0x20bf171: push   r15
    0x20bf173: push   r14
    0x20bf175: push   rbx
    0x20bf176: sub    rsp,0x58
    0x20bf17a: xorps  xmm0,xmm0
    0x20bf17d: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x20bf182: lea    rdi,[rsp+0x38]
    0x20bf187: lea    rdx,[rsp+0x10]
    0x20bf18c: call   1f46870 <GameEffects::ArgumentProcessor::ArgumentProcessor(std::__1::vector<GameEffects::ArgumentDefinition, GameEffects::Memory::Allocator<GameEffects::ArgumentDefinition> > const&, std::__1::shared_ptr<GameEffects::IModifierObject> const&)@plt>
    0x20bf191: lea    rdi,[rsp+0x10]
    0x20bf196: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20bf19b: lea    rsi,[rip+0xdd9a14]        # 2e98bb6 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3486>
    0x20bf1a2: lea    rdi,[rsp+0x28]
    0x20bf1a7: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x20bf1ac: lea    rdi,[rsp+0x8]
    0x20bf1b1: xor    esi,esi
    0x20bf1b3: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20bf1b8: mov    rdx,QWORD PTR [rsp+0x28]
    0x20bf1bd: mov    rcx,QWORD PTR [rsp+0x30]
    0x20bf1c2: lea    rdi,[rsp+0x10]
    0x20bf1c7: lea    rsi,[rsp+0x38]
    0x20bf1cc: lea    r8,[rsp+0x8]
    0x20bf1d1: call   1ebcf80 <GameEffects::ArgumentProcessor::GetNumericValue(eastl::basic_string_view<char>, FixedPointT<8u> const&) const@plt>
    0x20bf1d6: lea    rdi,[rsp+0x10]
    0x20bf1db: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x20bf1e0: mov    ebp,eax
    0x20bf1e2: test   ebp,ebp
    0x20bf1e4: je     20bf240
    0x20bf1e6: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x20bf1eb: mov    r15d,eax
    0x20bf1ee: lea    rdx,[rip+0xd4bbf3]        # 2e0ade8 <typeinfo name for GameCore::AI::GameCollectionAnalysis+0x48>
    0x20bf1f5: mov    edi,0x10
    0x20bf1fa: mov    ecx,0x353
    0x20bf1ff: mov    r8d,0x33
    0x20bf205: xor    r9d,r9d
    0x20bf208: mov    esi,r15d
    0x20bf20b: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x20bf210: mov    rbx,rax
    0x20bf213: mov    rdi,rbx
    0x20bf216: call   1f0b3b0 <GameCore::AI::AdjustCityAirDefenseEffect::AirDefenseData::AirDefenseData()@plt>
    0x20bf21b: movsxd rax,ebp
    0x20bf21e: imul   rsi,rax,0x51eb851f
    0x20bf225: mov    rax,rsi
    0x20bf228: shr    rax,0x3f
    0x20bf22c: sar    rsi,0x25
    0x20bf230: add    esi,eax
    0x20bf232: mov    rdi,rbx
    0x20bf235: add    rdi,0x8
    0x20bf239: call   1f3afa0 <FixedPointT<8u>::operator=(int)@plt>
    0x20bf23e: jmp    20bf242
    0x20bf240: xor    ebx,ebx
    0x20bf242: lea    rdi,[rsp+0x38]
    0x20bf247: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20bf24c: mov    rax,rbx
    0x20bf24f: add    rsp,0x58
    0x20bf253: pop    rbx
    0x20bf254: pop    r14
    0x20bf256: pop    r15
    0x20bf258: pop    rbp
    0x20bf259: ret
    0x20bf25a: mov    r14,rax
    0x20bf25d: lea    rdx,[rip+0xd4bb84]        # 2e0ade8 <typeinfo name for GameCore::AI::GameCollectionAnalysis+0x48>
    0x20bf264: mov    ecx,0x353
    0x20bf269: mov    r8d,0x33
    0x20bf26f: xor    r9d,r9d
    0x20bf272: mov    rdi,rbx
    0x20bf275: mov    esi,r15d
    0x20bf278: call   1e29870 <operator delete(void*, int, char const*, int, int, int)@plt>
    0x20bf27d: jmp    20bf29b
    0x20bf27f: jmp    20bf298
    0x20bf281: mov    r14,rax
    0x20bf284: lea    rdi,[rsp+0x10]
    0x20bf289: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20bf28e: mov    rdi,r14
    0x20bf291: call   1f76d40 <_Unwind_Resume@plt>
    0x20bf296: jmp    20bf298
    0x20bf298: mov    r14,rax
    0x20bf29b: lea    rdi,[rsp+0x38]
    0x20bf2a0: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20bf2a5: mov    rdi,r14
    0x20bf2a8: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x20bf170";
}
// XP2 pending 0x20bf2b0
bool GameCore::AI::AdjustCityAirDefenseEffect::Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const {
    /* XP2 assembly
    0x20bf2b0: push   rbp
    0x20bf2b1: push   r15
    0x20bf2b3: push   r14
    0x20bf2b5: push   r12
    0x20bf2b7: push   rbx
    0x20bf2b8: sub    rsp,0x20
    0x20bf2bc: mov    rbx,rsi
    0x20bf2bf: test   rdx,rdx
    0x20bf2c2: je     20bf364
    0x20bf2c8: mov    rdi,QWORD PTR [rbx+0x80]
    0x20bf2cf: test   rdi,rdi
    0x20bf2d2: je     20bf364
    0x20bf2d8: mov    bpl,0x1
    0x20bf2db: cmp    QWORD PTR [rbx+0x70],0x0
    0x20bf2e0: je     20bf366
    0x20bf2e6: call   1e1c4f0 <GameCore::Player::Instance::GetTargets() const@plt>
    0x20bf2eb: mov    rdi,rax
    0x20bf2ee: call   1ef03a0 <GameCore::AI::Targets::GetKnowledgeBase() const@plt>
    0x20bf2f3: mov    r14,rax
    0x20bf2f6: mov    rsi,QWORD PTR [rbx+0x70]
    0x20bf2fa: lea    r15,[rsp+0x18]
    0x20bf2ff: mov    rdi,r15
    0x20bf302: call   1fb23b0 <GameCore::City::IInstance::GetComponentID() const@plt>
    0x20bf307: mov    rdi,r14
    0x20bf30a: mov    rsi,r15
    0x20bf30d: call   1f2e2e0 <GameCore::AI::CivKnowledge::GetKnownCity(GameCore::Player::CityID) const@plt>
    0x20bf312: test   rax,rax
    0x20bf315: je     20bf366
    0x20bf317: mov    rdx,QWORD PTR [rbx+0x80]
    0x20bf31e: lea    r14,[rsp+0x10]
    0x20bf323: mov    rdi,r14
    0x20bf326: mov    rsi,rax
    0x20bf329: call   1e08a70 <GameCore::AI::ValueManager::CityValue(GameCore::AI::CityKnowledge const&, GameCore::Player::Instance const*)@plt>
    0x20bf32e: mov    r15,rsp
    0x20bf331: movss  xmm0,DWORD PTR [rip+0xd3e84b]        # 2dfdb84 <typeinfo name for std::__1::__function::__base<GameCore::AI::OffTurnProcessingStatus ()>+0x54>
    0x20bf339: mov    rdi,r15
    0x20bf33c: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x20bf341: lea    r12,[rsp+0x8]
    0x20bf346: mov    rdi,r12
    0x20bf349: mov    rsi,r14
    0x20bf34c: mov    rdx,r15
    0x20bf34f: call   1e67fc0 <FixedPointT<8u>::operator*(FixedPointT<8u> const&) const@plt>
    0x20bf354: mov    rdi,r12
    0x20bf357: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x20bf35c: add    DWORD PTR [rbx+0xc0],eax
    0x20bf362: jmp    20bf366
    0x20bf364: xor    ebp,ebp
    0x20bf366: mov    eax,ebp
    0x20bf368: add    rsp,0x20
    0x20bf36c: pop    rbx
    0x20bf36d: pop    r12
    0x20bf36f: pop    r14
    0x20bf371: pop    r15
    0x20bf373: pop    rbp
    0x20bf374: ret
    */
    throw "TODO: reconstruct 0x20bf2b0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::AdjustCityAirDefenseEffect::AirDefenseData
// XP2 pending 0x20dd9d0
GameCore::AI::AdjustCityAirDefenseEffect::AirDefenseData::AirDefenseData() {
    /* XP2 assembly
    0x20dd9d0: push   rbx
    0x20dd9d1: mov    rbx,rdi
    0x20dd9d4: call   1e100b0 <GameCore::AI::GameEffectAnalysis::AnalysisData::AnalysisData()@plt>
    0x20dd9d9: mov    rax,QWORD PTR [rip+0x1a2b5e8]        # 3b08fc8 <vtable for GameCore::AI::AdjustCityAirDefenseEffect::AirDefenseData+0xf7e00>
    0x20dd9e0: add    rax,0x10
    0x20dd9e4: mov    QWORD PTR [rbx],rax
    0x20dd9e7: add    rbx,0x8
    0x20dd9eb: mov    rdi,rbx
    0x20dd9ee: pop    rbx
    0x20dd9ef: jmp    1e4f8f0 <FixedPointT<8u>::FixedPointT()@plt>
    */
    throw "TODO: reconstruct 0x20dd9d0";
}
// XP2 pending 0x20e0dd0
GameCore::AI::AdjustCityAirDefenseEffect::AirDefenseData::~AirDefenseData() {
    /* XP2 assembly
    0x20e0dd0: push   rbx
    0x20e0dd1: mov    rbx,rdi
    0x20e0dd4: call   1e40870 <GameCore::AI::GameEffectAnalysis::AnalysisData::~AnalysisData()@plt>
    0x20e0dd9: mov    rdi,rbx
    0x20e0ddc: pop    rbx
    0x20e0ddd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x20e0dd0";
}
#endif // XP2 scaffold
