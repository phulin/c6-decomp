
#if 0 // XP2 scaffold
// GameCore::AI::AdjustPolicyHousingEffect
// XP2 pending 0x20ca820
GameCore::AI::GameEffectAnalysis::AnalysisData * GameCore::AI::AdjustPolicyHousingEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    /* XP2 assembly
    0x20ca820: push   rbp
    0x20ca821: push   rbx
    0x20ca822: sub    rsp,0x58
    0x20ca826: xorps  xmm0,xmm0
    0x20ca829: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x20ca82e: lea    rdi,[rsp+0x38]
    0x20ca833: lea    rdx,[rsp+0x10]
    0x20ca838: call   1f46870 <GameEffects::ArgumentProcessor::ArgumentProcessor(std::__1::vector<GameEffects::ArgumentDefinition, GameEffects::Memory::Allocator<GameEffects::ArgumentDefinition> > const&, std::__1::shared_ptr<GameEffects::IModifierObject> const&)@plt>
    0x20ca83d: lea    rdi,[rsp+0x10]
    0x20ca842: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20ca847: lea    rsi,[rip+0xdce368]        # 2e98bb6 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3486>
    0x20ca84e: lea    rdi,[rsp+0x28]
    0x20ca853: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x20ca858: lea    rdi,[rsp+0x8]
    0x20ca85d: xor    esi,esi
    0x20ca85f: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20ca864: mov    rdx,QWORD PTR [rsp+0x28]
    0x20ca869: mov    rcx,QWORD PTR [rsp+0x30]
    0x20ca86e: lea    rdi,[rsp+0x10]
    0x20ca873: lea    rsi,[rsp+0x38]
    0x20ca878: lea    r8,[rsp+0x8]
    0x20ca87d: call   1ebcf80 <GameEffects::ArgumentProcessor::GetNumericValue(eastl::basic_string_view<char>, FixedPointT<8u> const&) const@plt>
    0x20ca882: lea    rdi,[rsp+0x10]
    0x20ca887: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x20ca88c: mov    ebp,eax
    0x20ca88e: test   ebp,ebp
    0x20ca890: je     20ca8c8
    0x20ca892: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x20ca897: lea    rdx,[rip+0xd4054a]        # 2e0ade8 <typeinfo name for GameCore::AI::GameCollectionAnalysis+0x48>
    0x20ca89e: mov    edi,0x10
    0x20ca8a3: mov    ecx,0xfb0
    0x20ca8a8: mov    r8d,0x33
    0x20ca8ae: xor    r9d,r9d
    0x20ca8b1: mov    esi,eax
    0x20ca8b3: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x20ca8b8: mov    rbx,rax
    0x20ca8bb: mov    rdi,rbx
    0x20ca8be: call   1f755a0 <GameCore::AI::AdjustPolicyHousingEffect::PolicyHousingData::PolicyHousingData()@plt>
    0x20ca8c3: mov    DWORD PTR [rbx+0x8],ebp
    0x20ca8c6: jmp    20ca8ca
    0x20ca8c8: xor    ebx,ebx
    0x20ca8ca: lea    rdi,[rsp+0x38]
    0x20ca8cf: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20ca8d4: mov    rax,rbx
    0x20ca8d7: add    rsp,0x58
    0x20ca8db: pop    rbx
    0x20ca8dc: pop    rbp
    0x20ca8dd: ret
    0x20ca8de: jmp    20ca8f7
    0x20ca8e0: mov    rbx,rax
    0x20ca8e3: lea    rdi,[rsp+0x10]
    0x20ca8e8: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20ca8ed: mov    rdi,rbx
    0x20ca8f0: call   1f76d40 <_Unwind_Resume@plt>
    0x20ca8f5: jmp    20ca8f7
    0x20ca8f7: mov    rbx,rax
    0x20ca8fa: lea    rdi,[rsp+0x38]
    0x20ca8ff: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20ca904: mov    rdi,rbx
    0x20ca907: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x20ca820";
}
// XP2 pending 0x20ca910
bool GameCore::AI::AdjustPolicyHousingEffect::Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const {
    /* XP2 assembly
    0x20ca910: push   r15
    0x20ca912: push   r14
    0x20ca914: push   r13
    0x20ca916: push   r12
    0x20ca918: push   rbx
    0x20ca919: sub    rsp,0x10
    0x20ca91d: mov    r14,rdx
    0x20ca920: mov    rbx,rsi
    0x20ca923: test   r14,r14
    0x20ca926: je     20ca9b2
    0x20ca92c: mov    rdi,QWORD PTR [rbx+0x70]
    0x20ca930: test   rdi,rdi
    0x20ca933: je     20ca9b2
    0x20ca935: call   1fb6920 <GameCore::City::Instance::GetCityBuildAI() const@plt>
    0x20ca93a: mov    r15,rax
    0x20ca93d: mov    rdi,QWORD PTR [rbx+0x70]
    0x20ca941: call   1e792a0 <GameCore::City::Instance::GetGrowth() const@plt>
    0x20ca946: mov    r12,rax
    0x20ca949: movss  xmm0,DWORD PTR [rbx+0xbc]
    0x20ca951: mov    r13,rsp
    0x20ca954: mov    rdi,r13
    0x20ca957: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x20ca95c: mov    rdi,QWORD PTR [rbx+0x70]
    0x20ca960: call   1fb9540 <GameCore::City::Instance::GetPopulation() const@plt>
    0x20ca965: xor    r9d,r9d
    0x20ca968: cmp    DWORD PTR [r14+0x8],0x0
    0x20ca96d: setg   r9b
    0x20ca971: mov    r10d,DWORD PTR [rbx+0xb4]
    0x20ca978: mov    r11d,DWORD PTR [rbx+0xb8]
    0x20ca97f: lea    r14,[rsp+0x8]
    0x20ca984: mov    rdi,r14
    0x20ca987: mov    rsi,r15
    0x20ca98a: mov    rdx,r12
    0x20ca98d: mov    rcx,r13
    0x20ca990: mov    r8d,eax
    0x20ca993: push   r11
    0x20ca995: push   r10
    0x20ca997: call   1e52460 <GameCore::AI::ValueManager::HousingModifierValue(GameCore::AI::CityBuild const&, GameCore::City::Growth const&, FixedPointT<8u>, int, int, int, int)@plt>
    0x20ca99c: add    rsp,0x10
    0x20ca9a0: mov    rdi,r14
    0x20ca9a3: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x20ca9a8: add    DWORD PTR [rbx+0xc0],eax
    0x20ca9ae: mov    al,0x1
    0x20ca9b0: jmp    20ca9b4
    0x20ca9b2: xor    eax,eax
    0x20ca9b4: add    rsp,0x10
    0x20ca9b8: pop    rbx
    0x20ca9b9: pop    r12
    0x20ca9bb: pop    r13
    0x20ca9bd: pop    r14
    0x20ca9bf: pop    r15
    0x20ca9c1: ret
    */
    throw "TODO: reconstruct 0x20ca910";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::AdjustPolicyHousingEffect::PolicyHousingData
// XP2 pending 0x20debc0
GameCore::AI::AdjustPolicyHousingEffect::PolicyHousingData::PolicyHousingData() {
    /* XP2 assembly
    0x20debc0: push   rbx
    0x20debc1: mov    rbx,rdi
    0x20debc4: call   1e100b0 <GameCore::AI::GameEffectAnalysis::AnalysisData::AnalysisData()@plt>
    0x20debc9: mov    rax,QWORD PTR [rip+0x1a40fd0]        # 3b1fba0 <vtable for GameCore::AI::AdjustPolicyHousingEffect::PolicyHousingData+0x10d758>
    0x20debd0: add    rax,0x10
    0x20debd4: mov    QWORD PTR [rbx],rax
    0x20debd7: pop    rbx
    0x20debd8: ret
    */
    throw "TODO: reconstruct 0x20debc0";
}
// XP2 pending 0x20e1790
GameCore::AI::AdjustPolicyHousingEffect::PolicyHousingData::~PolicyHousingData() {
    /* XP2 assembly
    0x20e1790: push   rbx
    0x20e1791: mov    rbx,rdi
    0x20e1794: call   1e40870 <GameCore::AI::GameEffectAnalysis::AnalysisData::~AnalysisData()@plt>
    0x20e1799: mov    rdi,rbx
    0x20e179c: pop    rbx
    0x20e179d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x20e1790";
}
#endif // XP2 scaffold
