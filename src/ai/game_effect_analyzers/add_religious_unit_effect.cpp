
#if 0 // XP2 scaffold
// GameCore::AI::AddReligiousUnitEffect
// XP2 pending 0x20bd9b0
GameCore::AI::GameEffectAnalysis::AnalysisData * GameCore::AI::AddReligiousUnitEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    /* XP2 assembly
    0x20bd9b0: push   rbp
    0x20bd9b1: push   rbx
    0x20bd9b2: sub    rsp,0x48
    0x20bd9b6: xorps  xmm0,xmm0
    0x20bd9b9: movaps XMMWORD PTR [rsp],xmm0
    0x20bd9bd: lea    rdi,[rsp+0x28]
    0x20bd9c2: mov    rdx,rsp
    0x20bd9c5: call   1f46870 <GameEffects::ArgumentProcessor::ArgumentProcessor(std::__1::vector<GameEffects::ArgumentDefinition, GameEffects::Memory::Allocator<GameEffects::ArgumentDefinition> > const&, std::__1::shared_ptr<GameEffects::IModifierObject> const&)@plt>
    0x20bd9ca: mov    rdi,rsp
    0x20bd9cd: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20bd9d2: lea    rsi,[rip+0xe4c0a1]        # 2f09a7a <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x21a>
    0x20bd9d9: lea    rdi,[rsp+0x18]
    0x20bd9de: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x20bd9e3: call   1e12df0 <GameCore::Definitions::GetUnitDefinitions()@plt>
    0x20bd9e8: mov    rsi,QWORD PTR [rsp+0x18]
    0x20bd9ed: mov    rdx,QWORD PTR [rsp+0x20]
    0x20bd9f2: lea    rdi,[rsp+0x28]
    0x20bd9f7: mov    r8d,0xffffffff
    0x20bd9fd: mov    rcx,rax
    0x20bda00: call   1eb2a90 <unsigned int GameEffects::ArgumentProcessor::GetDefinitionIndex<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit> >(eastl::basic_string_view<char>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit> const&, unsigned int) const@plt>
    0x20bda05: mov    ebp,eax
    0x20bda07: cmp    ebp,0xffffffff
    0x20bda0a: je     20bda42
    0x20bda0c: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x20bda11: lea    rdx,[rip+0xd4d3d0]        # 2e0ade8 <typeinfo name for GameCore::AI::GameCollectionAnalysis+0x48>
    0x20bda18: mov    edi,0x10
    0x20bda1d: mov    ecx,0x1c9
    0x20bda22: mov    r8d,0x33
    0x20bda28: xor    r9d,r9d
    0x20bda2b: mov    esi,eax
    0x20bda2d: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x20bda32: mov    rbx,rax
    0x20bda35: mov    rdi,rbx
    0x20bda38: call   1f1a530 <GameCore::AI::AddReligiousUnitEffect::UnitData::UnitData()@plt>
    0x20bda3d: mov    DWORD PTR [rbx+0x8],ebp
    0x20bda40: jmp    20bda44
    0x20bda42: xor    ebx,ebx
    0x20bda44: lea    rdi,[rsp+0x28]
    0x20bda49: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20bda4e: mov    rax,rbx
    0x20bda51: add    rsp,0x48
    0x20bda55: pop    rbx
    0x20bda56: pop    rbp
    0x20bda57: ret
    0x20bda58: mov    rbx,rax
    0x20bda5b: mov    rdi,rsp
    0x20bda5e: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20bda63: mov    rdi,rbx
    0x20bda66: call   1f76d40 <_Unwind_Resume@plt>
    0x20bda6b: mov    rbx,rax
    0x20bda6e: lea    rdi,[rsp+0x28]
    0x20bda73: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20bda78: mov    rdi,rbx
    0x20bda7b: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x20bd9b0";
}
// XP2 pending 0x20bda80
bool GameCore::AI::AddReligiousUnitEffect::Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const {
    /* XP2 assembly
    0x20bda80: push   rbp
    0x20bda81: push   r15
    0x20bda83: push   r14
    0x20bda85: push   r13
    0x20bda87: push   r12
    0x20bda89: push   rbx
    0x20bda8a: sub    rsp,0x48
    0x20bda8e: mov    r13,rdx
    0x20bda91: mov    r12,rsi
    0x20bda94: test   r13,r13
    0x20bda97: je     20bdbe9
    0x20bda9d: cmp    QWORD PTR [r12+0x80],0x0
    0x20bdaa6: je     20bdbe9
    0x20bdaac: mov    al,0x1
    0x20bdaae: cmp    DWORD PTR [r13+0x8],0xffffffff
    0x20bdab3: je     20bdbeb
    0x20bdab9: lea    rdi,[rsp+0x8]
    0x20bdabe: xor    esi,esi
    0x20bdac0: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20bdac5: lea    rdi,[rsp+0x40]
    0x20bdaca: call   1f09a00 <GameCore::PlotCoord::PlotCoord()@plt>
    0x20bdacf: mov    rdi,QWORD PTR [r12+0x80]
    0x20bdad7: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x20bdadc: mov    r14,rax
    0x20bdadf: mov    rdi,r14
    0x20bdae2: call   1f00c70 <GameCore::Player::Cities::begin() const@plt>
    0x20bdae7: mov    QWORD PTR [rsp+0x18],rax
    0x20bdaec: mov    rdi,r14
    0x20bdaef: call   1f27f60 <GameCore::Player::Cities::end() const@plt>
    0x20bdaf4: mov    QWORD PTR [rsp+0x10],rax
    0x20bdaf9: lea    rdi,[rsp+0x18]
    0x20bdafe: jmp    20bdbc1
    0x20bdb03: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x20bdb10: lea    r14,[rsp+0x18]
    0x20bdb15: mov    rdi,r14
    0x20bdb18: call   1e8c370 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator*() const@plt>
    0x20bdb1d: mov    r15,rax
    0x20bdb20: mov    rbp,r13
    0x20bdb23: mov    r13d,DWORD PTR [rbp+0x8]
    0x20bdb27: movss  xmm0,DWORD PTR [r12+0xbc]
    0x20bdb31: lea    rbx,[rsp+0x30]
    0x20bdb36: mov    rdi,rbx
    0x20bdb39: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x20bdb3e: mov    ecx,DWORD PTR [r12+0xb4]
    0x20bdb46: mov    r8d,DWORD PTR [r12+0xb8]
    0x20bdb4e: mov    r9,QWORD PTR [r12+0x80]
    0x20bdb56: mov    QWORD PTR [rsp],r15
    0x20bdb5a: lea    r15,[rsp+0x28]
    0x20bdb5f: mov    rdi,r15
    0x20bdb62: mov    esi,r13d
    0x20bdb65: mov    r13,rbp
    0x20bdb68: mov    rdx,rbx
    0x20bdb6b: call   1e8edf0 <GameCore::AI::ValueManager::Value(GameCore::UnitTypes, FixedPointT<8u>, int, int, GameCore::Player::Instance const&, GameCore::City::Instance const&)@plt>
    0x20bdb70: mov    esi,0xa
    0x20bdb75: lea    rbx,[rsp+0x20]
    0x20bdb7a: mov    rdi,rbx
    0x20bdb7d: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20bdb82: lea    rbp,[rsp+0x38]
    0x20bdb87: mov    rdi,rbp
    0x20bdb8a: mov    rsi,r15
    0x20bdb8d: mov    rdx,rbx
    0x20bdb90: call   1dff260 <FixedPointT<8u>::operator/(FixedPointT<8u> const&) const@plt>
    0x20bdb95: lea    rbx,[rsp+0x8]
    0x20bdb9a: mov    rdi,rbx
    0x20bdb9d: mov    rsi,rbp
    0x20bdba0: call   1e83b40 <FixedPointT<8u>::operator<(FixedPointT<8u> const&) const@plt>
    0x20bdba5: test   al,al
    0x20bdba7: mov    rsi,rbx
    0x20bdbaa: cmovne rsi,rbp
    0x20bdbae: mov    rdi,rbx
    0x20bdbb1: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x20bdbb6: mov    rdi,r14
    0x20bdbb9: call   1f360a0 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator++()@plt>
    0x20bdbbe: mov    rdi,r14
    0x20bdbc1: lea    rsi,[rsp+0x10]
    0x20bdbc6: call   1e9e500 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x20bdbcb: test   al,al
    0x20bdbcd: jne    20bdb10
    0x20bdbd3: lea    rdi,[rsp+0x8]
    0x20bdbd8: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x20bdbdd: add    DWORD PTR [r12+0xc0],eax
    0x20bdbe5: mov    al,0x1
    0x20bdbe7: jmp    20bdbeb
    0x20bdbe9: xor    eax,eax
    0x20bdbeb: add    rsp,0x48
    0x20bdbef: pop    rbx
    0x20bdbf0: pop    r12
    0x20bdbf2: pop    r13
    0x20bdbf4: pop    r14
    0x20bdbf6: pop    r15
    0x20bdbf8: pop    rbp
    0x20bdbf9: ret
    */
    throw "TODO: reconstruct 0x20bda80";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::AddReligiousUnitEffect::UnitData
// XP2 pending 0x20dd740
GameCore::AI::AddReligiousUnitEffect::UnitData::UnitData() {
    /* XP2 assembly
    0x20dd740: push   rbx
    0x20dd741: mov    rbx,rdi
    0x20dd744: call   1e100b0 <GameCore::AI::GameEffectAnalysis::AnalysisData::AnalysisData()@plt>
    0x20dd749: mov    rax,QWORD PTR [rip+0x1a29de0]        # 3b07530 <vtable for GameCore::AI::AddReligiousUnitEffect::UnitData+0xf64e8>
    0x20dd750: add    rax,0x10
    0x20dd754: mov    QWORD PTR [rbx],rax
    0x20dd757: pop    rbx
    0x20dd758: ret
    */
    throw "TODO: reconstruct 0x20dd740";
}
// XP2 pending 0x20e0d10
GameCore::AI::AddReligiousUnitEffect::UnitData::~UnitData() {
    /* XP2 assembly
    0x20e0d10: push   rbx
    0x20e0d11: mov    rbx,rdi
    0x20e0d14: call   1e40870 <GameCore::AI::GameEffectAnalysis::AnalysisData::~AnalysisData()@plt>
    0x20e0d19: mov    rdi,rbx
    0x20e0d1c: pop    rbx
    0x20e0d1d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x20e0d10";
}
#endif // XP2 scaffold
