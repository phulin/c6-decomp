
#if 0 // XP2 scaffold
// GameCore::AI::PlayerTourismEffect
// XP2 pending 0x20caf70
GameCore::AI::GameEffectAnalysis::AnalysisData * GameCore::AI::PlayerTourismEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    /* XP2 assembly
    0x20caf70: push   rbp
    0x20caf71: push   r15
    0x20caf73: push   r14
    0x20caf75: push   rbx
    0x20caf76: sub    rsp,0x58
    0x20caf7a: xorps  xmm0,xmm0
    0x20caf7d: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x20caf82: lea    rdi,[rsp+0x38]
    0x20caf87: lea    rdx,[rsp+0x10]
    0x20caf8c: call   1f46870 <GameEffects::ArgumentProcessor::ArgumentProcessor(std::__1::vector<GameEffects::ArgumentDefinition, GameEffects::Memory::Allocator<GameEffects::ArgumentDefinition> > const&, std::__1::shared_ptr<GameEffects::IModifierObject> const&)@plt>
    0x20caf91: lea    rdi,[rsp+0x10]
    0x20caf96: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20caf9b: lea    rsi,[rip+0xdcdc14]        # 2e98bb6 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3486>
    0x20cafa2: lea    rdi,[rsp+0x28]
    0x20cafa7: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x20cafac: lea    rdi,[rsp+0x8]
    0x20cafb1: xor    esi,esi
    0x20cafb3: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20cafb8: mov    rdx,QWORD PTR [rsp+0x28]
    0x20cafbd: mov    rcx,QWORD PTR [rsp+0x30]
    0x20cafc2: lea    rdi,[rsp+0x10]
    0x20cafc7: lea    rsi,[rsp+0x38]
    0x20cafcc: lea    r8,[rsp+0x8]
    0x20cafd1: call   1ebcf80 <GameEffects::ArgumentProcessor::GetNumericValue(eastl::basic_string_view<char>, FixedPointT<8u> const&) const@plt>
    0x20cafd6: lea    rdi,[rsp+0x10]
    0x20cafdb: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x20cafe0: mov    ebp,eax
    0x20cafe2: test   ebp,ebp
    0x20cafe4: je     20cb038
    0x20cafe6: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x20cafeb: mov    r15d,eax
    0x20cafee: lea    rdx,[rip+0xd3fdf3]        # 2e0ade8 <typeinfo name for GameCore::AI::GameCollectionAnalysis+0x48>
    0x20caff5: mov    edi,0x10
    0x20caffa: mov    ecx,0x1042
    0x20cafff: mov    r8d,0x33
    0x20cb005: xor    r9d,r9d
    0x20cb008: mov    esi,r15d
    0x20cb00b: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x20cb010: mov    rbx,rax
    0x20cb013: mov    rdi,rbx
    0x20cb016: call   1eddb50 <GameCore::AI::PlayerTourismEffect::TourismData::TourismData()@plt>
    0x20cb01b: xorps  xmm0,xmm0
    0x20cb01e: cvtsi2ss xmm0,ebp
    0x20cb022: mulss  xmm0,DWORD PTR [rip+0xd32b5a]        # 2dfdb84 <typeinfo name for std::__1::__function::__base<GameCore::AI::OffTurnProcessingStatus ()>+0x54>
    0x20cb02a: mov    rdi,rbx
    0x20cb02d: add    rdi,0x8
    0x20cb031: call   1f49130 <FixedPointT<8u>::operator=(float)@plt>
    0x20cb036: jmp    20cb03a
    0x20cb038: xor    ebx,ebx
    0x20cb03a: lea    rdi,[rsp+0x38]
    0x20cb03f: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20cb044: mov    rax,rbx
    0x20cb047: add    rsp,0x58
    0x20cb04b: pop    rbx
    0x20cb04c: pop    r14
    0x20cb04e: pop    r15
    0x20cb050: pop    rbp
    0x20cb051: ret
    0x20cb052: mov    r14,rax
    0x20cb055: lea    rdx,[rip+0xd3fd8c]        # 2e0ade8 <typeinfo name for GameCore::AI::GameCollectionAnalysis+0x48>
    0x20cb05c: mov    ecx,0x1042
    0x20cb061: mov    r8d,0x33
    0x20cb067: xor    r9d,r9d
    0x20cb06a: mov    rdi,rbx
    0x20cb06d: mov    esi,r15d
    0x20cb070: call   1e29870 <operator delete(void*, int, char const*, int, int, int)@plt>
    0x20cb075: jmp    20cb093
    0x20cb077: jmp    20cb090
    0x20cb079: mov    r14,rax
    0x20cb07c: lea    rdi,[rsp+0x10]
    0x20cb081: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20cb086: mov    rdi,r14
    0x20cb089: call   1f76d40 <_Unwind_Resume@plt>
    0x20cb08e: jmp    20cb090
    0x20cb090: mov    r14,rax
    0x20cb093: lea    rdi,[rsp+0x38]
    0x20cb098: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20cb09d: mov    rdi,r14
    0x20cb0a0: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x20caf70";
}
// XP2 pending 0x20cb0b0
bool GameCore::AI::PlayerTourismEffect::Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const {
    /* XP2 assembly
    0x20cb0b0: push   rbp
    0x20cb0b1: push   r15
    0x20cb0b3: push   r14
    0x20cb0b5: push   r13
    0x20cb0b7: push   r12
    0x20cb0b9: push   rbx
    0x20cb0ba: sub    rsp,0x28
    0x20cb0be: mov    r12,rdx
    0x20cb0c1: mov    r15,rsi
    0x20cb0c4: test   r12,r12
    0x20cb0c7: je     20cb1e3
    0x20cb0cd: mov    rdi,QWORD PTR [r15+0x80]
    0x20cb0d4: mov    r14b,0x1
    0x20cb0d7: test   rdi,rdi
    0x20cb0da: je     20cb1e6
    0x20cb0e0: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x20cb0e5: mov    rbx,rax
    0x20cb0e8: mov    rdi,rbx
    0x20cb0eb: call   1f00c70 <GameCore::Player::Cities::begin() const@plt>
    0x20cb0f0: mov    QWORD PTR [rsp+0x8],rax
    0x20cb0f5: mov    rdi,rbx
    0x20cb0f8: call   1f27f60 <GameCore::Player::Cities::end() const@plt>
    0x20cb0fd: mov    QWORD PTR [rsp],rax
    0x20cb101: lea    rdi,[rsp+0x8]
    0x20cb106: mov    rsi,rsp
    0x20cb109: call   1e9e500 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x20cb10e: xor    ebx,ebx
    0x20cb110: test   al,al
    0x20cb112: je     20cb151
    0x20cb114: xor    ebx,ebx
    0x20cb116: lea    rbp,[rsp+0x8]
    0x20cb11b: mov    r13,rsp
    0x20cb11e: xchg   ax,ax
    0x20cb120: mov    rdi,rbp
    0x20cb123: call   1e8c370 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator*() const@plt>
    0x20cb128: mov    rdi,rax
    0x20cb12b: call   1f3c170 <GameCore::City::Instance::GetCulture() const@plt>
    0x20cb130: mov    rdi,rax
    0x20cb133: call   1eaaef0 <GameCore::City::Culture::GetTourism() const@plt>
    0x20cb138: add    ebx,eax
    0x20cb13a: mov    rdi,rbp
    0x20cb13d: call   1f360a0 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator++()@plt>
    0x20cb142: mov    rdi,rbp
    0x20cb145: mov    rsi,r13
    0x20cb148: call   1e9e500 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x20cb14d: test   al,al
    0x20cb14f: jne    20cb120
    0x20cb151: add    r12,0x8
    0x20cb155: mov    rbp,rsp
    0x20cb158: mov    rdi,rbp
    0x20cb15b: mov    esi,ebx
    0x20cb15d: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20cb162: lea    rbx,[rsp+0x18]
    0x20cb167: mov    rdi,rbx
    0x20cb16a: mov    rsi,r12
    0x20cb16d: mov    rdx,rbp
    0x20cb170: call   1e67fc0 <FixedPointT<8u>::operator*(FixedPointT<8u> const&) const@plt>
    0x20cb175: mov    rax,QWORD PTR [rip+0x1a525ec]        # 3b1d768 <GameCore::PSEUDOYIELD_TOURISM-0xe3010>
    0x20cb17c: mov    edx,DWORD PTR [rax]
    0x20cb17e: mov    rcx,QWORD PTR [r15+0x80]
    0x20cb185: lea    r12,[rsp+0x20]
    0x20cb18a: mov    r8d,0xffffffff
    0x20cb190: mov    rdi,r12
    0x20cb193: mov    rsi,rbx
    0x20cb196: call   1edd2c0 <GameCore::AI::ValueManager::NormalizePseudoYields(FixedPointT<8u>, GameCore::PseudoYieldTypes, GameCore::Player::Instance const*, GameCore::PlayerTypes)@plt>
    0x20cb19b: movss  xmm0,DWORD PTR [r15+0xbc]
    0x20cb1a4: lea    rbx,[rsp+0x10]
    0x20cb1a9: mov    rdi,rbx
    0x20cb1ac: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x20cb1b1: mov    ecx,DWORD PTR [r15+0xb4]
    0x20cb1b8: mov    r8d,DWORD PTR [r15+0xb8]
    0x20cb1bf: lea    rbp,[rsp+0x8]
    0x20cb1c4: mov    rdi,rbp
    0x20cb1c7: mov    rsi,r12
    0x20cb1ca: mov    rdx,rbx
    0x20cb1cd: call   1ea41f0 <GameCore::AI::ValueManager::DiscountTimedIncomeStream(FixedPointT<8u>, FixedPointT<8u>, int, int)@plt>
    0x20cb1d2: mov    rdi,rbp
    0x20cb1d5: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x20cb1da: add    DWORD PTR [r15+0xc0],eax
    0x20cb1e1: jmp    20cb1e6
    0x20cb1e3: xor    r14d,r14d
    0x20cb1e6: mov    eax,r14d
    0x20cb1e9: add    rsp,0x28
    0x20cb1ed: pop    rbx
    0x20cb1ee: pop    r12
    0x20cb1f0: pop    r13
    0x20cb1f2: pop    r14
    0x20cb1f4: pop    r15
    0x20cb1f6: pop    rbp
    0x20cb1f7: ret
    */
    throw "TODO: reconstruct 0x20cb0b0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::PlayerTourismEffect::TourismData
// XP2 pending 0x20dec60
GameCore::AI::PlayerTourismEffect::TourismData::TourismData() {
    /* XP2 assembly
    0x20dec60: push   rbx
    0x20dec61: mov    rbx,rdi
    0x20dec64: call   1e100b0 <GameCore::AI::GameEffectAnalysis::AnalysisData::AnalysisData()@plt>
    0x20dec69: mov    rax,QWORD PTR [rip+0x1a2c5e8]        # 3b0b258 <vtable for GameCore::AI::PlayerTourismEffect::TourismData+0xf8d10>
    0x20dec70: add    rax,0x10
    0x20dec74: mov    QWORD PTR [rbx],rax
    0x20dec77: add    rbx,0x8
    0x20dec7b: mov    rdi,rbx
    0x20dec7e: pop    rbx
    0x20dec7f: jmp    1e4f8f0 <FixedPointT<8u>::FixedPointT()@plt>
    */
    throw "TODO: reconstruct 0x20dec60";
}
// XP2 pending 0x20e1810
GameCore::AI::PlayerTourismEffect::TourismData::~TourismData() {
    /* XP2 assembly
    0x20e1810: push   rbx
    0x20e1811: mov    rbx,rdi
    0x20e1814: call   1e40870 <GameCore::AI::GameEffectAnalysis::AnalysisData::~AnalysisData()@plt>
    0x20e1819: mov    rdi,rbx
    0x20e181c: pop    rbx
    0x20e181d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x20e1810";
}
#endif // XP2 scaffold
