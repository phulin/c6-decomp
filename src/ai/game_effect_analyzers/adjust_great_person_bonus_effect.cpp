
#if 0 // XP2 scaffold
// GameCore::AI::AdjustGreatPersonBonusEffect
// XP2 pending 0x20c86e0
GameCore::AI::GameEffectAnalysis::AnalysisData * GameCore::AI::AdjustGreatPersonBonusEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    /* XP2 assembly
    0x20c86e0: push   rbp
    0x20c86e1: push   r14
    0x20c86e3: push   rbx
    0x20c86e4: sub    rsp,0x60
    0x20c86e8: xorps  xmm0,xmm0
    0x20c86eb: movaps XMMWORD PTR [rsp],xmm0
    0x20c86ef: lea    rdi,[rsp+0x40]
    0x20c86f4: mov    rdx,rsp
    0x20c86f7: call   1f46870 <GameEffects::ArgumentProcessor::ArgumentProcessor(std::__1::vector<GameEffects::ArgumentDefinition, GameEffects::Memory::Allocator<GameEffects::ArgumentDefinition> > const&, std::__1::shared_ptr<GameEffects::IModifierObject> const&)@plt>
    0x20c86fc: mov    rdi,rsp
    0x20c86ff: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20c8704: lea    rsi,[rip+0xdd04ab]        # 2e98bb6 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3486>
    0x20c870b: lea    rdi,[rsp+0x30]
    0x20c8710: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x20c8715: lea    rdi,[rsp+0x18]
    0x20c871a: xor    esi,esi
    0x20c871c: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20c8721: mov    rdx,QWORD PTR [rsp+0x30]
    0x20c8726: mov    rcx,QWORD PTR [rsp+0x38]
    0x20c872b: mov    rdi,rsp
    0x20c872e: lea    rsi,[rsp+0x40]
    0x20c8733: lea    r8,[rsp+0x18]
    0x20c8738: call   1ebcf80 <GameEffects::ArgumentProcessor::GetNumericValue(eastl::basic_string_view<char>, FixedPointT<8u> const&) const@plt>
    0x20c873d: mov    rdi,rsp
    0x20c8740: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x20c8745: mov    ebp,eax
    0x20c8747: lea    rsi,[rip+0xddb933]        # 2ea4081 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xe951>
    0x20c874e: lea    rdi,[rsp+0x20]
    0x20c8753: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x20c8758: mov    rdx,QWORD PTR [rsp+0x20]
    0x20c875d: mov    rcx,QWORD PTR [rsp+0x28]
    0x20c8762: mov    rdi,rsp
    0x20c8765: lea    rsi,[rsp+0x40]
    0x20c876a: xor    r8d,r8d
    0x20c876d: call   1e1f8d0 <GameEffects::ArgumentProcessor::GetStringValue(eastl::basic_string_view<char>, char const*) const@plt>
    0x20c8772: test   ebp,ebp
    0x20c8774: je     20c8787
    0x20c8776: mov    al,BYTE PTR [rsp]
    0x20c8779: test   al,0x1
    0x20c877b: je     20c878b
    0x20c877d: mov    rax,QWORD PTR [rsp+0x8]
    0x20c8782: test   rax,rax
    0x20c8785: jne    20c8795
    0x20c8787: xor    ebx,ebx
    0x20c8789: jmp    20c87fc
    0x20c878b: shr    al,1
    0x20c878d: movzx  eax,al
    0x20c8790: test   rax,rax
    0x20c8793: je     20c8787
    0x20c8795: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x20c879a: mov    r14d,eax
    0x20c879d: lea    rdx,[rip+0xd42644]        # 2e0ade8 <typeinfo name for GameCore::AI::GameCollectionAnalysis+0x48>
    0x20c87a4: mov    edi,0x10
    0x20c87a9: mov    ecx,0xdde
    0x20c87ae: mov    r8d,0x33
    0x20c87b4: xor    r9d,r9d
    0x20c87b7: mov    esi,r14d
    0x20c87ba: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x20c87bf: mov    rbx,rax
    0x20c87c2: mov    rdi,rbx
    0x20c87c5: call   1f52230 <GameCore::AI::AdjustGreatPersonBonusEffect::GpBonusData::GpBonusData()@plt>
    0x20c87ca: cvtsi2ss xmm0,ebp
    0x20c87ce: mulss  xmm0,DWORD PTR [rip+0xd353ae]        # 2dfdb84 <typeinfo name for std::__1::__function::__base<GameCore::AI::OffTurnProcessingStatus ()>+0x54>
    0x20c87d6: mov    rdi,rbx
    0x20c87d9: add    rdi,0x8
    0x20c87dd: call   1f49130 <FixedPointT<8u>::operator=(float)@plt>
    0x20c87e2: test   BYTE PTR [rsp],0x1
    0x20c87e6: je     20c87ef
    0x20c87e8: mov    rdi,QWORD PTR [rsp+0x10]
    0x20c87ed: jmp    20c87f4
    0x20c87ef: lea    rdi,[rsp+0x1]
    0x20c87f4: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x20c87f9: mov    DWORD PTR [rbx+0xc],eax
    0x20c87fc: mov    rdi,rsp
    0x20c87ff: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x20c8804: lea    rdi,[rsp+0x40]
    0x20c8809: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20c880e: mov    rax,rbx
    0x20c8811: add    rsp,0x60
    0x20c8815: pop    rbx
    0x20c8816: pop    r14
    0x20c8818: pop    rbp
    0x20c8819: ret
    0x20c881a: mov    rbp,rax
    0x20c881d: lea    rdx,[rip+0xd425c4]        # 2e0ade8 <typeinfo name for GameCore::AI::GameCollectionAnalysis+0x48>
    0x20c8824: mov    ecx,0xdde
    0x20c8829: mov    r8d,0x33
    0x20c882f: xor    r9d,r9d
    0x20c8832: mov    rdi,rbx
    0x20c8835: mov    esi,r14d
    0x20c8838: call   1e29870 <operator delete(void*, int, char const*, int, int, int)@plt>
    0x20c883d: jmp    20c8857
    0x20c883f: jmp    20c8863
    0x20c8841: mov    rbp,rax
    0x20c8844: mov    rdi,rsp
    0x20c8847: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20c884c: mov    rdi,rbp
    0x20c884f: call   1f76d40 <_Unwind_Resume@plt>
    0x20c8854: mov    rbp,rax
    0x20c8857: mov    rdi,rsp
    0x20c885a: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x20c885f: jmp    20c8866
    0x20c8861: jmp    20c8863
    0x20c8863: mov    rbp,rax
    0x20c8866: lea    rdi,[rsp+0x40]
    0x20c886b: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20c8870: mov    rdi,rbp
    0x20c8873: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x20c86e0";
}
// XP2 pending 0x20c8880
bool GameCore::AI::AdjustGreatPersonBonusEffect::Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const {
    /* XP2 assembly
    0x20c8880: push   rbp
    0x20c8881: push   r15
    0x20c8883: push   r14
    0x20c8885: push   r13
    0x20c8887: push   r12
    0x20c8889: push   rbx
    0x20c888a: sub    rsp,0x178
    0x20c8891: mov    rbx,rdx
    0x20c8894: mov    r13,rsi
    0x20c8897: test   rbx,rbx
    0x20c889a: je     20c8a4d
    0x20c88a0: mov    al,0x1
    0x20c88a2: cmp    QWORD PTR [r13+0x80],0x0
    0x20c88aa: je     20c94f8
    0x20c88b0: lea    rdi,[rsp+0x18]
    0x20c88b5: xor    esi,esi
    0x20c88b7: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20c88bc: mov    eax,DWORD PTR [rbx+0xc]
    0x20c88bf: cmp    eax,0xe96ca958
    0x20c88c4: jle    20c8a54
    0x20c88ca: cmp    eax,0x3d5ff1a1
    0x20c88cf: jle    20c8c7d
    0x20c88d5: cmp    eax,0x3d5ff1a2
    0x20c88da: je     20c8db0
    0x20c88e0: cmp    eax,0x7530bd65
    0x20c88e5: je     20c935a
    0x20c88eb: cmp    eax,0x5953bf98
    0x20c88f0: jne    20c94e5
    0x20c88f6: mov    QWORD PTR [rsp+0x30],rbx
    0x20c88fb: lea    r14,[rsp+0x8]
    0x20c8900: xor    esi,esi
    0x20c8902: mov    rdi,r14
    0x20c8905: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20c890a: mov    rdi,QWORD PTR [r13+0x80]
    0x20c8911: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x20c8916: mov    rbx,rax
    0x20c8919: mov    rdi,rbx
    0x20c891c: call   1f00c70 <GameCore::Player::Cities::begin() const@plt>
    0x20c8921: mov    QWORD PTR [rsp+0x20],rax
    0x20c8926: mov    rdi,rbx
    0x20c8929: call   1f27f60 <GameCore::Player::Cities::end() const@plt>
    0x20c892e: mov    QWORD PTR [rsp+0x10],rax
    0x20c8933: lea    rdi,[rsp+0x20]
    0x20c8938: lea    rsi,[rsp+0x10]
    0x20c893d: call   1e9e500 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x20c8942: test   al,al
    0x20c8944: je     20c89aa
    0x20c8946: lea    rbp,[rsp+0x20]
    0x20c894b: mov    r12,QWORD PTR [rip+0x1a43f06]        # 3b0c858 <GameCore::YIELD_PRODUCTION-0xfb0a8>
    0x20c8952: lea    rbx,[rsp+0x28]
    0x20c8957: lea    r15,[rsp+0x10]
    0x20c895c: nop    DWORD PTR [rax+0x0]
    0x20c8960: mov    rdi,rbp
    0x20c8963: call   1e8c370 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator*() const@plt>
    0x20c8968: mov    edx,DWORD PTR [r12]
    0x20c896c: mov    rdi,rbx
    0x20c896f: mov    rsi,rax
    0x20c8972: call   1f88e80 <GameCore::City::Instance::GetYield(GameCore::YieldTypes) const@plt>
    0x20c8977: mov    rdi,r14
    0x20c897a: mov    rsi,rbx
    0x20c897d: call   1e83b40 <FixedPointT<8u>::operator<(FixedPointT<8u> const&) const@plt>
    0x20c8982: test   al,al
    0x20c8984: mov    rsi,r14
    0x20c8987: cmovne rsi,rbx
    0x20c898b: mov    rdi,r14
    0x20c898e: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x20c8993: mov    rdi,rbp
    0x20c8996: call   1f360a0 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator++()@plt>
    0x20c899b: mov    rdi,rbp
    0x20c899e: mov    rsi,r15
    0x20c89a1: call   1e9e500 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x20c89a6: test   al,al
    0x20c89a8: jne    20c8960
    0x20c89aa: mov    rax,QWORD PTR [rsp+0x30]
    0x20c89af: lea    rsi,[rax+0x8]
    0x20c89b3: lea    rbx,[rsp+0x170]
    0x20c89bb: mov    rdi,rbx
    0x20c89be: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x20c89c3: mov    rax,QWORD PTR [rip+0x1a4e5be]        # 3b16f88 <GameCore::PSEUDOYIELD_WONDER-0xe97ac>
    0x20c89ca: mov    edx,DWORD PTR [rax]
    0x20c89cc: mov    rcx,QWORD PTR [r13+0x80]
    0x20c89d3: lea    rbp,[rsp+0x20]
    0x20c89d8: mov    r8d,0xffffffff
    0x20c89de: mov    rdi,rbp
    0x20c89e1: mov    rsi,rbx
    0x20c89e4: call   1edd2c0 <GameCore::AI::ValueManager::NormalizePseudoYields(FixedPointT<8u>, GameCore::PseudoYieldTypes, GameCore::Player::Instance const*, GameCore::PlayerTypes)@plt>
    0x20c89e9: lea    r14,[rsp+0x168]
    0x20c89f1: lea    rsi,[rsp+0x8]
    0x20c89f6: mov    rdi,r14
    0x20c89f9: mov    rdx,rbp
    0x20c89fc: call   1e67fc0 <FixedPointT<8u>::operator*(FixedPointT<8u> const&) const@plt>
    0x20c8a01: movss  xmm0,DWORD PTR [r13+0xbc]
    0x20c8a0a: lea    rbp,[rsp+0x160]
    0x20c8a12: mov    rdi,rbp
    0x20c8a15: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x20c8a1a: mov    ecx,DWORD PTR [r13+0xb4]
    0x20c8a21: mov    r8d,DWORD PTR [r13+0xb8]
    0x20c8a28: lea    rbx,[rsp+0x10]
    0x20c8a2d: mov    rdi,rbx
    0x20c8a30: mov    rsi,r14
    0x20c8a33: mov    rdx,rbp
    0x20c8a36: call   1ea41f0 <GameCore::AI::ValueManager::DiscountTimedIncomeStream(FixedPointT<8u>, FixedPointT<8u>, int, int)@plt>
    0x20c8a3b: lea    rdi,[rsp+0x18]
    0x20c8a40: mov    rsi,rbx
    0x20c8a43: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x20c8a48: jmp    20c8b92
    0x20c8a4d: xor    eax,eax
    0x20c8a4f: jmp    20c94f8
    0x20c8a54: cmp    eax,0xc25143f8
    0x20c8a59: jg     20c8b77
    0x20c8a5f: mov    QWORD PTR [rsp+0x30],rbx
    0x20c8a64: cmp    eax,0xbcfe99b8
    0x20c8a69: je     20c8fa6
    0x20c8a6f: cmp    eax,0xc1a005d2
    0x20c8a74: jne    20c94e5
    0x20c8a7a: lea    rdi,[rsp+0x8]
    0x20c8a7f: xor    esi,esi
    0x20c8a81: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20c8a86: mov    rdi,QWORD PTR [r13+0x80]
    0x20c8a8d: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x20c8a92: mov    rbx,rax
    0x20c8a95: mov    rdi,rbx
    0x20c8a98: call   1f00c70 <GameCore::Player::Cities::begin() const@plt>
    0x20c8a9d: mov    QWORD PTR [rsp+0x20],rax
    0x20c8aa2: mov    rdi,rbx
    0x20c8aa5: call   1f27f60 <GameCore::Player::Cities::end() const@plt>
    0x20c8aaa: mov    QWORD PTR [rsp+0x10],rax
    0x20c8aaf: lea    rdi,[rsp+0x20]
    0x20c8ab4: lea    rsi,[rsp+0x10]
    0x20c8ab9: call   1e9e500 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x20c8abe: test   al,al
    0x20c8ac0: je     20c8b19
    0x20c8ac2: lea    rbx,[rsp+0x20]
    0x20c8ac7: mov    r12,QWORD PTR [rip+0x1a43d8a]        # 3b0c858 <GameCore::YIELD_PRODUCTION-0xfb0a8>
    0x20c8ace: lea    rbp,[rsp+0x28]
    0x20c8ad3: lea    r14,[rsp+0x8]
    0x20c8ad8: lea    r15,[rsp+0x10]
    0x20c8add: nop    DWORD PTR [rax]
    0x20c8ae0: mov    rdi,rbx
    0x20c8ae3: call   1e8c370 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator*() const@plt>
    0x20c8ae8: mov    edx,DWORD PTR [r12]
    0x20c8aec: mov    rdi,rbp
    0x20c8aef: mov    rsi,rax
    0x20c8af2: call   1f88e80 <GameCore::City::Instance::GetYield(GameCore::YieldTypes) const@plt>
    0x20c8af7: mov    rdi,r14
    0x20c8afa: mov    rsi,rbp
    0x20c8afd: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x20c8b02: mov    rdi,rbx
    0x20c8b05: call   1f360a0 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator++()@plt>
    0x20c8b0a: mov    rdi,rbx
    0x20c8b0d: mov    rsi,r15
    0x20c8b10: call   1e9e500 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x20c8b15: test   al,al
    0x20c8b17: jne    20c8ae0
    0x20c8b19: mov    rsi,QWORD PTR [rsp+0x30]
    0x20c8b1e: add    rsi,0x8
    0x20c8b22: lea    rbx,[rsp+0x70]
    0x20c8b27: lea    rdx,[rsp+0x8]
    0x20c8b2c: mov    rdi,rbx
    0x20c8b2f: call   1e67fc0 <FixedPointT<8u>::operator*(FixedPointT<8u> const&) const@plt>
    0x20c8b34: mov    rax,QWORD PTR [rip+0x1a43d1d]        # 3b0c858 <GameCore::YIELD_PRODUCTION-0xfb0a8>
    0x20c8b3b: mov    edx,DWORD PTR [rax]
    0x20c8b3d: mov    rcx,QWORD PTR [r13+0x80]
    0x20c8b44: lea    rbp,[rsp+0x20]
    0x20c8b49: mov    rdi,rbp
    0x20c8b4c: mov    rsi,rbx
    0x20c8b4f: call   1e09920 <GameCore::AI::ValueManager::NormalizeYields(FixedPointT<8u>, GameCore::YieldTypes, GameCore::Player::Instance const*)@plt>
    0x20c8b54: lea    r14,[rsp+0x68]
    0x20c8b59: mov    rdi,r14
    0x20c8b5c: mov    rsi,rbp
    0x20c8b5f: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x20c8b64: movss  xmm0,DWORD PTR [r13+0xbc]
    0x20c8b6d: lea    rbp,[rsp+0x60]
    0x20c8b72: jmp    20c90cf
    0x20c8b77: cmp    eax,0xc25143f9
    0x20c8b7c: je     20c9102
    0x20c8b82: cmp    eax,0xc819e0a3
    0x20c8b87: mov    QWORD PTR [rsp+0x30],rbx
    0x20c8b8c: jne    20c94e5
    0x20c8b92: mov    rdi,QWORD PTR [r13+0x80]
    0x20c8b99: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x20c8b9e: mov    rdi,rax
    0x20c8ba1: call   1f135f0 <GameCore::Player::Units::GetCount() const@plt>
    0x20c8ba6: mov    ebx,eax
    0x20c8ba8: mov    rax,QWORD PTR [rsp+0x30]
    0x20c8bad: lea    rsi,[rax+0x8]
    0x20c8bb1: lea    rbp,[rsp+0x158]
    0x20c8bb9: mov    rdi,rbp
    0x20c8bbc: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x20c8bc1: mov    rax,QWORD PTR [rip+0x1a3ff00]        # 3b08ac8 <GameCore::PSEUDOYIELD_UNIT_COMBAT-0xf7c48>
    0x20c8bc8: mov    edx,DWORD PTR [rax]
    0x20c8bca: mov    rcx,QWORD PTR [r13+0x80]
    0x20c8bd1: lea    r14,[rsp+0x20]
    0x20c8bd6: mov    r8d,0xffffffff
    0x20c8bdc: mov    rdi,r14
    0x20c8bdf: mov    rsi,rbp
    0x20c8be2: call   1edd2c0 <GameCore::AI::ValueManager::NormalizePseudoYields(FixedPointT<8u>, GameCore::PseudoYieldTypes, GameCore::Player::Instance const*, GameCore::PlayerTypes)@plt>
    0x20c8be7: lea    rbp,[rsp+0x8]
    0x20c8bec: mov    rdi,rbp
    0x20c8bef: mov    esi,ebx
    0x20c8bf1: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20c8bf6: lea    rbx,[rsp+0x148]
    0x20c8bfe: mov    rdi,rbx
    0x20c8c01: mov    rsi,r14
    0x20c8c04: mov    rdx,rbp
    0x20c8c07: call   1e67fc0 <FixedPointT<8u>::operator*(FixedPointT<8u> const&) const@plt>
    0x20c8c0c: lea    rbp,[rsp+0x28]
    0x20c8c11: mov    esi,0xa
    0x20c8c16: mov    rdi,rbp
    0x20c8c19: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20c8c1e: lea    r14,[rsp+0x150]
    0x20c8c26: mov    rdi,r14
    0x20c8c29: mov    rsi,rbx
    0x20c8c2c: mov    rdx,rbp
    0x20c8c2f: call   1dff260 <FixedPointT<8u>::operator/(FixedPointT<8u> const&) const@plt>
    0x20c8c34: movss  xmm0,DWORD PTR [r13+0xbc]
    0x20c8c3d: lea    rbx,[rsp+0x140]
    0x20c8c45: mov    rdi,rbx
    0x20c8c48: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x20c8c4d: mov    ecx,DWORD PTR [r13+0xb4]
    0x20c8c54: mov    r8d,DWORD PTR [r13+0xb8]
    0x20c8c5b: lea    rbp,[rsp+0x10]
    0x20c8c60: mov    rdi,rbp
    0x20c8c63: mov    rsi,r14
    0x20c8c66: mov    rdx,rbx
    0x20c8c69: call   1ea41f0 <GameCore::AI::ValueManager::DiscountTimedIncomeStream(FixedPointT<8u>, FixedPointT<8u>, int, int)@plt>
    0x20c8c6e: lea    rdi,[rsp+0x18]
    0x20c8c73: mov    rsi,rbp
    0x20c8c76: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x20c8c7b: jmp    20c8c98
    0x20c8c7d: cmp    eax,0xe96ca959
    0x20c8c82: je     20c92a4
    0x20c8c88: cmp    eax,0xf8705d00
    0x20c8c8d: mov    QWORD PTR [rsp+0x30],rbx
    0x20c8c92: jne    20c94e5
    0x20c8c98: call   1f8abd0 <GameCore::Definitions::GetGreatPersonClassDefinitions()@plt>
    0x20c8c9d: mov    rbx,rax
    0x20c8ca0: mov    rdi,rbx
    0x20c8ca3: call   1e21bd0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatPersonClass>::begin() const@plt>
    0x20c8ca8: mov    rbp,rax
    0x20c8cab: mov    rdi,rbx
    0x20c8cae: call   1e37620 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatPersonClass>::end() const@plt>
    0x20c8cb3: mov    r12,rax
    0x20c8cb6: cmp    rbp,r12
    0x20c8cb9: je     20c94e5
    0x20c8cbf: add    QWORD PTR [rsp+0x30],0x8
    0x20c8cc5: data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x20c8cd0: mov    rdi,QWORD PTR [r13+0x80]
    0x20c8cd7: call   1f7fe50 <GameCore::Player::Instance::GetGreatPeoplePoints() const@plt>
    0x20c8cdc: mov    rbx,rax
    0x20c8cdf: mov    rdi,QWORD PTR [rbp+0x0]
    0x20c8ce3: call   1e0b030 <GameCore::Definition::GreatPersonClass::GetCollectionIndex() const@plt>
    0x20c8ce8: lea    r15,[rsp+0x20]
    0x20c8ced: mov    rdi,r15
    0x20c8cf0: mov    rsi,rbx
    0x20c8cf3: mov    edx,eax
    0x20c8cf5: call   1edd880 <GameCore::Player::GreatPeoplePoints::GetPointsEarnedThisTurn(GameCore::GreatPersonClassTypes) const@plt>
    0x20c8cfa: lea    r14,[rsp+0x10]
    0x20c8cff: mov    rdi,r14
    0x20c8d02: mov    rsi,QWORD PTR [rsp+0x30]
    0x20c8d07: mov    rdx,r15
    0x20c8d0a: call   1e67fc0 <FixedPointT<8u>::operator*(FixedPointT<8u> const&) const@plt>
    0x20c8d0f: mov    rdi,QWORD PTR [rbp+0x0]
    0x20c8d13: call   1e81aa0 <GameCore::Definition::GreatPersonClass::GetPseudoYieldReference() const@plt>
    0x20c8d18: mov    rdi,rax
    0x20c8d1b: call   1f413b0 <GameCore::Definition::PseudoYield::GetCollectionIndex() const@plt>
    0x20c8d20: mov    ebx,eax
    0x20c8d22: lea    r15,[rsp+0x130]
    0x20c8d2a: mov    rdi,r15
    0x20c8d2d: mov    rsi,r14
    0x20c8d30: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x20c8d35: mov    rcx,QWORD PTR [r13+0x80]
    0x20c8d3c: mov    r8d,0xffffffff
    0x20c8d42: lea    r14,[rsp+0x138]
    0x20c8d4a: mov    rdi,r14
    0x20c8d4d: mov    rsi,r15
    0x20c8d50: mov    edx,ebx
    0x20c8d52: call   1edd2c0 <GameCore::AI::ValueManager::NormalizePseudoYields(FixedPointT<8u>, GameCore::PseudoYieldTypes, GameCore::Player::Instance const*, GameCore::PlayerTypes)@plt>
    0x20c8d57: movss  xmm0,DWORD PTR [r13+0xbc]
    0x20c8d60: lea    rbx,[rsp+0x128]
    0x20c8d68: mov    rdi,rbx
    0x20c8d6b: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x20c8d70: mov    ecx,DWORD PTR [r13+0xb4]
    0x20c8d77: mov    r8d,DWORD PTR [r13+0xb8]
    0x20c8d7e: lea    r15,[rsp+0x8]
    0x20c8d83: mov    rdi,r15
    0x20c8d86: mov    rsi,r14
    0x20c8d89: mov    rdx,rbx
    0x20c8d8c: call   1ea41f0 <GameCore::AI::ValueManager::DiscountTimedIncomeStream(FixedPointT<8u>, FixedPointT<8u>, int, int)@plt>
    0x20c8d91: lea    rdi,[rsp+0x18]
    0x20c8d96: mov    rsi,r15
    0x20c8d99: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x20c8d9e: add    rbp,0x8
    0x20c8da2: cmp    r12,rbp
    0x20c8da5: jne    20c8cd0
    0x20c8dab: jmp    20c94e5
    0x20c8db0: mov    QWORD PTR [rsp+0x30],rbx
    0x20c8db5: lea    rdi,[rsp+0x8]
    0x20c8dba: xor    esi,esi
    0x20c8dbc: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20c8dc1: mov    QWORD PTR [rsp+0x40],r13
    0x20c8dc6: mov    rdi,QWORD PTR [r13+0x80]
    0x20c8dcd: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x20c8dd2: mov    rbx,rax
    0x20c8dd5: mov    rdi,rbx
    0x20c8dd8: call   1f00c70 <GameCore::Player::Cities::begin() const@plt>
    0x20c8ddd: mov    QWORD PTR [rsp+0x20],rax
    0x20c8de2: mov    rdi,rbx
    0x20c8de5: call   1f27f60 <GameCore::Player::Cities::end() const@plt>
    0x20c8dea: mov    QWORD PTR [rsp+0x10],rax
    0x20c8def: lea    rdi,[rsp+0x20]
    0x20c8df4: lea    rsi,[rsp+0x10]
    0x20c8df9: call   1e9e500 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x20c8dfe: test   al,al
    0x20c8e00: je     20c8e70
    0x20c8e02: lea    rbx,[rsp+0x20]
    0x20c8e07: lea    r14,[rsp+0x10]
    0x20c8e0c: mov    r15,QWORD PTR [rip+0x1a43a45]        # 3b0c858 <GameCore::YIELD_PRODUCTION-0xfb0a8>
    0x20c8e13: lea    r13,[rsp+0x28]
    0x20c8e18: lea    r12,[rsp+0x8]
    0x20c8e1d: nop    DWORD PTR [rax]
    0x20c8e20: mov    rdi,rbx
    0x20c8e23: call   1e8c370 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator*() const@plt>
    0x20c8e28: mov    rbp,rax
    0x20c8e2b: mov    rdi,rbp
    0x20c8e2e: call   1e894b0 <GameCore::City::Instance::GetBuildQueue() const@plt>
    0x20c8e33: mov    rdi,rax
    0x20c8e36: call   1e12bc0 <GameCore::City::BuildQueue::GetCurrentProductionUnit() const@plt>
    0x20c8e3b: cmp    eax,0xffffffff
    0x20c8e3e: je     20c8e59
    0x20c8e40: mov    edx,DWORD PTR [r15]
    0x20c8e43: mov    rdi,r13
    0x20c8e46: mov    rsi,rbp
    0x20c8e49: call   1f88e80 <GameCore::City::Instance::GetYield(GameCore::YieldTypes) const@plt>
    0x20c8e4e: mov    rdi,r12
    0x20c8e51: mov    rsi,r13
    0x20c8e54: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x20c8e59: mov    rdi,rbx
    0x20c8e5c: call   1f360a0 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator++()@plt>
    0x20c8e61: mov    rdi,rbx
    0x20c8e64: mov    rsi,r14
    0x20c8e67: call   1e9e500 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x20c8e6c: test   al,al
    0x20c8e6e: jne    20c8e20
    0x20c8e70: lea    rbx,[rsp+0x98]
    0x20c8e78: mov    esi,0x1
    0x20c8e7d: mov    rdi,rbx
    0x20c8e80: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20c8e85: mov    rax,QWORD PTR [rip+0x1a3fc3c]        # 3b08ac8 <GameCore::PSEUDOYIELD_UNIT_COMBAT-0xf7c48>
    0x20c8e8c: mov    edx,DWORD PTR [rax]
    0x20c8e8e: mov    r13,QWORD PTR [rsp+0x40]
    0x20c8e93: mov    rcx,QWORD PTR [r13+0x80]
    0x20c8e9a: mov    r8d,0xffffffff
    0x20c8ea0: lea    rbp,[rsp+0x10]
    0x20c8ea5: mov    rdi,rbp
    0x20c8ea8: mov    rsi,rbx
    0x20c8eab: call   1edd2c0 <GameCore::AI::ValueManager::NormalizePseudoYields(FixedPointT<8u>, GameCore::PseudoYieldTypes, GameCore::Player::Instance const*, GameCore::PlayerTypes)@plt>
    0x20c8eb0: lea    rbx,[rsp+0x28]
    0x20c8eb5: mov    esi,0x2
    0x20c8eba: mov    rdi,rbx
    0x20c8ebd: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20c8ec2: mov    rdi,rbx
    0x20c8ec5: mov    rsi,rbp
    0x20c8ec8: call   1e83b40 <FixedPointT<8u>::operator<(FixedPointT<8u> const&) const@plt>
    0x20c8ecd: test   al,al
    0x20c8ecf: cmovne rbp,rbx
    0x20c8ed3: lea    r14,[rsp+0x20]
    0x20c8ed8: mov    rdi,r14
    0x20c8edb: mov    rsi,rbp
    0x20c8ede: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x20c8ee3: mov    rsi,QWORD PTR [rsp+0x30]
    0x20c8ee8: add    rsi,0x8
    0x20c8eec: lea    rbp,[rsp+0x88]
    0x20c8ef4: lea    rdx,[rsp+0x8]
    0x20c8ef9: mov    rdi,rbp
    0x20c8efc: call   1e67fc0 <FixedPointT<8u>::operator*(FixedPointT<8u> const&) const@plt>
    0x20c8f01: mov    rdi,rbx
    0x20c8f04: mov    rsi,rbp
    0x20c8f07: mov    rdx,r14
    0x20c8f0a: call   1e67fc0 <FixedPointT<8u>::operator*(FixedPointT<8u> const&) const@plt>
    0x20c8f0f: lea    rbp,[rsp+0x38]
    0x20c8f14: mov    esi,0x4b
    0x20c8f19: mov    rdi,rbp
    0x20c8f1c: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20c8f21: mov    rdi,rbp
    0x20c8f24: mov    rsi,rbx
    0x20c8f27: call   1e83b40 <FixedPointT<8u>::operator<(FixedPointT<8u> const&) const@plt>
    0x20c8f2c: test   al,al
    0x20c8f2e: cmovne rbx,rbp
    0x20c8f32: lea    rbp,[rsp+0x90]
    0x20c8f3a: mov    rdi,rbp
    0x20c8f3d: mov    rsi,rbx
    0x20c8f40: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x20c8f45: mov    rax,QWORD PTR [rip+0x1a4390c]        # 3b0c858 <GameCore::YIELD_PRODUCTION-0xfb0a8>
    0x20c8f4c: mov    edx,DWORD PTR [rax]
    0x20c8f4e: mov    rcx,QWORD PTR [r13+0x80]
    0x20c8f55: lea    rbx,[rsp+0x10]
    0x20c8f5a: mov    rdi,rbx
    0x20c8f5d: mov    rsi,rbp
    0x20c8f60: call   1e09920 <GameCore::AI::ValueManager::NormalizeYields(FixedPointT<8u>, GameCore::YieldTypes, GameCore::Player::Instance const*)@plt>
    0x20c8f65: lea    r14,[rsp+0x80]
    0x20c8f6d: mov    rdi,r14
    0x20c8f70: mov    rsi,rbx
    0x20c8f73: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x20c8f78: movss  xmm0,DWORD PTR [r13+0xbc]
    0x20c8f81: lea    rbx,[rsp+0x78]
    0x20c8f86: mov    rdi,rbx
    0x20c8f89: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x20c8f8e: mov    ecx,DWORD PTR [r13+0xb4]
    0x20c8f95: mov    r8d,DWORD PTR [r13+0xb8]
    0x20c8f9c: lea    rbp,[rsp+0x28]
    0x20c8fa1: jmp    20c933f
    0x20c8fa6: lea    rdi,[rsp+0x8]
    0x20c8fab: xor    esi,esi
    0x20c8fad: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20c8fb2: lea    rdi,[rsp+0x28]
    0x20c8fb7: xor    esi,esi
    0x20c8fb9: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20c8fbe: mov    rdi,QWORD PTR [r13+0x80]
    0x20c8fc5: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x20c8fca: mov    rbx,rax
    0x20c8fcd: mov    rdi,rbx
    0x20c8fd0: call   1f00c70 <GameCore::Player::Cities::begin() const@plt>
    0x20c8fd5: mov    QWORD PTR [rsp+0x20],rax
    0x20c8fda: mov    rdi,rbx
    0x20c8fdd: call   1f27f60 <GameCore::Player::Cities::end() const@plt>
    0x20c8fe2: mov    QWORD PTR [rsp+0x10],rax
    0x20c8fe7: lea    rdi,[rsp+0x20]
    0x20c8fec: lea    rsi,[rsp+0x10]
    0x20c8ff1: call   1e9e500 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x20c8ff6: test   al,al
    0x20c8ff8: je     20c9076
    0x20c8ffa: lea    rbx,[rsp+0x20]
    0x20c8fff: lea    rbp,[rsp+0x8]
    0x20c9004: lea    r14,[rsp+0x38]
    0x20c9009: lea    r15,[rsp+0x28]
    0x20c900e: lea    r12,[rsp+0x10]
    0x20c9013: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x20c9020: mov    rdi,rbx
    0x20c9023: call   1e8c370 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator*() const@plt>
    0x20c9028: mov    rdi,rax
    0x20c902b: call   1fb6920 <GameCore::City::Instance::GetCityBuildAI() const@plt>
    0x20c9030: mov    rdi,rax
    0x20c9033: mov    rsi,rbp
    0x20c9036: call   1e94490 <GameCore::AI::CityBuild::GetBestProject(FixedPointT<8u>&) const@plt>
    0x20c903b: xor    esi,esi
    0x20c903d: mov    rdi,r14
    0x20c9040: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20c9045: mov    rdi,rbp
    0x20c9048: mov    rsi,r14
    0x20c904b: call   1e6bce0 <FixedPointT<8u>::operator>(FixedPointT<8u> const&) const@plt>
    0x20c9050: test   al,al
    0x20c9052: je     20c905f
    0x20c9054: mov    rdi,r15
    0x20c9057: mov    rsi,rbp
    0x20c905a: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x20c905f: mov    rdi,rbx
    0x20c9062: call   1f360a0 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator++()@plt>
    0x20c9067: mov    rdi,rbx
    0x20c906a: mov    rsi,r12
    0x20c906d: call   1e9e500 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x20c9072: test   al,al
    0x20c9074: jne    20c9020
    0x20c9076: mov    rsi,QWORD PTR [rsp+0x30]
    0x20c907b: add    rsi,0x8
    0x20c907f: lea    rbx,[rsp+0x58]
    0x20c9084: lea    rdx,[rsp+0x28]
    0x20c9089: mov    rdi,rbx
    0x20c908c: call   1e67fc0 <FixedPointT<8u>::operator*(FixedPointT<8u> const&) const@plt>
    0x20c9091: mov    rax,QWORD PTR [rip+0x1a437c0]        # 3b0c858 <GameCore::YIELD_PRODUCTION-0xfb0a8>
    0x20c9098: mov    edx,DWORD PTR [rax]
    0x20c909a: mov    rcx,QWORD PTR [r13+0x80]
    0x20c90a1: lea    rbp,[rsp+0x20]
    0x20c90a6: mov    rdi,rbp
    0x20c90a9: mov    rsi,rbx
    0x20c90ac: call   1e09920 <GameCore::AI::ValueManager::NormalizeYields(FixedPointT<8u>, GameCore::YieldTypes, GameCore::Player::Instance const*)@plt>
    0x20c90b1: lea    r14,[rsp+0x50]
    0x20c90b6: mov    rdi,r14
    0x20c90b9: mov    rsi,rbp
    0x20c90bc: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x20c90c1: movss  xmm0,DWORD PTR [r13+0xbc]
    0x20c90ca: lea    rbp,[rsp+0x48]
    0x20c90cf: mov    rdi,rbp
    0x20c90d2: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x20c90d7: mov    ecx,DWORD PTR [r13+0xb4]
    0x20c90de: mov    r8d,DWORD PTR [r13+0xb8]
    0x20c90e5: lea    rbx,[rsp+0x10]
    0x20c90ea: mov    rdi,rbx
    0x20c90ed: mov    rsi,r14
    0x20c90f0: mov    rdx,rbp
    0x20c90f3: call   1ea41f0 <GameCore::AI::ValueManager::DiscountTimedIncomeStream(FixedPointT<8u>, FixedPointT<8u>, int, int)@plt>
    0x20c90f8: lea    rdi,[rsp+0x18]
    0x20c90fd: jmp    20c94dd
    0x20c9102: mov    rdi,QWORD PTR [r13+0x80]
    0x20c9109: call   1e76360 <GameCore::Player::Instance::GetReligion() const@plt>
    0x20c910e: mov    rdi,rax
    0x20c9111: call   1e6bd90 <GameCore::Player::Religion::HasCreatedReligion() const@plt>
    0x20c9116: test   al,al
    0x20c9118: je     20c94e5
    0x20c911e: mov    rdi,QWORD PTR [r13+0x80]
    0x20c9125: call   1e76360 <GameCore::Player::Instance::GetReligion() const@plt>
    0x20c912a: lea    rbp,[rsp+0x10]
    0x20c912f: mov    rdi,rbp
    0x20c9132: mov    rsi,rax
    0x20c9135: call   1fb9728 <GameCore::Player::Religion::GetFaithBalance() const@plt>
    0x20c913a: lea    rbx,[rsp+0x8]
    0x20c913f: mov    esi,0x96
    0x20c9144: mov    rdi,rbx
    0x20c9147: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20c914c: mov    rdi,rbx
    0x20c914f: mov    rsi,rbp
    0x20c9152: call   1e83b40 <FixedPointT<8u>::operator<(FixedPointT<8u> const&) const@plt>
    0x20c9157: test   al,al
    0x20c9159: cmovne rbp,rbx
    0x20c915d: lea    r15,[rsp+0x28]
    0x20c9162: movss  xmm0,DWORD PTR [rip+0xd41c66]        # 2e0add0 <typeinfo name for GameCore::AI::GameCollectionAnalysis+0x30>
    0x20c916a: mov    rdi,r15
    0x20c916d: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x20c9172: lea    r14,[rsp+0x20]
    0x20c9177: mov    rdi,r14
    0x20c917a: mov    rsi,rbp
    0x20c917d: mov    rdx,r15
    0x20c9180: call   1e67fc0 <FixedPointT<8u>::operator*(FixedPointT<8u> const&) const@plt>
    0x20c9185: mov    rdi,QWORD PTR [r13+0x80]
    0x20c918c: call   1e76360 <GameCore::Player::Instance::GetReligion() const@plt>
    0x20c9191: mov    rdi,rbx
    0x20c9194: mov    rsi,rax
    0x20c9197: call   1fb9630 <GameCore::Player::Religion::GetFaithYield() const@plt>
    0x20c919c: mov    esi,0x64
    0x20c91a1: mov    rdi,r15
    0x20c91a4: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20c91a9: mov    rdi,r15
    0x20c91ac: mov    rsi,rbx
    0x20c91af: call   1e83b40 <FixedPointT<8u>::operator<(FixedPointT<8u> const&) const@plt>
    0x20c91b4: test   al,al
    0x20c91b6: cmovne rbx,r15
    0x20c91ba: lea    rbp,[rsp+0x38]
    0x20c91bf: movss  xmm0,DWORD PTR [rip+0xd33195]        # 2dfc35c <typeinfo name for GameCore::Message::Slot<GameCore::AI::CityManager, GameCore::AI::OffTurnProcessingStatus, std::__1::function<GameCore::AI::OffTurnProcessingStatus ()> >(GameCore::AI::CityManager*, GameCore::AI::OffTurnProcessingStatus (GameCore::AI::CityManager::*)(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>))::{lambda(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>)#1}+0xac>
    0x20c91c7: mov    rdi,rbp
    0x20c91ca: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x20c91cf: lea    r15,[rsp+0x10]
    0x20c91d4: mov    rdi,r15
    0x20c91d7: mov    rsi,rbx
    0x20c91da: mov    rdx,rbp
    0x20c91dd: call   1e67fc0 <FixedPointT<8u>::operator*(FixedPointT<8u> const&) const@plt>
    0x20c91e2: lea    rbx,[rsp+0x100]
    0x20c91ea: mov    rdi,rbx
    0x20c91ed: mov    rsi,r14
    0x20c91f0: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x20c91f5: mov    r12,QWORD PTR [rip+0x1a43804]        # 3b0ca00 <GameCore::YIELD_GOLD-0xfaefc>
    0x20c91fc: mov    edx,DWORD PTR [r12]
    0x20c9200: mov    rcx,QWORD PTR [r13+0x80]
    0x20c9207: lea    r14,[rsp+0x108]
    0x20c920f: mov    rdi,r14
    0x20c9212: mov    rsi,rbx
    0x20c9215: call   1e09920 <GameCore::AI::ValueManager::NormalizeYields(FixedPointT<8u>, GameCore::YieldTypes, GameCore::Player::Instance const*)@plt>
    0x20c921a: movss  xmm0,DWORD PTR [r13+0xbc]
    0x20c9223: lea    rbx,[rsp+0xf8]
    0x20c922b: mov    rdi,rbx
    0x20c922e: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x20c9233: mov    ecx,DWORD PTR [r13+0xb4]
    0x20c923a: lea    rbp,[rsp+0x8]
    0x20c923f: mov    rdi,rbp
    0x20c9242: mov    rsi,r14
    0x20c9245: mov    rdx,rbx
    0x20c9248: call   1e6abf0 <GameCore::AI::ValueManager::DiscountFixedAmount(FixedPointT<8u>, FixedPointT<8u>, int)@plt>
    0x20c924d: lea    r14,[rsp+0x18]
    0x20c9252: mov    rdi,r14
    0x20c9255: mov    rsi,rbp
    0x20c9258: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x20c925d: lea    rbp,[rsp+0xe8]
    0x20c9265: mov    rdi,rbp
    0x20c9268: mov    rsi,r15
    0x20c926b: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x20c9270: mov    edx,DWORD PTR [r12]
    0x20c9274: mov    rcx,QWORD PTR [r13+0x80]
    0x20c927b: lea    r15,[rsp+0xf0]
    0x20c9283: mov    rdi,r15
    0x20c9286: mov    rsi,rbp
    0x20c9289: call   1e09920 <GameCore::AI::ValueManager::NormalizeYields(FixedPointT<8u>, GameCore::YieldTypes, GameCore::Player::Instance const*)@plt>
    0x20c928e: movss  xmm0,DWORD PTR [r13+0xbc]
    0x20c9297: lea    rbp,[rsp+0xe0]
    0x20c929f: jmp    20c94b1
    0x20c92a4: mov    rdi,QWORD PTR [r13+0x80]
    0x20c92ab: call   1e05e60 <GameCore::Player::Instance::GetInfluence() const@plt>
    0x20c92b0: lea    r14,[rsp+0x20]
    0x20c92b5: mov    rdi,r14
    0x20c92b8: mov    rsi,rax
    0x20c92bb: call   1fb9218 <GameCore::Player::Influence::GetPointsPerTurn() const@plt>
    0x20c92c0: add    rbx,0x8
    0x20c92c4: lea    rbp,[rsp+0x10]
    0x20c92c9: mov    rdi,rbp
    0x20c92cc: mov    rsi,rbx
    0x20c92cf: mov    rdx,r14
    0x20c92d2: call   1e67fc0 <FixedPointT<8u>::operator*(FixedPointT<8u> const&) const@plt>
    0x20c92d7: lea    rbx,[rsp+0x118]
    0x20c92df: mov    rdi,rbx
    0x20c92e2: mov    rsi,rbp
    0x20c92e5: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x20c92ea: mov    rax,QWORD PTR [rip+0x1a3fe47]        # 3b09138 <GameCore::PSEUDOYIELD_INFLUENCE-0xf75c4>
    0x20c92f1: mov    edx,DWORD PTR [rax]
    0x20c92f3: mov    rcx,QWORD PTR [r13+0x80]
    0x20c92fa: lea    r14,[rsp+0x120]
    0x20c9302: mov    r8d,0xffffffff
    0x20c9308: mov    rdi,r14
    0x20c930b: mov    rsi,rbx
    0x20c930e: call   1edd2c0 <GameCore::AI::ValueManager::NormalizePseudoYields(FixedPointT<8u>, GameCore::PseudoYieldTypes, GameCore::Player::Instance const*, GameCore::PlayerTypes)@plt>
    0x20c9313: movss  xmm0,DWORD PTR [r13+0xbc]
    0x20c931c: lea    rbx,[rsp+0x110]
    0x20c9324: mov    rdi,rbx
    0x20c9327: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x20c932c: mov    ecx,DWORD PTR [r13+0xb4]
    0x20c9333: mov    r8d,DWORD PTR [r13+0xb8]
    0x20c933a: lea    rbp,[rsp+0x8]
    0x20c933f: mov    rdi,rbp
    0x20c9342: mov    rsi,r14
    0x20c9345: mov    rdx,rbx
    0x20c9348: call   1ea41f0 <GameCore::AI::ValueManager::DiscountTimedIncomeStream(FixedPointT<8u>, FixedPointT<8u>, int, int)@plt>
    0x20c934d: lea    rdi,[rsp+0x18]
    0x20c9352: mov    rsi,rbp
    0x20c9355: jmp    20c94e0
    0x20c935a: mov    rdi,QWORD PTR [r13+0x80]
    0x20c9361: call   1fb1030 <GameCore::Player::Instance::GetTreasury() const@plt>
    0x20c9366: lea    r15,[rsp+0xd8]
    0x20c936e: mov    rdi,r15
    0x20c9371: mov    rsi,rax
    0x20c9374: call   1fb8cb0 <GameCore::Player::Treasury::GetGoldBalance() const@plt>
    0x20c9379: lea    rbp,[rsp+0x10]
    0x20c937e: movss  xmm0,DWORD PTR [rip+0xd32fce]        # 2dfc354 <typeinfo name for GameCore::Message::Slot<GameCore::AI::CityManager, GameCore::AI::OffTurnProcessingStatus, std::__1::function<GameCore::AI::OffTurnProcessingStatus ()> >(GameCore::AI::CityManager*, GameCore::AI::OffTurnProcessingStatus (GameCore::AI::CityManager::*)(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>))::{lambda(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>)#1}+0xa4>
    0x20c9386: mov    rdi,rbp
    0x20c9389: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x20c938e: lea    r14,[rsp+0x20]
    0x20c9393: mov    rdi,r14
    0x20c9396: mov    rsi,r15
    0x20c9399: mov    rdx,rbp
    0x20c939c: call   1e67fc0 <FixedPointT<8u>::operator*(FixedPointT<8u> const&) const@plt>
    0x20c93a1: mov    rdi,QWORD PTR [r13+0x80]
    0x20c93a8: call   1fb1030 <GameCore::Player::Instance::GetTreasury() const@plt>
    0x20c93ad: lea    r15,[rsp+0xd0]
    0x20c93b5: mov    rdi,r15
    0x20c93b8: mov    rsi,rax
    0x20c93bb: call   1fb95d0 <GameCore::Player::Treasury::GetGoldYield() const@plt>
    0x20c93c0: lea    rbp,[rsp+0x8]
    0x20c93c5: mov    rdi,rbp
    0x20c93c8: movss  xmm0,DWORD PTR [rip+0xd32f84]        # 2dfc354 <typeinfo name for GameCore::Message::Slot<GameCore::AI::CityManager, GameCore::AI::OffTurnProcessingStatus, std::__1::function<GameCore::AI::OffTurnProcessingStatus ()> >(GameCore::AI::CityManager*, GameCore::AI::OffTurnProcessingStatus (GameCore::AI::CityManager::*)(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>))::{lambda(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>)#1}+0xa4>
    0x20c93d0: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x20c93d5: lea    rdi,[rsp+0x10]
    0x20c93da: mov    rsi,r15
    0x20c93dd: mov    rdx,rbp
    0x20c93e0: call   1e67fc0 <FixedPointT<8u>::operator*(FixedPointT<8u> const&) const@plt>
    0x20c93e5: add    rbx,0x8
    0x20c93e9: lea    rbp,[rsp+0xc0]
    0x20c93f1: mov    rdi,rbp
    0x20c93f4: mov    rsi,r14
    0x20c93f7: mov    rdx,rbx
    0x20c93fa: call   1e67fc0 <FixedPointT<8u>::operator*(FixedPointT<8u> const&) const@plt>
    0x20c93ff: mov    r15,rbx
    0x20c9402: mov    r12,QWORD PTR [rip+0x1a435f7]        # 3b0ca00 <GameCore::YIELD_GOLD-0xfaefc>
    0x20c9409: mov    edx,DWORD PTR [r12]
    0x20c940d: mov    rcx,QWORD PTR [r13+0x80]
    0x20c9414: lea    r14,[rsp+0xc8]
    0x20c941c: mov    rdi,r14
    0x20c941f: mov    rsi,rbp
    0x20c9422: call   1e09920 <GameCore::AI::ValueManager::NormalizeYields(FixedPointT<8u>, GameCore::YieldTypes, GameCore::Player::Instance const*)@plt>
    0x20c9427: movss  xmm0,DWORD PTR [r13+0xbc]
    0x20c9430: lea    rbx,[rsp+0xb8]
    0x20c9438: mov    rdi,rbx
    0x20c943b: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x20c9440: mov    ecx,DWORD PTR [r13+0xb4]
    0x20c9447: lea    rbp,[rsp+0x8]
    0x20c944c: mov    rdi,rbp
    0x20c944f: mov    rsi,r14
    0x20c9452: mov    rdx,rbx
    0x20c9455: call   1e6abf0 <GameCore::AI::ValueManager::DiscountFixedAmount(FixedPointT<8u>, FixedPointT<8u>, int)@plt>
    0x20c945a: lea    r14,[rsp+0x18]
    0x20c945f: mov    rdi,r14
    0x20c9462: mov    rsi,rbp
    0x20c9465: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x20c946a: lea    rbp,[rsp+0xa8]
    0x20c9472: mov    rdi,rbp
    0x20c9475: lea    rsi,[rsp+0x10]
    0x20c947a: mov    rdx,r15
    0x20c947d: call   1e67fc0 <FixedPointT<8u>::operator*(FixedPointT<8u> const&) const@plt>
    0x20c9482: mov    edx,DWORD PTR [r12]
    0x20c9486: mov    rcx,QWORD PTR [r13+0x80]
    0x20c948d: lea    r15,[rsp+0xb0]
    0x20c9495: mov    rdi,r15
    0x20c9498: mov    rsi,rbp
    0x20c949b: call   1e09920 <GameCore::AI::ValueManager::NormalizeYields(FixedPointT<8u>, GameCore::YieldTypes, GameCore::Player::Instance const*)@plt>
    0x20c94a0: movss  xmm0,DWORD PTR [r13+0xbc]
    0x20c94a9: lea    rbp,[rsp+0xa0]
    0x20c94b1: mov    rdi,rbp
    0x20c94b4: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x20c94b9: mov    ecx,DWORD PTR [r13+0xb4]
    0x20c94c0: mov    r8d,DWORD PTR [r13+0xb8]
    0x20c94c7: lea    rbx,[rsp+0x8]
    0x20c94cc: mov    rdi,rbx
    0x20c94cf: mov    rsi,r15
    0x20c94d2: mov    rdx,rbp
    0x20c94d5: call   1ea41f0 <GameCore::AI::ValueManager::DiscountTimedIncomeStream(FixedPointT<8u>, FixedPointT<8u>, int, int)@plt>
    0x20c94da: mov    rdi,r14
    0x20c94dd: mov    rsi,rbx
    0x20c94e0: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x20c94e5: lea    rdi,[rsp+0x18]
    0x20c94ea: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x20c94ef: add    DWORD PTR [r13+0xc0],eax
    0x20c94f6: mov    al,0x1
    0x20c94f8: add    rsp,0x178
    0x20c94ff: pop    rbx
    0x20c9500: pop    r12
    0x20c9502: pop    r13
    0x20c9504: pop    r14
    0x20c9506: pop    r15
    0x20c9508: pop    rbp
    0x20c9509: ret
    */
    throw "TODO: reconstruct 0x20c8880";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::AdjustGreatPersonBonusEffect::GpBonusData
// XP2 pending 0x20dea70
GameCore::AI::AdjustGreatPersonBonusEffect::GpBonusData::GpBonusData() {
    /* XP2 assembly
    0x20dea70: push   rbx
    0x20dea71: mov    rbx,rdi
    0x20dea74: call   1e100b0 <GameCore::AI::GameEffectAnalysis::AnalysisData::AnalysisData()@plt>
    0x20dea79: mov    rax,QWORD PTR [rip+0x1a3cd00]        # 3b1b780 <vtable for GameCore::AI::AdjustGreatPersonBonusEffect::GpBonusData+0x109578>
    0x20dea80: add    rax,0x10
    0x20dea84: mov    QWORD PTR [rbx],rax
    0x20dea87: add    rbx,0x8
    0x20dea8b: mov    rdi,rbx
    0x20dea8e: pop    rbx
    0x20dea8f: jmp    1e4f8f0 <FixedPointT<8u>::FixedPointT()@plt>
    */
    throw "TODO: reconstruct 0x20dea70";
}
// XP2 pending 0x20e1670
GameCore::AI::AdjustGreatPersonBonusEffect::GpBonusData::~GpBonusData() {
    /* XP2 assembly
    0x20e1670: push   rbx
    0x20e1671: mov    rbx,rdi
    0x20e1674: call   1e40870 <GameCore::AI::GameEffectAnalysis::AnalysisData::~AnalysisData()@plt>
    0x20e1679: mov    rdi,rbx
    0x20e167c: pop    rbx
    0x20e167d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x20e1670";
}
#endif // XP2 scaffold
