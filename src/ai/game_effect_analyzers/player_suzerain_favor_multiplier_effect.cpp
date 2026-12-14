
#if 0 // XP2 scaffold
// GameCore::AI::PlayerSuzerainFavorMultiplierEffect
// XP2 pending 0x20cac20
GameCore::AI::GameEffectAnalysis::AnalysisData * GameCore::AI::PlayerSuzerainFavorMultiplierEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    /* XP2 assembly
    0x20cac20: push   rbp
    0x20cac21: push   rbx
    0x20cac22: sub    rsp,0x58
    0x20cac26: xorps  xmm0,xmm0
    0x20cac29: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x20cac2e: lea    rdi,[rsp+0x38]
    0x20cac33: lea    rdx,[rsp+0x10]
    0x20cac38: call   1f46870 <GameEffects::ArgumentProcessor::ArgumentProcessor(std::__1::vector<GameEffects::ArgumentDefinition, GameEffects::Memory::Allocator<GameEffects::ArgumentDefinition> > const&, std::__1::shared_ptr<GameEffects::IModifierObject> const&)@plt>
    0x20cac3d: lea    rdi,[rsp+0x10]
    0x20cac42: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20cac47: lea    rsi,[rip+0xdcdf68]        # 2e98bb6 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3486>
    0x20cac4e: lea    rdi,[rsp+0x28]
    0x20cac53: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x20cac58: lea    rdi,[rsp+0x8]
    0x20cac5d: xor    esi,esi
    0x20cac5f: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20cac64: mov    rdx,QWORD PTR [rsp+0x28]
    0x20cac69: mov    rcx,QWORD PTR [rsp+0x30]
    0x20cac6e: lea    rdi,[rsp+0x10]
    0x20cac73: lea    rsi,[rsp+0x38]
    0x20cac78: lea    r8,[rsp+0x8]
    0x20cac7d: call   1ebcf80 <GameEffects::ArgumentProcessor::GetNumericValue(eastl::basic_string_view<char>, FixedPointT<8u> const&) const@plt>
    0x20cac82: lea    rdi,[rsp+0x10]
    0x20cac87: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x20cac8c: mov    ebp,eax
    0x20cac8e: test   ebp,ebp
    0x20cac90: je     20cacc8
    0x20cac92: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x20cac97: lea    rdx,[rip+0xd4014a]        # 2e0ade8 <typeinfo name for GameCore::AI::GameCollectionAnalysis+0x48>
    0x20cac9e: mov    edi,0x10
    0x20caca3: mov    ecx,0xff6
    0x20caca8: mov    r8d,0x33
    0x20cacae: xor    r9d,r9d
    0x20cacb1: mov    esi,eax
    0x20cacb3: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x20cacb8: mov    rbx,rax
    0x20cacbb: mov    rdi,rbx
    0x20cacbe: call   1f72e70 <GameCore::AI::PlayerSuzerainFavorMultiplierEffect::SuzerainFavorMultiplierFavorData::SuzerainFavorMultiplierFavorData()@plt>
    0x20cacc3: mov    DWORD PTR [rbx+0x8],ebp
    0x20cacc6: jmp    20cacca
    0x20cacc8: xor    ebx,ebx
    0x20cacca: lea    rdi,[rsp+0x38]
    0x20caccf: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20cacd4: mov    rax,rbx
    0x20cacd7: add    rsp,0x58
    0x20cacdb: pop    rbx
    0x20cacdc: pop    rbp
    0x20cacdd: ret
    0x20cacde: jmp    20cacf7
    0x20cace0: mov    rbx,rax
    0x20cace3: lea    rdi,[rsp+0x10]
    0x20cace8: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20caced: mov    rdi,rbx
    0x20cacf0: call   1f76d40 <_Unwind_Resume@plt>
    0x20cacf5: jmp    20cacf7
    0x20cacf7: mov    rbx,rax
    0x20cacfa: lea    rdi,[rsp+0x38]
    0x20cacff: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20cad04: mov    rdi,rbx
    0x20cad07: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x20cac20";
}
// XP2 pending 0x20cad10
bool GameCore::AI::PlayerSuzerainFavorMultiplierEffect::Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const {
    /* XP2 assembly
    0x20cad10: push   r15
    0x20cad12: push   r14
    0x20cad14: push   r12
    0x20cad16: push   rbx
    0x20cad17: sub    rsp,0x28
    0x20cad1b: mov    rbx,rdx
    0x20cad1e: mov    r14,rsi
    0x20cad21: test   rbx,rbx
    0x20cad24: je     20cadd4
    0x20cad2a: mov    rdi,QWORD PTR [r14+0x80]
    0x20cad31: test   rdi,rdi
    0x20cad34: je     20cadd8
    0x20cad3a: call   1e05e60 <GameCore::Player::Instance::GetInfluence() const@plt>
    0x20cad3f: mov    rdi,rax
    0x20cad42: call   1e017a0 <GameCore::Player::Influence::CountTributaries() const@plt>
    0x20cad47: imul   eax,DWORD PTR [rbx+0x8]
    0x20cad4b: lea    r15,[rsp+0x18]
    0x20cad50: mov    rdi,r15
    0x20cad53: mov    esi,eax
    0x20cad55: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20cad5a: mov    rax,QWORD PTR [rip+0x1a483cf]        # 3b13130 <GameCore::PSEUDOYIELD_DIPLOMATIC_FAVOR-0xed590>
    0x20cad61: mov    edx,DWORD PTR [rax]
    0x20cad63: mov    rcx,QWORD PTR [r14+0x80]
    0x20cad6a: lea    rbx,[rsp+0x20]
    0x20cad6f: mov    r8d,0xffffffff
    0x20cad75: mov    rdi,rbx
    0x20cad78: mov    rsi,r15
    0x20cad7b: call   1edd2c0 <GameCore::AI::ValueManager::NormalizePseudoYields(FixedPointT<8u>, GameCore::PseudoYieldTypes, GameCore::Player::Instance const*, GameCore::PlayerTypes)@plt>
    0x20cad80: lea    r15,[rsp+0x8]
    0x20cad85: mov    rdi,r15
    0x20cad88: mov    rsi,rbx
    0x20cad8b: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x20cad90: movss  xmm0,DWORD PTR [r14+0xbc]
    0x20cad99: mov    r12,rsp
    0x20cad9c: mov    rdi,r12
    0x20cad9f: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x20cada4: mov    ecx,DWORD PTR [r14+0xb4]
    0x20cadab: mov    r8d,DWORD PTR [r14+0xb8]
    0x20cadb2: lea    rbx,[rsp+0x10]
    0x20cadb7: mov    rdi,rbx
    0x20cadba: mov    rsi,r15
    0x20cadbd: mov    rdx,r12
    0x20cadc0: call   1ea41f0 <GameCore::AI::ValueManager::DiscountTimedIncomeStream(FixedPointT<8u>, FixedPointT<8u>, int, int)@plt>
    0x20cadc5: mov    rdi,rbx
    0x20cadc8: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x20cadcd: test   eax,eax
    0x20cadcf: setne  al
    0x20cadd2: jmp    20cadda
    0x20cadd4: xor    eax,eax
    0x20cadd6: jmp    20cadda
    0x20cadd8: mov    al,0x1
    0x20cadda: add    rsp,0x28
    0x20cadde: pop    rbx
    0x20caddf: pop    r12
    0x20cade1: pop    r14
    0x20cade3: pop    r15
    0x20cade5: ret
    */
    throw "TODO: reconstruct 0x20cad10";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::PlayerSuzerainFavorMultiplierEffect::SuzerainFavorMultiplierFavorData
// XP2 pending 0x20dec10
GameCore::AI::PlayerSuzerainFavorMultiplierEffect::SuzerainFavorMultiplierFavorData::SuzerainFavorMultiplierFavorData() {
    /* XP2 assembly
    0x20dec10: push   rbx
    0x20dec11: mov    rbx,rdi
    0x20dec14: call   1e100b0 <GameCore::AI::GameEffectAnalysis::AnalysisData::AnalysisData()@plt>
    0x20dec19: mov    rax,QWORD PTR [rip+0x1a27e98]        # 3b06ab8 <vtable for GameCore::AI::PlayerSuzerainFavorMultiplierEffect::SuzerainFavorMultiplierFavorData+0xf45f0>
    0x20dec20: add    rax,0x10
    0x20dec24: mov    QWORD PTR [rbx],rax
    0x20dec27: pop    rbx
    0x20dec28: ret
    */
    throw "TODO: reconstruct 0x20dec10";
}
// XP2 pending 0x20e17d0
GameCore::AI::PlayerSuzerainFavorMultiplierEffect::SuzerainFavorMultiplierFavorData::~SuzerainFavorMultiplierFavorData() {
    /* XP2 assembly
    0x20e17d0: push   rbx
    0x20e17d1: mov    rbx,rdi
    0x20e17d4: call   1e40870 <GameCore::AI::GameEffectAnalysis::AnalysisData::~AnalysisData()@plt>
    0x20e17d9: mov    rdi,rbx
    0x20e17dc: pop    rbx
    0x20e17dd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x20e17d0";
}
#endif // XP2 scaffold
