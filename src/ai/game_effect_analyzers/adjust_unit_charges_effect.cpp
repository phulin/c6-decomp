
#if 0 // XP2 scaffold
// GameCore::AI::AdjustUnitChargesEffect
// XP2 pending 0x20ccff0
GameCore::AI::GameEffectAnalysis::AnalysisData * GameCore::AI::AdjustUnitChargesEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    /* XP2 assembly
    0x20ccff0: push   rbp
    0x20ccff1: push   rbx
    0x20ccff2: sub    rsp,0x58
    0x20ccff6: xorps  xmm0,xmm0
    0x20ccff9: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x20ccffe: lea    rdi,[rsp+0x38]
    0x20cd003: lea    rdx,[rsp+0x10]
    0x20cd008: call   1f46870 <GameEffects::ArgumentProcessor::ArgumentProcessor(std::__1::vector<GameEffects::ArgumentDefinition, GameEffects::Memory::Allocator<GameEffects::ArgumentDefinition> > const&, std::__1::shared_ptr<GameEffects::IModifierObject> const&)@plt>
    0x20cd00d: lea    rdi,[rsp+0x10]
    0x20cd012: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20cd017: lea    rsi,[rip+0xdcbb98]        # 2e98bb6 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3486>
    0x20cd01e: lea    rdi,[rsp+0x28]
    0x20cd023: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x20cd028: lea    rdi,[rsp+0x8]
    0x20cd02d: xor    esi,esi
    0x20cd02f: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20cd034: mov    rdx,QWORD PTR [rsp+0x28]
    0x20cd039: mov    rcx,QWORD PTR [rsp+0x30]
    0x20cd03e: lea    rdi,[rsp+0x10]
    0x20cd043: lea    rsi,[rsp+0x38]
    0x20cd048: lea    r8,[rsp+0x8]
    0x20cd04d: call   1ebcf80 <GameEffects::ArgumentProcessor::GetNumericValue(eastl::basic_string_view<char>, FixedPointT<8u> const&) const@plt>
    0x20cd052: lea    rdi,[rsp+0x10]
    0x20cd057: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x20cd05c: mov    ebp,eax
    0x20cd05e: test   ebp,ebp
    0x20cd060: je     20cd098
    0x20cd062: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x20cd067: lea    rdx,[rip+0xd3dd7a]        # 2e0ade8 <typeinfo name for GameCore::AI::GameCollectionAnalysis+0x48>
    0x20cd06e: mov    edi,0x10
    0x20cd073: mov    ecx,0x124f
    0x20cd078: mov    r8d,0x33
    0x20cd07e: xor    r9d,r9d
    0x20cd081: mov    esi,eax
    0x20cd083: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x20cd088: mov    rbx,rax
    0x20cd08b: mov    rdi,rbx
    0x20cd08e: call   1e12580 <GameCore::AI::AdjustUnitChargesEffect::ChargeData::ChargeData()@plt>
    0x20cd093: mov    DWORD PTR [rbx+0x8],ebp
    0x20cd096: jmp    20cd09a
    0x20cd098: xor    ebx,ebx
    0x20cd09a: lea    rdi,[rsp+0x38]
    0x20cd09f: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20cd0a4: mov    rax,rbx
    0x20cd0a7: add    rsp,0x58
    0x20cd0ab: pop    rbx
    0x20cd0ac: pop    rbp
    0x20cd0ad: ret
    0x20cd0ae: jmp    20cd0c7
    0x20cd0b0: mov    rbx,rax
    0x20cd0b3: lea    rdi,[rsp+0x10]
    0x20cd0b8: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20cd0bd: mov    rdi,rbx
    0x20cd0c0: call   1f76d40 <_Unwind_Resume@plt>
    0x20cd0c5: jmp    20cd0c7
    0x20cd0c7: mov    rbx,rax
    0x20cd0ca: lea    rdi,[rsp+0x38]
    0x20cd0cf: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20cd0d4: mov    rdi,rbx
    0x20cd0d7: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x20ccff0";
}
// XP2 pending 0x20cd0e0
bool GameCore::AI::AdjustUnitChargesEffect::Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const {
    /* XP2 assembly
    0x20cd0e0: push   rbp
    0x20cd0e1: push   r15
    0x20cd0e3: push   r14
    0x20cd0e5: push   r13
    0x20cd0e7: push   r12
    0x20cd0e9: push   rbx
    0x20cd0ea: sub    rsp,0x48
    0x20cd0ee: mov    rbx,rdx
    0x20cd0f1: mov    rbp,rsi
    0x20cd0f4: test   rbx,rbx
    0x20cd0f7: je     20cd2b6
    0x20cd0fd: mov    rdi,QWORD PTR [rbp+0x90]
    0x20cd104: mov    r14b,0x1
    0x20cd107: test   rdi,rdi
    0x20cd10a: je     20cd2b9
    0x20cd110: cmp    QWORD PTR [rbp+0x80],0x0
    0x20cd118: je     20cd2b9
    0x20cd11e: call   1f52500 <GameCore::Unit::Instance::GetBuildCharges() const@plt>
    0x20cd123: test   eax,eax
    0x20cd125: jle    20cd2b9
    0x20cd12b: mov    QWORD PTR [rsp+0x20],rbx
    0x20cd130: lea    r13,[rsp+0x8]
    0x20cd135: xor    esi,esi
    0x20cd137: mov    rdi,r13
    0x20cd13a: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20cd13f: mov    QWORD PTR [rsp+0x28],rbp
    0x20cd144: mov    rdi,QWORD PTR [rbp+0x80]
    0x20cd14b: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x20cd150: mov    rbx,rax
    0x20cd153: mov    rdi,rbx
    0x20cd156: call   1f00c70 <GameCore::Player::Cities::begin() const@plt>
    0x20cd15b: mov    QWORD PTR [rsp+0x10],rax
    0x20cd160: mov    rdi,rbx
    0x20cd163: call   1f27f60 <GameCore::Player::Cities::end() const@plt>
    0x20cd168: mov    QWORD PTR [rsp+0x18],rax
    0x20cd16d: lea    rdi,[rsp+0x10]
    0x20cd172: lea    rsi,[rsp+0x18]
    0x20cd177: call   1e9e500 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x20cd17c: test   al,al
    0x20cd17e: je     20cd21f
    0x20cd184: lea    rbp,[rsp+0x10]
    0x20cd189: lea    rbx,[rsp+0x40]
    0x20cd18e: lea    r14,[rsp+0x18]
    0x20cd193: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x20cd1a0: mov    rdi,rbp
    0x20cd1a3: call   1e8c370 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator*() const@plt>
    0x20cd1a8: mov    rdi,rax
    0x20cd1ab: call   1fb6920 <GameCore::City::Instance::GetCityBuildAI() const@plt>
    0x20cd1b0: mov    r15,rax
    0x20cd1b3: mov    rdi,r15
    0x20cd1b6: call   1f1b400 <GameCore::AI::CityBuild::GetBestImprovementToMake() const@plt>
    0x20cd1bb: mov    r12d,eax
    0x20cd1be: mov    edx,0xffffffff
    0x20cd1c3: xor    ecx,ecx
    0x20cd1c5: mov    rdi,r15
    0x20cd1c8: mov    esi,r12d
    0x20cd1cb: call   1e57a60 <GameCore::AI::CityBuild::GetBestLocationFor(GameCore::ImprovementTypes, GameCore::ResourceTypes, bool) const@plt>
    0x20cd1d0: cmp    r12d,0xffffffff
    0x20cd1d4: je     20cd208
    0x20cd1d6: test   rax,rax
    0x20cd1d9: je     20cd208
    0x20cd1db: mov    rdi,rbx
    0x20cd1de: mov    rsi,r15
    0x20cd1e1: mov    edx,r12d
    0x20cd1e4: mov    rcx,rax
    0x20cd1e7: call   1e00860 <GameCore::AI::CityBuild::PresentValueOf(GameCore::ImprovementTypes, GameCore::Map::Plot::Instance const*) const@plt>
    0x20cd1ec: mov    rdi,r13
    0x20cd1ef: mov    rsi,rbx
    0x20cd1f2: call   1e83b40 <FixedPointT<8u>::operator<(FixedPointT<8u> const&) const@plt>
    0x20cd1f7: test   al,al
    0x20cd1f9: mov    rsi,r13
    0x20cd1fc: cmovne rsi,rbx
    0x20cd200: mov    rdi,r13
    0x20cd203: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x20cd208: mov    rdi,rbp
    0x20cd20b: call   1f360a0 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator++()@plt>
    0x20cd210: mov    rdi,rbp
    0x20cd213: mov    rsi,r14
    0x20cd216: call   1e9e500 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x20cd21b: test   al,al
    0x20cd21d: jne    20cd1a0
    0x20cd21f: lea    rbx,[rsp+0x10]
    0x20cd224: xor    esi,esi
    0x20cd226: mov    rdi,rbx
    0x20cd229: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20cd22e: lea    rdi,[rsp+0x8]
    0x20cd233: mov    rsi,rbx
    0x20cd236: call   1e6bce0 <FixedPointT<8u>::operator>(FixedPointT<8u> const&) const@plt>
    0x20cd23b: test   al,al
    0x20cd23d: je     20cd2b1
    0x20cd23f: mov    rax,QWORD PTR [rsp+0x20]
    0x20cd244: mov    esi,DWORD PTR [rax+0x8]
    0x20cd247: lea    rbx,[rsp+0x18]
    0x20cd24c: mov    rdi,rbx
    0x20cd24f: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20cd254: lea    r14,[rsp+0x38]
    0x20cd259: lea    rsi,[rsp+0x8]
    0x20cd25e: mov    rdi,r14
    0x20cd261: mov    rdx,rbx
    0x20cd264: call   1e67fc0 <FixedPointT<8u>::operator*(FixedPointT<8u> const&) const@plt>
    0x20cd269: mov    rbx,QWORD PTR [rsp+0x28]
    0x20cd26e: movss  xmm0,DWORD PTR [rbx+0xbc]
    0x20cd276: lea    r15,[rsp+0x30]
    0x20cd27b: mov    rdi,r15
    0x20cd27e: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x20cd283: mov    ecx,DWORD PTR [rbx+0xb4]
    0x20cd289: mov    r8d,DWORD PTR [rbx+0xb8]
    0x20cd290: lea    rbp,[rsp+0x10]
    0x20cd295: mov    rdi,rbp
    0x20cd298: mov    rsi,r14
    0x20cd29b: mov    rdx,r15
    0x20cd29e: call   1ea41f0 <GameCore::AI::ValueManager::DiscountTimedIncomeStream(FixedPointT<8u>, FixedPointT<8u>, int, int)@plt>
    0x20cd2a3: mov    rdi,rbp
    0x20cd2a6: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x20cd2ab: add    DWORD PTR [rbx+0xc0],eax
    0x20cd2b1: mov    r14b,0x1
    0x20cd2b4: jmp    20cd2b9
    0x20cd2b6: xor    r14d,r14d
    0x20cd2b9: mov    eax,r14d
    0x20cd2bc: add    rsp,0x48
    0x20cd2c0: pop    rbx
    0x20cd2c1: pop    r12
    0x20cd2c3: pop    r13
    0x20cd2c5: pop    r14
    0x20cd2c7: pop    r15
    0x20cd2c9: pop    rbp
    0x20cd2ca: ret
    */
    throw "TODO: reconstruct 0x20cd0e0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::AdjustUnitChargesEffect::ChargeData
// XP2 pending 0x20deed0
GameCore::AI::AdjustUnitChargesEffect::ChargeData::ChargeData() {
    /* XP2 assembly
    0x20deed0: push   rbx
    0x20deed1: mov    rbx,rdi
    0x20deed4: call   1e100b0 <GameCore::AI::GameEffectAnalysis::AnalysisData::AnalysisData()@plt>
    0x20deed9: mov    rax,QWORD PTR [rip+0x1a3ecb0]        # 3b1db90 <vtable for GameCore::AI::AdjustUnitChargesEffect::ChargeData+0x10b388>
    0x20deee0: add    rax,0x10
    0x20deee4: mov    QWORD PTR [rbx],rax
    0x20deee7: pop    rbx
    0x20deee8: ret
    */
    throw "TODO: reconstruct 0x20deed0";
}
// XP2 pending 0x20e1970
GameCore::AI::AdjustUnitChargesEffect::ChargeData::~ChargeData() {
    /* XP2 assembly
    0x20e1970: push   rbx
    0x20e1971: mov    rbx,rdi
    0x20e1974: call   1e40870 <GameCore::AI::GameEffectAnalysis::AnalysisData::~AnalysisData()@plt>
    0x20e1979: mov    rdi,rbx
    0x20e197c: pop    rbx
    0x20e197d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x20e1970";
}
#endif // XP2 scaffold
