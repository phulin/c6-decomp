
#if 0 // XP2 scaffold
// GameCore::AI::AdjustCityCorpsArmyProductionEffect
// XP2 pending 0x20c0130
GameCore::AI::GameEffectAnalysis::AnalysisData * GameCore::AI::AdjustCityCorpsArmyProductionEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    /* XP2 assembly
    0x20c0130: push   rbp
    0x20c0131: push   r15
    0x20c0133: push   r14
    0x20c0135: push   rbx
    0x20c0136: sub    rsp,0x68
    0x20c013a: xorps  xmm0,xmm0
    0x20c013d: movaps XMMWORD PTR [rsp],xmm0
    0x20c0141: lea    rdi,[rsp+0x48]
    0x20c0146: mov    rdx,rsp
    0x20c0149: call   1f46870 <GameEffects::ArgumentProcessor::ArgumentProcessor(std::__1::vector<GameEffects::ArgumentDefinition, GameEffects::Memory::Allocator<GameEffects::ArgumentDefinition> > const&, std::__1::shared_ptr<GameEffects::IModifierObject> const&)@plt>
    0x20c014e: mov    rdi,rsp
    0x20c0151: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20c0156: lea    rsi,[rip+0xdd8a59]        # 2e98bb6 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3486>
    0x20c015d: lea    rdi,[rsp+0x38]
    0x20c0162: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x20c0167: lea    rdi,[rsp+0x20]
    0x20c016c: xor    esi,esi
    0x20c016e: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20c0173: mov    rdx,QWORD PTR [rsp+0x38]
    0x20c0178: mov    rcx,QWORD PTR [rsp+0x40]
    0x20c017d: mov    rdi,rsp
    0x20c0180: lea    rsi,[rsp+0x48]
    0x20c0185: lea    r8,[rsp+0x20]
    0x20c018a: call   1ebcf80 <GameEffects::ArgumentProcessor::GetNumericValue(eastl::basic_string_view<char>, FixedPointT<8u> const&) const@plt>
    0x20c018f: mov    rdi,rsp
    0x20c0192: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x20c0197: mov    ebp,eax
    0x20c0199: test   ebp,ebp
    0x20c019b: je     20c022d
    0x20c01a1: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x20c01a6: mov    r15d,eax
    0x20c01a9: lea    rdx,[rip+0xd4ac38]        # 2e0ade8 <typeinfo name for GameCore::AI::GameCollectionAnalysis+0x48>
    0x20c01b0: mov    edi,0x10
    0x20c01b5: mov    ecx,0x477
    0x20c01ba: mov    r8d,0x33
    0x20c01c0: xor    r9d,r9d
    0x20c01c3: mov    esi,r15d
    0x20c01c6: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x20c01cb: mov    rbx,rax
    0x20c01ce: mov    rdi,rbx
    0x20c01d1: call   1f969e0 <GameCore::AI::AdjustCityCorpsArmyProductionEffect::CorpsDiscountData::CorpsDiscountData()@plt>
    0x20c01d6: xorps  xmm0,xmm0
    0x20c01d9: cvtsi2ss xmm0,ebp
    0x20c01dd: mulss  xmm0,DWORD PTR [rip+0xd3d99f]        # 2dfdb84 <typeinfo name for std::__1::__function::__base<GameCore::AI::OffTurnProcessingStatus ()>+0x54>
    0x20c01e5: mov    rdi,rbx
    0x20c01e8: add    rdi,0x8
    0x20c01ec: call   1f49130 <FixedPointT<8u>::operator=(float)@plt>
    0x20c01f1: lea    rsi,[rip+0xd4ac49]        # 2e0ae41 <typeinfo name for GameCore::AI::GameCollectionAnalysis+0xa1>
    0x20c01f8: lea    rdi,[rsp+0x28]
    0x20c01fd: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x20c0202: mov    rdx,QWORD PTR [rsp+0x28]
    0x20c0207: mov    rcx,QWORD PTR [rsp+0x30]
    0x20c020c: lea    r8,[rip+0xd4ac39]        # 2e0ae4c <typeinfo name for GameCore::AI::GameCollectionAnalysis+0xac>
    0x20c0213: mov    rdi,rsp
    0x20c0216: lea    rsi,[rsp+0x48]
    0x20c021b: call   1e1f8d0 <GameEffects::ArgumentProcessor::GetStringValue(eastl::basic_string_view<char>, char const*) const@plt>
    0x20c0220: test   BYTE PTR [rsp],0x1
    0x20c0224: je     20c0231
    0x20c0226: mov    rdi,QWORD PTR [rsp+0x10]
    0x20c022b: jmp    20c0236
    0x20c022d: xor    ebx,ebx
    0x20c022f: jmp    20c024d
    0x20c0231: lea    rdi,[rsp+0x1]
    0x20c0236: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x20c023b: mov    edi,eax
    0x20c023d: call   1f7d110 <GameCore::Definition::Utility::NameToDomainType(int)@plt>
    0x20c0242: mov    DWORD PTR [rbx+0xc],eax
    0x20c0245: mov    rdi,rsp
    0x20c0248: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x20c024d: lea    rdi,[rsp+0x48]
    0x20c0252: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20c0257: mov    rax,rbx
    0x20c025a: add    rsp,0x68
    0x20c025e: pop    rbx
    0x20c025f: pop    r14
    0x20c0261: pop    r15
    0x20c0263: pop    rbp
    0x20c0264: ret
    0x20c0265: mov    r14,rax
    0x20c0268: lea    rdx,[rip+0xd4ab79]        # 2e0ade8 <typeinfo name for GameCore::AI::GameCollectionAnalysis+0x48>
    0x20c026f: mov    ecx,0x477
    0x20c0274: mov    r8d,0x33
    0x20c027a: xor    r9d,r9d
    0x20c027d: mov    rdi,rbx
    0x20c0280: mov    esi,r15d
    0x20c0283: call   1e29870 <operator delete(void*, int, char const*, int, int, int)@plt>
    0x20c0288: jmp    20c02b3
    0x20c028a: jmp    20c02b0
    0x20c028c: mov    r14,rax
    0x20c028f: mov    rdi,rsp
    0x20c0292: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20c0297: mov    rdi,r14
    0x20c029a: call   1f76d40 <_Unwind_Resume@plt>
    0x20c029f: mov    r14,rax
    0x20c02a2: mov    rdi,rsp
    0x20c02a5: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x20c02aa: jmp    20c02b3
    0x20c02ac: jmp    20c02b0
    0x20c02ae: jmp    20c02b0
    0x20c02b0: mov    r14,rax
    0x20c02b3: lea    rdi,[rsp+0x48]
    0x20c02b8: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20c02bd: mov    rdi,r14
    0x20c02c0: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x20c0130";
}
// XP2 pending 0x20c02d0
bool GameCore::AI::AdjustCityCorpsArmyProductionEffect::Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const {
    /* XP2 assembly
    0x20c02d0: push   r15
    0x20c02d2: push   r14
    0x20c02d4: push   r13
    0x20c02d6: push   r12
    0x20c02d8: push   rbx
    0x20c02d9: sub    rsp,0x20
    0x20c02dd: mov    rbx,rdx
    0x20c02e0: mov    r14,rsi
    0x20c02e3: test   rbx,rbx
    0x20c02e6: je     20c03b8
    0x20c02ec: cmp    QWORD PTR [r14+0x80],0x0
    0x20c02f4: je     20c03b8
    0x20c02fa: mov    rdi,QWORD PTR [r14+0x70]
    0x20c02fe: test   rdi,rdi
    0x20c0301: je     20c03b8
    0x20c0307: call   1fb6920 <GameCore::City::Instance::GetCityBuildAI() const@plt>
    0x20c030c: mov    r15,rax
    0x20c030f: lea    r12,[rbx+0x8]
    0x20c0313: mov    esi,DWORD PTR [rbx+0xc]
    0x20c0316: mov    rdi,r15
    0x20c0319: call   1f5b410 <GameCore::AI::CityBuild::GetBestUnitToBuild(GameCore::DomainTypes) const@plt>
    0x20c031e: lea    r13,[rsp+0x10]
    0x20c0323: mov    rdi,r13
    0x20c0326: mov    rsi,r15
    0x20c0329: mov    edx,eax
    0x20c032b: call   1fa7fb0 <GameCore::AI::CityBuild::PresentValueOf(GameCore::UnitTypes) const@plt>
    0x20c0330: lea    rdi,[rsp+0x8]
    0x20c0335: mov    rsi,r12
    0x20c0338: mov    rdx,r13
    0x20c033b: call   1e67fc0 <FixedPointT<8u>::operator*(FixedPointT<8u> const&) const@plt>
    0x20c0340: call   1ebda40 <GameCore::Rules::Units::Get()@plt>
    0x20c0345: mov    r15,rax
    0x20c0348: mov    rdi,QWORD PTR [r14+0x80]
    0x20c034f: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x20c0354: mov    edx,DWORD PTR [rbx+0xc]
    0x20c0357: xor    r12d,r12d
    0x20c035a: mov    ecx,0x1
    0x20c035f: xor    r8d,r8d
    0x20c0362: mov    rdi,r15
    0x20c0365: mov    esi,eax
    0x20c0367: call   1e002d0 <GameCore::Rules::Units::Instance::CanFormMilitaryFormation(GameCore::PlayerTypes, GameCore::DomainTypes, GameCore::MilitaryFormationTypes, GameCore::Unit::Instance const*)@plt>
    0x20c036c: test   al,al
    0x20c036e: je     20c0384
    0x20c0370: lea    rdi,[rsp+0x8]
    0x20c0375: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x20c037a: add    DWORD PTR [r14+0xc0],eax
    0x20c0381: mov    r12b,0x1
    0x20c0384: call   1ebda40 <GameCore::Rules::Units::Get()@plt>
    0x20c0389: mov    r15,rax
    0x20c038c: mov    rdi,QWORD PTR [r14+0x80]
    0x20c0393: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x20c0398: mov    edx,DWORD PTR [rbx+0xc]
    0x20c039b: mov    ecx,0x2
    0x20c03a0: xor    r8d,r8d
    0x20c03a3: mov    rdi,r15
    0x20c03a6: mov    esi,eax
    0x20c03a8: call   1e002d0 <GameCore::Rules::Units::Instance::CanFormMilitaryFormation(GameCore::PlayerTypes, GameCore::DomainTypes, GameCore::MilitaryFormationTypes, GameCore::Unit::Instance const*)@plt>
    0x20c03ad: test   al,al
    0x20c03af: je     20c03bc
    0x20c03b1: lea    rdi,[rsp+0x8]
    0x20c03b6: jmp    20c03ee
    0x20c03b8: xor    eax,eax
    0x20c03ba: jmp    20c03fc
    0x20c03bc: test   r12b,r12b
    0x20c03bf: jne    20c03fa
    0x20c03c1: lea    r15,[rsp+0x18]
    0x20c03c6: movss  xmm0,DWORD PTR [rip+0xd3bf86]        # 2dfc354 <typeinfo name for GameCore::Message::Slot<GameCore::AI::CityManager, GameCore::AI::OffTurnProcessingStatus, std::__1::function<GameCore::AI::OffTurnProcessingStatus ()> >(GameCore::AI::CityManager*, GameCore::AI::OffTurnProcessingStatus (GameCore::AI::CityManager::*)(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>))::{lambda(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>)#1}+0xa4>
    0x20c03ce: mov    rdi,r15
    0x20c03d1: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x20c03d6: lea    rbx,[rsp+0x10]
    0x20c03db: lea    rsi,[rsp+0x8]
    0x20c03e0: mov    rdi,rbx
    0x20c03e3: mov    rdx,r15
    0x20c03e6: call   1e67fc0 <FixedPointT<8u>::operator*(FixedPointT<8u> const&) const@plt>
    0x20c03eb: mov    rdi,rbx
    0x20c03ee: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x20c03f3: add    DWORD PTR [r14+0xc0],eax
    0x20c03fa: mov    al,0x1
    0x20c03fc: add    rsp,0x20
    0x20c0400: pop    rbx
    0x20c0401: pop    r12
    0x20c0403: pop    r13
    0x20c0405: pop    r14
    0x20c0407: pop    r15
    0x20c0409: ret
    */
    throw "TODO: reconstruct 0x20c02d0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::AdjustCityCorpsArmyProductionEffect::CorpsDiscountData
// XP2 pending 0x20ddbc0
GameCore::AI::AdjustCityCorpsArmyProductionEffect::CorpsDiscountData::CorpsDiscountData() {
    /* XP2 assembly
    0x20ddbc0: push   rbx
    0x20ddbc1: mov    rbx,rdi
    0x20ddbc4: call   1e100b0 <GameCore::AI::GameEffectAnalysis::AnalysisData::AnalysisData()@plt>
    0x20ddbc9: mov    rax,QWORD PTR [rip+0x1a31a90]        # 3b0f660 <vtable for GameCore::AI::AdjustCityCorpsArmyProductionEffect::CorpsDiscountData+0xfe2d8>
    0x20ddbd0: add    rax,0x10
    0x20ddbd4: mov    QWORD PTR [rbx],rax
    0x20ddbd7: add    rbx,0x8
    0x20ddbdb: mov    rdi,rbx
    0x20ddbde: pop    rbx
    0x20ddbdf: jmp    1e4f8f0 <FixedPointT<8u>::FixedPointT()@plt>
    */
    throw "TODO: reconstruct 0x20ddbc0";
}
// XP2 pending 0x20e0eb0
GameCore::AI::AdjustCityCorpsArmyProductionEffect::CorpsDiscountData::~CorpsDiscountData() {
    /* XP2 assembly
    0x20e0eb0: push   rbx
    0x20e0eb1: mov    rbx,rdi
    0x20e0eb4: call   1e40870 <GameCore::AI::GameEffectAnalysis::AnalysisData::~AnalysisData()@plt>
    0x20e0eb9: mov    rdi,rbx
    0x20e0ebc: pop    rbx
    0x20e0ebd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x20e0eb0";
}
#endif // XP2 scaffold
