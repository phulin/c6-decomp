
#if 0 // XP2 scaffold
// GameCore::AI::AdjustUnitMaintenanceDiscount
// XP2 pending 0x20cedd0
GameCore::AI::GameEffectAnalysis::AnalysisData * GameCore::AI::AdjustUnitMaintenanceDiscount::InitializeData(const GameEffects::ArgumentList & arguments) const {
    /* XP2 assembly
    0x20cedd0: push   rbp
    0x20cedd1: push   rbx
    0x20cedd2: sub    rsp,0x58
    0x20cedd6: xorps  xmm0,xmm0
    0x20cedd9: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x20cedde: lea    rdi,[rsp+0x38]
    0x20cede3: lea    rdx,[rsp+0x10]
    0x20cede8: call   1f46870 <GameEffects::ArgumentProcessor::ArgumentProcessor(std::__1::vector<GameEffects::ArgumentDefinition, GameEffects::Memory::Allocator<GameEffects::ArgumentDefinition> > const&, std::__1::shared_ptr<GameEffects::IModifierObject> const&)@plt>
    0x20ceded: lea    rdi,[rsp+0x10]
    0x20cedf2: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20cedf7: lea    rsi,[rip+0xdc9db8]        # 2e98bb6 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3486>
    0x20cedfe: lea    rdi,[rsp+0x28]
    0x20cee03: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x20cee08: lea    rdi,[rsp+0x8]
    0x20cee0d: xor    esi,esi
    0x20cee0f: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20cee14: mov    rdx,QWORD PTR [rsp+0x28]
    0x20cee19: mov    rcx,QWORD PTR [rsp+0x30]
    0x20cee1e: lea    rdi,[rsp+0x10]
    0x20cee23: lea    rsi,[rsp+0x38]
    0x20cee28: lea    r8,[rsp+0x8]
    0x20cee2d: call   1ebcf80 <GameEffects::ArgumentProcessor::GetNumericValue(eastl::basic_string_view<char>, FixedPointT<8u> const&) const@plt>
    0x20cee32: lea    rdi,[rsp+0x10]
    0x20cee37: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x20cee3c: mov    ebp,eax
    0x20cee3e: test   ebp,ebp
    0x20cee40: je     20cee78
    0x20cee42: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x20cee47: lea    rdx,[rip+0xd3bf9a]        # 2e0ade8 <typeinfo name for GameCore::AI::GameCollectionAnalysis+0x48>
    0x20cee4e: mov    edi,0x10
    0x20cee53: mov    ecx,0x143a
    0x20cee58: mov    r8d,0x33
    0x20cee5e: xor    r9d,r9d
    0x20cee61: mov    esi,eax
    0x20cee63: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x20cee68: mov    rbx,rax
    0x20cee6b: mov    rdi,rbx
    0x20cee6e: call   1f313f0 <GameCore::AI::AdjustUnitMaintenanceDiscount::MaintenanceData::MaintenanceData()@plt>
    0x20cee73: mov    DWORD PTR [rbx+0x8],ebp
    0x20cee76: jmp    20cee7a
    0x20cee78: xor    ebx,ebx
    0x20cee7a: lea    rdi,[rsp+0x38]
    0x20cee7f: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20cee84: mov    rax,rbx
    0x20cee87: add    rsp,0x58
    0x20cee8b: pop    rbx
    0x20cee8c: pop    rbp
    0x20cee8d: ret
    0x20cee8e: jmp    20ceea7
    0x20cee90: mov    rbx,rax
    0x20cee93: lea    rdi,[rsp+0x10]
    0x20cee98: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20cee9d: mov    rdi,rbx
    0x20ceea0: call   1f76d40 <_Unwind_Resume@plt>
    0x20ceea5: jmp    20ceea7
    0x20ceea7: mov    rbx,rax
    0x20ceeaa: lea    rdi,[rsp+0x38]
    0x20ceeaf: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20ceeb4: mov    rdi,rbx
    0x20ceeb7: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x20cedd0";
}
// XP2 pending 0x20ceec0
bool GameCore::AI::AdjustUnitMaintenanceDiscount::Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const {
    /* XP2 assembly
    0x20ceec0: push   rbp
    0x20ceec1: push   r15
    0x20ceec3: push   r14
    0x20ceec5: push   r13
    0x20ceec7: push   r12
    0x20ceec9: push   rbx
    0x20ceeca: sub    rsp,0x58
    0x20ceece: mov    rbp,rdx
    0x20ceed1: mov    rbx,rsi
    0x20ceed4: test   rbp,rbp
    0x20ceed7: je     20cf0cb
    0x20ceedd: mov    al,0x1
    0x20ceedf: cmp    QWORD PTR [rbx+0x80],0x0
    0x20ceee7: je     20cf0cd
    0x20ceeed: call   1e12df0 <GameCore::Definitions::GetUnitDefinitions()@plt>
    0x20ceef2: mov    r12,rax
    0x20ceef5: mov    rdi,rsp
    0x20ceef8: xor    esi,esi
    0x20ceefa: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20ceeff: mov    QWORD PTR [rsp+0x18],rbx
    0x20cef04: mov    rdi,QWORD PTR [rbx+0x80]
    0x20cef0b: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x20cef10: mov    rdi,rax
    0x20cef13: call   1f34760 <GameCore::Player::Units::GetList() const@plt>
    0x20cef18: mov    rbx,rax
    0x20cef1b: mov    rdi,rbx
    0x20cef1e: call   1f69a40 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::begin() const@plt>
    0x20cef23: mov    QWORD PTR [rsp+0x8],rax
    0x20cef28: mov    rdi,rbx
    0x20cef2b: call   1f7ddd0 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::end() const@plt>
    0x20cef30: mov    QWORD PTR [rsp+0x10],rax
    0x20cef35: lea    rdi,[rsp+0x8]
    0x20cef3a: lea    rsi,[rsp+0x10]
    0x20cef3f: call   1f5b630 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x20cef44: test   al,al
    0x20cef46: je     20cefec
    0x20cef4c: lea    rbx,[rsp+0x8]
    0x20cef51: lea    r13,[rsp+0x50]
    0x20cef56: cs nop WORD PTR [rax+rax*1+0x0]
    0x20cef60: mov    rdi,rbx
    0x20cef63: call   1ee3800 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::const_iterator::operator*() const@plt>
    0x20cef68: mov    r14,rax
    0x20cef6b: mov    r15d,DWORD PTR [rbp+0x8]
    0x20cef6f: mov    rdi,r14
    0x20cef72: call   1e0fc50 <GameCore::Unit::IInstance::GetType() const@plt>
    0x20cef77: mov    rdi,r12
    0x20cef7a: mov    esi,eax
    0x20cef7c: call   1f905f0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::At(unsigned int) const@plt>
    0x20cef81: mov    rdi,rax
    0x20cef84: call   1f56ce0 <GameCore::Definition::Unit::GetMaintenance() const@plt>
    0x20cef89: cmp    r15d,eax
    0x20cef8c: jge    20cefa0
    0x20cef8e: mov    esi,DWORD PTR [rbp+0x8]
    0x20cef91: jmp    20cefbc
    0x20cef93: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x20cefa0: mov    rdi,r14
    0x20cefa3: call   1e0fc50 <GameCore::Unit::IInstance::GetType() const@plt>
    0x20cefa8: mov    rdi,r12
    0x20cefab: mov    esi,eax
    0x20cefad: call   1f905f0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::At(unsigned int) const@plt>
    0x20cefb2: mov    rdi,rax
    0x20cefb5: call   1f56ce0 <GameCore::Definition::Unit::GetMaintenance() const@plt>
    0x20cefba: mov    esi,eax
    0x20cefbc: mov    rdi,r13
    0x20cefbf: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20cefc4: mov    rdi,rsp
    0x20cefc7: mov    rsi,r13
    0x20cefca: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x20cefcf: mov    rdi,rbx
    0x20cefd2: call   1f4f740 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::const_iterator::operator++()@plt>
    0x20cefd7: mov    rdi,rbx
    0x20cefda: lea    rsi,[rsp+0x10]
    0x20cefdf: call   1f5b630 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x20cefe4: test   al,al
    0x20cefe6: jne    20cef60
    0x20cefec: lea    rbp,[rsp+0x48]
    0x20ceff1: mov    r14,rsp
    0x20ceff4: mov    rdi,rbp
    0x20ceff7: mov    rsi,r14
    0x20ceffa: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x20cefff: mov    rax,QWORD PTR [rip+0x1a3d9fa]        # 3b0ca00 <GameCore::YIELD_GOLD-0xfaefc>
    0x20cf006: mov    edx,DWORD PTR [rax]
    0x20cf008: lea    rbx,[rsp+0x8]
    0x20cf00d: xor    ecx,ecx
    0x20cf00f: mov    rdi,rbx
    0x20cf012: mov    rsi,rbp
    0x20cf015: call   1e09920 <GameCore::AI::ValueManager::NormalizeYields(FixedPointT<8u>, GameCore::YieldTypes, GameCore::Player::Instance const*)@plt>
    0x20cf01a: mov    rdi,r14
    0x20cf01d: mov    rsi,rbx
    0x20cf020: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x20cf025: lea    r12,[rsp+0x40]
    0x20cf02a: mov    rdi,r12
    0x20cf02d: mov    rsi,r14
    0x20cf030: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x20cf035: mov    rbx,QWORD PTR [rsp+0x18]
    0x20cf03a: movss  xmm0,DWORD PTR [rbx+0xbc]
    0x20cf042: lea    rbp,[rsp+0x38]
    0x20cf047: mov    rdi,rbp
    0x20cf04a: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x20cf04f: mov    ecx,DWORD PTR [rbx+0xb8]
    0x20cf055: lea    r15,[rsp+0x30]
    0x20cf05a: mov    rdi,r15
    0x20cf05d: mov    rsi,r12
    0x20cf060: mov    rdx,rbp
    0x20cf063: call   1f41710 <GameCore::AI::ValueManager::DiscountIncomeStream(FixedPointT<8u>, FixedPointT<8u>, int)@plt>
    0x20cf068: lea    r12,[rsp+0x28]
    0x20cf06d: mov    rdi,r12
    0x20cf070: mov    rsi,r14
    0x20cf073: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x20cf078: movss  xmm0,DWORD PTR [rbx+0xbc]
    0x20cf080: lea    rbp,[rsp+0x20]
    0x20cf085: mov    rdi,rbp
    0x20cf088: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x20cf08d: mov    ecx,DWORD PTR [rbx+0xb4]
    0x20cf093: lea    r14,[rsp+0x10]
    0x20cf098: mov    rdi,r14
    0x20cf09b: mov    rsi,r12
    0x20cf09e: mov    rdx,rbp
    0x20cf0a1: call   1f41710 <GameCore::AI::ValueManager::DiscountIncomeStream(FixedPointT<8u>, FixedPointT<8u>, int)@plt>
    0x20cf0a6: lea    rbp,[rsp+0x8]
    0x20cf0ab: mov    rdi,rbp
    0x20cf0ae: mov    rsi,r15
    0x20cf0b1: mov    rdx,r14
    0x20cf0b4: call   1f0ac40 <FixedPointT<8u>::operator-(FixedPointT<8u> const&) const@plt>
    0x20cf0b9: mov    rdi,rbp
    0x20cf0bc: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x20cf0c1: add    DWORD PTR [rbx+0xc0],eax
    0x20cf0c7: mov    al,0x1
    0x20cf0c9: jmp    20cf0cd
    0x20cf0cb: xor    eax,eax
    0x20cf0cd: add    rsp,0x58
    0x20cf0d1: pop    rbx
    0x20cf0d2: pop    r12
    0x20cf0d4: pop    r13
    0x20cf0d6: pop    r14
    0x20cf0d8: pop    r15
    0x20cf0da: pop    rbp
    0x20cf0db: ret
    */
    throw "TODO: reconstruct 0x20ceec0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::AdjustUnitMaintenanceDiscount::MaintenanceData
// XP2 pending 0x20df1e0
GameCore::AI::AdjustUnitMaintenanceDiscount::MaintenanceData::MaintenanceData() {
    /* XP2 assembly
    0x20df1e0: push   rbx
    0x20df1e1: mov    rbx,rdi
    0x20df1e4: call   1e100b0 <GameCore::AI::GameEffectAnalysis::AnalysisData::AnalysisData()@plt>
    0x20df1e9: mov    rax,QWORD PTR [rip+0x1a38560]        # 3b17750 <vtable for GameCore::AI::AdjustUnitMaintenanceDiscount::MaintenanceData+0x104c88>
    0x20df1f0: add    rax,0x10
    0x20df1f4: mov    QWORD PTR [rbx],rax
    0x20df1f7: pop    rbx
    0x20df1f8: ret
    */
    throw "TODO: reconstruct 0x20df1e0";
}
// XP2 pending 0x20e1ae0
GameCore::AI::AdjustUnitMaintenanceDiscount::MaintenanceData::~MaintenanceData() {
    /* XP2 assembly
    0x20e1ae0: push   rbx
    0x20e1ae1: mov    rbx,rdi
    0x20e1ae4: call   1e40870 <GameCore::AI::GameEffectAnalysis::AnalysisData::~AnalysisData()@plt>
    0x20e1ae9: mov    rdi,rbx
    0x20e1aec: pop    rbx
    0x20e1aed: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x20e1ae0";
}
#endif // XP2 scaffold
