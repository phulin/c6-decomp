
#if 0 // XP2 scaffold
// GameCore::Map::Resource::Manager
// XP2 pending 0x2bcb9e0
bool GameCore::Map::Resource::Manager::IsResourceVisible(GameCore::PlayerTypes ePlayer, GameCore::ResourceTypes eResource) {
    /* XP2 assembly
    0x2bcb9e0: push   rbx
    0x2bcb9e1: mov    ebx,esi
    0x2bcb9e3: cmp    edi,0xffffffff
    0x2bcb9e6: je     2bcb9f8
    0x2bcb9e8: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x2bcb9ed: mov    rdi,rax
    0x2bcb9f0: mov    esi,ebx
    0x2bcb9f2: pop    rbx
    0x2bcb9f3: jmp    1e51950 <GameCore::Map::Resource::Manager::IsResourceVisible(GameCore::Player::Instance const&, GameCore::ResourceTypes)@plt>
    0x2bcb9f8: cmp    ebx,0xffffffff
    0x2bcb9fb: setne  al
    0x2bcb9fe: pop    rbx
    0x2bcb9ff: ret
    */
    throw "TODO: reconstruct 0x2bcb9e0";
}
// XP2 pending 0x2bcba00
bool GameCore::Map::Resource::Manager::IsResourceVisible(const GameCore::Player::Instance & kPlayer, GameCore::ResourceTypes eResource) {
    /* XP2 assembly
    0x2bcba00: push   rbx
    0x2bcba01: mov    ebx,esi
    0x2bcba03: call   1f32e70 <GameCore::Player::Instance::GetResources() const@plt>
    0x2bcba08: mov    rdi,rax
    0x2bcba0b: mov    esi,ebx
    0x2bcba0d: pop    rbx
    0x2bcba0e: jmp    1e305a0 <GameCore::Player::Resources::IsResourceVisible(GameCore::ResourceTypes) const@plt>
    */
    throw "TODO: reconstruct 0x2bcba00";
}
// XP2 pending 0x2bcbed0
bool GameCore::Map::Resource::Manager::MoveHiddenResource(GameCore::Map::Plot::Instance * pkPlot) {
    /* XP2 assembly
    0x2bcbed0: push   rbp
    0x2bcbed1: push   r15
    0x2bcbed3: push   r14
    0x2bcbed5: push   r13
    0x2bcbed7: push   r12
    0x2bcbed9: push   rbx
    0x2bcbeda: sub    rsp,0x28
    0x2bcbede: mov    rbx,rdi
    0x2bcbee1: call   1ec1860 <GameCore::Context::Globals::EditMap()@plt>
    0x2bcbee6: mov    rdi,rax
    0x2bcbee9: call   1e90910 <GameCore::Map::Instance::GetResourceBuilder()@plt>
    0x2bcbeee: mov    r14,rax
    0x2bcbef1: xorps  xmm0,xmm0
    0x2bcbef4: movaps XMMWORD PTR [rsp],xmm0
    0x2bcbef8: mov    QWORD PTR [rsp+0x10],0x0
    0x2bcbf01: xor    ebp,ebp
    0x2bcbf03: lea    r15,[rsp+0x20]
    0x2bcbf08: jmp    2bcbf13
    0x2bcbf0a: nop    WORD PTR [rax+rax*1+0x0]
    0x2bcbf10: add    ebp,0x1
    0x2bcbf13: call   1f67cc0 <GameCore::City::CityHexspace::GetNumPlots()@plt>
    0x2bcbf18: cmp    ebp,eax
    0x2bcbf1a: jae    2bcbf8e
    0x2bcbf1c: test   ebp,ebp
    0x2bcbf1e: je     2bcbf10
    0x2bcbf20: mov    rdi,r15
    0x2bcbf23: mov    rsi,rbx
    0x2bcbf26: call   1e28000 <GameCore::Map::Plot::Instance::GetLocation() const@plt>
    0x2bcbf2b: mov    rdi,r15
    0x2bcbf2e: mov    esi,ebp
    0x2bcbf30: call   1e97df0 <GameCore::City::CityHexspace::GetPlotFromCenterLocation(GameCore::PlotCoord, int)@plt>
    0x2bcbf35: mov    r12,rax
    0x2bcbf38: test   r12,r12
    0x2bcbf3b: je     2bcbf10
    0x2bcbf3d: mov    rdi,rbx
    0x2bcbf40: mov    rsi,r12
    0x2bcbf43: mov    edx,ebp
    0x2bcbf45: call   1f2cd20 <GameCore::Map::Resource::Manager::ScorePlotForResourceMove(GameCore::Map::Plot::Instance*, GameCore::Map::Plot::Instance const*, unsigned int)@plt>
    0x2bcbf4a: mov    r13d,eax
    0x2bcbf4d: test   r13d,r13d
    0x2bcbf50: jle    2bcbf10
    0x2bcbf52: mov    rdi,r12
    0x2bcbf55: call   1fb8d18 <GameCore::Map::Plot::Instance::GetIndex() const@plt>
    0x2bcbf5a: mov    DWORD PTR [rsp+0x18],eax
    0x2bcbf5e: mov    DWORD PTR [rsp+0x1c],r13d
    0x2bcbf63: mov    rax,QWORD PTR [rsp+0x8]
    0x2bcbf68: cmp    rax,QWORD PTR [rsp+0x10]
    0x2bcbf6d: je     2bcbf7f
    0x2bcbf6f: mov    rcx,QWORD PTR [rsp+0x18]
    0x2bcbf74: mov    QWORD PTR [rax],rcx
    0x2bcbf77: add    QWORD PTR [rsp+0x8],0x8
    0x2bcbf7d: jmp    2bcbf10
    0x2bcbf7f: mov    rdi,rsp
    0x2bcbf82: lea    rsi,[rsp+0x18]
    0x2bcbf87: call   2bcc900 <void std::__1::vector<GameCore::Map::Resource::Manager::MoveHiddenResource(GameCore::Map::Plot::Instance*)::PotentialLocation, std::__1::allocator<GameCore::Map::Resource::Manager::MoveHiddenResource(GameCore::Map::Plot::Instance*)::PotentialLocation> >::__push_back_slow_path<GameCore::Map::Resource::Manager::MoveHiddenResource(GameCore::Map::Plot::Instance*)::PotentialLocation const&>(GameCore::Map::Resource::Manager::MoveHiddenResource(GameCore::Map::Plot::Instance*)::PotentialLocation const&)>
    0x2bcbf8c: jmp    2bcbf10
    0x2bcbf8e: mov    rax,QWORD PTR [rsp+0x8]
    0x2bcbf93: cmp    rax,QWORD PTR [rsp]
    0x2bcbf97: jne    2bcbfaf
    0x2bcbf99: xor    ebp,ebp
    0x2bcbf9b: mov    edx,0xffffffff
    0x2bcbfa0: xor    ecx,ecx
    0x2bcbfa2: mov    rdi,r14
    0x2bcbfa5: mov    rsi,rbx
    0x2bcbfa8: call   1f20a10 <GameCore::Map::Resource::Builder::SetResourceType(GameCore::Map::Plot::Instance*, GameCore::ResourceTypes, int)@plt>
    0x2bcbfad: jmp    2bcc00a
    0x2bcbfaf: mov    rdi,QWORD PTR [rsp]
    0x2bcbfb3: mov    rsi,QWORD PTR [rsp+0x8]
    0x2bcbfb8: call   2bcc140 <void ASL::StdLib::Sort::sort<std::__1::__wrap_iter<GameCore::Map::Resource::Manager::MoveHiddenResource(GameCore::Map::Plot::Instance*)::PotentialLocation*>, GameCore::Map::Resource::Manager::MoveHiddenResource(GameCore::Map::Plot::Instance*)::$_0>(std::__1::__wrap_iter<GameCore::Map::Resource::Manager::MoveHiddenResource(GameCore::Map::Plot::Instance*)::PotentialLocation*>, std::__1::__wrap_iter<GameCore::Map::Resource::Manager::MoveHiddenResource(GameCore::Map::Plot::Instance*)::PotentialLocation*>, GameCore::Map::Resource::Manager::MoveHiddenResource(GameCore::Map::Plot::Instance*)::$_0)>
    0x2bcbfbd: call   1ec1860 <GameCore::Context::Globals::EditMap()@plt>
    0x2bcbfc2: mov    rcx,QWORD PTR [rax]
    0x2bcbfc5: mov    rdx,QWORD PTR [rsp]
    0x2bcbfc9: mov    esi,DWORD PTR [rdx]
    0x2bcbfcb: mov    rdi,rax
    0x2bcbfce: call   QWORD PTR [rcx+0x40]
    0x2bcbfd1: mov    r15,rax
    0x2bcbfd4: mov    rdi,rbx
    0x2bcbfd7: call   1e21ae0 <GameCore::Map::Plot::Instance::GetResourceType() const@plt>
    0x2bcbfdc: mov    ebp,eax
    0x2bcbfde: mov    rdi,rbx
    0x2bcbfe1: call   1fb90e0 <GameCore::Map::Plot::Instance::GetResourceCount() const@plt>
    0x2bcbfe6: mov    rdi,r14
    0x2bcbfe9: mov    rsi,r15
    0x2bcbfec: mov    edx,ebp
    0x2bcbfee: mov    ecx,eax
    0x2bcbff0: call   1f20a10 <GameCore::Map::Resource::Builder::SetResourceType(GameCore::Map::Plot::Instance*, GameCore::ResourceTypes, int)@plt>
    0x2bcbff5: mov    bpl,0x1
    0x2bcbff8: mov    edx,0xffffffff
    0x2bcbffd: xor    ecx,ecx
    0x2bcbfff: mov    rdi,r14
    0x2bcc002: mov    rsi,rbx
    0x2bcc005: call   1f20a10 <GameCore::Map::Resource::Builder::SetResourceType(GameCore::Map::Plot::Instance*, GameCore::ResourceTypes, int)@plt>
    0x2bcc00a: mov    rdi,rsp
    0x2bcc00d: call   2bcc150 <std::__1::__vector_base<GameCore::Map::Resource::Manager::MoveHiddenResource(GameCore::Map::Plot::Instance*)::PotentialLocation, std::__1::allocator<GameCore::Map::Resource::Manager::MoveHiddenResource(GameCore::Map::Plot::Instance*)::PotentialLocation> >::~__vector_base()>
    0x2bcc012: mov    eax,ebp
    0x2bcc014: add    rsp,0x28
    0x2bcc018: pop    rbx
    0x2bcc019: pop    r12
    0x2bcc01b: pop    r13
    0x2bcc01d: pop    r14
    0x2bcc01f: pop    r15
    0x2bcc021: pop    rbp
    0x2bcc022: ret
    0x2bcc023: jmp    2bcc02d
    0x2bcc025: jmp    2bcc02d
    0x2bcc027: jmp    2bcc02d
    0x2bcc029: jmp    2bcc02d
    0x2bcc02b: jmp    2bcc02d
    0x2bcc02d: mov    rbx,rax
    0x2bcc030: mov    rdi,rsp
    0x2bcc033: call   2bcc150 <std::__1::__vector_base<GameCore::Map::Resource::Manager::MoveHiddenResource(GameCore::Map::Plot::Instance*)::PotentialLocation, std::__1::allocator<GameCore::Map::Resource::Manager::MoveHiddenResource(GameCore::Map::Plot::Instance*)::PotentialLocation> >::~__vector_base()>
    0x2bcc038: mov    rdi,rbx
    0x2bcc03b: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2bcbed0";
}
// XP2 pending 0x2bcc040
int GameCore::Map::Resource::Manager::ScorePlotForResourceMove(GameCore::Map::Plot::Instance * pkOriginPlot, const GameCore::Map::Plot::Instance * pkTargetPlot, uint uiIndex) {
    /* XP2 assembly
    0x2bcc040: push   rbp
    0x2bcc041: push   r15
    0x2bcc043: push   r14
    0x2bcc045: push   r13
    0x2bcc047: push   r12
    0x2bcc049: push   rbx
    0x2bcc04a: sub    rsp,0x18
    0x2bcc04e: mov    r14d,edx
    0x2bcc051: mov    r15,rsi
    0x2bcc054: mov    r12,rdi
    0x2bcc057: call   1ec1860 <GameCore::Context::Globals::EditMap()@plt>
    0x2bcc05c: mov    rdi,rax
    0x2bcc05f: call   1e90910 <GameCore::Map::Instance::GetResourceBuilder()@plt>
    0x2bcc064: mov    rbp,rax
    0x2bcc067: mov    rdi,r12
    0x2bcc06a: call   1e21ae0 <GameCore::Map::Plot::Instance::GetResourceType() const@plt>
    0x2bcc06f: xor    ebx,ebx
    0x2bcc071: xor    ecx,ecx
    0x2bcc073: mov    rdi,rbp
    0x2bcc076: mov    rsi,r15
    0x2bcc079: mov    edx,eax
    0x2bcc07b: call   1f87900 <GameCore::Map::Resource::Builder::CanHaveResource(GameCore::Map::Plot::Instance const*, GameCore::ResourceTypes, bool) const@plt>
    0x2bcc080: test   al,al
    0x2bcc082: je     2bcc125
    0x2bcc088: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x2bcc08d: mov    rbx,rax
    0x2bcc090: lea    r13,[rsp+0x10]
    0x2bcc095: mov    rdi,r13
    0x2bcc098: mov    rsi,r12
    0x2bcc09b: call   1e28000 <GameCore::Map::Plot::Instance::GetLocation() const@plt>
    0x2bcc0a0: lea    rbp,[rsp+0x8]
    0x2bcc0a5: mov    rdi,rbp
    0x2bcc0a8: mov    rsi,r15
    0x2bcc0ab: call   1e28000 <GameCore::Map::Plot::Instance::GetLocation() const@plt>
    0x2bcc0b0: mov    rdi,rbx
    0x2bcc0b3: mov    rsi,r13
    0x2bcc0b6: mov    rdx,rbp
    0x2bcc0b9: call   1efc160 <GameCore::Map::IInstance::GetPlotDistance(GameCore::PlotCoord const&, GameCore::PlotCoord const&) const@plt>
    0x2bcc0be: mov    ecx,0x3
    0x2bcc0c3: sub    ecx,eax
    0x2bcc0c5: imul   ebp,ecx,0x190
    0x2bcc0cb: mov    rdi,r12
    0x2bcc0ce: call   1f21ed0 <GameCore::Map::Plot::Instance::GetTerrainType() const@plt>
    0x2bcc0d3: mov    r13d,eax
    0x2bcc0d6: mov    rdi,r15
    0x2bcc0d9: call   1f21ed0 <GameCore::Map::Plot::Instance::GetTerrainType() const@plt>
    0x2bcc0de: lea    ebx,[rbp+0xc8]
    0x2bcc0e4: cmp    r13d,eax
    0x2bcc0e7: cmovne ebx,ebp
    0x2bcc0ea: mov    rdi,r12
    0x2bcc0ed: call   1f76400 <GameCore::Map::Plot::Instance::GetFeatureType() const@plt>
    0x2bcc0f2: mov    r13d,eax
    0x2bcc0f5: mov    rdi,r15
    0x2bcc0f8: call   1f76400 <GameCore::Map::Plot::Instance::GetFeatureType() const@plt>
    0x2bcc0fd: lea    ebp,[rbx+0x64]
    0x2bcc100: cmp    r13d,eax
    0x2bcc103: cmovne ebp,ebx
    0x2bcc106: mov    rdi,r12
    0x2bcc109: call   1fb9548 <GameCore::Map::Plot::Instance::GetOwner() const@plt>
    0x2bcc10e: mov    r12d,eax
    0x2bcc111: mov    rdi,r15
    0x2bcc114: call   1fb9548 <GameCore::Map::Plot::Instance::GetOwner() const@plt>
    0x2bcc119: lea    ebx,[rbp+0x32]
    0x2bcc11c: cmp    r12d,eax
    0x2bcc11f: cmovne ebx,ebp
    0x2bcc122: add    ebx,r14d
    0x2bcc125: mov    eax,ebx
    0x2bcc127: add    rsp,0x18
    0x2bcc12b: pop    rbx
    0x2bcc12c: pop    r12
    0x2bcc12e: pop    r13
    0x2bcc130: pop    r14
    0x2bcc132: pop    r15
    0x2bcc134: pop    rbp
    0x2bcc135: ret
    */
    throw "TODO: reconstruct 0x2bcc040";
}
// XP2 pending 0x2bcc1d0
bool GameCore::Map::Resource::Manager::CanAccessResourceForUnitProduction(const GameCore::City::Instance & kProductionCity, GameCore::DomainTypes eProductionDomain, GameCore::ResourceTypes eResource, GameCore::City::Operations::ResultsType * pkResults) {
    /* XP2 assembly
    0x2bcc1d0: push   rbp
    0x2bcc1d1: push   r15
    0x2bcc1d3: push   r14
    0x2bcc1d5: push   r13
    0x2bcc1d7: push   r12
    0x2bcc1d9: push   rbx
    0x2bcc1da: sub    rsp,0x98
    0x2bcc1e1: mov    rbp,rcx
    0x2bcc1e4: mov    r12d,edx
    0x2bcc1e7: mov    DWORD PTR [rsp+0x14],esi
    0x2bcc1eb: mov    r13,rdi
    0x2bcc1ee: call   1ed4ef0 <GameCore::City::IInstance::GetOwner() const@plt>
    0x2bcc1f3: mov    edi,eax
    0x2bcc1f5: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x2bcc1fa: mov    r15,rax
    0x2bcc1fd: mov    rdi,r15
    0x2bcc200: call   1e763c0 <GameCore::Player::Instance::GetLevel() const@plt>
    0x2bcc205: mov    ebx,eax
    0x2bcc207: call   1fb79a0 <GameCore::Definitions::GetCivilizationLevelDefinitions()@plt>
    0x2bcc20c: mov    rdi,rax
    0x2bcc20f: mov    esi,ebx
    0x2bcc211: call   1f1faf0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::CivilizationLevel>::Find(unsigned int) const@plt>
    0x2bcc216: test   rax,rax
    0x2bcc219: je     2bcc22d
    0x2bcc21b: mov    rdi,rax
    0x2bcc21e: call   1fa0c10 <GameCore::Definition::CivilizationLevel::IsIgnoresUnitStrategicResourceRequirements() const@plt>
    0x2bcc223: mov    bl,0x1
    0x2bcc225: test   al,al
    0x2bcc227: jne    2bcc40d
    0x2bcc22d: mov    rdi,r15
    0x2bcc230: call   1f32e70 <GameCore::Player::Instance::GetResources() const@plt>
    0x2bcc235: xor    edx,edx
    0x2bcc237: mov    ecx,0x1
    0x2bcc23c: mov    rdi,rax
    0x2bcc23f: mov    esi,r12d
    0x2bcc242: call   1f5c170 <GameCore::Player::Resources::GetResourceAmount(GameCore::ResourceTypes, GameCore::ResourceOwnershipTypes, bool) const@plt>
    0x2bcc247: mov    ebx,eax
    0x2bcc249: mov    rdi,r15
    0x2bcc24c: call   1f32e70 <GameCore::Player::Instance::GetResources() const@plt>
    0x2bcc251: mov    edx,0x1
    0x2bcc256: mov    ecx,0x1
    0x2bcc25b: mov    rdi,rax
    0x2bcc25e: mov    esi,r12d
    0x2bcc261: call   1f5c170 <GameCore::Player::Resources::GetResourceAmount(GameCore::ResourceTypes, GameCore::ResourceOwnershipTypes, bool) const@plt>
    0x2bcc266: mov    r14d,eax
    0x2bcc269: add    r14d,ebx
    0x2bcc26c: call   1ebacf0 <GameCore::Context::Globals::GetParameters()@plt>
    0x2bcc271: mov    rdi,rax
    0x2bcc274: call   1fb2e30 <GameCore::Game::GlobalParameters::STRATEGIC_RESOURCE_MINIMUM_FOR_PRODUCTION_ANYWHERE() const@plt>
    0x2bcc279: mov    bl,0x1
    0x2bcc27b: cmp    r14d,eax
    0x2bcc27e: jge    2bcc40d
    0x2bcc284: test   r14d,r14d
    0x2bcc287: jle    2bcc2a1
    0x2bcc289: mov    rdi,r15
    0x2bcc28c: call   1f32e70 <GameCore::Player::Instance::GetResources() const@plt>
    0x2bcc291: mov    rdi,rax
    0x2bcc294: call   1e46320 <GameCore::Player::Resources::IsFullAccessOneStrategic() const@plt>
    0x2bcc299: test   eax,eax
    0x2bcc29b: jne    2bcc40d
    0x2bcc2a1: call   1ebacf0 <GameCore::Context::Globals::GetParameters()@plt>
    0x2bcc2a6: mov    rdi,rax
    0x2bcc2a9: call   1e9b110 <GameCore::Game::GlobalParameters::STRATEGIC_RESOURCE_MINIMUM_FOR_PRODUCTION_WITH_DISTRICT() const@plt>
    0x2bcc2ae: cmp    r14d,eax
    0x2bcc2b1: mov    r14,rbp
    0x2bcc2b4: jl     2bcc2d2
    0x2bcc2b6: mov    rdi,r13
    0x2bcc2b9: call   1ed2630 <GameCore::City::Instance::GetDistricts() const@plt>
    0x2bcc2be: mov    rdi,rax
    0x2bcc2c1: mov    esi,DWORD PTR [rsp+0x14]
    0x2bcc2c5: call   1e54580 <GameCore::City::Districts::HasDistrictOfMilitaryDomain(GameCore::DomainTypes) const@plt>
    0x2bcc2ca: test   al,al
    0x2bcc2cc: jne    2bcc40d
    0x2bcc2d2: test   r14,r14
    0x2bcc2d5: je     2bcc40b
    0x2bcc2db: call   1e4bf70 <GameCore::Definitions::GetResourceDefinitions()@plt>
    0x2bcc2e0: mov    rdi,rax
    0x2bcc2e3: mov    esi,r12d
    0x2bcc2e6: call   1e52a10 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>::At(unsigned int) const@plt>
    0x2bcc2eb: mov    r12,rax
    0x2bcc2ee: mov    rdi,r15
    0x2bcc2f1: call   1e16f80 <GameCore::Player::Instance::GetDistricts() const@plt>
    0x2bcc2f6: mov    rdi,rax
    0x2bcc2f9: mov    esi,DWORD PTR [rsp+0x14]
    0x2bcc2fd: call   1ecd630 <GameCore::Player::Districts::GetMilitaryDomainDistrict(GameCore::DomainTypes) const@plt>
    0x2bcc302: mov    ebx,eax
    0x2bcc304: call   1f23800 <GameCore::Definitions::GetDistrictDefinitions()@plt>
    0x2bcc309: mov    rdi,rax
    0x2bcc30c: mov    esi,ebx
    0x2bcc30e: call   1ecc450 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District>::At(unsigned int) const@plt>
    0x2bcc313: mov    rbp,rax
    0x2bcc316: xor    ebx,ebx
    0x2bcc318: test   r12,r12
    0x2bcc31b: je     2bcc40d
    0x2bcc321: test   rbp,rbp
    0x2bcc324: je     2bcc40d
    0x2bcc32a: lea    rsi,[rip+0x39efaf]        # 2f6b2e0 <typeinfo name for GameCore::Map::Plot::Instance+0xe0>
    0x2bcc331: lea    rdi,[rsp+0x18]
    0x2bcc336: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x2bcc33b: mov    rdi,r12
    0x2bcc33e: call   1ec56e0 <GameCore::Definition::Resource::GetName() const@plt>
    0x2bcc343: lea    rdi,[rsp+0x18]
    0x2bcc348: mov    rsi,rax
    0x2bcc34b: call   1f2b3e0 <Localization::String& operator<< <char const*>(Localization::String&, char const*)@plt>
    0x2bcc350: call   1ebacf0 <GameCore::Context::Globals::GetParameters()@plt>
    0x2bcc355: mov    rdi,rax
    0x2bcc358: call   1fb2e30 <GameCore::Game::GlobalParameters::STRATEGIC_RESOURCE_MINIMUM_FOR_PRODUCTION_ANYWHERE() const@plt>
    0x2bcc35d: lea    rdi,[rsp+0x18]
    0x2bcc362: mov    esi,eax
    0x2bcc364: call   1f688c0 <Localization::String& operator<< <int>(Localization::String&, int)@plt>
    0x2bcc369: call   1ebacf0 <GameCore::Context::Globals::GetParameters()@plt>
    0x2bcc36e: mov    rdi,rax
    0x2bcc371: call   1e9b110 <GameCore::Game::GlobalParameters::STRATEGIC_RESOURCE_MINIMUM_FOR_PRODUCTION_WITH_DISTRICT() const@plt>
    0x2bcc376: lea    rdi,[rsp+0x18]
    0x2bcc37b: mov    esi,eax
    0x2bcc37d: call   1f688c0 <Localization::String& operator<< <int>(Localization::String&, int)@plt>
    0x2bcc382: mov    rdi,rbp
    0x2bcc385: call   1f635d0 <GameCore::Definition::District::GetName() const@plt>
    0x2bcc38a: lea    rdi,[rsp+0x18]
    0x2bcc38f: mov    rsi,rax
    0x2bcc392: call   1f2b3e0 <Localization::String& operator<< <char const*>(Localization::String&, char const*)@plt>
    0x2bcc397: lea    rsi,[rip+0x323902]        # 2eefca0 <typeinfo name for GameCore::Game::Economic::Manager+0x180>
    0x2bcc39e: lea    rdi,[rsp+0x8]
    0x2bcc3a3: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x2bcc3a8: mov    rdi,r12
    0x2bcc3ab: call   1eb3140 <GameCore::Definition::Resource::GetTypeName() const@plt>
    0x2bcc3b0: lea    rdi,[rsp+0x8]
    0x2bcc3b5: mov    rsi,rax
    0x2bcc3b8: call   1e9bda0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Append(char const*)@plt>
    0x2bcc3bd: lea    rsi,[rip+0x33ba30]        # 2f07df4 <typeinfo name for GameCore::Cache::City::EventStream::Manager+0x34>
    0x2bcc3c4: lea    rdi,[rsp+0x8]
    0x2bcc3c9: call   1f065e0 <void String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::AppendLiteral<2ul>(char const (&) [2ul])@plt>
    0x2bcc3ce: lea    rdi,[rsp+0x8]
    0x2bcc3d3: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x2bcc3d8: lea    rdi,[rsp+0x18]
    0x2bcc3dd: mov    rsi,rax
    0x2bcc3e0: call   1f2b3e0 <Localization::String& operator<< <char const*>(Localization::String&, char const*)@plt>
    0x2bcc3e5: lea    rdx,[rsp+0x18]
    0x2bcc3ea: mov    esi,0x87150719
    0x2bcc3ef: mov    rdi,r14
    0x2bcc3f2: call   1f3e910 <GameCore::Reporting::AddString(Data::TypedVariantMap&, unsigned int, Localization::String const&)@plt>
    0x2bcc3f7: lea    rdi,[rsp+0x8]
    0x2bcc3fc: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2bcc401: lea    rdi,[rsp+0x18]
    0x2bcc406: call   1e2f960 <Localization::String::~String()@plt>
    0x2bcc40b: xor    ebx,ebx
    0x2bcc40d: mov    eax,ebx
    0x2bcc40f: add    rsp,0x98
    0x2bcc416: pop    rbx
    0x2bcc417: pop    r12
    0x2bcc419: pop    r13
    0x2bcc41b: pop    r14
    0x2bcc41d: pop    r15
    0x2bcc41f: pop    rbp
    0x2bcc420: ret
    0x2bcc421: jmp    2bcc432
    0x2bcc423: mov    rbx,rax
    0x2bcc426: lea    rdi,[rsp+0x8]
    0x2bcc42b: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2bcc430: jmp    2bcc435
    0x2bcc432: mov    rbx,rax
    0x2bcc435: lea    rdi,[rsp+0x18]
    0x2bcc43a: call   1e2f960 <Localization::String::~String()@plt>
    0x2bcc43f: mov    rdi,rbx
    0x2bcc442: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2bcc1d0";
}
// XP2 pending 0x2bcc6d0
bool GameCore::Map::Resource::Manager::CanAccessResourceForUnitUpgrade(const GameCore::PlayerTypes eUnitOwner, GameCore::DomainTypes eUpgradeDomain, GameCore::ResourceTypes eResource) {
    /* XP2 assembly
    0x2bcc6d0: push   rbp
    0x2bcc6d1: push   r14
    0x2bcc6d3: push   rbx
    0x2bcc6d4: mov    r14d,edx
    0x2bcc6d7: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x2bcc6dc: mov    rbx,rax
    0x2bcc6df: mov    rdi,rbx
    0x2bcc6e2: call   1e763c0 <GameCore::Player::Instance::GetLevel() const@plt>
    0x2bcc6e7: mov    ebp,eax
    0x2bcc6e9: call   1fb79a0 <GameCore::Definitions::GetCivilizationLevelDefinitions()@plt>
    0x2bcc6ee: mov    rdi,rax
    0x2bcc6f1: mov    esi,ebp
    0x2bcc6f3: call   1f1faf0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::CivilizationLevel>::Find(unsigned int) const@plt>
    0x2bcc6f8: test   rax,rax
    0x2bcc6fb: je     2bcc70d
    0x2bcc6fd: mov    rdi,rax
    0x2bcc700: call   1fa0c10 <GameCore::Definition::CivilizationLevel::IsIgnoresUnitStrategicResourceRequirements() const@plt>
    0x2bcc705: mov    ecx,eax
    0x2bcc707: mov    al,0x1
    0x2bcc709: test   cl,cl
    0x2bcc70b: jne    2bcc75c
    0x2bcc70d: mov    rdi,rbx
    0x2bcc710: call   1f32e70 <GameCore::Player::Instance::GetResources() const@plt>
    0x2bcc715: xor    edx,edx
    0x2bcc717: mov    ecx,0x1
    0x2bcc71c: mov    rdi,rax
    0x2bcc71f: mov    esi,r14d
    0x2bcc722: call   1f5c170 <GameCore::Player::Resources::GetResourceAmount(GameCore::ResourceTypes, GameCore::ResourceOwnershipTypes, bool) const@plt>
    0x2bcc727: mov    ebp,eax
    0x2bcc729: mov    rdi,rbx
    0x2bcc72c: call   1f32e70 <GameCore::Player::Instance::GetResources() const@plt>
    0x2bcc731: mov    edx,0x1
    0x2bcc736: mov    ecx,0x1
    0x2bcc73b: mov    rdi,rax
    0x2bcc73e: mov    esi,r14d
    0x2bcc741: call   1f5c170 <GameCore::Player::Resources::GetResourceAmount(GameCore::ResourceTypes, GameCore::ResourceOwnershipTypes, bool) const@plt>
    0x2bcc746: mov    ebx,eax
    0x2bcc748: add    ebx,ebp
    0x2bcc74a: call   1ebacf0 <GameCore::Context::Globals::GetParameters()@plt>
    0x2bcc74f: mov    rdi,rax
    0x2bcc752: call   1eb3510 <GameCore::Game::GlobalParameters::STRATEGIC_RESOURCE_MINIMUM_FOR_UNIT_UPGRADING() const@plt>
    0x2bcc757: cmp    ebx,eax
    0x2bcc759: setge  al
    0x2bcc75c: pop    rbx
    0x2bcc75d: pop    r14
    0x2bcc75f: pop    rbp
    0x2bcc760: ret
    */
    throw "TODO: reconstruct 0x2bcc6d0";
}
// XP2 pending 0x2bcc860
bool GameCore::Map::Resource::Manager::HasResourceInTerritory(const GameCore::Player::Instance & kPlayer, GameCore::ResourceTypes eResource) {
    /* XP2 assembly
    0x2bcc860: push   rbp
    0x2bcc861: push   r14
    0x2bcc863: push   rbx
    0x2bcc864: sub    rsp,0x10
    0x2bcc868: mov    ebp,esi
    0x2bcc86a: cmp    ebp,0xffffffff
    0x2bcc86d: je     2bcc8e7
    0x2bcc86f: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x2bcc874: mov    rbx,rax
    0x2bcc877: mov    rdi,rbx
    0x2bcc87a: call   1f00c70 <GameCore::Player::Cities::begin() const@plt>
    0x2bcc87f: mov    QWORD PTR [rsp+0x8],rax
    0x2bcc884: mov    rdi,rbx
    0x2bcc887: call   1f27f60 <GameCore::Player::Cities::end() const@plt>
    0x2bcc88c: mov    QWORD PTR [rsp],rax
    0x2bcc890: lea    rdi,[rsp+0x8]
    0x2bcc895: mov    rsi,rsp
    0x2bcc898: call   1e9e500 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x2bcc89d: test   al,al
    0x2bcc89f: je     2bcc8e7
    0x2bcc8a1: lea    rbx,[rsp+0x8]
    0x2bcc8a6: mov    r14,rsp
    0x2bcc8a9: nop    DWORD PTR [rax+0x0]
    0x2bcc8b0: mov    rdi,rbx
    0x2bcc8b3: call   1e8c370 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator*() const@plt>
    0x2bcc8b8: mov    rdi,rax
    0x2bcc8bb: call   1f3fc80 <GameCore::City::Instance::GetResources() const@plt>
    0x2bcc8c0: xor    edx,edx
    0x2bcc8c2: mov    rdi,rax
    0x2bcc8c5: mov    esi,ebp
    0x2bcc8c7: call   1e9f090 <GameCore::City::Resources::CountLocalResourceTypes(GameCore::ResourceTypes, bool) const@plt>
    0x2bcc8cc: test   eax,eax
    0x2bcc8ce: jg     2bcc8f2
    0x2bcc8d0: mov    rdi,rbx
    0x2bcc8d3: call   1f360a0 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator++()@plt>
    0x2bcc8d8: mov    rdi,rbx
    0x2bcc8db: mov    rsi,r14
    0x2bcc8de: call   1e9e500 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x2bcc8e3: test   al,al
    0x2bcc8e5: jne    2bcc8b0
    0x2bcc8e7: xor    eax,eax
    0x2bcc8e9: add    rsp,0x10
    0x2bcc8ed: pop    rbx
    0x2bcc8ee: pop    r14
    0x2bcc8f0: pop    rbp
    0x2bcc8f1: ret
    0x2bcc8f2: mov    al,0x1
    0x2bcc8f4: jmp    2bcc8e9
    */
    throw "TODO: reconstruct 0x2bcc860";
}
#endif // XP2 scaffold
