
#if 0 // XP2 scaffold
// GameCore::AI::AdjustGreatPersonPtsPercentEffect
// XP2 pending 0x20c6460
GameCore::AI::GameEffectAnalysis::AnalysisData * GameCore::AI::AdjustGreatPersonPtsPercentEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    /* XP2 assembly
    0x20c6460: push   rbp
    0x20c6461: push   rbx
    0x20c6462: sub    rsp,0x58
    0x20c6466: xorps  xmm0,xmm0
    0x20c6469: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x20c646e: lea    rdi,[rsp+0x38]
    0x20c6473: lea    rdx,[rsp+0x10]
    0x20c6478: call   1f46870 <GameEffects::ArgumentProcessor::ArgumentProcessor(std::__1::vector<GameEffects::ArgumentDefinition, GameEffects::Memory::Allocator<GameEffects::ArgumentDefinition> > const&, std::__1::shared_ptr<GameEffects::IModifierObject> const&)@plt>
    0x20c647d: lea    rdi,[rsp+0x10]
    0x20c6482: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20c6487: lea    rsi,[rip+0xdd2728]        # 2e98bb6 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3486>
    0x20c648e: lea    rdi,[rsp+0x28]
    0x20c6493: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x20c6498: lea    rdi,[rsp+0x8]
    0x20c649d: xor    esi,esi
    0x20c649f: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20c64a4: mov    rdx,QWORD PTR [rsp+0x28]
    0x20c64a9: mov    rcx,QWORD PTR [rsp+0x30]
    0x20c64ae: lea    rdi,[rsp+0x10]
    0x20c64b3: lea    rsi,[rsp+0x38]
    0x20c64b8: lea    r8,[rsp+0x8]
    0x20c64bd: call   1ebcf80 <GameEffects::ArgumentProcessor::GetNumericValue(eastl::basic_string_view<char>, FixedPointT<8u> const&) const@plt>
    0x20c64c2: lea    rdi,[rsp+0x10]
    0x20c64c7: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x20c64cc: mov    ebp,eax
    0x20c64ce: test   ebp,ebp
    0x20c64d0: je     20c6508
    0x20c64d2: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x20c64d7: lea    rdx,[rip+0xd4490a]        # 2e0ade8 <typeinfo name for GameCore::AI::GameCollectionAnalysis+0x48>
    0x20c64de: mov    edi,0x10
    0x20c64e3: mov    ecx,0xb9f
    0x20c64e8: mov    r8d,0x33
    0x20c64ee: xor    r9d,r9d
    0x20c64f1: mov    esi,eax
    0x20c64f3: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x20c64f8: mov    rbx,rax
    0x20c64fb: mov    rdi,rbx
    0x20c64fe: call   1e517a0 <GameCore::AI::AdjustGreatPersonPtsPercentEffect::GreatPersonData::GreatPersonData()@plt>
    0x20c6503: mov    DWORD PTR [rbx+0xc],ebp
    0x20c6506: jmp    20c650a
    0x20c6508: xor    ebx,ebx
    0x20c650a: lea    rdi,[rsp+0x38]
    0x20c650f: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20c6514: mov    rax,rbx
    0x20c6517: add    rsp,0x58
    0x20c651b: pop    rbx
    0x20c651c: pop    rbp
    0x20c651d: ret
    0x20c651e: jmp    20c6537
    0x20c6520: mov    rbx,rax
    0x20c6523: lea    rdi,[rsp+0x10]
    0x20c6528: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20c652d: mov    rdi,rbx
    0x20c6530: call   1f76d40 <_Unwind_Resume@plt>
    0x20c6535: jmp    20c6537
    0x20c6537: mov    rbx,rax
    0x20c653a: lea    rdi,[rsp+0x38]
    0x20c653f: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20c6544: mov    rdi,rbx
    0x20c6547: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x20c6460";
}
// XP2 pending 0x20c6550
bool GameCore::AI::AdjustGreatPersonPtsPercentEffect::Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const {
    /* XP2 assembly
    0x20c6550: push   rbp
    0x20c6551: push   r15
    0x20c6553: push   r14
    0x20c6555: push   r13
    0x20c6557: push   r12
    0x20c6559: push   rbx
    0x20c655a: sub    rsp,0x48
    0x20c655e: mov    rbp,rdx
    0x20c6561: mov    rbx,rsi
    0x20c6564: test   rbp,rbp
    0x20c6567: je     20c6678
    0x20c656d: mov    r15d,DWORD PTR [rbx+0x6c]
    0x20c6571: mov    rdi,QWORD PTR [rbx+0x80]
    0x20c6578: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x20c657d: mov    r14b,0x1
    0x20c6580: cmp    eax,DWORD PTR [rbx+0x40]
    0x20c6583: jne    20c667b
    0x20c6589: mov    rdi,QWORD PTR [rbx+0x80]
    0x20c6590: call   1f7fe50 <GameCore::Player::Instance::GetGreatPeoplePoints() const@plt>
    0x20c6595: lea    r12,[rsp+0x38]
    0x20c659a: mov    rdi,r12
    0x20c659d: mov    rsi,rax
    0x20c65a0: mov    edx,r15d
    0x20c65a3: call   1edd880 <GameCore::Player::GreatPeoplePoints::GetPointsEarnedThisTurn(GameCore::GreatPersonClassTypes) const@plt>
    0x20c65a8: lea    r15,[rsp+0x10]
    0x20c65ad: movss  xmm0,DWORD PTR [rip+0xd375cf]        # 2dfdb84 <typeinfo name for std::__1::__function::__base<GameCore::AI::OffTurnProcessingStatus ()>+0x54>
    0x20c65b5: mov    rdi,r15
    0x20c65b8: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x20c65bd: lea    r13,[rsp+0x30]
    0x20c65c2: mov    rdi,r13
    0x20c65c5: mov    rsi,r12
    0x20c65c8: mov    rdx,r15
    0x20c65cb: call   1e67fc0 <FixedPointT<8u>::operator*(FixedPointT<8u> const&) const@plt>
    0x20c65d0: mov    esi,DWORD PTR [rbp+0xc]
    0x20c65d3: lea    rbp,[rsp+0x8]
    0x20c65d8: mov    rdi,rbp
    0x20c65db: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20c65e0: lea    r15,[rsp+0x40]
    0x20c65e5: mov    rdi,r15
    0x20c65e8: mov    rsi,r13
    0x20c65eb: mov    rdx,rbp
    0x20c65ee: call   1e67fc0 <FixedPointT<8u>::operator*(FixedPointT<8u> const&) const@plt>
    0x20c65f3: lea    r12,[rsp+0x28]
    0x20c65f8: mov    rdi,r12
    0x20c65fb: mov    rsi,r15
    0x20c65fe: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x20c6603: mov    rax,QWORD PTR [rip+0x1a463f6]        # 3b0ca00 <GameCore::YIELD_GOLD-0xfaefc>
    0x20c660a: mov    edx,DWORD PTR [rax]
    0x20c660c: mov    rcx,QWORD PTR [rbx+0x80]
    0x20c6613: lea    rbp,[rsp+0x10]
    0x20c6618: mov    rdi,rbp
    0x20c661b: mov    rsi,r12
    0x20c661e: call   1e09920 <GameCore::AI::ValueManager::NormalizeYields(FixedPointT<8u>, GameCore::YieldTypes, GameCore::Player::Instance const*)@plt>
    0x20c6623: lea    r15,[rsp+0x20]
    0x20c6628: mov    rdi,r15
    0x20c662b: mov    rsi,rbp
    0x20c662e: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x20c6633: movss  xmm0,DWORD PTR [rbx+0xbc]
    0x20c663b: lea    r12,[rsp+0x18]
    0x20c6640: mov    rdi,r12
    0x20c6643: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x20c6648: mov    ecx,DWORD PTR [rbx+0xb4]
    0x20c664e: mov    r8d,DWORD PTR [rbx+0xb8]
    0x20c6655: lea    rbp,[rsp+0x8]
    0x20c665a: mov    rdi,rbp
    0x20c665d: mov    rsi,r15
    0x20c6660: mov    rdx,r12
    0x20c6663: call   1ea41f0 <GameCore::AI::ValueManager::DiscountTimedIncomeStream(FixedPointT<8u>, FixedPointT<8u>, int, int)@plt>
    0x20c6668: mov    rdi,rbp
    0x20c666b: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x20c6670: add    DWORD PTR [rbx+0xc0],eax
    0x20c6676: jmp    20c667b
    0x20c6678: xor    r14d,r14d
    0x20c667b: mov    eax,r14d
    0x20c667e: add    rsp,0x48
    0x20c6682: pop    rbx
    0x20c6683: pop    r12
    0x20c6685: pop    r13
    0x20c6687: pop    r14
    0x20c6689: pop    r15
    0x20c668b: pop    rbp
    0x20c668c: ret
    */
    throw "TODO: reconstruct 0x20c6550";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::AdjustGreatPersonPtsPercentEffect::GreatPersonData
// XP2 pending 0x20de740
GameCore::AI::AdjustGreatPersonPtsPercentEffect::GreatPersonData::GreatPersonData() {
    /* XP2 assembly
    0x20de740: push   rbx
    0x20de741: mov    rbx,rdi
    0x20de744: call   1e100b0 <GameCore::AI::GameEffectAnalysis::AnalysisData::AnalysisData()@plt>
    0x20de749: mov    rax,QWORD PTR [rip+0x1a37560]        # 3b15cb0 <vtable for GameCore::AI::AdjustGreatPersonPtsPercentEffect::GreatPersonData+0x103de8>
    0x20de750: add    rax,0x10
    0x20de754: mov    QWORD PTR [rbx],rax
    0x20de757: pop    rbx
    0x20de758: ret
    */
    throw "TODO: reconstruct 0x20de740";
}
// XP2 pending 0x20e14d0
GameCore::AI::AdjustGreatPersonPtsPercentEffect::GreatPersonData::~GreatPersonData() {
    /* XP2 assembly
    0x20e14d0: push   rbx
    0x20e14d1: mov    rbx,rdi
    0x20e14d4: call   1e40870 <GameCore::AI::GameEffectAnalysis::AnalysisData::~AnalysisData()@plt>
    0x20e14d9: mov    rdi,rbx
    0x20e14dc: pop    rbx
    0x20e14dd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x20e14d0";
}
#endif // XP2 scaffold
