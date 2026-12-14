
#if 0 // XP2 scaffold
// GameCore::AI::AdjustUnitNoForeignSpreadEffect
// XP2 pending 0x20da5d0
GameCore::AI::GameEffectAnalysis::AnalysisData * GameCore::AI::AdjustUnitNoForeignSpreadEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    /* XP2 assembly
    0x20da5d0: push   rbp
    0x20da5d1: push   rbx
    0x20da5d2: sub    rsp,0x48
    0x20da5d6: xorps  xmm0,xmm0
    0x20da5d9: movaps XMMWORD PTR [rsp],xmm0
    0x20da5dd: lea    rdi,[rsp+0x28]
    0x20da5e2: mov    rdx,rsp
    0x20da5e5: call   1f46870 <GameEffects::ArgumentProcessor::ArgumentProcessor(std::__1::vector<GameEffects::ArgumentDefinition, GameEffects::Memory::Allocator<GameEffects::ArgumentDefinition> > const&, std::__1::shared_ptr<GameEffects::IModifierObject> const&)@plt>
    0x20da5ea: mov    rdi,rsp
    0x20da5ed: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20da5f2: lea    rsi,[rip+0xd309d4]        # 2e0afcd <typeinfo name for GameCore::AI::GameCollectionAnalysis+0x22d>
    0x20da5f9: lea    rdi,[rsp+0x18]
    0x20da5fe: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x20da603: mov    rsi,QWORD PTR [rsp+0x18]
    0x20da608: mov    rdx,QWORD PTR [rsp+0x20]
    0x20da60d: lea    rdi,[rsp+0x28]
    0x20da612: xor    ecx,ecx
    0x20da614: call   1f73f40 <GameEffects::ArgumentProcessor::GetBooleanValue(eastl::basic_string_view<char>, bool) const@plt>
    0x20da619: mov    ebp,eax
    0x20da61b: test   bpl,bpl
    0x20da61e: je     20da657
    0x20da620: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x20da625: lea    rdx,[rip+0xd307bc]        # 2e0ade8 <typeinfo name for GameCore::AI::GameCollectionAnalysis+0x48>
    0x20da62c: mov    edi,0x10
    0x20da631: mov    ecx,0x20b3
    0x20da636: mov    r8d,0x33
    0x20da63c: xor    r9d,r9d
    0x20da63f: mov    esi,eax
    0x20da641: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x20da646: mov    rbx,rax
    0x20da649: mov    rdi,rbx
    0x20da64c: call   1fb5ba0 <GameCore::AI::AdjustUnitNoForeignSpreadEffect::ForeignSpreadData::ForeignSpreadData()@plt>
    0x20da651: mov    BYTE PTR [rbx+0x8],bpl
    0x20da655: jmp    20da659
    0x20da657: xor    ebx,ebx
    0x20da659: lea    rdi,[rsp+0x28]
    0x20da65e: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20da663: mov    rax,rbx
    0x20da666: add    rsp,0x48
    0x20da66a: pop    rbx
    0x20da66b: pop    rbp
    0x20da66c: ret
    0x20da66d: mov    rbx,rax
    0x20da670: mov    rdi,rsp
    0x20da673: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20da678: mov    rdi,rbx
    0x20da67b: call   1f76d40 <_Unwind_Resume@plt>
    0x20da680: mov    rbx,rax
    0x20da683: lea    rdi,[rsp+0x28]
    0x20da688: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20da68d: mov    rdi,rbx
    0x20da690: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x20da5d0";
}
// XP2 pending 0x20da6a0
bool GameCore::AI::AdjustUnitNoForeignSpreadEffect::Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const {
    /* XP2 assembly
    0x20da6a0: push   rbp
    0x20da6a1: push   r15
    0x20da6a3: push   r14
    0x20da6a5: push   r13
    0x20da6a7: push   r12
    0x20da6a9: push   rbx
    0x20da6aa: sub    rsp,0x48
    0x20da6ae: mov    r12,rsi
    0x20da6b1: test   rdx,rdx
    0x20da6b4: je     20da83b
    0x20da6ba: mov    rdi,QWORD PTR [r12+0x80]
    0x20da6c2: mov    r15b,0x1
    0x20da6c5: test   rdi,rdi
    0x20da6c8: je     20da83e
    0x20da6ce: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x20da6d3: mov    rdi,rax
    0x20da6d6: call   1eed140 <GameCore::Player::Cities::GetCount() const@plt>
    0x20da6db: mov    DWORD PTR [rsp+0x1c],eax
    0x20da6df: mov    rdi,QWORD PTR [r12+0x80]
    0x20da6e7: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x20da6ec: mov    rbx,rax
    0x20da6ef: mov    rdi,rbx
    0x20da6f2: call   1f61d00 <GameCore::Player::Units::begin() const@plt>
    0x20da6f7: mov    QWORD PTR [rsp+0x10],rax
    0x20da6fc: mov    rdi,rbx
    0x20da6ff: call   1edecd0 <GameCore::Player::Units::end() const@plt>
    0x20da704: mov    QWORD PTR [rsp+0x8],rax
    0x20da709: lea    rdi,[rsp+0x10]
    0x20da70e: lea    rsi,[rsp+0x8]
    0x20da713: call   1f5b630 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x20da718: xor    ebp,ebp
    0x20da71a: test   al,al
    0x20da71c: je     20da764
    0x20da71e: xor    ebp,ebp
    0x20da720: lea    rbx,[rsp+0x10]
    0x20da725: lea    r13,[rsp+0x8]
    0x20da72a: nop    WORD PTR [rax+rax*1+0x0]
    0x20da730: mov    rdi,rbx
    0x20da733: call   1ee3800 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::const_iterator::operator*() const@plt>
    0x20da738: mov    rdi,rax
    0x20da73b: call   1f0a840 <GameCore::Unit::Instance::GetReligion() const@plt>
    0x20da740: mov    rdi,rax
    0x20da743: call   1fb88c8 <GameCore::Unit::Religion::IsNoForeignSpread() const@plt>
    0x20da748: movzx  eax,al
    0x20da74b: add    ebp,eax
    0x20da74d: mov    rdi,rbx
    0x20da750: call   1f4f740 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::const_iterator::operator++()@plt>
    0x20da755: mov    rdi,rbx
    0x20da758: mov    rsi,r13
    0x20da75b: call   1f5b630 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x20da760: test   al,al
    0x20da762: jne    20da730
    0x20da764: lea    rbx,[rsp+0x40]
    0x20da769: mov    esi,0x3
    0x20da76e: mov    rdi,rbx
    0x20da771: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20da776: mov    rax,QWORD PTR [rip+0x1a3f793]        # 3b19f10 <GameCore::PSEUDOYIELD_UNIT_RELIGIOUS-0xe6814>
    0x20da77d: mov    edx,DWORD PTR [rax]
    0x20da77f: mov    rcx,QWORD PTR [r12+0x80]
    0x20da787: lea    r13,[rsp+0x10]
    0x20da78c: mov    r8d,0xffffffff
    0x20da792: mov    rdi,r13
    0x20da795: mov    rsi,rbx
    0x20da798: call   1edd2c0 <GameCore::AI::ValueManager::NormalizePseudoYields(FixedPointT<8u>, GameCore::PseudoYieldTypes, GameCore::Player::Instance const*, GameCore::PlayerTypes)@plt>
    0x20da79d: mov    rbx,rsp
    0x20da7a0: mov    rdi,rbx
    0x20da7a3: mov    esi,ebp
    0x20da7a5: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20da7aa: lea    r14,[rsp+0x38]
    0x20da7af: mov    rdi,r14
    0x20da7b2: mov    rsi,r13
    0x20da7b5: mov    rdx,rbx
    0x20da7b8: call   1e67fc0 <FixedPointT<8u>::operator*(FixedPointT<8u> const&) const@plt>
    0x20da7bd: lea    rbx,[rsp+0x30]
    0x20da7c2: mov    rdi,rbx
    0x20da7c5: mov    esi,DWORD PTR [rsp+0x1c]
    0x20da7c9: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20da7ce: lea    rbp,[rsp+0x8]
    0x20da7d3: mov    rdi,rbp
    0x20da7d6: mov    rsi,r14
    0x20da7d9: mov    rdx,rbx
    0x20da7dc: call   1dff260 <FixedPointT<8u>::operator/(FixedPointT<8u> const&) const@plt>
    0x20da7e1: lea    r14,[rsp+0x28]
    0x20da7e6: mov    rdi,r14
    0x20da7e9: mov    rsi,rbp
    0x20da7ec: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x20da7f1: movss  xmm0,DWORD PTR [r12+0xbc]
    0x20da7fb: lea    rbp,[rsp+0x20]
    0x20da800: mov    rdi,rbp
    0x20da803: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x20da808: mov    ecx,DWORD PTR [r12+0xb4]
    0x20da810: mov    r8d,DWORD PTR [r12+0xb8]
    0x20da818: mov    rbx,rsp
    0x20da81b: mov    rdi,rbx
    0x20da81e: mov    rsi,r14
    0x20da821: mov    rdx,rbp
    0x20da824: call   1ea41f0 <GameCore::AI::ValueManager::DiscountTimedIncomeStream(FixedPointT<8u>, FixedPointT<8u>, int, int)@plt>
    0x20da829: mov    rdi,rbx
    0x20da82c: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x20da831: sub    DWORD PTR [r12+0xc0],eax
    0x20da839: jmp    20da83e
    0x20da83b: xor    r15d,r15d
    0x20da83e: mov    eax,r15d
    0x20da841: add    rsp,0x48
    0x20da845: pop    rbx
    0x20da846: pop    r12
    0x20da848: pop    r13
    0x20da84a: pop    r14
    0x20da84c: pop    r15
    0x20da84e: pop    rbp
    0x20da84f: ret
    */
    throw "TODO: reconstruct 0x20da6a0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::AdjustUnitNoForeignSpreadEffect::ForeignSpreadData
// XP2 pending 0x20e08e0
GameCore::AI::AdjustUnitNoForeignSpreadEffect::ForeignSpreadData::ForeignSpreadData() {
    /* XP2 assembly
    0x20e08e0: push   rbx
    0x20e08e1: mov    rbx,rdi
    0x20e08e4: call   1e100b0 <GameCore::AI::GameEffectAnalysis::AnalysisData::AnalysisData()@plt>
    0x20e08e9: mov    rax,QWORD PTR [rip+0x1a321e0]        # 3b12ad0 <vtable for GameCore::AI::AdjustUnitNoForeignSpreadEffect::ForeignSpreadData+0xfee08>
    0x20e08f0: add    rax,0x10
    0x20e08f4: mov    QWORD PTR [rbx],rax
    0x20e08f7: pop    rbx
    0x20e08f8: ret
    */
    throw "TODO: reconstruct 0x20e08e0";
}
// XP2 pending 0x20e29f0
GameCore::AI::AdjustUnitNoForeignSpreadEffect::ForeignSpreadData::~ForeignSpreadData() {
    /* XP2 assembly
    0x20e29f0: push   rbx
    0x20e29f1: mov    rbx,rdi
    0x20e29f4: call   1e40870 <GameCore::AI::GameEffectAnalysis::AnalysisData::~AnalysisData()@plt>
    0x20e29f9: mov    rdi,rbx
    0x20e29fc: pop    rbx
    0x20e29fd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x20e29f0";
}
#endif // XP2 scaffold
