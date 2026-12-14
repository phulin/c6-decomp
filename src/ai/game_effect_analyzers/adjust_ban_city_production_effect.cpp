
#if 0 // XP2 scaffold
// GameCore::AI::AdjustBanCityProductionEffect
// XP2 pending 0x20c3700
GameCore::AI::GameEffectAnalysis::AnalysisData * GameCore::AI::AdjustBanCityProductionEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    /* XP2 assembly
    0x20c3700: push   rbx
    0x20c3701: sub    rsp,0x70
    0x20c3705: xorps  xmm0,xmm0
    0x20c3708: movaps XMMWORD PTR [rsp],xmm0
    0x20c370c: lea    rdi,[rsp+0x10]
    0x20c3711: mov    rdx,rsp
    0x20c3714: call   1f46870 <GameEffects::ArgumentProcessor::ArgumentProcessor(std::__1::vector<GameEffects::ArgumentDefinition, GameEffects::Memory::Allocator<GameEffects::ArgumentDefinition> > const&, std::__1::shared_ptr<GameEffects::IModifierObject> const&)@plt>
    0x20c3719: mov    rdi,rsp
    0x20c371c: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20c3721: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x20c3726: lea    rdx,[rip+0xd476bb]        # 2e0ade8 <typeinfo name for GameCore::AI::GameCollectionAnalysis+0x48>
    0x20c372d: mov    edi,0x18
    0x20c3732: mov    ecx,0x840
    0x20c3737: mov    r8d,0x33
    0x20c373d: xor    r9d,r9d
    0x20c3740: mov    esi,eax
    0x20c3742: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x20c3747: mov    rbx,rax
    0x20c374a: mov    rdi,rbx
    0x20c374d: call   1f00cf0 <GameCore::AI::AdjustBanCityProductionEffect::ProductionData::ProductionData()@plt>
    0x20c3752: lea    rsi,[rip+0xe4b0cf]        # 2f0e828 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameGreatPeople, GameCore::Cache::Game::GreatPeople>+0x118>
    0x20c3759: lea    rdi,[rsp+0x60]
    0x20c375e: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x20c3763: call   1e7c250 <GameCore::Definitions::GetBuildingDefinitions()@plt>
    0x20c3768: mov    rsi,QWORD PTR [rsp+0x60]
    0x20c376d: mov    rdx,QWORD PTR [rsp+0x68]
    0x20c3772: lea    rdi,[rsp+0x10]
    0x20c3777: mov    r8d,0xffffffff
    0x20c377d: mov    rcx,rax
    0x20c3780: call   1e3c300 <unsigned int GameEffects::ArgumentProcessor::GetDefinitionIndex<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building> >(eastl::basic_string_view<char>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building> const&, unsigned int) const@plt>
    0x20c3785: mov    DWORD PTR [rbx+0x8],eax
    0x20c3788: lea    rsi,[rip+0xe6d3f9]        # 2f30b88 <Serialization::CurrentVersion+0x80>
    0x20c378f: lea    rdi,[rsp+0x50]
    0x20c3794: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x20c3799: call   1f23800 <GameCore::Definitions::GetDistrictDefinitions()@plt>
    0x20c379e: mov    rsi,QWORD PTR [rsp+0x50]
    0x20c37a3: mov    rdx,QWORD PTR [rsp+0x58]
    0x20c37a8: lea    rdi,[rsp+0x10]
    0x20c37ad: mov    r8d,0xffffffff
    0x20c37b3: mov    rcx,rax
    0x20c37b6: call   1f470e0 <unsigned int GameEffects::ArgumentProcessor::GetDefinitionIndex<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District> >(eastl::basic_string_view<char>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District> const&, unsigned int) const@plt>
    0x20c37bb: mov    DWORD PTR [rbx+0xc],eax
    0x20c37be: lea    rsi,[rip+0xd476bf]        # 2e0ae84 <typeinfo name for GameCore::AI::GameCollectionAnalysis+0xe4>
    0x20c37c5: lea    rdi,[rsp+0x40]
    0x20c37ca: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x20c37cf: call   1fa6760 <GameCore::Definitions::GetProjectDefinitions()@plt>
    0x20c37d4: mov    rsi,QWORD PTR [rsp+0x40]
    0x20c37d9: mov    rdx,QWORD PTR [rsp+0x48]
    0x20c37de: lea    rdi,[rsp+0x10]
    0x20c37e3: mov    r8d,0xffffffff
    0x20c37e9: mov    rcx,rax
    0x20c37ec: call   1ead5d0 <unsigned int GameEffects::ArgumentProcessor::GetDefinitionIndex<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project> >(eastl::basic_string_view<char>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project> const&, unsigned int) const@plt>
    0x20c37f1: mov    DWORD PTR [rbx+0x10],eax
    0x20c37f4: lea    rsi,[rip+0xd47695]        # 2e0ae90 <typeinfo name for GameCore::AI::GameCollectionAnalysis+0xf0>
    0x20c37fb: lea    rdi,[rsp+0x30]
    0x20c3800: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x20c3805: mov    rsi,QWORD PTR [rsp+0x30]
    0x20c380a: mov    rdx,QWORD PTR [rsp+0x38]
    0x20c380f: lea    rdi,[rsp+0x10]
    0x20c3814: xor    ecx,ecx
    0x20c3816: call   1f73f40 <GameEffects::ArgumentProcessor::GetBooleanValue(eastl::basic_string_view<char>, bool) const@plt>
    0x20c381b: mov    BYTE PTR [rbx+0x14],al
    0x20c381e: lea    rdi,[rsp+0x10]
    0x20c3823: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20c3828: mov    rax,rbx
    0x20c382b: add    rsp,0x70
    0x20c382f: pop    rbx
    0x20c3830: ret
    0x20c3831: mov    rbx,rax
    0x20c3834: mov    rdi,rsp
    0x20c3837: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20c383c: mov    rdi,rbx
    0x20c383f: call   1f76d40 <_Unwind_Resume@plt>
    0x20c3844: mov    rbx,rax
    0x20c3847: lea    rdi,[rsp+0x10]
    0x20c384c: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20c3851: mov    rdi,rbx
    0x20c3854: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x20c3700";
}
// XP2 pending 0x20c3860
bool GameCore::AI::AdjustBanCityProductionEffect::Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const {
    /* XP2 assembly
    0x20c3860: push   rbp
    0x20c3861: push   r15
    0x20c3863: push   r14
    0x20c3865: push   r13
    0x20c3867: push   r12
    0x20c3869: push   rbx
    0x20c386a: sub    rsp,0x38
    0x20c386e: mov    r15,rdx
    0x20c3871: mov    rbx,rsi
    0x20c3874: xor    ebp,ebp
    0x20c3876: test   r15,r15
    0x20c3879: je     20c3ac7
    0x20c387f: mov    rdi,QWORD PTR [rbx+0x80]
    0x20c3886: test   rdi,rdi
    0x20c3889: je     20c3abe
    0x20c388f: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x20c3894: cmp    eax,DWORD PTR [rbx+0x40]
    0x20c3897: jne    20c3abe
    0x20c389d: mov    rdi,QWORD PTR [rbx+0x80]
    0x20c38a4: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x20c38a9: mov    r14,rax
    0x20c38ac: mov    rdi,r14
    0x20c38af: call   1f00c70 <GameCore::Player::Cities::begin() const@plt>
    0x20c38b4: mov    QWORD PTR [rsp+0x10],rax
    0x20c38b9: mov    rdi,r14
    0x20c38bc: call   1f27f60 <GameCore::Player::Cities::end() const@plt>
    0x20c38c1: mov    QWORD PTR [rsp+0x8],rax
    0x20c38c6: lea    rdi,[rsp+0x10]
    0x20c38cb: lea    rsi,[rsp+0x8]
    0x20c38d0: call   1e9e500 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x20c38d5: test   al,al
    0x20c38d7: je     20c3abe
    0x20c38dd: mov    QWORD PTR [rsp+0x18],rbx
    0x20c38e2: xor    r14d,r14d
    0x20c38e5: lea    r13,[rsp+0x10]
    0x20c38ea: nop    WORD PTR [rax+rax*1+0x0]
    0x20c38f0: mov    rdi,r13
    0x20c38f3: call   1e8c370 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator*() const@plt>
    0x20c38f8: mov    r12,rax
    0x20c38fb: cmp    DWORD PTR [r15+0x8],0xffffffff
    0x20c3900: je     20c391e
    0x20c3902: mov    rdi,r12
    0x20c3905: call   1f64d60 <GameCore::City::Instance::GetBuildings() const@plt>
    0x20c390a: mov    esi,DWORD PTR [r15+0x8]
    0x20c390e: mov    rdi,rax
    0x20c3911: call   1fb8bc0 <GameCore::City::Buildings::HasBuilding(GameCore::BuildingTypes) const@plt>
    0x20c3916: test   al,al
    0x20c3918: je     20c3930
    0x20c391a: add    r14d,0x1
    0x20c391e: cmp    DWORD PTR [r15+0x10],0xffffffff
    0x20c3923: jne    20c393b
    0x20c3925: jmp    20c39a0
    0x20c3927: nop    WORD PTR [rax+rax*1+0x0]
    0x20c3930: add    r14d,0xffffffff
    0x20c3934: cmp    DWORD PTR [r15+0x10],0xffffffff
    0x20c3939: je     20c39a0
    0x20c393b: call   1fa6760 <GameCore::Definitions::GetProjectDefinitions()@plt>
    0x20c3940: mov    esi,DWORD PTR [r15+0x10]
    0x20c3944: mov    rdi,rax
    0x20c3947: call   1e35240 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project>::At(unsigned int) const@plt>
    0x20c394c: mov    rbp,rax
    0x20c394f: mov    rdi,rbp
    0x20c3952: call   1e542b0 <GameCore::Definition::Project::GetPrereqDistrictReference() const@plt>
    0x20c3957: test   rax,rax
    0x20c395a: je     20c39a0
    0x20c395c: mov    rdi,rbp
    0x20c395f: call   1e542b0 <GameCore::Definition::Project::GetPrereqDistrictReference() const@plt>
    0x20c3964: mov    rdi,rax
    0x20c3967: call   1f3df00 <GameCore::Definition::District::GetCollectionIndex() const@plt>
    0x20c396c: mov    ebp,eax
    0x20c396e: cmp    ebp,0xffffffff
    0x20c3971: je     20c39a0
    0x20c3973: mov    rdi,r12
    0x20c3976: call   1ed2630 <GameCore::City::Instance::GetDistricts() const@plt>
    0x20c397b: mov    edx,0x1
    0x20c3980: mov    ecx,0x1
    0x20c3985: mov    rdi,rax
    0x20c3988: mov    esi,ebp
    0x20c398a: call   1fb9640 <GameCore::City::Districts::HasDistrict(GameCore::DistrictTypes, bool, bool) const@plt>
    0x20c398f: test   al,al
    0x20c3991: je     20c3a70
    0x20c3997: add    r14d,0xffffffff
    0x20c399b: nop    DWORD PTR [rax+rax*1+0x0]
    0x20c39a0: cmp    DWORD PTR [r15+0xc],0xffffffff
    0x20c39a5: je     20c3a90
    0x20c39ab: movzx  ebx,BYTE PTR [r15+0x14]
    0x20c39b0: mov    rdi,r12
    0x20c39b3: call   1ed2630 <GameCore::City::Instance::GetDistricts() const@plt>
    0x20c39b8: mov    esi,DWORD PTR [r15+0xc]
    0x20c39bc: mov    edx,0x1
    0x20c39c1: mov    ecx,0x1
    0x20c39c6: mov    rdi,rax
    0x20c39c9: call   1fb9640 <GameCore::City::Districts::HasDistrict(GameCore::DistrictTypes, bool, bool) const@plt>
    0x20c39ce: cmp    bl,0x0
    0x20c39d1: je     20c3a60
    0x20c39d7: test   al,al
    0x20c39d9: je     20c3a6a
    0x20c39df: mov    rbx,r13
    0x20c39e2: mov    rdi,r12
    0x20c39e5: call   1ed2630 <GameCore::City::Instance::GetDistricts() const@plt>
    0x20c39ea: mov    esi,DWORD PTR [r15+0xc]
    0x20c39ee: mov    edx,0x1
    0x20c39f3: mov    rdi,rax
    0x20c39f6: call   1f3d9b0 <GameCore::City::Districts::GetDistrict(GameCore::DistrictTypes, bool) const@plt>
    0x20c39fb: mov    r13,rax
    0x20c39fe: lea    rdi,[rsp+0x20]
    0x20c3a03: call   1e32900 <Types::Vector<GameCore::BuildingTypes, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x20c3a08: mov    rdi,r12
    0x20c3a0b: call   1f64d60 <GameCore::City::Instance::GetBuildings() const@plt>
    0x20c3a10: mov    rbp,rax
    0x20c3a13: mov    rdi,r13
    0x20c3a16: call   1fa72e0 <GameCore::District::Instance::GetPlot() const@plt>
    0x20c3a1b: mov    rdi,rax
    0x20c3a1e: call   1fb8d18 <GameCore::Map::Plot::Instance::GetIndex() const@plt>
    0x20c3a23: mov    rdi,rbp
    0x20c3a26: mov    esi,eax
    0x20c3a28: lea    rdx,[rsp+0x20]
    0x20c3a2d: call   1ec94d0 <GameCore::City::Buildings::GetBuildingsAtLocation(int, Types::Vector<GameCore::BuildingTypes, Types::LinearAlloc::Default<1u, 0u> >&) const@plt>
    0x20c3a32: lea    rbp,[rsp+0x20]
    0x20c3a37: mov    rdi,rbp
    0x20c3a3a: call   1f6ec90 <Types::Vector<GameCore::BuildingTypes, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x20c3a3f: lea    r14d,[r14+rax*2]
    0x20c3a43: add    r14d,0xfffffffd
    0x20c3a47: mov    rdi,rbp
    0x20c3a4a: call   1fb9150 <Types::Vector<GameCore::BuildingTypes, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x20c3a4f: mov    r13,rbx
    0x20c3a52: jmp    20c3a90
    0x20c3a54: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x20c3a60: test   al,al
    0x20c3a62: je     20c3a81
    0x20c3a64: add    r14d,0x1
    0x20c3a68: jmp    20c3a90
    0x20c3a6a: add    r14d,0xfffffffd
    0x20c3a6e: jmp    20c3a90
    0x20c3a70: add    r14d,0x1
    0x20c3a74: cmp    DWORD PTR [r15+0xc],0xffffffff
    0x20c3a79: jne    20c39ab
    0x20c3a7f: jmp    20c3a90
    0x20c3a81: add    r14d,0xffffffff
    0x20c3a85: data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x20c3a90: mov    rdi,r13
    0x20c3a93: call   1f360a0 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator++()@plt>
    0x20c3a98: mov    rdi,r13
    0x20c3a9b: lea    rsi,[rsp+0x8]
    0x20c3aa0: call   1e9e500 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x20c3aa5: test   al,al
    0x20c3aa7: jne    20c38f0
    0x20c3aad: xor    eax,eax
    0x20c3aaf: test   r14d,r14d
    0x20c3ab2: cmovns eax,r14d
    0x20c3ab6: imul   ebp,eax,0x32
    0x20c3ab9: mov    rbx,QWORD PTR [rsp+0x18]
    0x20c3abe: mov    DWORD PTR [rbx+0xc0],ebp
    0x20c3ac4: mov    bpl,0x1
    0x20c3ac7: mov    eax,ebp
    0x20c3ac9: add    rsp,0x38
    0x20c3acd: pop    rbx
    0x20c3ace: pop    r12
    0x20c3ad0: pop    r13
    0x20c3ad2: pop    r14
    0x20c3ad4: pop    r15
    0x20c3ad6: pop    rbp
    0x20c3ad7: ret
    0x20c3ad8: mov    rbx,rax
    0x20c3adb: lea    rdi,[rsp+0x20]
    0x20c3ae0: call   1fb9150 <Types::Vector<GameCore::BuildingTypes, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x20c3ae5: mov    rdi,rbx
    0x20c3ae8: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x20c3860";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::AdjustBanCityProductionEffect::ProductionData
// XP2 pending 0x20de1e0
GameCore::AI::AdjustBanCityProductionEffect::ProductionData::ProductionData() {
    /* XP2 assembly
    0x20de1e0: push   rbx
    0x20de1e1: mov    rbx,rdi
    0x20de1e4: call   1e100b0 <GameCore::AI::GameEffectAnalysis::AnalysisData::AnalysisData()@plt>
    0x20de1e9: mov    rax,QWORD PTR [rip+0x1a419e8]        # 3b1fbd8 <vtable for GameCore::AI::AdjustBanCityProductionEffect::ProductionData+0x10e1d0>
    0x20de1f0: add    rax,0x10
    0x20de1f4: mov    QWORD PTR [rbx],rax
    0x20de1f7: pop    rbx
    0x20de1f8: ret
    */
    throw "TODO: reconstruct 0x20de1e0";
}
// XP2 pending 0x20e1270
GameCore::AI::AdjustBanCityProductionEffect::ProductionData::~ProductionData() {
    /* XP2 assembly
    0x20e1270: push   rbx
    0x20e1271: mov    rbx,rdi
    0x20e1274: call   1e40870 <GameCore::AI::GameEffectAnalysis::AnalysisData::~AnalysisData()@plt>
    0x20e1279: mov    rdi,rbx
    0x20e127c: pop    rbx
    0x20e127d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x20e1270";
}
#endif // XP2 scaffold
