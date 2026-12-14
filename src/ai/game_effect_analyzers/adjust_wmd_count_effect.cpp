
#if 0 // XP2 scaffold
// GameCore::AI::AdjustWmdCountEffect
// XP2 pending 0x20d0450
GameCore::AI::GameEffectAnalysis::AnalysisData * GameCore::AI::AdjustWmdCountEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    /* XP2 assembly
    0x20d0450: push   rbp
    0x20d0451: push   r14
    0x20d0453: push   rbx
    0x20d0454: sub    rsp,0x60
    0x20d0458: xorps  xmm0,xmm0
    0x20d045b: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x20d0460: lea    rdi,[rsp+0x40]
    0x20d0465: lea    rdx,[rsp+0x10]
    0x20d046a: call   1f46870 <GameEffects::ArgumentProcessor::ArgumentProcessor(std::__1::vector<GameEffects::ArgumentDefinition, GameEffects::Memory::Allocator<GameEffects::ArgumentDefinition> > const&, std::__1::shared_ptr<GameEffects::IModifierObject> const&)@plt>
    0x20d046f: lea    rdi,[rsp+0x10]
    0x20d0474: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20d0479: lea    rsi,[rip+0xdc8736]        # 2e98bb6 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3486>
    0x20d0480: lea    rdi,[rsp+0x30]
    0x20d0485: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x20d048a: lea    rdi,[rsp+0x8]
    0x20d048f: xor    esi,esi
    0x20d0491: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20d0496: mov    rdx,QWORD PTR [rsp+0x30]
    0x20d049b: mov    rcx,QWORD PTR [rsp+0x38]
    0x20d04a0: lea    rdi,[rsp+0x10]
    0x20d04a5: lea    rsi,[rsp+0x40]
    0x20d04aa: lea    r8,[rsp+0x8]
    0x20d04af: call   1ebcf80 <GameEffects::ArgumentProcessor::GetNumericValue(eastl::basic_string_view<char>, FixedPointT<8u> const&) const@plt>
    0x20d04b4: lea    rdi,[rsp+0x10]
    0x20d04b9: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x20d04be: mov    r14d,eax
    0x20d04c1: lea    rsi,[rip+0xe90d56]        # 2f6121e <Serialization::CurrentVersion+0x4e>
    0x20d04c8: lea    rdi,[rsp+0x20]
    0x20d04cd: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x20d04d2: call   1f62f10 <GameCore::Definitions::GetWMDDefinitions()@plt>
    0x20d04d7: mov    rsi,QWORD PTR [rsp+0x20]
    0x20d04dc: mov    rdx,QWORD PTR [rsp+0x28]
    0x20d04e1: lea    rdi,[rsp+0x40]
    0x20d04e6: mov    r8d,0xffffffff
    0x20d04ec: mov    rcx,rax
    0x20d04ef: call   1e1d930 <unsigned int GameEffects::ArgumentProcessor::GetDefinitionIndex<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::WMD> >(eastl::basic_string_view<char>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::WMD> const&, unsigned int) const@plt>
    0x20d04f4: mov    ebp,eax
    0x20d04f6: xor    ebx,ebx
    0x20d04f8: test   r14d,r14d
    0x20d04fb: je     20d053a
    0x20d04fd: cmp    ebp,0xffffffff
    0x20d0500: je     20d053a
    0x20d0502: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x20d0507: lea    rdx,[rip+0xd3a8da]        # 2e0ade8 <typeinfo name for GameCore::AI::GameCollectionAnalysis+0x48>
    0x20d050e: mov    edi,0x10
    0x20d0513: mov    ecx,0x15aa
    0x20d0518: mov    r8d,0x33
    0x20d051e: xor    r9d,r9d
    0x20d0521: mov    esi,eax
    0x20d0523: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x20d0528: mov    rbx,rax
    0x20d052b: mov    rdi,rbx
    0x20d052e: call   1e496f0 <GameCore::AI::AdjustWmdCountEffect::WmdData::WmdData()@plt>
    0x20d0533: mov    DWORD PTR [rbx+0x8],r14d
    0x20d0537: mov    DWORD PTR [rbx+0xc],ebp
    0x20d053a: lea    rdi,[rsp+0x40]
    0x20d053f: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20d0544: mov    rax,rbx
    0x20d0547: add    rsp,0x60
    0x20d054b: pop    rbx
    0x20d054c: pop    r14
    0x20d054e: pop    rbp
    0x20d054f: ret
    0x20d0550: jmp    20d0569
    0x20d0552: mov    rbx,rax
    0x20d0555: lea    rdi,[rsp+0x10]
    0x20d055a: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20d055f: mov    rdi,rbx
    0x20d0562: call   1f76d40 <_Unwind_Resume@plt>
    0x20d0567: jmp    20d0569
    0x20d0569: mov    rbx,rax
    0x20d056c: lea    rdi,[rsp+0x40]
    0x20d0571: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20d0576: mov    rdi,rbx
    0x20d0579: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x20d0450";
}
// XP2 pending 0x20d0580
bool GameCore::AI::AdjustWmdCountEffect::Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const {
    /* XP2 assembly
    0x20d0580: push   rbp
    0x20d0581: push   r15
    0x20d0583: push   r14
    0x20d0585: push   r12
    0x20d0587: push   rbx
    0x20d0588: sub    rsp,0x30
    0x20d058c: mov    rbp,rdx
    0x20d058f: mov    rbx,rsi
    0x20d0592: test   rbp,rbp
    0x20d0595: je     20d06ac
    0x20d059b: mov    rdi,QWORD PTR [rbx+0x80]
    0x20d05a2: mov    r14b,0x1
    0x20d05a5: test   rdi,rdi
    0x20d05a8: je     20d06af
    0x20d05ae: call   1f63ed0 <GameCore::Player::Instance::GetWMDs() const@plt>
    0x20d05b3: mov    rdi,rax
    0x20d05b6: call   1f8fe50 <GameCore::Player::WMDs::GetAllWMDCounts() const@plt>
    0x20d05bb: cmp    eax,0x2
    0x20d05be: jg     20d06af
    0x20d05c4: call   1f62f10 <GameCore::Definitions::GetWMDDefinitions()@plt>
    0x20d05c9: mov    esi,DWORD PTR [rbp+0xc]
    0x20d05cc: mov    rdi,rax
    0x20d05cf: call   1e57b20 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::WMD>::At(unsigned int) const@plt>
    0x20d05d4: mov    rdi,rax
    0x20d05d7: call   1eba730 <GameCore::Definition::WMD::GetBlastRadius() const@plt>
    0x20d05dc: imul   eax,eax
    0x20d05df: lea    r12,[rsp+0x20]
    0x20d05e4: mov    rdi,r12
    0x20d05e7: mov    esi,eax
    0x20d05e9: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20d05ee: mov    rax,QWORD PTR [rip+0x1a4595b]        # 3b15f50 <GameCore::PSEUDOYIELD_NUCLEAR_WEAPON-0xea80c>
    0x20d05f5: mov    edx,DWORD PTR [rax]
    0x20d05f7: mov    rcx,QWORD PTR [rbx+0x80]
    0x20d05fe: lea    r15,[rsp+0x28]
    0x20d0603: mov    r8d,0xffffffff
    0x20d0609: mov    rdi,r15
    0x20d060c: mov    rsi,r12
    0x20d060f: call   1edd2c0 <GameCore::AI::ValueManager::NormalizePseudoYields(FixedPointT<8u>, GameCore::PseudoYieldTypes, GameCore::Player::Instance const*, GameCore::PlayerTypes)@plt>
    0x20d0614: mov    rdi,QWORD PTR [rbx+0x80]
    0x20d061b: call   1f63ed0 <GameCore::Player::Instance::GetWMDs() const@plt>
    0x20d0620: mov    rdi,rax
    0x20d0623: call   1f8fe50 <GameCore::Player::WMDs::GetAllWMDCounts() const@plt>
    0x20d0628: add    eax,0x1
    0x20d062b: imul   eax,eax
    0x20d062e: mov    r12,rsp
    0x20d0631: mov    rdi,r12
    0x20d0634: mov    esi,eax
    0x20d0636: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20d063b: mov    rdi,r15
    0x20d063e: mov    rsi,r12
    0x20d0641: call   1eeff40 <FixedPointT<8u>::operator/=(FixedPointT<8u> const&)@plt>
    0x20d0646: mov    esi,DWORD PTR [rbp+0x8]
    0x20d0649: lea    rbp,[rsp+0x10]
    0x20d064e: mov    rdi,rbp
    0x20d0651: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20d0656: lea    r12,[rsp+0x18]
    0x20d065b: mov    rdi,r12
    0x20d065e: mov    rsi,r15
    0x20d0661: mov    rdx,rbp
    0x20d0664: call   1e67fc0 <FixedPointT<8u>::operator*(FixedPointT<8u> const&) const@plt>
    0x20d0669: movss  xmm0,DWORD PTR [rbx+0xbc]
    0x20d0671: lea    r15,[rsp+0x8]
    0x20d0676: mov    rdi,r15
    0x20d0679: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x20d067e: mov    ecx,DWORD PTR [rbx+0xb4]
    0x20d0684: mov    r8d,DWORD PTR [rbx+0xb8]
    0x20d068b: mov    rbp,rsp
    0x20d068e: mov    rdi,rbp
    0x20d0691: mov    rsi,r12
    0x20d0694: mov    rdx,r15
    0x20d0697: call   1ea41f0 <GameCore::AI::ValueManager::DiscountTimedIncomeStream(FixedPointT<8u>, FixedPointT<8u>, int, int)@plt>
    0x20d069c: mov    rdi,rbp
    0x20d069f: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x20d06a4: add    DWORD PTR [rbx+0xc0],eax
    0x20d06aa: jmp    20d06af
    0x20d06ac: xor    r14d,r14d
    0x20d06af: mov    eax,r14d
    0x20d06b2: add    rsp,0x30
    0x20d06b6: pop    rbx
    0x20d06b7: pop    r12
    0x20d06b9: pop    r14
    0x20d06bb: pop    r15
    0x20d06bd: pop    rbp
    0x20d06be: ret
    */
    throw "TODO: reconstruct 0x20d0580";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::AdjustWmdCountEffect::WmdData
// XP2 pending 0x20df500
GameCore::AI::AdjustWmdCountEffect::WmdData::WmdData() {
    /* XP2 assembly
    0x20df500: push   rbx
    0x20df501: mov    rbx,rdi
    0x20df504: call   1e100b0 <GameCore::AI::GameEffectAnalysis::AnalysisData::AnalysisData()@plt>
    0x20df509: mov    rax,QWORD PTR [rip+0x1a26ea0]        # 3b063b0 <vtable for GameCore::AI::AdjustWmdCountEffect::WmdData+0xf36a8>
    0x20df510: add    rax,0x10
    0x20df514: mov    QWORD PTR [rbx],rax
    0x20df517: pop    rbx
    0x20df518: ret
    */
    throw "TODO: reconstruct 0x20df500";
}
// XP2 pending 0x20e1c10
GameCore::AI::AdjustWmdCountEffect::WmdData::~WmdData() {
    /* XP2 assembly
    0x20e1c10: push   rbx
    0x20e1c11: mov    rbx,rdi
    0x20e1c14: call   1e40870 <GameCore::AI::GameEffectAnalysis::AnalysisData::~AnalysisData()@plt>
    0x20e1c19: mov    rdi,rbx
    0x20e1c1c: pop    rbx
    0x20e1c1d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x20e1c10";
}
#endif // XP2 scaffold
