
#if 0 // XP2 scaffold
// GameCore::AI::AdjustPlayerResourceStockpileCapEffect
// XP2 pending 0x20d4130
GameCore::AI::GameEffectAnalysis::AnalysisData * GameCore::AI::AdjustPlayerResourceStockpileCapEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    /* XP2 assembly
    0x20d4130: push   rbp
    0x20d4131: push   rbx
    0x20d4132: sub    rsp,0x68
    0x20d4136: xorps  xmm0,xmm0
    0x20d4139: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x20d413e: lea    rdi,[rsp+0x48]
    0x20d4143: lea    rdx,[rsp+0x10]
    0x20d4148: call   1f46870 <GameEffects::ArgumentProcessor::ArgumentProcessor(std::__1::vector<GameEffects::ArgumentDefinition, GameEffects::Memory::Allocator<GameEffects::ArgumentDefinition> > const&, std::__1::shared_ptr<GameEffects::IModifierObject> const&)@plt>
    0x20d414d: lea    rdi,[rsp+0x10]
    0x20d4152: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20d4157: lea    rsi,[rip+0xdc4a58]        # 2e98bb6 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3486>
    0x20d415e: lea    rdi,[rsp+0x38]
    0x20d4163: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x20d4168: lea    rdi,[rsp+0x8]
    0x20d416d: xor    esi,esi
    0x20d416f: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20d4174: mov    rdx,QWORD PTR [rsp+0x38]
    0x20d4179: mov    rcx,QWORD PTR [rsp+0x40]
    0x20d417e: lea    rdi,[rsp+0x10]
    0x20d4183: lea    rsi,[rsp+0x48]
    0x20d4188: lea    r8,[rsp+0x8]
    0x20d418d: call   1ebcf80 <GameEffects::ArgumentProcessor::GetNumericValue(eastl::basic_string_view<char>, FixedPointT<8u> const&) const@plt>
    0x20d4192: lea    rdi,[rsp+0x10]
    0x20d4197: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x20d419c: mov    ebp,eax
    0x20d419e: test   ebp,ebp
    0x20d41a0: je     20d420e
    0x20d41a2: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x20d41a7: lea    rdx,[rip+0xd36c3a]        # 2e0ade8 <typeinfo name for GameCore::AI::GameCollectionAnalysis+0x48>
    0x20d41ae: mov    edi,0x10
    0x20d41b3: mov    ecx,0x19a3
    0x20d41b8: mov    r8d,0x33
    0x20d41be: xor    r9d,r9d
    0x20d41c1: mov    esi,eax
    0x20d41c3: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x20d41c8: mov    rbx,rax
    0x20d41cb: mov    rdi,rbx
    0x20d41ce: call   1ef14d0 <GameCore::AI::AdjustPlayerResourceStockpileCapEffect::StockpileData::StockpileData()@plt>
    0x20d41d3: mov    DWORD PTR [rbx+0x8],ebp
    0x20d41d6: lea    rsi,[rip+0xeacb16]        # 2f80cf3 <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0x533>
    0x20d41dd: lea    rdi,[rsp+0x28]
    0x20d41e2: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x20d41e7: call   1e4bf70 <GameCore::Definitions::GetResourceDefinitions()@plt>
    0x20d41ec: mov    rsi,QWORD PTR [rsp+0x28]
    0x20d41f1: mov    rdx,QWORD PTR [rsp+0x30]
    0x20d41f6: lea    rdi,[rsp+0x48]
    0x20d41fb: mov    r8d,0xffffffff
    0x20d4201: mov    rcx,rax
    0x20d4204: call   1f6def0 <unsigned int GameEffects::ArgumentProcessor::GetDefinitionIndex<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource> >(eastl::basic_string_view<char>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource> const&, unsigned int) const@plt>
    0x20d4209: mov    DWORD PTR [rbx+0xc],eax
    0x20d420c: jmp    20d4210
    0x20d420e: xor    ebx,ebx
    0x20d4210: lea    rdi,[rsp+0x48]
    0x20d4215: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20d421a: mov    rax,rbx
    0x20d421d: add    rsp,0x68
    0x20d4221: pop    rbx
    0x20d4222: pop    rbp
    0x20d4223: ret
    0x20d4224: jmp    20d423d
    0x20d4226: mov    rbx,rax
    0x20d4229: lea    rdi,[rsp+0x10]
    0x20d422e: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20d4233: mov    rdi,rbx
    0x20d4236: call   1f76d40 <_Unwind_Resume@plt>
    0x20d423b: jmp    20d423d
    0x20d423d: mov    rbx,rax
    0x20d4240: lea    rdi,[rsp+0x48]
    0x20d4245: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20d424a: mov    rdi,rbx
    0x20d424d: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x20d4130";
}
// XP2 pending 0x20d4260
bool GameCore::AI::AdjustPlayerResourceStockpileCapEffect::Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const {
    /* XP2 assembly
    0x20d4260: push   rbp
    0x20d4261: push   r15
    0x20d4263: push   r14
    0x20d4265: push   r13
    0x20d4267: push   r12
    0x20d4269: push   rbx
    0x20d426a: sub    rsp,0x28
    0x20d426e: mov    rbp,rdx
    0x20d4271: mov    r13,rsi
    0x20d4274: test   rbp,rbp
    0x20d4277: je     20d4350
    0x20d427d: mov    al,0x1
    0x20d427f: cmp    QWORD PTR [r13+0x80],0x0
    0x20d4287: je     20d440b
    0x20d428d: mov    rdi,QWORD PTR [r13+0x70]
    0x20d4291: test   rdi,rdi
    0x20d4294: je     20d440b
    0x20d429a: call   1fb6920 <GameCore::City::Instance::GetCityBuildAI() const@plt>
    0x20d429f: mov    r15,rax
    0x20d42a2: mov    rbx,rsp
    0x20d42a5: xor    esi,esi
    0x20d42a7: mov    rdi,rbx
    0x20d42aa: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20d42af: mov    r12d,DWORD PTR [rbp+0xc]
    0x20d42b3: call   1e4bf70 <GameCore::Definitions::GetResourceDefinitions()@plt>
    0x20d42b8: mov    r14,rax
    0x20d42bb: cmp    r12d,0xffffffff
    0x20d42bf: mov    QWORD PTR [rsp+0x8],r13
    0x20d42c4: je     20d4357
    0x20d42ca: mov    esi,DWORD PTR [rbp+0xc]
    0x20d42cd: mov    rdi,r14
    0x20d42d0: call   1e52a10 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>::At(unsigned int) const@plt>
    0x20d42d5: mov    rdi,rax
    0x20d42d8: call   1f3a6d0 <GameCore::Definition::Resource::GetStrategicUnitCollection() const@plt>
    0x20d42dd: mov    r14,rax
    0x20d42e0: mov    rdi,r14
    0x20d42e3: call   1f34ad0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Unit>::begin() const@plt>
    0x20d42e8: mov    rbp,rax
    0x20d42eb: mov    rdi,r14
    0x20d42ee: call   1e04710 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Unit>::end() const@plt>
    0x20d42f3: mov    r14,rax
    0x20d42f6: cmp    rbp,r14
    0x20d42f9: je     20d43f6
    0x20d42ff: lea    r12,[rsp+0x20]
    0x20d4304: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x20d4310: mov    rdi,QWORD PTR [rbp+0x0]
    0x20d4314: call   1f94000 <GameCore::Definition::Unit::GetCollectionIndex() const@plt>
    0x20d4319: mov    rdi,r12
    0x20d431c: mov    rsi,r15
    0x20d431f: mov    edx,eax
    0x20d4321: call   1fa7fb0 <GameCore::AI::CityBuild::PresentValueOf(GameCore::UnitTypes) const@plt>
    0x20d4326: mov    rdi,rbx
    0x20d4329: mov    rsi,r12
    0x20d432c: call   1e83b40 <FixedPointT<8u>::operator<(FixedPointT<8u> const&) const@plt>
    0x20d4331: test   al,al
    0x20d4333: mov    rsi,rbx
    0x20d4336: cmovne rsi,r12
    0x20d433a: mov    rdi,rbx
    0x20d433d: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x20d4342: add    rbp,0x8
    0x20d4346: cmp    r14,rbp
    0x20d4349: jne    20d4310
    0x20d434b: jmp    20d43f6
    0x20d4350: xor    eax,eax
    0x20d4352: jmp    20d440b
    0x20d4357: mov    rdi,r14
    0x20d435a: call   1e03ba0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>::begin() const@plt>
    0x20d435f: mov    r12,rax
    0x20d4362: mov    rdi,r14
    0x20d4365: call   1e2dd70 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>::end() const@plt>
    0x20d436a: mov    QWORD PTR [rsp+0x10],rax
    0x20d436f: cmp    r12,rax
    0x20d4372: je     20d43f6
    0x20d4378: lea    r14,[rsp+0x18]
    0x20d437d: nop    DWORD PTR [rax]
    0x20d4380: mov    rdi,QWORD PTR [r12]
    0x20d4384: call   1f3a6d0 <GameCore::Definition::Resource::GetStrategicUnitCollection() const@plt>
    0x20d4389: mov    r13,rax
    0x20d438c: mov    rdi,r13
    0x20d438f: call   1f34ad0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Unit>::begin() const@plt>
    0x20d4394: mov    rbp,rax
    0x20d4397: mov    rdi,r13
    0x20d439a: call   1e04710 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Unit>::end() const@plt>
    0x20d439f: mov    r13,rax
    0x20d43a2: cmp    rbp,r13
    0x20d43a5: je     20d43eb
    0x20d43a7: nop    WORD PTR [rax+rax*1+0x0]
    0x20d43b0: mov    rdi,QWORD PTR [rbp+0x0]
    0x20d43b4: call   1f94000 <GameCore::Definition::Unit::GetCollectionIndex() const@plt>
    0x20d43b9: mov    rdi,r14
    0x20d43bc: mov    rsi,r15
    0x20d43bf: mov    edx,eax
    0x20d43c1: call   1fa7fb0 <GameCore::AI::CityBuild::PresentValueOf(GameCore::UnitTypes) const@plt>
    0x20d43c6: mov    rdi,rbx
    0x20d43c9: mov    rsi,r14
    0x20d43cc: call   1e83b40 <FixedPointT<8u>::operator<(FixedPointT<8u> const&) const@plt>
    0x20d43d1: test   al,al
    0x20d43d3: mov    rsi,rbx
    0x20d43d6: cmovne rsi,r14
    0x20d43da: mov    rdi,rbx
    0x20d43dd: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x20d43e2: add    rbp,0x8
    0x20d43e6: cmp    r13,rbp
    0x20d43e9: jne    20d43b0
    0x20d43eb: add    r12,0x8
    0x20d43ef: cmp    r12,QWORD PTR [rsp+0x10]
    0x20d43f4: jne    20d4380
    0x20d43f6: mov    rdi,rsp
    0x20d43f9: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x20d43fe: mov    rcx,QWORD PTR [rsp+0x8]
    0x20d4403: add    DWORD PTR [rcx+0xc0],eax
    0x20d4409: mov    al,0x1
    0x20d440b: add    rsp,0x28
    0x20d440f: pop    rbx
    0x20d4410: pop    r12
    0x20d4412: pop    r13
    0x20d4414: pop    r14
    0x20d4416: pop    r15
    0x20d4418: pop    rbp
    0x20d4419: ret
    */
    throw "TODO: reconstruct 0x20d4260";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::AdjustPlayerResourceStockpileCapEffect::StockpileData
// XP2 pending 0x20dfe00
GameCore::AI::AdjustPlayerResourceStockpileCapEffect::StockpileData::StockpileData() {
    /* XP2 assembly
    0x20dfe00: push   rbx
    0x20dfe01: mov    rbx,rdi
    0x20dfe04: call   1e100b0 <GameCore::AI::GameEffectAnalysis::AnalysisData::AnalysisData()@plt>
    0x20dfe09: mov    rax,QWORD PTR [rip+0x1a37998]        # 3b177a8 <vtable for GameCore::AI::AdjustPlayerResourceStockpileCapEffect::StockpileData+0x104520>
    0x20dfe10: add    rax,0x10
    0x20dfe14: mov    QWORD PTR [rbx],rax
    0x20dfe17: pop    rbx
    0x20dfe18: ret
    */
    throw "TODO: reconstruct 0x20dfe00";
}
// XP2 pending 0x20e2020
GameCore::AI::AdjustPlayerResourceStockpileCapEffect::StockpileData::~StockpileData() {
    /* XP2 assembly
    0x20e2020: push   rbx
    0x20e2021: mov    rbx,rdi
    0x20e2024: call   1e40870 <GameCore::AI::GameEffectAnalysis::AnalysisData::~AnalysisData()@plt>
    0x20e2029: mov    rdi,rbx
    0x20e202c: pop    rbx
    0x20e202d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x20e2020";
}
#endif // XP2 scaffold
