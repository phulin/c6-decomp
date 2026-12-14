
#if 0 // XP2 scaffold
// GameCore::AI::AllianceTradeRouteRequirement
// XP2 pending 0x20f1d10
GameCore::AI::GameRequirementAnalysis::DataPtr GameCore::AI::AllianceTradeRouteRequirement::InitializeData(const GameEffects::Arguments & arguments, const GameEffects::ArgumentList & newArguments) const {
    /* XP2 assembly
    0x20f1d10: xor    eax,eax
    0x20f1d12: ret
    */
    throw "TODO: reconstruct 0x20f1d10";
}
// XP2 pending 0x20f1d20
bool GameCore::AI::AllianceTradeRouteRequirement::MeetsRequirement(GameCore::AI::GameModifierAnalysis & analysis, GameCore::AI::GameRequirementAnalysis::DataPtr data, GameCore::AI::AiMapChanges & changes) const {
    /* XP2 assembly
    0x20f1d20: push   r15
    0x20f1d22: push   r14
    0x20f1d24: push   r13
    0x20f1d26: push   r12
    0x20f1d28: push   rbx
    0x20f1d29: sub    rsp,0x10
    0x20f1d2d: mov    r12,rsi
    0x20f1d30: mov    rdi,QWORD PTR [r12+0x80]
    0x20f1d38: test   rdi,rdi
    0x20f1d3b: je     20f1def
    0x20f1d41: cmp    DWORD PTR [r12+0x40],0xffffffff
    0x20f1d47: je     20f1def
    0x20f1d4d: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x20f1d52: mov    rbx,rax
    0x20f1d55: mov    rdi,rbx
    0x20f1d58: call   1f00c70 <GameCore::Player::Cities::begin() const@plt>
    0x20f1d5d: mov    QWORD PTR [rsp+0x8],rax
    0x20f1d62: mov    rdi,rbx
    0x20f1d65: call   1f27f60 <GameCore::Player::Cities::end() const@plt>
    0x20f1d6a: mov    QWORD PTR [rsp],rax
    0x20f1d6e: lea    rdi,[rsp+0x8]
    0x20f1d73: mov    rsi,rsp
    0x20f1d76: call   1e9e500 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x20f1d7b: test   al,al
    0x20f1d7d: je     20f1def
    0x20f1d7f: lea    r14,[rsp+0x8]
    0x20f1d84: mov    r15,rsp
    0x20f1d87: mov    rdi,r14
    0x20f1d8a: call   1e8c370 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator*() const@plt>
    0x20f1d8f: mov    rdi,rax
    0x20f1d92: call   1fb6920 <GameCore::City::Instance::GetCityBuildAI() const@plt>
    0x20f1d97: mov    rdi,rax
    0x20f1d9a: call   1eb2170 <GameCore::AI::CityBuild::GetTrade() const@plt>
    0x20f1d9f: mov    r13,rax
    0x20f1da2: mov    rdi,r13
    0x20f1da5: call   1e65920 <GameCore::AI::Trade::City::begin() const@plt>
    0x20f1daa: mov    rbx,rax
    0x20f1dad: mov    rdi,r13
    0x20f1db0: call   1e0db40 <GameCore::AI::Trade::City::end() const@plt>
    0x20f1db5: mov    r13,rax
    0x20f1db8: cmp    rbx,r13
    0x20f1dbb: je     20f1dd8
    0x20f1dbd: nop    DWORD PTR [rax]
    0x20f1dc0: mov    rdi,rbx
    0x20f1dc3: call   1f37400 <GameCore::Player::ComponentID::GetOwner() const@plt>
    0x20f1dc8: cmp    eax,DWORD PTR [r12+0x40]
    0x20f1dcd: je     20f1dff
    0x20f1dcf: add    rbx,0x10
    0x20f1dd3: cmp    r13,rbx
    0x20f1dd6: jne    20f1dc0
    0x20f1dd8: mov    rdi,r14
    0x20f1ddb: call   1f360a0 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator++()@plt>
    0x20f1de0: mov    rdi,r14
    0x20f1de3: mov    rsi,r15
    0x20f1de6: call   1e9e500 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x20f1deb: test   al,al
    0x20f1ded: jne    20f1d87
    0x20f1def: xor    eax,eax
    0x20f1df1: add    rsp,0x10
    0x20f1df5: pop    rbx
    0x20f1df6: pop    r12
    0x20f1df8: pop    r13
    0x20f1dfa: pop    r14
    0x20f1dfc: pop    r15
    0x20f1dfe: ret
    0x20f1dff: mov    al,0x1
    0x20f1e01: jmp    20f1df1
    */
    throw "TODO: reconstruct 0x20f1d20";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::AlwaysMetRequirement
// XP2 pending 0x20f3810
GameCore::AI::GameRequirementAnalysis::DataPtr GameCore::AI::AlwaysMetRequirement::InitializeData(const GameEffects::Arguments & arguments, const GameEffects::ArgumentList & newArguments) const {
    /* XP2 assembly
    0x20f3810: xor    eax,eax
    0x20f3812: ret
    */
    throw "TODO: reconstruct 0x20f3810";
}
// XP2 pending 0x20f3820
bool GameCore::AI::AlwaysMetRequirement::MeetsRequirement(GameCore::AI::GameModifierAnalysis & analysis, GameCore::AI::GameRequirementAnalysis::DataPtr data, GameCore::AI::AiMapChanges & changes) const {
    /* XP2 assembly
    0x20f3820: mov    al,0x1
    0x20f3822: ret
    */
    throw "TODO: reconstruct 0x20f3820";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::CityHasBuildingRequirement
// XP2 pending 0x20ee650
GameCore::AI::GameRequirementAnalysis::DataPtr GameCore::AI::CityHasBuildingRequirement::InitializeData(const GameEffects::Arguments & arguments, const GameEffects::ArgumentList & newArguments) const {
    /* XP2 assembly
    0x20ee650: push   r15
    0x20ee652: push   r14
    0x20ee654: push   rbx
    0x20ee655: sub    rsp,0x20
    0x20ee659: mov    r14,rsi
    0x20ee65c: xorps  xmm0,xmm0
    0x20ee65f: movaps XMMWORD PTR [rsp],xmm0
    0x20ee663: mov    QWORD PTR [rsp+0x10],0x0
    0x20ee66c: lea    rbx,[rip+0xe201b5]        # 2f0e828 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameGreatPeople, GameCore::Cache::Game::GreatPeople>+0x118>
    0x20ee673: mov    rdi,rbx
    0x20ee676: call   1efa060 <std::__1::char_traits<char>::length(char const*)@plt>
    0x20ee67b: mov    r15,rsp
    0x20ee67e: mov    rdi,r15
    0x20ee681: mov    rsi,rbx
    0x20ee684: mov    rdx,rax
    0x20ee687: call   1faa3f0 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::__init(char const*, unsigned long)@plt>
    0x20ee68c: mov    rdi,r14
    0x20ee68f: mov    rsi,r15
    0x20ee692: call   1e46080 <std::MSVC2012::Detail::_Hash<std::MSVC2012::Detail::_Umap_traits<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::MSVC2012::Detail::_Uhash_compare<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::MSVC2012::hash<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > >, std::__1::equal_to<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > > >, std::__1::allocator<std::__1::pair<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > > >, false> >::find(std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const&) const@plt>
    0x20ee697: mov    rbx,rax
    0x20ee69a: mov    rdi,rsp
    0x20ee69d: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x20ee6a2: mov    rdi,r14
    0x20ee6a5: call   1f8c740 <std::MSVC2012::Detail::_Hash<std::MSVC2012::Detail::_Umap_traits<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::MSVC2012::Detail::_Uhash_compare<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::MSVC2012::hash<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > >, std::__1::equal_to<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > > >, std::__1::allocator<std::__1::pair<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > > >, false> >::end() const@plt>
    0x20ee6aa: cmp    rbx,rax
    0x20ee6ad: je     20ee727
    0x20ee6af: mov    r15,rbx
    0x20ee6b2: call   1e7c250 <GameCore::Definitions::GetBuildingDefinitions()@plt>
    0x20ee6b7: mov    r14,rax
    0x20ee6ba: add    rbx,0x28
    0x20ee6be: test   BYTE PTR [r15+0x28],0x1
    0x20ee6c3: jne    20ee6cb
    0x20ee6c5: add    rbx,0x1
    0x20ee6c9: jmp    20ee6cf
    0x20ee6cb: mov    rbx,QWORD PTR [rbx+0x10]
    0x20ee6cf: mov    rdi,rbx
    0x20ee6d2: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x20ee6d7: mov    rdi,r14
    0x20ee6da: mov    esi,eax
    0x20ee6dc: call   1e728a0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>::Find(unsigned int) const@plt>
    0x20ee6e1: mov    r14,rax
    0x20ee6e4: test   r14,r14
    0x20ee6e7: je     20ee727
    0x20ee6e9: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x20ee6ee: lea    rdx,[rip+0xd260a1]        # 2e14796 <std::__1::piecewise_construct+0x1>
    0x20ee6f5: mov    edi,0x10
    0x20ee6fa: mov    ecx,0x1d7
    0x20ee6ff: mov    r8d,0x33
    0x20ee705: xor    r9d,r9d
    0x20ee708: mov    esi,eax
    0x20ee70a: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x20ee70f: mov    rbx,rax
    0x20ee712: mov    rdi,rbx
    0x20ee715: call   1f31190 <GameCore::AI::CityHasBuildingRequirement::BuildingTypeData::BuildingTypeData()@plt>
    0x20ee71a: mov    rdi,r14
    0x20ee71d: call   1e58e50 <GameCore::Definition::Building::GetCollectionIndex() const@plt>
    0x20ee722: mov    DWORD PTR [rbx+0x8],eax
    0x20ee725: jmp    20ee729
    0x20ee727: xor    ebx,ebx
    0x20ee729: mov    rax,rbx
    0x20ee72c: add    rsp,0x20
    0x20ee730: pop    rbx
    0x20ee731: pop    r14
    0x20ee733: pop    r15
    0x20ee735: ret
    0x20ee736: mov    rbx,rax
    0x20ee739: mov    rdi,rsp
    0x20ee73c: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x20ee741: mov    rdi,rbx
    0x20ee744: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x20ee650";
}
// XP2 pending 0x20ee750
bool GameCore::AI::CityHasBuildingRequirement::MeetsRequirement(GameCore::AI::GameModifierAnalysis & analysis, GameCore::AI::GameRequirementAnalysis::DataPtr data, GameCore::AI::AiMapChanges & changes) const {
    /* XP2 assembly
    0x20ee750: push   r14
    0x20ee752: push   rbx
    0x20ee753: push   rax
    0x20ee754: mov    r14,rdx
    0x20ee757: mov    rbx,rsi
    0x20ee75a: xor    eax,eax
    0x20ee75c: test   r14,r14
    0x20ee75f: je     20ee7a8
    0x20ee761: mov    rcx,QWORD PTR [rbx+0x70]
    0x20ee765: test   rcx,rcx
    0x20ee768: je     20ee7a8
    0x20ee76a: call   1e7c250 <GameCore::Definitions::GetBuildingDefinitions()@plt>
    0x20ee76f: mov    esi,DWORD PTR [r14+0x8]
    0x20ee773: mov    rdi,rax
    0x20ee776: call   1e931b0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>::At(unsigned int) const@plt>
    0x20ee77b: mov    rdi,rax
    0x20ee77e: call   1ea0f80 <GameCore::Definition::Building::IsIsWonder() const@plt>
    0x20ee783: mov    rcx,QWORD PTR [rbx+0x70]
    0x20ee787: test   al,al
    0x20ee789: je     20ee7b0
    0x20ee78b: mov    r14,rsp
    0x20ee78e: mov    rdi,r14
    0x20ee791: mov    rsi,rcx
    0x20ee794: call   1fb23b0 <GameCore::City::IInstance::GetComponentID() const@plt>
    0x20ee799: add    rbx,0x10
    0x20ee79d: mov    rdi,r14
    0x20ee7a0: mov    rsi,rbx
    0x20ee7a3: call   1f814a0 <GameCore::Player::ComponentID::operator==(GameCore::Player::ComponentID const&) const@plt>
    0x20ee7a8: add    rsp,0x8
    0x20ee7ac: pop    rbx
    0x20ee7ad: pop    r14
    0x20ee7af: ret
    0x20ee7b0: mov    rdi,rcx
    0x20ee7b3: call   1f64d60 <GameCore::City::Instance::GetBuildings() const@plt>
    0x20ee7b8: mov    esi,DWORD PTR [r14+0x8]
    0x20ee7bc: mov    rdi,rax
    0x20ee7bf: add    rsp,0x8
    0x20ee7c3: pop    rbx
    0x20ee7c4: pop    r14
    0x20ee7c6: jmp    1fb8bc0 <GameCore::City::Buildings::HasBuilding(GameCore::BuildingTypes) const@plt>
    */
    throw "TODO: reconstruct 0x20ee750";
}
// XP2 pending 0x20ee7d0
GameCore::AI::GameRequirementAnalysis::DataPtr GameCore::AI::CityHasBuildingRequirement::clone(GameCore::AI::GameRequirementAnalysis::DataPtr data) const {
    /* XP2 assembly
    0x20ee7d0: push   r14
    0x20ee7d2: push   rbx
    0x20ee7d3: push   rax
    0x20ee7d4: mov    r14,rsi
    0x20ee7d7: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x20ee7dc: lea    rdx,[rip+0xd25fb3]        # 2e14796 <std::__1::piecewise_construct+0x1>
    0x20ee7e3: mov    edi,0x10
    0x20ee7e8: mov    ecx,0x1f0
    0x20ee7ed: mov    r8d,0x33
    0x20ee7f3: xor    r9d,r9d
    0x20ee7f6: mov    esi,eax
    0x20ee7f8: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x20ee7fd: mov    rbx,rax
    0x20ee800: mov    rdi,rbx
    0x20ee803: call   1f31190 <GameCore::AI::CityHasBuildingRequirement::BuildingTypeData::BuildingTypeData()@plt>
    0x20ee808: mov    eax,DWORD PTR [r14+0x8]
    0x20ee80c: mov    DWORD PTR [rbx+0x8],eax
    0x20ee80f: mov    rax,rbx
    0x20ee812: add    rsp,0x8
    0x20ee816: pop    rbx
    0x20ee817: pop    r14
    0x20ee819: ret
    */
    throw "TODO: reconstruct 0x20ee7d0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::CityHasBuildingRequirement::BuildingTypeData
// XP2 pending 0x20f3240
GameCore::AI::CityHasBuildingRequirement::BuildingTypeData::BuildingTypeData() {
    /* XP2 assembly
    0x20f3240: push   rbx
    0x20f3241: mov    rbx,rdi
    0x20f3244: call   1e48480 <GameCore::AI::GameRequirementAnalysis::AnalysisData::AnalysisData()@plt>
    0x20f3249: mov    rax,QWORD PTR [rip+0x1a1f210]        # 3b12460 <vtable for GameCore::AI::CityHasBuildingRequirement::BuildingTypeData+0xfcd38>
    0x20f3250: add    rax,0x10
    0x20f3254: mov    QWORD PTR [rbx],rax
    0x20f3257: pop    rbx
    0x20f3258: ret
    */
    throw "TODO: reconstruct 0x20f3240";
}
// XP2 pending 0x20f3990
GameCore::AI::CityHasBuildingRequirement::BuildingTypeData::~BuildingTypeData() {
    /* XP2 assembly
    0x20f3990: push   rbx
    0x20f3991: mov    rbx,rdi
    0x20f3994: call   1e244e0 <GameCore::AI::GameRequirementAnalysis::AnalysisData::~AnalysisData()@plt>
    0x20f3999: mov    rdi,rbx
    0x20f399c: pop    rbx
    0x20f399d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x20f3990";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::CityHasDistrictRequirement
// XP2 pending 0x20ee820
GameCore::AI::GameRequirementAnalysis::DataPtr GameCore::AI::CityHasDistrictRequirement::InitializeData(const GameEffects::Arguments & arguments, const GameEffects::ArgumentList & newArguments) const {
    /* XP2 assembly
    0x20ee820: push   rbx
    0x20ee821: sub    rsp,0x40
    0x20ee825: xorps  xmm0,xmm0
    0x20ee828: movaps XMMWORD PTR [rsp],xmm0
    0x20ee82c: lea    rdi,[rsp+0x20]
    0x20ee831: mov    rax,rsp
    0x20ee834: mov    rsi,rdx
    0x20ee837: mov    rdx,rax
    0x20ee83a: call   1f46870 <GameEffects::ArgumentProcessor::ArgumentProcessor(std::__1::vector<GameEffects::ArgumentDefinition, GameEffects::Memory::Allocator<GameEffects::ArgumentDefinition> > const&, std::__1::shared_ptr<GameEffects::IModifierObject> const&)@plt>
    0x20ee83f: mov    rdi,rsp
    0x20ee842: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20ee847: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x20ee84c: lea    rdx,[rip+0xd25f43]        # 2e14796 <std::__1::piecewise_construct+0x1>
    0x20ee853: mov    edi,0x10
    0x20ee858: mov    ecx,0x1fa
    0x20ee85d: mov    r8d,0x33
    0x20ee863: xor    r9d,r9d
    0x20ee866: mov    esi,eax
    0x20ee868: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x20ee86d: mov    rbx,rax
    0x20ee870: mov    rdi,rbx
    0x20ee873: call   1ee9760 <GameCore::AI::CityHasDistrictRequirement::DistrictTypeData::DistrictTypeData()@plt>
    0x20ee878: lea    rsi,[rip+0xe42309]        # 2f30b88 <Serialization::CurrentVersion+0x80>
    0x20ee87f: lea    rdi,[rsp+0x10]
    0x20ee884: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x20ee889: call   1f23800 <GameCore::Definitions::GetDistrictDefinitions()@plt>
    0x20ee88e: mov    rsi,QWORD PTR [rsp+0x10]
    0x20ee893: mov    rdx,QWORD PTR [rsp+0x18]
    0x20ee898: lea    rdi,[rsp+0x20]
    0x20ee89d: mov    r8d,0xffffffff
    0x20ee8a3: mov    rcx,rax
    0x20ee8a6: call   1f470e0 <unsigned int GameEffects::ArgumentProcessor::GetDefinitionIndex<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District> >(eastl::basic_string_view<char>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District> const&, unsigned int) const@plt>
    0x20ee8ab: mov    DWORD PTR [rbx+0x8],eax
    0x20ee8ae: lea    rdi,[rsp+0x20]
    0x20ee8b3: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20ee8b8: mov    rax,rbx
    0x20ee8bb: add    rsp,0x40
    0x20ee8bf: pop    rbx
    0x20ee8c0: ret
    0x20ee8c1: mov    rbx,rax
    0x20ee8c4: mov    rdi,rsp
    0x20ee8c7: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20ee8cc: mov    rdi,rbx
    0x20ee8cf: call   1f76d40 <_Unwind_Resume@plt>
    0x20ee8d4: mov    rbx,rax
    0x20ee8d7: lea    rdi,[rsp+0x20]
    0x20ee8dc: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20ee8e1: mov    rdi,rbx
    0x20ee8e4: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x20ee820";
}
// XP2 pending 0x20ee8f0
bool GameCore::AI::CityHasDistrictRequirement::MeetsRequirement(GameCore::AI::GameModifierAnalysis & analysis, GameCore::AI::GameRequirementAnalysis::DataPtr data, GameCore::AI::AiMapChanges & changes) const {
    /* XP2 assembly
    0x20ee8f0: push   rbp
    0x20ee8f1: push   r15
    0x20ee8f3: push   r14
    0x20ee8f5: push   rbx
    0x20ee8f6: push   rax
    0x20ee8f7: mov    rbx,rdx
    0x20ee8fa: mov    r14,rsi
    0x20ee8fd: xor    eax,eax
    0x20ee8ff: test   rbx,rbx
    0x20ee902: je     20ee9ab
    0x20ee908: mov    rdi,QWORD PTR [r14+0x70]
    0x20ee90c: test   rdi,rdi
    0x20ee90f: je     20ee9ab
    0x20ee915: mov    eax,DWORD PTR [rbx+0x8]
    0x20ee918: cmp    eax,0xffffffff
    0x20ee91b: je     20ee9a9
    0x20ee921: cmp    DWORD PTR [r14+0x1c],eax
    0x20ee925: je     20ee9a5
    0x20ee927: call   1ed2630 <GameCore::City::Instance::GetDistricts() const@plt>
    0x20ee92c: mov    esi,DWORD PTR [rbx+0x8]
    0x20ee92f: mov    edx,0x1
    0x20ee934: mov    ecx,0x1
    0x20ee939: mov    rdi,rax
    0x20ee93c: call   1fb9640 <GameCore::City::Districts::HasDistrict(GameCore::DistrictTypes, bool, bool) const@plt>
    0x20ee941: test   al,al
    0x20ee943: jne    20ee9a5
    0x20ee945: call   1f23800 <GameCore::Definitions::GetDistrictDefinitions()@plt>
    0x20ee94a: mov    esi,DWORD PTR [rbx+0x8]
    0x20ee94d: mov    rdi,rax
    0x20ee950: call   1ecc450 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District>::At(unsigned int) const@plt>
    0x20ee955: mov    rdi,rax
    0x20ee958: call   1f1cd30 <GameCore::Definition::District::GetReplacedByCollection() const@plt>
    0x20ee95d: mov    r15,rax
    0x20ee960: mov    rdi,r15
    0x20ee963: call   1f15e70 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::DistrictReplace>::begin() const@plt>
    0x20ee968: mov    rbx,rax
    0x20ee96b: mov    rdi,r15
    0x20ee96e: call   1fa0ca0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::DistrictReplace>::end() const@plt>
    0x20ee973: mov    r15,rax
    0x20ee976: cmp    rbx,r15
    0x20ee979: je     20ee9a9
    0x20ee97b: nop    DWORD PTR [rax+rax*1+0x0]
    0x20ee980: mov    ebp,DWORD PTR [r14+0x1c]
    0x20ee984: mov    rdi,QWORD PTR [rbx]
    0x20ee987: call   1f0e730 <GameCore::Definition::DistrictReplace::GetReplacementDistrictReference() const@plt>
    0x20ee98c: mov    rdi,rax
    0x20ee98f: call   1f3df00 <GameCore::Definition::District::GetCollectionIndex() const@plt>
    0x20ee994: cmp    ebp,eax
    0x20ee996: je     20ee9a5
    0x20ee998: add    rbx,0x8
    0x20ee99c: xor    eax,eax
    0x20ee99e: cmp    r15,rbx
    0x20ee9a1: jne    20ee980
    0x20ee9a3: jmp    20ee9ab
    0x20ee9a5: mov    al,0x1
    0x20ee9a7: jmp    20ee9ab
    0x20ee9a9: xor    eax,eax
    0x20ee9ab: add    rsp,0x8
    0x20ee9af: pop    rbx
    0x20ee9b0: pop    r14
    0x20ee9b2: pop    r15
    0x20ee9b4: pop    rbp
    0x20ee9b5: ret
    */
    throw "TODO: reconstruct 0x20ee8f0";
}
// XP2 pending 0x20ee9c0
GameCore::AI::GameRequirementAnalysis::DataPtr GameCore::AI::CityHasDistrictRequirement::clone(GameCore::AI::GameRequirementAnalysis::DataPtr data) const {
    /* XP2 assembly
    0x20ee9c0: push   r14
    0x20ee9c2: push   rbx
    0x20ee9c3: push   rax
    0x20ee9c4: mov    r14,rsi
    0x20ee9c7: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x20ee9cc: lea    rdx,[rip+0xd25dc3]        # 2e14796 <std::__1::piecewise_construct+0x1>
    0x20ee9d3: mov    edi,0x10
    0x20ee9d8: mov    ecx,0x21b
    0x20ee9dd: mov    r8d,0x33
    0x20ee9e3: xor    r9d,r9d
    0x20ee9e6: mov    esi,eax
    0x20ee9e8: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x20ee9ed: mov    rbx,rax
    0x20ee9f0: mov    rdi,rbx
    0x20ee9f3: call   1ee9760 <GameCore::AI::CityHasDistrictRequirement::DistrictTypeData::DistrictTypeData()@plt>
    0x20ee9f8: mov    eax,DWORD PTR [r14+0x8]
    0x20ee9fc: mov    DWORD PTR [rbx+0x8],eax
    0x20ee9ff: mov    rax,rbx
    0x20eea02: add    rsp,0x8
    0x20eea06: pop    rbx
    0x20eea07: pop    r14
    0x20eea09: ret
    */
    throw "TODO: reconstruct 0x20ee9c0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::CityHasDistrictRequirement::DistrictTypeData
// XP2 pending 0x20f3260
GameCore::AI::CityHasDistrictRequirement::DistrictTypeData::DistrictTypeData() {
    /* XP2 assembly
    0x20f3260: push   rbx
    0x20f3261: mov    rbx,rdi
    0x20f3264: call   1e48480 <GameCore::AI::GameRequirementAnalysis::AnalysisData::AnalysisData()@plt>
    0x20f3269: mov    rax,QWORD PTR [rip+0x1a25178]        # 3b183e8 <vtable for GameCore::AI::CityHasDistrictRequirement::DistrictTypeData+0x102c80>
    0x20f3270: add    rax,0x10
    0x20f3274: mov    QWORD PTR [rbx],rax
    0x20f3277: pop    rbx
    0x20f3278: ret
    */
    throw "TODO: reconstruct 0x20f3260";
}
// XP2 pending 0x20f39c0
GameCore::AI::CityHasDistrictRequirement::DistrictTypeData::~DistrictTypeData() {
    /* XP2 assembly
    0x20f39c0: push   rbx
    0x20f39c1: mov    rbx,rdi
    0x20f39c4: call   1e244e0 <GameCore::AI::GameRequirementAnalysis::AnalysisData::~AnalysisData()@plt>
    0x20f39c9: mov    rdi,rbx
    0x20f39cc: pop    rbx
    0x20f39cd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x20f39c0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::CityHasDistrictsRequirement
// XP2 pending 0x20eea10
GameCore::AI::GameRequirementAnalysis::DataPtr GameCore::AI::CityHasDistrictsRequirement::InitializeData(const GameEffects::Arguments & arguments, const GameEffects::ArgumentList & newArguments) const {
    /* XP2 assembly
    0x20eea10: push   r15
    0x20eea12: push   r14
    0x20eea14: push   rbx
    0x20eea15: sub    rsp,0x20
    0x20eea19: mov    r14,rsi
    0x20eea1c: xorps  xmm0,xmm0
    0x20eea1f: movaps XMMWORD PTR [rsp],xmm0
    0x20eea23: mov    QWORD PTR [rsp+0x10],0x0
    0x20eea2c: lea    rbx,[rip+0xdaa183]        # 2e98bb6 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3486>
    0x20eea33: mov    rdi,rbx
    0x20eea36: call   1efa060 <std::__1::char_traits<char>::length(char const*)@plt>
    0x20eea3b: mov    r15,rsp
    0x20eea3e: mov    rdi,r15
    0x20eea41: mov    rsi,rbx
    0x20eea44: mov    rdx,rax
    0x20eea47: call   1faa3f0 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::__init(char const*, unsigned long)@plt>
    0x20eea4c: mov    rdi,r14
    0x20eea4f: mov    rsi,r15
    0x20eea52: call   1e46080 <std::MSVC2012::Detail::_Hash<std::MSVC2012::Detail::_Umap_traits<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::MSVC2012::Detail::_Uhash_compare<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::MSVC2012::hash<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > >, std::__1::equal_to<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > > >, std::__1::allocator<std::__1::pair<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > > >, false> >::find(std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const&) const@plt>
    0x20eea57: mov    r15,rax
    0x20eea5a: mov    rdi,rsp
    0x20eea5d: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x20eea62: mov    rdi,r14
    0x20eea65: call   1f8c740 <std::MSVC2012::Detail::_Hash<std::MSVC2012::Detail::_Umap_traits<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::MSVC2012::Detail::_Uhash_compare<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::MSVC2012::hash<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > >, std::__1::equal_to<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > > >, std::__1::allocator<std::__1::pair<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > > >, false> >::end() const@plt>
    0x20eea6a: cmp    r15,rax
    0x20eea6d: je     20eeab2
    0x20eea6f: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x20eea74: lea    rdx,[rip+0xd25d1b]        # 2e14796 <std::__1::piecewise_construct+0x1>
    0x20eea7b: mov    edi,0x10
    0x20eea80: mov    ecx,0x227
    0x20eea85: mov    r8d,0x33
    0x20eea8b: xor    r9d,r9d
    0x20eea8e: mov    esi,eax
    0x20eea90: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x20eea95: mov    rbx,rax
    0x20eea98: mov    rdi,rbx
    0x20eea9b: call   1ed3950 <GameCore::AI::CityHasDistrictsRequirement::NumDistrictsData::NumDistrictsData()@plt>
    0x20eeaa0: add    r15,0x28
    0x20eeaa4: lea    rsi,[rbx+0x8]
    0x20eeaa8: mov    rdi,r15
    0x20eeaab: call   1e99dc0 <GameEffects::LexicalConversion::Convert(std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const&, int&)@plt>
    0x20eeab0: jmp    20eeab4
    0x20eeab2: xor    ebx,ebx
    0x20eeab4: mov    rax,rbx
    0x20eeab7: add    rsp,0x20
    0x20eeabb: pop    rbx
    0x20eeabc: pop    r14
    0x20eeabe: pop    r15
    0x20eeac0: ret
    0x20eeac1: mov    rbx,rax
    0x20eeac4: mov    rdi,rsp
    0x20eeac7: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x20eeacc: mov    rdi,rbx
    0x20eeacf: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x20eea10";
}
// XP2 pending 0x20eeae0
bool GameCore::AI::CityHasDistrictsRequirement::MeetsRequirement(GameCore::AI::GameModifierAnalysis & analysis, GameCore::AI::GameRequirementAnalysis::DataPtr data, GameCore::AI::AiMapChanges & changes) const {
    /* XP2 assembly
    0x20eeae0: push   rbx
    0x20eeae1: mov    rbx,rdx
    0x20eeae4: test   rbx,rbx
    0x20eeae7: je     20eeb1d
    0x20eeae9: mov    rdi,QWORD PTR [rsi+0x70]
    0x20eeaed: test   rdi,rdi
    0x20eeaf0: je     20eeb1d
    0x20eeaf2: call   1ed2630 <GameCore::City::Instance::GetDistricts() const@plt>
    0x20eeaf7: mov    esi,0x1
    0x20eeafc: mov    edx,0x1
    0x20eeb01: xor    ecx,ecx
    0x20eeb03: mov    r8d,0x1
    0x20eeb09: xor    r9d,r9d
    0x20eeb0c: mov    rdi,rax
    0x20eeb0f: call   1fb89f0 <GameCore::City::Districts::GetNumDistricts(bool, bool, bool, bool, bool) const@plt>
    0x20eeb14: mov    ecx,eax
    0x20eeb16: mov    al,0x1
    0x20eeb18: cmp    ecx,DWORD PTR [rbx+0x8]
    0x20eeb1b: jge    20eeb1f
    0x20eeb1d: xor    eax,eax
    0x20eeb1f: pop    rbx
    0x20eeb20: ret
    */
    throw "TODO: reconstruct 0x20eeae0";
}
// XP2 pending 0x20eeb30
GameCore::AI::GameRequirementAnalysis::DataPtr GameCore::AI::CityHasDistrictsRequirement::clone(GameCore::AI::GameRequirementAnalysis::DataPtr data) const {
    /* XP2 assembly
    0x20eeb30: push   r14
    0x20eeb32: push   rbx
    0x20eeb33: push   rax
    0x20eeb34: mov    r14,rsi
    0x20eeb37: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x20eeb3c: lea    rdx,[rip+0xd25c53]        # 2e14796 <std::__1::piecewise_construct+0x1>
    0x20eeb43: mov    edi,0x10
    0x20eeb48: mov    ecx,0x23d
    0x20eeb4d: mov    r8d,0x33
    0x20eeb53: xor    r9d,r9d
    0x20eeb56: mov    esi,eax
    0x20eeb58: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x20eeb5d: mov    rbx,rax
    0x20eeb60: mov    rdi,rbx
    0x20eeb63: call   1ed3950 <GameCore::AI::CityHasDistrictsRequirement::NumDistrictsData::NumDistrictsData()@plt>
    0x20eeb68: mov    eax,DWORD PTR [r14+0x8]
    0x20eeb6c: mov    DWORD PTR [rbx+0x8],eax
    0x20eeb6f: mov    rax,rbx
    0x20eeb72: add    rsp,0x8
    0x20eeb76: pop    rbx
    0x20eeb77: pop    r14
    0x20eeb79: ret
    */
    throw "TODO: reconstruct 0x20eeb30";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::CityHasDistrictsRequirement::NumDistrictsData
// XP2 pending 0x20f32c0
GameCore::AI::CityHasDistrictsRequirement::NumDistrictsData::NumDistrictsData() {
    /* XP2 assembly
    0x20f32c0: push   rbx
    0x20f32c1: mov    rbx,rdi
    0x20f32c4: call   1e48480 <GameCore::AI::GameRequirementAnalysis::AnalysisData::AnalysisData()@plt>
    0x20f32c9: mov    rax,QWORD PTR [rip+0x1a205b0]        # 3b13880 <vtable for GameCore::AI::CityHasDistrictsRequirement::NumDistrictsData+0xfe0d8>
    0x20f32d0: add    rax,0x10
    0x20f32d4: mov    QWORD PTR [rbx],rax
    0x20f32d7: pop    rbx
    0x20f32d8: ret
    */
    throw "TODO: reconstruct 0x20f32c0";
}
// XP2 pending 0x20f39e0
GameCore::AI::CityHasDistrictsRequirement::NumDistrictsData::~NumDistrictsData() {
    /* XP2 assembly
    0x20f39e0: push   rbx
    0x20f39e1: mov    rbx,rdi
    0x20f39e4: call   1e244e0 <GameCore::AI::GameRequirementAnalysis::AnalysisData::~AnalysisData()@plt>
    0x20f39e9: mov    rdi,rbx
    0x20f39ec: pop    rbx
    0x20f39ed: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x20f39e0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::CityHasGarrisonRequirement
// XP2 pending 0x20eeb80
GameCore::AI::GameRequirementAnalysis::DataPtr GameCore::AI::CityHasGarrisonRequirement::InitializeData(const GameEffects::Arguments & arguments, const GameEffects::ArgumentList & newArguments) const {
    /* XP2 assembly
    0x20eeb80: xor    eax,eax
    0x20eeb82: ret
    */
    throw "TODO: reconstruct 0x20eeb80";
}
// XP2 pending 0x20eeb90
bool GameCore::AI::CityHasGarrisonRequirement::MeetsRequirement(GameCore::AI::GameModifierAnalysis & analysis, GameCore::AI::GameRequirementAnalysis::DataPtr data, GameCore::AI::AiMapChanges & changes) const {
    /* XP2 assembly
    0x20eeb90: push   rax
    0x20eeb91: mov    rdi,QWORD PTR [rsi+0x70]
    0x20eeb95: test   rdi,rdi
    0x20eeb98: je     20eeba7
    0x20eeb9a: call   1fb9540 <GameCore::City::Instance::GetPopulation() const@plt>
    0x20eeb9f: cmp    eax,0x8
    0x20eeba2: setg   al
    0x20eeba5: jmp    20eeba9
    0x20eeba7: xor    eax,eax
    0x20eeba9: pop    rcx
    0x20eebaa: ret
    */
    throw "TODO: reconstruct 0x20eeb90";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::CityHasGoodDistrictRequirement
// XP2 pending 0x20eec00
GameCore::AI::GameRequirementAnalysis::DataPtr GameCore::AI::CityHasGoodDistrictRequirement::InitializeData(const GameEffects::Arguments & arguments, const GameEffects::ArgumentList & newArguments) const {
    /* XP2 assembly
    0x20eec00: push   rbp
    0x20eec01: push   r15
    0x20eec03: push   r14
    0x20eec05: push   rbx
    0x20eec06: sub    rsp,0x78
    0x20eec0a: xorps  xmm0,xmm0
    0x20eec0d: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x20eec12: lea    rdi,[rsp+0x58]
    0x20eec17: lea    rax,[rsp+0x10]
    0x20eec1c: mov    rsi,rdx
    0x20eec1f: mov    rdx,rax
    0x20eec22: call   1f46870 <GameEffects::ArgumentProcessor::ArgumentProcessor(std::__1::vector<GameEffects::ArgumentDefinition, GameEffects::Memory::Allocator<GameEffects::ArgumentDefinition> > const&, std::__1::shared_ptr<GameEffects::IModifierObject> const&)@plt>
    0x20eec27: lea    rdi,[rsp+0x10]
    0x20eec2c: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20eec31: lea    rsi,[rip+0xda9f7e]        # 2e98bb6 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3486>
    0x20eec38: lea    rdi,[rsp+0x48]
    0x20eec3d: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x20eec42: lea    rdi,[rsp+0x8]
    0x20eec47: xor    esi,esi
    0x20eec49: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20eec4e: mov    rdx,QWORD PTR [rsp+0x48]
    0x20eec53: mov    rcx,QWORD PTR [rsp+0x50]
    0x20eec58: lea    rdi,[rsp+0x10]
    0x20eec5d: lea    rsi,[rsp+0x58]
    0x20eec62: lea    r8,[rsp+0x8]
    0x20eec67: call   1ebcf80 <GameEffects::ArgumentProcessor::GetNumericValue(eastl::basic_string_view<char>, FixedPointT<8u> const&) const@plt>
    0x20eec6c: lea    rdi,[rsp+0x10]
    0x20eec71: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x20eec76: mov    r14d,eax
    0x20eec79: lea    rsi,[rip+0xda8494]        # 2e97114 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x19e4>
    0x20eec80: lea    rdi,[rsp+0x38]
    0x20eec85: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x20eec8a: call   1f5ee30 <GameCore::Definitions::GetYieldDefinitions()@plt>
    0x20eec8f: mov    rsi,QWORD PTR [rsp+0x38]
    0x20eec94: mov    rdx,QWORD PTR [rsp+0x40]
    0x20eec99: lea    rdi,[rsp+0x58]
    0x20eec9e: mov    r8d,0xffffffff
    0x20eeca4: mov    rcx,rax
    0x20eeca7: call   1f04d70 <unsigned int GameEffects::ArgumentProcessor::GetDefinitionIndex<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> >(eastl::basic_string_view<char>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> const&, unsigned int) const@plt>
    0x20eecac: mov    r15d,eax
    0x20eecaf: lea    rsi,[rip+0xe41ed2]        # 2f30b88 <Serialization::CurrentVersion+0x80>
    0x20eecb6: lea    rdi,[rsp+0x28]
    0x20eecbb: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x20eecc0: call   1f23800 <GameCore::Definitions::GetDistrictDefinitions()@plt>
    0x20eecc5: mov    rsi,QWORD PTR [rsp+0x28]
    0x20eecca: mov    rdx,QWORD PTR [rsp+0x30]
    0x20eeccf: lea    rdi,[rsp+0x58]
    0x20eecd4: mov    r8d,0xffffffff
    0x20eecda: mov    rcx,rax
    0x20eecdd: call   1f470e0 <unsigned int GameEffects::ArgumentProcessor::GetDefinitionIndex<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District> >(eastl::basic_string_view<char>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District> const&, unsigned int) const@plt>
    0x20eece2: mov    ebx,eax
    0x20eece4: xor    ebp,ebp
    0x20eece6: cmp    r15d,0xffffffff
    0x20eecea: je     20eed2d
    0x20eecec: cmp    ebx,0xffffffff
    0x20eecef: je     20eed2d
    0x20eecf1: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x20eecf6: lea    rdx,[rip+0xd25a99]        # 2e14796 <std::__1::piecewise_construct+0x1>
    0x20eecfd: mov    edi,0x18
    0x20eed02: mov    ecx,0x269
    0x20eed07: mov    r8d,0x33
    0x20eed0d: xor    r9d,r9d
    0x20eed10: mov    esi,eax
    0x20eed12: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x20eed17: mov    rbp,rax
    0x20eed1a: mov    rdi,rbp
    0x20eed1d: call   1ecfee0 <GameCore::AI::CityHasGoodDistrictRequirement::DistrictData::DistrictData()@plt>
    0x20eed22: mov    DWORD PTR [rbp+0x10],r14d
    0x20eed26: mov    DWORD PTR [rbp+0x8],ebx
    0x20eed29: mov    DWORD PTR [rbp+0xc],r15d
    0x20eed2d: lea    rdi,[rsp+0x58]
    0x20eed32: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20eed37: mov    rax,rbp
    0x20eed3a: add    rsp,0x78
    0x20eed3e: pop    rbx
    0x20eed3f: pop    r14
    0x20eed41: pop    r15
    0x20eed43: pop    rbp
    0x20eed44: ret
    0x20eed45: jmp    20eed60
    0x20eed47: mov    rbx,rax
    0x20eed4a: lea    rdi,[rsp+0x10]
    0x20eed4f: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20eed54: mov    rdi,rbx
    0x20eed57: call   1f76d40 <_Unwind_Resume@plt>
    0x20eed5c: jmp    20eed60
    0x20eed5e: jmp    20eed60
    0x20eed60: mov    rbx,rax
    0x20eed63: lea    rdi,[rsp+0x58]
    0x20eed68: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20eed6d: mov    rdi,rbx
    0x20eed70: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x20eec00";
}
// XP2 pending 0x20eed80
bool GameCore::AI::CityHasGoodDistrictRequirement::MeetsRequirement(GameCore::AI::GameModifierAnalysis & analysis, GameCore::AI::GameRequirementAnalysis::DataPtr baseData, GameCore::AI::AiMapChanges & changes) const {
    /* XP2 assembly
    0x20eed80: push   rbp
    0x20eed81: push   r15
    0x20eed83: push   r14
    0x20eed85: push   rbx
    0x20eed86: push   rax
    0x20eed87: mov    rbx,rdx
    0x20eed8a: mov    r14,rsi
    0x20eed8d: xor    ebp,ebp
    0x20eed8f: test   rbx,rbx
    0x20eed92: je     20eedd9
    0x20eed94: mov    rdi,QWORD PTR [r14+0x70]
    0x20eed98: test   rdi,rdi
    0x20eed9b: je     20eedd9
    0x20eed9d: call   1ed2630 <GameCore::City::Instance::GetDistricts() const@plt>
    0x20eeda2: mov    esi,DWORD PTR [rbx+0x8]
    0x20eeda5: mov    edx,0x1
    0x20eedaa: mov    rdi,rax
    0x20eedad: call   1f3d9b0 <GameCore::City::Districts::GetDistrict(GameCore::DistrictTypes, bool) const@plt>
    0x20eedb2: mov    r15,rax
    0x20eedb5: test   r15,r15
    0x20eedb8: je     20eedd7
    0x20eedba: mov    esi,DWORD PTR [rbx+0xc]
    0x20eedbd: xor    ebp,ebp
    0x20eedbf: xor    edx,edx
    0x20eedc1: mov    rdi,r15
    0x20eedc4: call   1f653e0 <GameCore::District::Instance::GetAdjacencyYield(GameCore::YieldTypes, bool) const@plt>
    0x20eedc9: cmp    eax,DWORD PTR [rbx+0x10]
    0x20eedcc: jl     20eedd9
    0x20eedce: mov    QWORD PTR [r14+0x78],r15
    0x20eedd2: mov    bpl,0x1
    0x20eedd5: jmp    20eedd9
    0x20eedd7: xor    ebp,ebp
    0x20eedd9: mov    eax,ebp
    0x20eeddb: add    rsp,0x8
    0x20eeddf: pop    rbx
    0x20eede0: pop    r14
    0x20eede2: pop    r15
    0x20eede4: pop    rbp
    0x20eede5: ret
    */
    throw "TODO: reconstruct 0x20eed80";
}
// XP2 pending 0x20eedf0
GameCore::AI::GameRequirementAnalysis::DataPtr GameCore::AI::CityHasGoodDistrictRequirement::clone(GameCore::AI::GameRequirementAnalysis::DataPtr data) const {
    /* XP2 assembly
    0x20eedf0: push   r14
    0x20eedf2: push   rbx
    0x20eedf3: push   rax
    0x20eedf4: mov    r14,rsi
    0x20eedf7: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x20eedfc: lea    rdx,[rip+0xd25993]        # 2e14796 <std::__1::piecewise_construct+0x1>
    0x20eee03: mov    edi,0x18
    0x20eee08: mov    ecx,0x282
    0x20eee0d: mov    r8d,0x33
    0x20eee13: xor    r9d,r9d
    0x20eee16: mov    esi,eax
    0x20eee18: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x20eee1d: mov    rbx,rax
    0x20eee20: mov    rdi,rbx
    0x20eee23: call   1ecfee0 <GameCore::AI::CityHasGoodDistrictRequirement::DistrictData::DistrictData()@plt>
    0x20eee28: mov    eax,DWORD PTR [r14+0x10]
    0x20eee2c: mov    DWORD PTR [rbx+0x10],eax
    0x20eee2f: mov    eax,DWORD PTR [r14+0x8]
    0x20eee33: mov    DWORD PTR [rbx+0x8],eax
    0x20eee36: mov    eax,DWORD PTR [r14+0xc]
    0x20eee3a: mov    DWORD PTR [rbx+0xc],eax
    0x20eee3d: mov    rax,rbx
    0x20eee40: add    rsp,0x8
    0x20eee44: pop    rbx
    0x20eee45: pop    r14
    0x20eee47: ret
    */
    throw "TODO: reconstruct 0x20eedf0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::CityHasGoodDistrictRequirement::DistrictData
// XP2 pending 0x20f32e0
GameCore::AI::CityHasGoodDistrictRequirement::DistrictData::DistrictData() {
    /* XP2 assembly
    0x20f32e0: push   rbx
    0x20f32e1: mov    rbx,rdi
    0x20f32e4: call   1e48480 <GameCore::AI::GameRequirementAnalysis::AnalysisData::AnalysisData()@plt>
    0x20f32e9: mov    rax,QWORD PTR [rip+0x1a262e8]        # 3b195d8 <vtable for GameCore::AI::CityHasGoodDistrictRequirement::DistrictData+0x103df0>
    0x20f32f0: add    rax,0x10
    0x20f32f4: mov    QWORD PTR [rbx],rax
    0x20f32f7: pop    rbx
    0x20f32f8: ret
    */
    throw "TODO: reconstruct 0x20f32e0";
}
// XP2 pending 0x20f3a00
GameCore::AI::CityHasGoodDistrictRequirement::DistrictData::~DistrictData() {
    /* XP2 assembly
    0x20f3a00: push   rbx
    0x20f3a01: mov    rbx,rdi
    0x20f3a04: call   1e244e0 <GameCore::AI::GameRequirementAnalysis::AnalysisData::~AnalysisData()@plt>
    0x20f3a09: mov    rdi,rbx
    0x20f3a0c: pop    rbx
    0x20f3a0d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x20f3a00";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::CityHasGovernorRequirement
// XP2 pending 0x20eebb0
GameCore::AI::GameRequirementAnalysis::DataPtr GameCore::AI::CityHasGovernorRequirement::InitializeData(const GameEffects::Arguments & arguments, const GameEffects::ArgumentList & newArguments) const {
    /* XP2 assembly
    0x20eebb0: xor    eax,eax
    0x20eebb2: ret
    */
    throw "TODO: reconstruct 0x20eebb0";
}
// XP2 pending 0x20eebc0
bool GameCore::AI::CityHasGovernorRequirement::MeetsRequirement(GameCore::AI::GameModifierAnalysis & analysis, GameCore::AI::GameRequirementAnalysis::DataPtr data, GameCore::AI::AiMapChanges & changes) const {
    /* XP2 assembly
    0x20eebc0: push   rbx
    0x20eebc1: mov    rbx,rsi
    0x20eebc4: mov    rdi,QWORD PTR [rbx+0x70]
    0x20eebc8: test   rdi,rdi
    0x20eebcb: je     20eebf5
    0x20eebcd: mov    al,0x1
    0x20eebcf: cmp    DWORD PTR [rbx+0x24],0xffffffff
    0x20eebd3: jne    20eebf7
    0x20eebd5: call   1ed4ef0 <GameCore::City::IInstance::GetOwner() const@plt>
    0x20eebda: mov    edi,eax
    0x20eebdc: call   1fa9db0 <GameCore::Player::Governors::Get(GameCore::PlayerTypes)@plt>
    0x20eebe1: mov    rsi,QWORD PTR [rbx+0x70]
    0x20eebe5: mov    rdi,rax
    0x20eebe8: call   1f9e3c0 <GameCore::Player::Governors::GetAssignedGovernor(GameCore::City::Instance const*) const@plt>
    0x20eebed: test   rax,rax
    0x20eebf0: setne  al
    0x20eebf3: jmp    20eebf7
    0x20eebf5: xor    eax,eax
    0x20eebf7: pop    rbx
    0x20eebf8: ret
    */
    throw "TODO: reconstruct 0x20eebc0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::CityHasPantheonRequirement
// XP2 pending 0x20eefd0
GameCore::AI::GameRequirementAnalysis::DataPtr GameCore::AI::CityHasPantheonRequirement::InitializeData(const GameEffects::Arguments & arguments, const GameEffects::ArgumentList & newArguments) const {
    /* XP2 assembly
    0x20eefd0: xor    eax,eax
    0x20eefd2: ret
    */
    throw "TODO: reconstruct 0x20eefd0";
}
// XP2 pending 0x20eefe0
bool GameCore::AI::CityHasPantheonRequirement::MeetsRequirement(GameCore::AI::GameModifierAnalysis & analysis, GameCore::AI::GameRequirementAnalysis::DataPtr data, GameCore::AI::AiMapChanges & changes) const {
    /* XP2 assembly
    0x20eefe0: push   rbp
    0x20eefe1: push   rbx
    0x20eefe2: push   rax
    0x20eefe3: mov    rbx,rsi
    0x20eefe6: mov    rdi,QWORD PTR [rbx+0x70]
    0x20eefea: test   rdi,rdi
    0x20eefed: je     20ef013
    0x20eefef: cmp    QWORD PTR [rbx+0x80],0x0
    0x20eeff7: je     20ef013
    0x20eeff9: call   1ed4ef0 <GameCore::City::IInstance::GetOwner() const@plt>
    0x20eeffe: mov    ebp,eax
    0x20ef000: mov    rdi,QWORD PTR [rbx+0x80]
    0x20ef007: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x20ef00c: cmp    ebp,eax
    0x20ef00e: sete   al
    0x20ef011: jmp    20ef015
    0x20ef013: xor    eax,eax
    0x20ef015: add    rsp,0x8
    0x20ef019: pop    rbx
    0x20ef01a: pop    rbp
    0x20ef01b: ret
    */
    throw "TODO: reconstruct 0x20eefe0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::CityHasPopulationRequirement
// XP2 pending 0x20eee50
GameCore::AI::GameRequirementAnalysis::DataPtr GameCore::AI::CityHasPopulationRequirement::InitializeData(const GameEffects::Arguments & arguments, const GameEffects::ArgumentList & newArguments) const {
    /* XP2 assembly
    0x20eee50: push   rbp
    0x20eee51: push   rbx
    0x20eee52: sub    rsp,0x58
    0x20eee56: xorps  xmm0,xmm0
    0x20eee59: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x20eee5e: lea    rdi,[rsp+0x38]
    0x20eee63: lea    rax,[rsp+0x10]
    0x20eee68: mov    rsi,rdx
    0x20eee6b: mov    rdx,rax
    0x20eee6e: call   1f46870 <GameEffects::ArgumentProcessor::ArgumentProcessor(std::__1::vector<GameEffects::ArgumentDefinition, GameEffects::Memory::Allocator<GameEffects::ArgumentDefinition> > const&, std::__1::shared_ptr<GameEffects::IModifierObject> const&)@plt>
    0x20eee73: lea    rdi,[rsp+0x10]
    0x20eee78: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20eee7d: lea    rsi,[rip+0xda9d32]        # 2e98bb6 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3486>
    0x20eee84: lea    rdi,[rsp+0x28]
    0x20eee89: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x20eee8e: lea    rdi,[rsp+0x8]
    0x20eee93: xor    esi,esi
    0x20eee95: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20eee9a: mov    rdx,QWORD PTR [rsp+0x28]
    0x20eee9f: mov    rcx,QWORD PTR [rsp+0x30]
    0x20eeea4: lea    rdi,[rsp+0x10]
    0x20eeea9: lea    rsi,[rsp+0x38]
    0x20eeeae: lea    r8,[rsp+0x8]
    0x20eeeb3: call   1ebcf80 <GameEffects::ArgumentProcessor::GetNumericValue(eastl::basic_string_view<char>, FixedPointT<8u> const&) const@plt>
    0x20eeeb8: lea    rdi,[rsp+0x10]
    0x20eeebd: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x20eeec2: mov    ebp,eax
    0x20eeec4: test   ebp,ebp
    0x20eeec6: jle    20eeefe
    0x20eeec8: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x20eeecd: lea    rdx,[rip+0xd258c2]        # 2e14796 <std::__1::piecewise_construct+0x1>
    0x20eeed4: mov    edi,0x10
    0x20eeed9: mov    ecx,0x292
    0x20eeede: mov    r8d,0x33
    0x20eeee4: xor    r9d,r9d
    0x20eeee7: mov    esi,eax
    0x20eeee9: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x20eeeee: mov    rbx,rax
    0x20eeef1: mov    rdi,rbx
    0x20eeef4: call   1f7ee00 <GameCore::AI::CityHasPopulationRequirement::PopulationData::PopulationData()@plt>
    0x20eeef9: mov    DWORD PTR [rbx+0x8],ebp
    0x20eeefc: jmp    20eef00
    0x20eeefe: xor    ebx,ebx
    0x20eef00: lea    rdi,[rsp+0x38]
    0x20eef05: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20eef0a: mov    rax,rbx
    0x20eef0d: add    rsp,0x58
    0x20eef11: pop    rbx
    0x20eef12: pop    rbp
    0x20eef13: ret
    0x20eef14: jmp    20eef2d
    0x20eef16: mov    rbx,rax
    0x20eef19: lea    rdi,[rsp+0x10]
    0x20eef1e: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20eef23: mov    rdi,rbx
    0x20eef26: call   1f76d40 <_Unwind_Resume@plt>
    0x20eef2b: jmp    20eef2d
    0x20eef2d: mov    rbx,rax
    0x20eef30: lea    rdi,[rsp+0x38]
    0x20eef35: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20eef3a: mov    rdi,rbx
    0x20eef3d: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x20eee50";
}
// XP2 pending 0x20eef50
bool GameCore::AI::CityHasPopulationRequirement::MeetsRequirement(GameCore::AI::GameModifierAnalysis & analysis, GameCore::AI::GameRequirementAnalysis::DataPtr baseData, GameCore::AI::AiMapChanges & changes) const {
    /* XP2 assembly
    0x20eef50: push   rbx
    0x20eef51: mov    rbx,rdx
    0x20eef54: test   rbx,rbx
    0x20eef57: je     20eef70
    0x20eef59: mov    rdi,QWORD PTR [rsi+0x70]
    0x20eef5d: test   rdi,rdi
    0x20eef60: je     20eef70
    0x20eef62: call   1fb9540 <GameCore::City::Instance::GetPopulation() const@plt>
    0x20eef67: mov    ecx,eax
    0x20eef69: mov    al,0x1
    0x20eef6b: cmp    ecx,DWORD PTR [rbx+0x8]
    0x20eef6e: jge    20eef72
    0x20eef70: xor    eax,eax
    0x20eef72: pop    rbx
    0x20eef73: ret
    */
    throw "TODO: reconstruct 0x20eef50";
}
// XP2 pending 0x20eef80
GameCore::AI::GameRequirementAnalysis::DataPtr GameCore::AI::CityHasPopulationRequirement::clone(GameCore::AI::GameRequirementAnalysis::DataPtr data) const {
    /* XP2 assembly
    0x20eef80: push   r14
    0x20eef82: push   rbx
    0x20eef83: push   rax
    0x20eef84: mov    r14,rsi
    0x20eef87: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x20eef8c: lea    rdx,[rip+0xd25803]        # 2e14796 <std::__1::piecewise_construct+0x1>
    0x20eef93: mov    edi,0x10
    0x20eef98: mov    ecx,0x2a7
    0x20eef9d: mov    r8d,0x33
    0x20eefa3: xor    r9d,r9d
    0x20eefa6: mov    esi,eax
    0x20eefa8: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x20eefad: mov    rbx,rax
    0x20eefb0: mov    rdi,rbx
    0x20eefb3: call   1f7ee00 <GameCore::AI::CityHasPopulationRequirement::PopulationData::PopulationData()@plt>
    0x20eefb8: mov    eax,DWORD PTR [r14+0x8]
    0x20eefbc: mov    DWORD PTR [rbx+0x8],eax
    0x20eefbf: mov    rax,rbx
    0x20eefc2: add    rsp,0x8
    0x20eefc6: pop    rbx
    0x20eefc7: pop    r14
    0x20eefc9: ret
    */
    throw "TODO: reconstruct 0x20eef80";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::CityHasPopulationRequirement::PopulationData
// XP2 pending 0x20f3300
GameCore::AI::CityHasPopulationRequirement::PopulationData::PopulationData() {
    /* XP2 assembly
    0x20f3300: push   rbx
    0x20f3301: mov    rbx,rdi
    0x20f3304: call   1e48480 <GameCore::AI::GameRequirementAnalysis::AnalysisData::AnalysisData()@plt>
    0x20f3309: mov    rax,QWORD PTR [rip+0x1a23bf0]        # 3b16f00 <vtable for GameCore::AI::CityHasPopulationRequirement::PopulationData+0x1016d8>
    0x20f3310: add    rax,0x10
    0x20f3314: mov    QWORD PTR [rbx],rax
    0x20f3317: pop    rbx
    0x20f3318: ret
    */
    throw "TODO: reconstruct 0x20f3300";
}
// XP2 pending 0x20f3a20
GameCore::AI::CityHasPopulationRequirement::PopulationData::~PopulationData() {
    /* XP2 assembly
    0x20f3a20: push   rbx
    0x20f3a21: mov    rbx,rdi
    0x20f3a24: call   1e244e0 <GameCore::AI::GameRequirementAnalysis::AnalysisData::~AnalysisData()@plt>
    0x20f3a29: mov    rdi,rbx
    0x20f3a2c: pop    rbx
    0x20f3a2d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x20f3a20";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::CityHasReligionRequirement
// XP2 pending 0x20ef020
GameCore::AI::GameRequirementAnalysis::DataPtr GameCore::AI::CityHasReligionRequirement::InitializeData(const GameEffects::Arguments & arguments, const GameEffects::ArgumentList & newArguments) const {
    /* XP2 assembly
    0x20ef020: xor    eax,eax
    0x20ef022: ret
    */
    throw "TODO: reconstruct 0x20ef020";
}
// XP2 pending 0x20ef030
bool GameCore::AI::CityHasReligionRequirement::MeetsRequirement(GameCore::AI::GameModifierAnalysis & analysis, GameCore::AI::GameRequirementAnalysis::DataPtr data, GameCore::AI::AiMapChanges & changes) const {
    /* XP2 assembly
    0x20ef030: push   rbp
    0x20ef031: push   rbx
    0x20ef032: push   rax
    0x20ef033: mov    rbx,rsi
    0x20ef036: mov    rdi,QWORD PTR [rbx+0x70]
    0x20ef03a: test   rdi,rdi
    0x20ef03d: je     20ef05a
    0x20ef03f: mov    bpl,0x1
    0x20ef042: cmp    DWORD PTR [rbx+0x48],0xffffffff
    0x20ef046: je     20ef05c
    0x20ef048: call   1f105c0 <GameCore::City::Instance::GetReligion() const@plt>
    0x20ef04d: mov    rdi,rax
    0x20ef050: call   1fb8f20 <GameCore::City::Religion::GetMajorityReligion() const@plt>
    0x20ef055: cmp    eax,DWORD PTR [rbx+0x48]
    0x20ef058: je     20ef05c
    0x20ef05a: xor    ebp,ebp
    0x20ef05c: mov    eax,ebp
    0x20ef05e: add    rsp,0x8
    0x20ef062: pop    rbx
    0x20ef063: pop    rbp
    0x20ef064: ret
    */
    throw "TODO: reconstruct 0x20ef030";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::CityIsOwnerCapitalContinentRequirement
// XP2 pending 0x20ef070
GameCore::AI::GameRequirementAnalysis::DataPtr GameCore::AI::CityIsOwnerCapitalContinentRequirement::InitializeData(const GameEffects::Arguments & arguments, const GameEffects::ArgumentList & newArguments) const {
    /* XP2 assembly
    0x20ef070: xor    eax,eax
    0x20ef072: ret
    */
    throw "TODO: reconstruct 0x20ef070";
}
// XP2 pending 0x20ef080
bool GameCore::AI::CityIsOwnerCapitalContinentRequirement::MeetsRequirement(GameCore::AI::GameModifierAnalysis & analysis, GameCore::AI::GameRequirementAnalysis::DataPtr data, GameCore::AI::AiMapChanges & changes) const {
    /* XP2 assembly
    0x20ef080: push   rbp
    0x20ef081: push   r14
    0x20ef083: push   rbx
    0x20ef084: mov    rbx,rsi
    0x20ef087: mov    rdi,QWORD PTR [rbx+0x70]
    0x20ef08b: test   rdi,rdi
    0x20ef08e: je     20ef0e7
    0x20ef090: call   1ed4ef0 <GameCore::City::IInstance::GetOwner() const@plt>
    0x20ef095: mov    ebp,eax
    0x20ef097: cmp    ebp,0xffffffff
    0x20ef09a: je     20ef0e7
    0x20ef09c: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x20ef0a1: mov    rdi,rax
    0x20ef0a4: mov    esi,ebp
    0x20ef0a6: call   1e97ac0 <GameCore::Player::Manager::GetPlayer(GameCore::PlayerTypes)@plt>
    0x20ef0ab: mov    r14,rax
    0x20ef0ae: mov    rdi,r14
    0x20ef0b1: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x20ef0b6: mov    rdi,rax
    0x20ef0b9: call   1f14b80 <GameCore::Player::Cities::GetCapitalCity() const@plt>
    0x20ef0be: mov    bpl,0x1
    0x20ef0c1: test   rax,rax
    0x20ef0c4: je     20ef0e9
    0x20ef0c6: mov    rdi,r14
    0x20ef0c9: call   1e61db0 <GameCore::Player::Instance::GetCapitalContinent() const@plt>
    0x20ef0ce: mov    r14d,eax
    0x20ef0d1: mov    rdi,QWORD PTR [rbx+0x70]
    0x20ef0d5: call   1f8bf40 <GameCore::City::IInstance::GetPlot() const@plt>
    0x20ef0da: mov    rdi,rax
    0x20ef0dd: call   1e22400 <GameCore::Map::Plot::Instance::GetContinentType() const@plt>
    0x20ef0e2: cmp    r14d,eax
    0x20ef0e5: je     20ef0e9
    0x20ef0e7: xor    ebp,ebp
    0x20ef0e9: mov    eax,ebp
    0x20ef0eb: pop    rbx
    0x20ef0ec: pop    r14
    0x20ef0ee: pop    rbp
    0x20ef0ef: ret
    */
    throw "TODO: reconstruct 0x20ef080";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::CombatTypeMatchesRequirement
// XP2 pending 0x20ef0f0
GameCore::AI::GameRequirementAnalysis::DataPtr GameCore::AI::CombatTypeMatchesRequirement::InitializeData(const GameEffects::Arguments & arguments, const GameEffects::ArgumentList & newArguments) const {
    /* XP2 assembly
    0x20ef0f0: push   r15
    0x20ef0f2: push   r14
    0x20ef0f4: push   rbx
    0x20ef0f5: sub    rsp,0x20
    0x20ef0f9: mov    r14,rsi
    0x20ef0fc: xorps  xmm0,xmm0
    0x20ef0ff: movaps XMMWORD PTR [rsp],xmm0
    0x20ef103: mov    QWORD PTR [rsp+0x10],0x0
    0x20ef10c: lea    rbx,[rip+0xd256ec]        # 2e147ff <std::__1::piecewise_construct+0x6a>
    0x20ef113: mov    rdi,rbx
    0x20ef116: call   1efa060 <std::__1::char_traits<char>::length(char const*)@plt>
    0x20ef11b: mov    r15,rsp
    0x20ef11e: mov    rdi,r15
    0x20ef121: mov    rsi,rbx
    0x20ef124: mov    rdx,rax
    0x20ef127: call   1faa3f0 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::__init(char const*, unsigned long)@plt>
    0x20ef12c: mov    rdi,r14
    0x20ef12f: mov    rsi,r15
    0x20ef132: call   1e46080 <std::MSVC2012::Detail::_Hash<std::MSVC2012::Detail::_Umap_traits<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::MSVC2012::Detail::_Uhash_compare<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::MSVC2012::hash<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > >, std::__1::equal_to<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > > >, std::__1::allocator<std::__1::pair<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > > >, false> >::find(std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const&) const@plt>
    0x20ef137: mov    rbx,rax
    0x20ef13a: mov    rdi,rsp
    0x20ef13d: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x20ef142: mov    rdi,r14
    0x20ef145: call   1f8c740 <std::MSVC2012::Detail::_Hash<std::MSVC2012::Detail::_Umap_traits<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::MSVC2012::Detail::_Uhash_compare<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::MSVC2012::hash<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > >, std::__1::equal_to<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > > >, std::__1::allocator<std::__1::pair<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > > >, false> >::end() const@plt>
    0x20ef14a: cmp    rbx,rax
    0x20ef14d: je     20ef194
    0x20ef14f: mov    r15,rbx
    0x20ef152: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x20ef157: lea    rdx,[rip+0xd25638]        # 2e14796 <std::__1::piecewise_construct+0x1>
    0x20ef15e: mov    edi,0x10
    0x20ef163: mov    ecx,0x2ef
    0x20ef168: mov    r8d,0x33
    0x20ef16e: xor    r9d,r9d
    0x20ef171: mov    esi,eax
    0x20ef173: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x20ef178: mov    r14,rax
    0x20ef17b: mov    rdi,r14
    0x20ef17e: call   1f096a0 <GameCore::AI::CombatTypeMatchesRequirement::CombatTypeData::CombatTypeData()@plt>
    0x20ef183: add    rbx,0x28
    0x20ef187: test   BYTE PTR [r15+0x28],0x1
    0x20ef18c: jne    20ef199
    0x20ef18e: add    rbx,0x1
    0x20ef192: jmp    20ef19d
    0x20ef194: xor    r14d,r14d
    0x20ef197: jmp    20ef1a9
    0x20ef199: mov    rbx,QWORD PTR [rbx+0x10]
    0x20ef19d: mov    rdi,rbx
    0x20ef1a0: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x20ef1a5: mov    DWORD PTR [r14+0x8],eax
    0x20ef1a9: mov    rax,r14
    0x20ef1ac: add    rsp,0x20
    0x20ef1b0: pop    rbx
    0x20ef1b1: pop    r14
    0x20ef1b3: pop    r15
    0x20ef1b5: ret
    0x20ef1b6: mov    rbx,rax
    0x20ef1b9: mov    rdi,rsp
    0x20ef1bc: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x20ef1c1: mov    rdi,rbx
    0x20ef1c4: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x20ef0f0";
}
// XP2 pending 0x20ef1d0
bool GameCore::AI::CombatTypeMatchesRequirement::MeetsRequirement(GameCore::AI::GameModifierAnalysis & analysis, GameCore::AI::GameRequirementAnalysis::DataPtr data, GameCore::AI::AiMapChanges & changes) const {
    /* XP2 assembly
    0x20ef1d0: push   r15
    0x20ef1d2: push   r14
    0x20ef1d4: push   rbx
    0x20ef1d5: mov    r15,rdx
    0x20ef1d8: mov    rbx,rsi
    0x20ef1db: xor    eax,eax
    0x20ef1dd: test   r15,r15
    0x20ef1e0: je     20ef25a
    0x20ef1e2: cmp    DWORD PTR [rbx+0x5c],0xffffffff
    0x20ef1e6: je     20ef25a
    0x20ef1e8: call   1e12df0 <GameCore::Definitions::GetUnitDefinitions()@plt>
    0x20ef1ed: mov    esi,DWORD PTR [rbx+0x5c]
    0x20ef1f0: mov    rdi,rax
    0x20ef1f3: call   1f905f0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::At(unsigned int) const@plt>
    0x20ef1f8: mov    r14,rax
    0x20ef1fb: test   r14,r14
    0x20ef1fe: je     20ef258
    0x20ef200: mov    eax,DWORD PTR [r15+0x8]
    0x20ef204: cmp    eax,0x2ec4ce4d
    0x20ef209: jne    20ef21f
    0x20ef20b: mov    rdi,r14
    0x20ef20e: call   1f3f160 <GameCore::Definition::Unit::GetRangedCombat() const@plt>
    0x20ef213: mov    ecx,eax
    0x20ef215: mov    al,0x1
    0x20ef217: test   ecx,ecx
    0x20ef219: jg     20ef25a
    0x20ef21b: mov    eax,DWORD PTR [r15+0x8]
    0x20ef21f: cmp    eax,0x4fc9163d
    0x20ef224: jne    20ef236
    0x20ef226: mov    rdi,r14
    0x20ef229: call   1f2efb0 <GameCore::Definition::Unit::GetBombard() const@plt>
    0x20ef22e: mov    ecx,eax
    0x20ef230: mov    al,0x1
    0x20ef232: test   ecx,ecx
    0x20ef234: jg     20ef25a
    0x20ef236: cmp    DWORD PTR [r15+0x8],0x2ca3edd1
    0x20ef23e: jne    20ef258
    0x20ef240: mov    rdi,r14
    0x20ef243: call   1f3f160 <GameCore::Definition::Unit::GetRangedCombat() const@plt>
    0x20ef248: test   eax,eax
    0x20ef24a: jne    20ef258
    0x20ef24c: mov    rdi,r14
    0x20ef24f: call   1f2efb0 <GameCore::Definition::Unit::GetBombard() const@plt>
    0x20ef254: test   eax,eax
    0x20ef256: je     20ef260
    0x20ef258: xor    eax,eax
    0x20ef25a: pop    rbx
    0x20ef25b: pop    r14
    0x20ef25d: pop    r15
    0x20ef25f: ret
    0x20ef260: mov    al,0x1
    0x20ef262: jmp    20ef25a
    */
    throw "TODO: reconstruct 0x20ef1d0";
}
// XP2 pending 0x20ef270
GameCore::AI::GameRequirementAnalysis::DataPtr GameCore::AI::CombatTypeMatchesRequirement::clone(GameCore::AI::GameRequirementAnalysis::DataPtr data) const {
    /* XP2 assembly
    0x20ef270: push   r14
    0x20ef272: push   rbx
    0x20ef273: push   rax
    0x20ef274: mov    r14,rsi
    0x20ef277: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x20ef27c: lea    rdx,[rip+0xd25513]        # 2e14796 <std::__1::piecewise_construct+0x1>
    0x20ef283: mov    edi,0x10
    0x20ef288: mov    ecx,0x315
    0x20ef28d: mov    r8d,0x33
    0x20ef293: xor    r9d,r9d
    0x20ef296: mov    esi,eax
    0x20ef298: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x20ef29d: mov    rbx,rax
    0x20ef2a0: mov    rdi,rbx
    0x20ef2a3: call   1f096a0 <GameCore::AI::CombatTypeMatchesRequirement::CombatTypeData::CombatTypeData()@plt>
    0x20ef2a8: mov    eax,DWORD PTR [r14+0x8]
    0x20ef2ac: mov    DWORD PTR [rbx+0x8],eax
    0x20ef2af: mov    rax,rbx
    0x20ef2b2: add    rsp,0x8
    0x20ef2b6: pop    rbx
    0x20ef2b7: pop    r14
    0x20ef2b9: ret
    */
    throw "TODO: reconstruct 0x20ef270";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::CombatTypeMatchesRequirement::CombatTypeData
// XP2 pending 0x20f3330
GameCore::AI::CombatTypeMatchesRequirement::CombatTypeData::CombatTypeData() {
    /* XP2 assembly
    0x20f3330: push   rbx
    0x20f3331: mov    rbx,rdi
    0x20f3334: call   1e48480 <GameCore::AI::GameRequirementAnalysis::AnalysisData::AnalysisData()@plt>
    0x20f3339: mov    rax,QWORD PTR [rip+0x1a2ae48]        # 3b1e188 <vtable for GameCore::AI::CombatTypeMatchesRequirement::CombatTypeData+0x108920>
    0x20f3340: add    rax,0x10
    0x20f3344: mov    QWORD PTR [rbx],rax
    0x20f3347: pop    rbx
    0x20f3348: ret
    */
    throw "TODO: reconstruct 0x20f3330";
}
// XP2 pending 0x20f3a40
GameCore::AI::CombatTypeMatchesRequirement::CombatTypeData::~CombatTypeData() {
    /* XP2 assembly
    0x20f3a40: push   rbx
    0x20f3a41: mov    rbx,rdi
    0x20f3a44: call   1e244e0 <GameCore::AI::GameRequirementAnalysis::AnalysisData::~AnalysisData()@plt>
    0x20f3a49: mov    rdi,rbx
    0x20f3a4c: pop    rbx
    0x20f3a4d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x20f3a40";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::DeclaredFriendRequirement
// XP2 pending 0x20ef2c0
GameCore::AI::GameRequirementAnalysis::DataPtr GameCore::AI::DeclaredFriendRequirement::InitializeData(const GameEffects::Arguments & arguments, const GameEffects::ArgumentList & newArguments) const {
    /* XP2 assembly
    0x20ef2c0: xor    eax,eax
    0x20ef2c2: ret
    */
    throw "TODO: reconstruct 0x20ef2c0";
}
// XP2 pending 0x20ef2d0
bool GameCore::AI::DeclaredFriendRequirement::MeetsRequirement(GameCore::AI::GameModifierAnalysis & analysis, GameCore::AI::GameRequirementAnalysis::DataPtr data, GameCore::AI::AiMapChanges & changes) const {
    /* XP2 assembly
    0x20ef2d0: push   rbx
    0x20ef2d1: mov    rbx,rsi
    0x20ef2d4: mov    rdi,QWORD PTR [rbx+0x80]
    0x20ef2db: test   rdi,rdi
    0x20ef2de: je     20ef2f7
    0x20ef2e0: cmp    DWORD PTR [rbx+0x40],0xffffffff
    0x20ef2e4: je     20ef2f7
    0x20ef2e6: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x20ef2eb: mov    esi,DWORD PTR [rbx+0x40]
    0x20ef2ee: mov    rdi,rax
    0x20ef2f1: pop    rbx
    0x20ef2f2: jmp    1fb96e8 <GameCore::Player::Diplomacy::HasDeclaredFriendship(GameCore::PlayerTypes) const@plt>
    0x20ef2f7: xor    eax,eax
    0x20ef2f9: pop    rbx
    0x20ef2fa: ret
    */
    throw "TODO: reconstruct 0x20ef2d0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::DistrictMatchesRequirement
// XP2 pending 0x20ef380
GameCore::AI::GameRequirementAnalysis::DataPtr GameCore::AI::DistrictMatchesRequirement::InitializeData(const GameEffects::Arguments & arguments, const GameEffects::ArgumentList & newArguments) const {
    /* XP2 assembly
    0x20ef380: push   rbp
    0x20ef381: push   r15
    0x20ef383: push   r14
    0x20ef385: push   r13
    0x20ef387: push   r12
    0x20ef389: push   rbx
    0x20ef38a: sub    rsp,0x38
    0x20ef38e: mov    rbx,rsi
    0x20ef391: xorps  xmm0,xmm0
    0x20ef394: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x20ef399: mov    QWORD PTR [rsp+0x20],0x0
    0x20ef3a2: lea    rbp,[rip+0xe417df]        # 2f30b88 <Serialization::CurrentVersion+0x80>
    0x20ef3a9: mov    rdi,rbp
    0x20ef3ac: call   1efa060 <std::__1::char_traits<char>::length(char const*)@plt>
    0x20ef3b1: lea    r14,[rsp+0x10]
    0x20ef3b6: mov    rdi,r14
    0x20ef3b9: mov    rsi,rbp
    0x20ef3bc: mov    rdx,rax
    0x20ef3bf: call   1faa3f0 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::__init(char const*, unsigned long)@plt>
    0x20ef3c4: mov    rdi,rbx
    0x20ef3c7: mov    rsi,r14
    0x20ef3ca: call   1e46080 <std::MSVC2012::Detail::_Hash<std::MSVC2012::Detail::_Umap_traits<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::MSVC2012::Detail::_Uhash_compare<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::MSVC2012::hash<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > >, std::__1::equal_to<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > > >, std::__1::allocator<std::__1::pair<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > > >, false> >::find(std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const&) const@plt>
    0x20ef3cf: mov    QWORD PTR [rsp+0x8],rax
    0x20ef3d4: lea    rdi,[rsp+0x10]
    0x20ef3d9: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x20ef3de: mov    rdi,rbx
    0x20ef3e1: call   1f8c740 <std::MSVC2012::Detail::_Hash<std::MSVC2012::Detail::_Umap_traits<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::MSVC2012::Detail::_Uhash_compare<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::MSVC2012::hash<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > >, std::__1::equal_to<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > > >, std::__1::allocator<std::__1::pair<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > > >, false> >::end() const@plt>
    0x20ef3e6: cmp    QWORD PTR [rsp+0x8],rax
    0x20ef3eb: je     20ef49b
    0x20ef3f1: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x20ef3f6: lea    rdx,[rip+0xd25399]        # 2e14796 <std::__1::piecewise_construct+0x1>
    0x20ef3fd: mov    edi,0x10
    0x20ef402: mov    ecx,0x34b
    0x20ef407: mov    r8d,0x33
    0x20ef40d: xor    r9d,r9d
    0x20ef410: mov    esi,eax
    0x20ef412: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x20ef417: mov    r14,rax
    0x20ef41a: mov    rdi,r14
    0x20ef41d: call   1e62f50 <GameCore::AI::DistrictMatchesRequirement::DistrictTypeData::DistrictTypeData()@plt>
    0x20ef422: call   1f23800 <GameCore::Definitions::GetDistrictDefinitions()@plt>
    0x20ef427: mov    r15,rax
    0x20ef42a: mov    rdi,r15
    0x20ef42d: call   1f93850 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District>::begin() const@plt>
    0x20ef432: mov    rbx,rax
    0x20ef435: mov    rdi,r15
    0x20ef438: call   1ea9e00 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District>::end() const@plt>
    0x20ef43d: mov    r12,rax
    0x20ef440: lea    rax,[rsp+0x8]
    0x20ef445: mov    QWORD PTR [rsp+0x10],rax
    0x20ef44a: cmp    rbx,r12
    0x20ef44d: je     20ef480
    0x20ef44f: lea    r13,[rsp+0x10]
    0x20ef454: lea    rbp,[rsp+0x30]
    0x20ef459: nop    DWORD PTR [rax+0x0]
    0x20ef460: mov    rax,QWORD PTR [rbx]
    0x20ef463: mov    QWORD PTR [rsp+0x30],rax
    0x20ef468: mov    rdi,r13
    0x20ef46b: mov    rsi,rbp
    0x20ef46e: call   20f2dc0 <GameCore::AI::DistrictMatchesRequirement::InitializeData(std::MSVC2012::unordered_map<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::MSVC2012::hash<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > >, std::__1::equal_to<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > >, std::__1::allocator<std::__1::pair<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > > > > const&, std::__1::vector<GameEffects::ArgumentDefinition, GameEffects::Memory::Allocator<GameEffects::ArgumentDefinition> > const&) const::$_10::operator()(GameCore::Definition::District const* const&) const>
    0x20ef473: test   al,al
    0x20ef475: jne    20ef480
    0x20ef477: add    rbx,0x8
    0x20ef47b: cmp    r12,rbx
    0x20ef47e: jne    20ef460
    0x20ef480: mov    rdi,r15
    0x20ef483: call   1ea9e00 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District>::end() const@plt>
    0x20ef488: cmp    rbx,rax
    0x20ef48b: je     20ef49e
    0x20ef48d: mov    rdi,QWORD PTR [rbx]
    0x20ef490: call   1f3df00 <GameCore::Definition::District::GetCollectionIndex() const@plt>
    0x20ef495: mov    DWORD PTR [r14+0x8],eax
    0x20ef499: jmp    20ef49e
    0x20ef49b: xor    r14d,r14d
    0x20ef49e: mov    rax,r14
    0x20ef4a1: add    rsp,0x38
    0x20ef4a5: pop    rbx
    0x20ef4a6: pop    r12
    0x20ef4a8: pop    r13
    0x20ef4aa: pop    r14
    0x20ef4ac: pop    r15
    0x20ef4ae: pop    rbp
    0x20ef4af: ret
    0x20ef4b0: mov    rbx,rax
    0x20ef4b3: lea    rdi,[rsp+0x10]
    0x20ef4b8: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x20ef4bd: mov    rdi,rbx
    0x20ef4c0: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x20ef380";
}
// XP2 pending 0x20ef4d0
bool GameCore::AI::DistrictMatchesRequirement::MeetsRequirement(GameCore::AI::GameModifierAnalysis & analysis, GameCore::AI::GameRequirementAnalysis::DataPtr data, GameCore::AI::AiMapChanges & changes) const {
    /* XP2 assembly
    0x20ef4d0: push   rbx
    0x20ef4d1: mov    rbx,rdx
    0x20ef4d4: test   rbx,rbx
    0x20ef4d7: je     20ef4f9
    0x20ef4d9: mov    rdi,QWORD PTR [rsi+0x78]
    0x20ef4dd: test   rdi,rdi
    0x20ef4e0: je     20ef4e9
    0x20ef4e2: call   1fb92a0 <GameCore::District::Instance::GetType() const@plt>
    0x20ef4e7: jmp    20ef4f1
    0x20ef4e9: mov    eax,DWORD PTR [rsi+0x1c]
    0x20ef4ec: cmp    eax,0xffffffff
    0x20ef4ef: je     20ef4f9
    0x20ef4f1: cmp    eax,DWORD PTR [rbx+0x8]
    0x20ef4f4: sete   al
    0x20ef4f7: jmp    20ef4fb
    0x20ef4f9: xor    eax,eax
    0x20ef4fb: pop    rbx
    0x20ef4fc: ret
    */
    throw "TODO: reconstruct 0x20ef4d0";
}
// XP2 pending 0x20ef500
GameCore::AI::GameRequirementAnalysis::DataPtr GameCore::AI::DistrictMatchesRequirement::clone(GameCore::AI::GameRequirementAnalysis::DataPtr data) const {
    /* XP2 assembly
    0x20ef500: push   r14
    0x20ef502: push   rbx
    0x20ef503: push   rax
    0x20ef504: mov    r14,rsi
    0x20ef507: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x20ef50c: lea    rdx,[rip+0xd25283]        # 2e14796 <std::__1::piecewise_construct+0x1>
    0x20ef513: mov    edi,0x10
    0x20ef518: mov    ecx,0x36e
    0x20ef51d: mov    r8d,0x33
    0x20ef523: xor    r9d,r9d
    0x20ef526: mov    esi,eax
    0x20ef528: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x20ef52d: mov    rbx,rax
    0x20ef530: mov    rdi,rbx
    0x20ef533: call   1e62f50 <GameCore::AI::DistrictMatchesRequirement::DistrictTypeData::DistrictTypeData()@plt>
    0x20ef538: mov    eax,DWORD PTR [r14+0x8]
    0x20ef53c: mov    DWORD PTR [rbx+0x8],eax
    0x20ef53f: mov    rax,rbx
    0x20ef542: add    rsp,0x8
    0x20ef546: pop    rbx
    0x20ef547: pop    r14
    0x20ef549: ret
    */
    throw "TODO: reconstruct 0x20ef500";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::DistrictMatchesRequirement::DistrictTypeData
// XP2 pending 0x20f3350
GameCore::AI::DistrictMatchesRequirement::DistrictTypeData::DistrictTypeData() {
    /* XP2 assembly
    0x20f3350: push   rbx
    0x20f3351: mov    rbx,rdi
    0x20f3354: call   1e48480 <GameCore::AI::GameRequirementAnalysis::AnalysisData::AnalysisData()@plt>
    0x20f3359: mov    rax,QWORD PTR [rip+0x1a17a38]        # 3b0ad98 <vtable for GameCore::AI::DistrictMatchesRequirement::DistrictTypeData+0xf54f0>
    0x20f3360: add    rax,0x10
    0x20f3364: mov    QWORD PTR [rbx],rax
    0x20f3367: pop    rbx
    0x20f3368: ret
    */
    throw "TODO: reconstruct 0x20f3350";
}
// XP2 pending 0x20f3a60
GameCore::AI::DistrictMatchesRequirement::DistrictTypeData::~DistrictTypeData() {
    /* XP2 assembly
    0x20f3a60: push   rbx
    0x20f3a61: mov    rbx,rdi
    0x20f3a64: call   1e244e0 <GameCore::AI::GameRequirementAnalysis::AnalysisData::~AnalysisData()@plt>
    0x20f3a69: mov    rdi,rbx
    0x20f3a6c: pop    rbx
    0x20f3a6d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x20f3a60";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::HadFriendlyMeetingRequirement
// XP2 pending 0x20ef300
GameCore::AI::GameRequirementAnalysis::DataPtr GameCore::AI::HadFriendlyMeetingRequirement::InitializeData(const GameEffects::Arguments & arguments, const GameEffects::ArgumentList & newArguments) const {
    /* XP2 assembly
    0x20ef300: xor    eax,eax
    0x20ef302: ret
    */
    throw "TODO: reconstruct 0x20ef300";
}
// XP2 pending 0x20ef310
bool GameCore::AI::HadFriendlyMeetingRequirement::MeetsRequirement(GameCore::AI::GameModifierAnalysis & analysis, GameCore::AI::GameRequirementAnalysis::DataPtr data, GameCore::AI::AiMapChanges & changes) const {
    /* XP2 assembly
    0x20ef310: push   rbx
    0x20ef311: mov    rbx,rsi
    0x20ef314: mov    rdi,QWORD PTR [rbx+0x80]
    0x20ef31b: test   rdi,rdi
    0x20ef31e: je     20ef337
    0x20ef320: cmp    DWORD PTR [rbx+0x40],0xffffffff
    0x20ef324: je     20ef337
    0x20ef326: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x20ef32b: mov    esi,DWORD PTR [rbx+0x40]
    0x20ef32e: mov    rdi,rax
    0x20ef331: pop    rbx
    0x20ef332: jmp    1ef8140 <GameCore::Player::Diplomacy::HadFriendlyMeeting(GameCore::PlayerTypes) const@plt>
    0x20ef337: xor    eax,eax
    0x20ef339: pop    rbx
    0x20ef33a: ret
    */
    throw "TODO: reconstruct 0x20ef310";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::HasDelegationRequirement
// XP2 pending 0x20ef340
GameCore::AI::GameRequirementAnalysis::DataPtr GameCore::AI::HasDelegationRequirement::InitializeData(const GameEffects::Arguments & arguments, const GameEffects::ArgumentList & newArguments) const {
    /* XP2 assembly
    0x20ef340: xor    eax,eax
    0x20ef342: ret
    */
    throw "TODO: reconstruct 0x20ef340";
}
// XP2 pending 0x20ef350
bool GameCore::AI::HasDelegationRequirement::MeetsRequirement(GameCore::AI::GameModifierAnalysis & analysis, GameCore::AI::GameRequirementAnalysis::DataPtr data, GameCore::AI::AiMapChanges & changes) const {
    /* XP2 assembly
    0x20ef350: push   rbx
    0x20ef351: mov    rbx,rsi
    0x20ef354: mov    rdi,QWORD PTR [rbx+0x80]
    0x20ef35b: test   rdi,rdi
    0x20ef35e: je     20ef377
    0x20ef360: cmp    DWORD PTR [rbx+0x40],0xffffffff
    0x20ef364: je     20ef377
    0x20ef366: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x20ef36b: mov    esi,DWORD PTR [rbx+0x40]
    0x20ef36e: mov    rdi,rax
    0x20ef371: pop    rbx
    0x20ef372: jmp    1fb8800 <GameCore::Player::Diplomacy::HasDelegationAt(GameCore::PlayerTypes) const@plt>
    0x20ef377: xor    eax,eax
    0x20ef379: pop    rbx
    0x20ef37a: ret
    */
    throw "TODO: reconstruct 0x20ef350";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::HasDenouncedRequirement
// XP2 pending 0x20ef550
GameCore::AI::GameRequirementAnalysis::DataPtr GameCore::AI::HasDenouncedRequirement::InitializeData(const GameEffects::Arguments & arguments, const GameEffects::ArgumentList & newArguments) const {
    /* XP2 assembly
    0x20ef550: xor    eax,eax
    0x20ef552: ret
    */
    throw "TODO: reconstruct 0x20ef550";
}
// XP2 pending 0x20ef560
bool GameCore::AI::HasDenouncedRequirement::MeetsRequirement(GameCore::AI::GameModifierAnalysis & analysis, GameCore::AI::GameRequirementAnalysis::DataPtr data, GameCore::AI::AiMapChanges & changes) const {
    /* XP2 assembly
    0x20ef560: push   rbx
    0x20ef561: mov    rbx,rsi
    0x20ef564: mov    rdi,QWORD PTR [rbx+0x80]
    0x20ef56b: test   rdi,rdi
    0x20ef56e: je     20ef587
    0x20ef570: cmp    DWORD PTR [rbx+0x40],0xffffffff
    0x20ef574: je     20ef587
    0x20ef576: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x20ef57b: mov    esi,DWORD PTR [rbx+0x40]
    0x20ef57e: mov    rdi,rax
    0x20ef581: pop    rbx
    0x20ef582: jmp    1ec31a0 <GameCore::Player::Diplomacy::HasDenounced(GameCore::PlayerTypes) const@plt>
    0x20ef587: xor    eax,eax
    0x20ef589: pop    rbx
    0x20ef58a: ret
    */
    throw "TODO: reconstruct 0x20ef560";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::IsMetRequirement
// XP2 pending 0x20f3830
GameCore::AI::GameRequirementAnalysis::DataPtr GameCore::AI::IsMetRequirement::InitializeData(const GameEffects::Arguments & arguments, const GameEffects::ArgumentList & newArguments) const {
    /* XP2 assembly
    0x20f3830: xor    eax,eax
    0x20f3832: ret
    */
    throw "TODO: reconstruct 0x20f3830";
}
// XP2 pending 0x20f3840
bool GameCore::AI::IsMetRequirement::MeetsRequirement(GameCore::AI::GameModifierAnalysis & analysis, GameCore::AI::GameRequirementAnalysis::DataPtr data, GameCore::AI::AiMapChanges & changes) const {
    /* XP2 assembly
    0x20f3840: mov    al,0x1
    0x20f3842: ret
    */
    throw "TODO: reconstruct 0x20f3840";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::IsNotMetRequirement
// XP2 pending 0x20f3850
GameCore::AI::GameRequirementAnalysis::DataPtr GameCore::AI::IsNotMetRequirement::InitializeData(const GameEffects::Arguments & arguments, const GameEffects::ArgumentList & newArguments) const {
    /* XP2 assembly
    0x20f3850: xor    eax,eax
    0x20f3852: ret
    */
    throw "TODO: reconstruct 0x20f3850";
}
// XP2 pending 0x20f3860
bool GameCore::AI::IsNotMetRequirement::MeetsRequirement(GameCore::AI::GameModifierAnalysis & analysis, GameCore::AI::GameRequirementAnalysis::DataPtr data, GameCore::AI::AiMapChanges & changes) const {
    /* XP2 assembly
    0x20f3860: xor    eax,eax
    0x20f3862: ret
    */
    throw "TODO: reconstruct 0x20f3860";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::NearCultureBorderRequirement
// XP2 pending 0x20ef590
GameCore::AI::GameRequirementAnalysis::DataPtr GameCore::AI::NearCultureBorderRequirement::InitializeData(const GameEffects::Arguments & arguments, const GameEffects::ArgumentList & newArguments) const {
    /* XP2 assembly
    0x20ef590: push   r15
    0x20ef592: push   r14
    0x20ef594: push   r13
    0x20ef596: push   r12
    0x20ef598: push   rbx
    0x20ef599: sub    rsp,0x20
    0x20ef59d: mov    rbx,rsi
    0x20ef5a0: xorps  xmm0,xmm0
    0x20ef5a3: movaps XMMWORD PTR [rsp],xmm0
    0x20ef5a7: mov    QWORD PTR [rsp+0x10],0x0
    0x20ef5b0: lea    r14,[rip+0xd25253]        # 2e1480a <std::__1::piecewise_construct+0x75>
    0x20ef5b7: mov    rdi,r14
    0x20ef5ba: call   1efa060 <std::__1::char_traits<char>::length(char const*)@plt>
    0x20ef5bf: mov    r15,rsp
    0x20ef5c2: mov    rdi,r15
    0x20ef5c5: mov    rsi,r14
    0x20ef5c8: mov    rdx,rax
    0x20ef5cb: call   1faa3f0 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::__init(char const*, unsigned long)@plt>
    0x20ef5d0: mov    rdi,rbx
    0x20ef5d3: mov    rsi,r15
    0x20ef5d6: call   1e46080 <std::MSVC2012::Detail::_Hash<std::MSVC2012::Detail::_Umap_traits<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::MSVC2012::Detail::_Uhash_compare<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::MSVC2012::hash<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > >, std::__1::equal_to<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > > >, std::__1::allocator<std::__1::pair<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > > >, false> >::find(std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const&) const@plt>
    0x20ef5db: mov    r12,rax
    0x20ef5de: mov    rdi,rsp
    0x20ef5e1: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x20ef5e6: xorps  xmm0,xmm0
    0x20ef5e9: movaps XMMWORD PTR [rsp],xmm0
    0x20ef5ed: mov    QWORD PTR [rsp+0x10],0x0
    0x20ef5f6: lea    r14,[rip+0xd2521d]        # 2e1481a <std::__1::piecewise_construct+0x85>
    0x20ef5fd: mov    rdi,r14
    0x20ef600: call   1efa060 <std::__1::char_traits<char>::length(char const*)@plt>
    0x20ef605: mov    r15,rsp
    0x20ef608: mov    rdi,r15
    0x20ef60b: mov    rsi,r14
    0x20ef60e: mov    rdx,rax
    0x20ef611: call   1faa3f0 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::__init(char const*, unsigned long)@plt>
    0x20ef616: mov    rdi,rbx
    0x20ef619: mov    rsi,r15
    0x20ef61c: call   1e46080 <std::MSVC2012::Detail::_Hash<std::MSVC2012::Detail::_Umap_traits<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::MSVC2012::Detail::_Uhash_compare<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::MSVC2012::hash<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > >, std::__1::equal_to<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > > >, std::__1::allocator<std::__1::pair<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > > >, false> >::find(std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const&) const@plt>
    0x20ef621: mov    r14,rax
    0x20ef624: mov    rdi,rsp
    0x20ef627: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x20ef62c: mov    rdi,rbx
    0x20ef62f: call   1f8c740 <std::MSVC2012::Detail::_Hash<std::MSVC2012::Detail::_Umap_traits<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::MSVC2012::Detail::_Uhash_compare<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::MSVC2012::hash<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > >, std::__1::equal_to<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > > >, std::__1::allocator<std::__1::pair<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > > >, false> >::end() const@plt>
    0x20ef634: cmp    r12,rax
    0x20ef637: je     20ef68d
    0x20ef639: mov    rdi,rbx
    0x20ef63c: call   1f8c740 <std::MSVC2012::Detail::_Hash<std::MSVC2012::Detail::_Umap_traits<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::MSVC2012::Detail::_Uhash_compare<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::MSVC2012::hash<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > >, std::__1::equal_to<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > > >, std::__1::allocator<std::__1::pair<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > > >, false> >::end() const@plt>
    0x20ef641: cmp    r14,rax
    0x20ef644: je     20ef68d
    0x20ef646: mov    rbx,r12
    0x20ef649: mov    r13,r14
    0x20ef64c: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x20ef651: lea    rdx,[rip+0xd2513e]        # 2e14796 <std::__1::piecewise_construct+0x1>
    0x20ef658: mov    edi,0x10
    0x20ef65d: mov    ecx,0x389
    0x20ef662: mov    r8d,0x33
    0x20ef668: xor    r9d,r9d
    0x20ef66b: mov    esi,eax
    0x20ef66d: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x20ef672: mov    r15,rax
    0x20ef675: mov    rdi,r15
    0x20ef678: call   1f7b5e0 <GameCore::AI::NearCultureBorderRequirement::CultureBorderData::CultureBorderData()@plt>
    0x20ef67d: add    r12,0x28
    0x20ef681: test   BYTE PTR [rbx+0x28],0x1
    0x20ef685: jne    20ef692
    0x20ef687: add    r12,0x1
    0x20ef68b: jmp    20ef697
    0x20ef68d: xor    r15d,r15d
    0x20ef690: jmp    20ef6d2
    0x20ef692: mov    r12,QWORD PTR [r12+0x10]
    0x20ef697: xor    esi,esi
    0x20ef699: mov    edx,0xa
    0x20ef69e: mov    rdi,r12
    0x20ef6a1: call   1f3d7d0 <Platform::strtol(char const*, char**, int)@plt>
    0x20ef6a6: mov    DWORD PTR [r15+0x8],eax
    0x20ef6aa: add    r14,0x28
    0x20ef6ae: test   BYTE PTR [r13+0x28],0x1
    0x20ef6b3: jne    20ef6bb
    0x20ef6b5: add    r14,0x1
    0x20ef6b9: jmp    20ef6bf
    0x20ef6bb: mov    r14,QWORD PTR [r14+0x10]
    0x20ef6bf: xor    esi,esi
    0x20ef6c1: mov    edx,0xa
    0x20ef6c6: mov    rdi,r14
    0x20ef6c9: call   1f3d7d0 <Platform::strtol(char const*, char**, int)@plt>
    0x20ef6ce: mov    DWORD PTR [r15+0xc],eax
    0x20ef6d2: mov    rax,r15
    0x20ef6d5: add    rsp,0x20
    0x20ef6d9: pop    rbx
    0x20ef6da: pop    r12
    0x20ef6dc: pop    r13
    0x20ef6de: pop    r14
    0x20ef6e0: pop    r15
    0x20ef6e2: ret
    0x20ef6e3: jmp    20ef6e5
    0x20ef6e5: mov    rbx,rax
    0x20ef6e8: mov    rdi,rsp
    0x20ef6eb: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x20ef6f0: mov    rdi,rbx
    0x20ef6f3: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x20ef590";
}
// XP2 pending 0x20ef700
bool GameCore::AI::NearCultureBorderRequirement::MeetsRequirement(GameCore::AI::GameModifierAnalysis & analysis, GameCore::AI::GameRequirementAnalysis::DataPtr data, GameCore::AI::AiMapChanges & changes) const {
    /* XP2 assembly
    0x20ef700: push   rbp
    0x20ef701: push   r15
    0x20ef703: push   r14
    0x20ef705: push   r13
    0x20ef707: push   r12
    0x20ef709: push   rbx
    0x20ef70a: sub    rsp,0x48
    0x20ef70e: mov    QWORD PTR [rsp+0x8],rdx
    0x20ef713: mov    rbx,rsi
    0x20ef716: cmp    QWORD PTR [rbx+0x80],0x0
    0x20ef71e: je     20ef83a
    0x20ef724: cmp    QWORD PTR [rsp+0x8],0x0
    0x20ef72a: je     20ef83a
    0x20ef730: cmp    DWORD PTR [rbx+0x40],0xffffffff
    0x20ef734: je     20ef83a
    0x20ef73a: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x20ef73f: mov    QWORD PTR [rsp+0x18],rax
    0x20ef744: mov    rdi,QWORD PTR [rbx+0x80]
    0x20ef74b: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x20ef750: mov    r13d,eax
    0x20ef753: mov    rdi,QWORD PTR [rbx+0x80]
    0x20ef75a: call   1e1c4f0 <GameCore::Player::Instance::GetTargets() const@plt>
    0x20ef75f: mov    rdi,rax
    0x20ef762: call   1ef03a0 <GameCore::AI::Targets::GetKnowledgeBase() const@plt>
    0x20ef767: mov    esi,DWORD PTR [rbx+0x40]
    0x20ef76a: mov    rdi,rax
    0x20ef76d: call   1e32040 <GameCore::AI::CivKnowledge::GetArmyKnowledge(GameCore::PlayerTypes) const@plt>
    0x20ef772: mov    rbp,rax
    0x20ef775: mov    rdi,rbp
    0x20ef778: call   1e9fc80 <GameCore::AI::ArmyKnowledge::begin() const@plt>
    0x20ef77d: mov    rbx,rax
    0x20ef780: mov    rdi,rbp
    0x20ef783: call   1e25620 <GameCore::AI::ArmyKnowledge::end() const@plt>
    0x20ef788: mov    QWORD PTR [rsp+0x10],rax
    0x20ef78d: xor    r15d,r15d
    0x20ef790: cmp    rbx,rax
    0x20ef793: je     20ef82d
    0x20ef799: lea    rbp,[rsp+0x38]
    0x20ef79e: xchg   ax,ax
    0x20ef7a0: mov    rdi,rbx
    0x20ef7a3: call   1e55300 <Types::Vector<GameCore::AI::UnitInfo, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x20ef7a8: mov    r12,rax
    0x20ef7ab: mov    rdi,rbx
    0x20ef7ae: call   1e047d0 <Types::Vector<GameCore::AI::UnitInfo, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x20ef7b3: mov    r14,rax
    0x20ef7b6: cmp    r12,r14
    0x20ef7b9: je     20ef81e
    0x20ef7bb: nop    DWORD PTR [rax+rax*1+0x0]
    0x20ef7c0: cmp    DWORD PTR [r12+0xc],0x2
    0x20ef7c6: ja     20ef815
    0x20ef7c8: mov    esi,DWORD PTR [r12+0x10]
    0x20ef7cd: mov    edx,DWORD PTR [r12+0x14]
    0x20ef7d2: mov    rdi,rbp
    0x20ef7d5: call   1e23f30 <HEXVec_i::HEXVec_i(int, int)@plt>
    0x20ef7da: mov    BYTE PTR [rsp+0x7],0x0
    0x20ef7df: lea    rax,[rsp+0x7]
    0x20ef7e4: mov    QWORD PTR [rsp+0x20],rax
    0x20ef7e9: mov    rax,QWORD PTR [rsp+0x18]
    0x20ef7ee: mov    QWORD PTR [rsp+0x28],rax
    0x20ef7f3: mov    DWORD PTR [rsp+0x30],r13d
    0x20ef7f8: mov    rax,QWORD PTR [rsp+0x8]
    0x20ef7fd: mov    esi,DWORD PTR [rax+0x8]
    0x20ef800: mov    rdi,rbp
    0x20ef803: lea    rdx,[rsp+0x20]
    0x20ef808: call   20ef850 <void Hex::EnumerateNeighborhood<GameCore::AI::NearCultureBorderRequirement::MeetsRequirement(GameCore::AI::GameModifierAnalysis&, GameCore::AI::GameRequirementAnalysis::AnalysisData const*, Types::Vector<GameCore::AI::AiMapChange, Types::LinearAlloc::Default<1u, 0u> >&) const::$_11>(HEXVec_i const&, unsigned int, GameCore::AI::NearCultureBorderRequirement::MeetsRequirement(GameCore::AI::GameModifierAnalysis&, GameCore::AI::GameRequirementAnalysis::AnalysisData const*, Types::Vector<GameCore::AI::AiMapChange, Types::LinearAlloc::Default<1u, 0u> >&) const::$_11&)>
    0x20ef80d: movzx  eax,BYTE PTR [rsp+0x7]
    0x20ef812: add    r15d,eax
    0x20ef815: add    r12,0x20
    0x20ef819: cmp    r14,r12
    0x20ef81c: jne    20ef7c0
    0x20ef81e: add    rbx,0x18
    0x20ef822: cmp    rbx,QWORD PTR [rsp+0x10]
    0x20ef827: jne    20ef7a0
    0x20ef82d: mov    al,0x1
    0x20ef82f: mov    rcx,QWORD PTR [rsp+0x8]
    0x20ef834: cmp    r15d,DWORD PTR [rcx+0xc]
    0x20ef838: jge    20ef83c
    0x20ef83a: xor    eax,eax
    0x20ef83c: add    rsp,0x48
    0x20ef840: pop    rbx
    0x20ef841: pop    r12
    0x20ef843: pop    r13
    0x20ef845: pop    r14
    0x20ef847: pop    r15
    0x20ef849: pop    rbp
    0x20ef84a: ret
    */
    throw "TODO: reconstruct 0x20ef700";
}
// XP2 pending 0x20ef9e0
GameCore::AI::GameRequirementAnalysis::DataPtr GameCore::AI::NearCultureBorderRequirement::clone(GameCore::AI::GameRequirementAnalysis::DataPtr data) const {
    /* XP2 assembly
    0x20ef9e0: push   r14
    0x20ef9e2: push   rbx
    0x20ef9e3: push   rax
    0x20ef9e4: mov    r14,rsi
    0x20ef9e7: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x20ef9ec: lea    rdx,[rip+0xd24da3]        # 2e14796 <std::__1::piecewise_construct+0x1>
    0x20ef9f3: mov    edi,0x10
    0x20ef9f8: mov    ecx,0x3ba
    0x20ef9fd: mov    r8d,0x33
    0x20efa03: xor    r9d,r9d
    0x20efa06: mov    esi,eax
    0x20efa08: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x20efa0d: mov    rbx,rax
    0x20efa10: mov    rdi,rbx
    0x20efa13: call   1f7b5e0 <GameCore::AI::NearCultureBorderRequirement::CultureBorderData::CultureBorderData()@plt>
    0x20efa18: mov    eax,DWORD PTR [r14+0x8]
    0x20efa1c: mov    DWORD PTR [rbx+0x8],eax
    0x20efa1f: mov    eax,DWORD PTR [r14+0xc]
    0x20efa23: mov    DWORD PTR [rbx+0xc],eax
    0x20efa26: mov    rax,rbx
    0x20efa29: add    rsp,0x8
    0x20efa2d: pop    rbx
    0x20efa2e: pop    r14
    0x20efa30: ret
    */
    throw "TODO: reconstruct 0x20ef9e0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::NearCultureBorderRequirement::CultureBorderData
// XP2 pending 0x20f3370
GameCore::AI::NearCultureBorderRequirement::CultureBorderData::CultureBorderData() {
    /* XP2 assembly
    0x20f3370: push   rbx
    0x20f3371: mov    rbx,rdi
    0x20f3374: call   1e48480 <GameCore::AI::GameRequirementAnalysis::AnalysisData::AnalysisData()@plt>
    0x20f3379: mov    rax,QWORD PTR [rip+0x1a166c0]        # 3b09a40 <vtable for GameCore::AI::NearCultureBorderRequirement::CultureBorderData+0xf4158>
    0x20f3380: add    rax,0x10
    0x20f3384: mov    QWORD PTR [rbx],rax
    0x20f3387: pop    rbx
    0x20f3388: ret
    */
    throw "TODO: reconstruct 0x20f3370";
}
// XP2 pending 0x20f3a80
GameCore::AI::NearCultureBorderRequirement::CultureBorderData::~CultureBorderData() {
    /* XP2 assembly
    0x20f3a80: push   rbx
    0x20f3a81: mov    rbx,rdi
    0x20f3a84: call   1e244e0 <GameCore::AI::GameRequirementAnalysis::AnalysisData::~AnalysisData()@plt>
    0x20f3a89: mov    rdi,rbx
    0x20f3a8c: pop    rbx
    0x20f3a8d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x20f3a80";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::NeverMetRequirement
// XP2 pending 0x20f3870
GameCore::AI::GameRequirementAnalysis::DataPtr GameCore::AI::NeverMetRequirement::InitializeData(const GameEffects::Arguments & arguments, const GameEffects::ArgumentList & newArguments) const {
    /* XP2 assembly
    0x20f3870: xor    eax,eax
    0x20f3872: ret
    */
    throw "TODO: reconstruct 0x20f3870";
}
// XP2 pending 0x20f3880
bool GameCore::AI::NeverMetRequirement::MeetsRequirement(GameCore::AI::GameModifierAnalysis & analysis, GameCore::AI::GameRequirementAnalysis::DataPtr data, GameCore::AI::AiMapChanges & changes) const {
    /* XP2 assembly
    0x20f3880: xor    eax,eax
    0x20f3882: ret
    */
    throw "TODO: reconstruct 0x20f3880";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::OpponentIsBarbarianRequirement
// XP2 pending 0x20efa40
GameCore::AI::GameRequirementAnalysis::DataPtr GameCore::AI::OpponentIsBarbarianRequirement::InitializeData(const GameEffects::Arguments & arguments, const GameEffects::ArgumentList & newArguments) const {
    /* XP2 assembly
    0x20efa40: xor    eax,eax
    0x20efa42: ret
    */
    throw "TODO: reconstruct 0x20efa40";
}
// XP2 pending 0x20efa50
bool GameCore::AI::OpponentIsBarbarianRequirement::MeetsRequirement(GameCore::AI::GameModifierAnalysis & analysis, GameCore::AI::GameRequirementAnalysis::DataPtr data, GameCore::AI::AiMapChanges & changes) const {
    /* XP2 assembly
    0x20efa50: push   rax
    0x20efa51: mov    edi,DWORD PTR [rsi+0x40]
    0x20efa54: cmp    edi,0xffffffff
    0x20efa57: je     20efa67
    0x20efa59: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x20efa5e: mov    rdi,rax
    0x20efa61: pop    rax
    0x20efa62: jmp    1f6ea20 <GameCore::Player::Instance::IsBarbarian() const@plt>
    0x20efa67: mov    al,0x1
    0x20efa69: pop    rcx
    0x20efa6a: ret
    */
    throw "TODO: reconstruct 0x20efa50";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::OpponentIsDistrictRequirement
// XP2 pending 0x20efa70
GameCore::AI::GameRequirementAnalysis::DataPtr GameCore::AI::OpponentIsDistrictRequirement::InitializeData(const GameEffects::Arguments & arguments, const GameEffects::ArgumentList & newArguments) const {
    /* XP2 assembly
    0x20efa70: xor    eax,eax
    0x20efa72: ret
    */
    throw "TODO: reconstruct 0x20efa70";
}
// XP2 pending 0x20efa80
bool GameCore::AI::OpponentIsDistrictRequirement::MeetsRequirement(GameCore::AI::GameModifierAnalysis & analysis, GameCore::AI::GameRequirementAnalysis::DataPtr data, GameCore::AI::AiMapChanges & changes) const {
    /* XP2 assembly
    0x20efa80: cmp    QWORD PTR [rsi+0x78],0x0
    0x20efa85: setne  al
    0x20efa88: ret
    */
    throw "TODO: reconstruct 0x20efa80";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::OpponentIsFortifiedRequirement
// XP2 pending 0x20efa90
GameCore::AI::GameRequirementAnalysis::DataPtr GameCore::AI::OpponentIsFortifiedRequirement::InitializeData(const GameEffects::Arguments & arguments, const GameEffects::ArgumentList & newArguments) const {
    /* XP2 assembly
    0x20efa90: xor    eax,eax
    0x20efa92: ret
    */
    throw "TODO: reconstruct 0x20efa90";
}
// XP2 pending 0x20efaa0
bool GameCore::AI::OpponentIsFortifiedRequirement::MeetsRequirement(GameCore::AI::GameModifierAnalysis & analysis, GameCore::AI::GameRequirementAnalysis::DataPtr data, GameCore::AI::AiMapChanges & changes) const {
    /* XP2 assembly
    0x20efaa0: push   rax
    0x20efaa1: mov    rdi,QWORD PTR [rsi+0x90]
    0x20efaa8: test   rdi,rdi
    0x20efaab: je     20efab9
    0x20efaad: call   1f58db0 <GameCore::Unit::Instance::GetFortifyTurns() const@plt>
    0x20efab2: test   eax,eax
    0x20efab4: setg   al
    0x20efab7: jmp    20efabb
    0x20efab9: xor    eax,eax
    0x20efabb: pop    rcx
    0x20efabc: ret
    */
    throw "TODO: reconstruct 0x20efaa0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::OpponentPromotionClassRequirement
// XP2 pending 0x20efac0
GameCore::AI::GameRequirementAnalysis::DataPtr GameCore::AI::OpponentPromotionClassRequirement::InitializeData(const GameEffects::Arguments & arguments, const GameEffects::ArgumentList & newArguments) const {
    /* XP2 assembly
    0x20efac0: push   rbp
    0x20efac1: push   r14
    0x20efac3: push   rbx
    0x20efac4: sub    rsp,0x20
    0x20efac8: mov    rbp,rsi
    0x20efacb: xorps  xmm0,xmm0
    0x20eface: movaps XMMWORD PTR [rsp],xmm0
    0x20efad2: mov    QWORD PTR [rsp+0x10],0x0
    0x20efadb: lea    rbx,[rip+0xd1b4f4]        # 2e0afd6 <typeinfo name for GameCore::AI::GameCollectionAnalysis+0x236>
    0x20efae2: mov    rdi,rbx
    0x20efae5: call   1efa060 <std::__1::char_traits<char>::length(char const*)@plt>
    0x20efaea: mov    r14,rsp
    0x20efaed: mov    rdi,r14
    0x20efaf0: mov    rsi,rbx
    0x20efaf3: mov    rdx,rax
    0x20efaf6: call   1faa3f0 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::__init(char const*, unsigned long)@plt>
    0x20efafb: mov    rdi,rbp
    0x20efafe: mov    rsi,r14
    0x20efb01: call   1e46080 <std::MSVC2012::Detail::_Hash<std::MSVC2012::Detail::_Umap_traits<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::MSVC2012::Detail::_Uhash_compare<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::MSVC2012::hash<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > >, std::__1::equal_to<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > > >, std::__1::allocator<std::__1::pair<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > > >, false> >::find(std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const&) const@plt>
    0x20efb06: mov    rbx,rax
    0x20efb09: mov    rdi,rsp
    0x20efb0c: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x20efb11: mov    rdi,rbp
    0x20efb14: call   1f8c740 <std::MSVC2012::Detail::_Hash<std::MSVC2012::Detail::_Umap_traits<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::MSVC2012::Detail::_Uhash_compare<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::MSVC2012::hash<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > >, std::__1::equal_to<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > > >, std::__1::allocator<std::__1::pair<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > > >, false> >::end() const@plt>
    0x20efb19: cmp    rbx,rax
    0x20efb1c: je     20efb64
    0x20efb1e: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x20efb23: mov    ebp,eax
    0x20efb25: lea    rdx,[rip+0xd24c6a]        # 2e14796 <std::__1::piecewise_construct+0x1>
    0x20efb2c: mov    edi,0x10
    0x20efb31: mov    ecx,0x3e5
    0x20efb36: mov    r8d,0x33
    0x20efb3c: xor    r9d,r9d
    0x20efb3f: mov    esi,ebp
    0x20efb41: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x20efb46: mov    r14,rax
    0x20efb49: mov    rdi,r14
    0x20efb4c: call   1e1ff50 <GameCore::AI::OpponentPromotionClassRequirement::PromotionClassData::PromotionClassData()@plt>
    0x20efb51: mov    rax,rbx
    0x20efb54: add    rbx,0x28
    0x20efb58: test   BYTE PTR [rax+0x28],0x1
    0x20efb5c: jne    20efb69
    0x20efb5e: add    rbx,0x1
    0x20efb62: jmp    20efb6d
    0x20efb64: xor    r14d,r14d
    0x20efb67: jmp    20efb7c
    0x20efb69: mov    rbx,QWORD PTR [rbx+0x10]
    0x20efb6d: mov    rdi,r14
    0x20efb70: add    rdi,0x8
    0x20efb74: mov    rsi,rbx
    0x20efb77: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x20efb7c: mov    rax,r14
    0x20efb7f: add    rsp,0x20
    0x20efb83: pop    rbx
    0x20efb84: pop    r14
    0x20efb86: pop    rbp
    0x20efb87: ret
    0x20efb88: mov    rbx,rax
    0x20efb8b: lea    rdx,[rip+0xd24c04]        # 2e14796 <std::__1::piecewise_construct+0x1>
    0x20efb92: mov    ecx,0x3e5
    0x20efb97: mov    r8d,0x33
    0x20efb9d: xor    r9d,r9d
    0x20efba0: mov    rdi,r14
    0x20efba3: mov    esi,ebp
    0x20efba5: call   1e29870 <operator delete(void*, int, char const*, int, int, int)@plt>
    0x20efbaa: mov    rdi,rbx
    0x20efbad: call   1f76d40 <_Unwind_Resume@plt>
    0x20efbb2: mov    rbx,rax
    0x20efbb5: mov    rdi,rsp
    0x20efbb8: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x20efbbd: mov    rdi,rbx
    0x20efbc0: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x20efac0";
}
// XP2 pending 0x20efbd0
bool GameCore::AI::OpponentPromotionClassRequirement::MeetsRequirement(GameCore::AI::GameModifierAnalysis & analysis, GameCore::AI::GameRequirementAnalysis::DataPtr data, GameCore::AI::AiMapChanges & changes) const {
    /* XP2 assembly
    0x20efbd0: push   r14
    0x20efbd2: push   rbx
    0x20efbd3: push   rax
    0x20efbd4: mov    r14,rdx
    0x20efbd7: mov    rbx,rsi
    0x20efbda: test   r14,r14
    0x20efbdd: je     20efc18
    0x20efbdf: cmp    DWORD PTR [rbx+0x5c],0xffffffff
    0x20efbe3: je     20efc18
    0x20efbe5: call   1e12df0 <GameCore::Definitions::GetUnitDefinitions()@plt>
    0x20efbea: mov    esi,DWORD PTR [rbx+0x5c]
    0x20efbed: mov    rdi,rax
    0x20efbf0: call   1f905f0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::At(unsigned int) const@plt>
    0x20efbf5: test   rax,rax
    0x20efbf8: je     20efc18
    0x20efbfa: mov    rdi,rax
    0x20efbfd: call   1f61e90 <GameCore::Definition::Unit::GetPromotionClass() const@plt>
    0x20efc02: add    r14,0x8
    0x20efc06: mov    rdi,rax
    0x20efc09: mov    rsi,r14
    0x20efc0c: add    rsp,0x8
    0x20efc10: pop    rbx
    0x20efc11: pop    r14
    0x20efc13: jmp    1e62a70 <String::operator==(char const*, String::Base<(String::Encoding)0> const&)@plt>
    0x20efc18: xor    eax,eax
    0x20efc1a: add    rsp,0x8
    0x20efc1e: pop    rbx
    0x20efc1f: pop    r14
    0x20efc21: ret
    */
    throw "TODO: reconstruct 0x20efbd0";
}
// XP2 pending 0x20efc30
GameCore::AI::GameRequirementAnalysis::DataPtr GameCore::AI::OpponentPromotionClassRequirement::clone(GameCore::AI::GameRequirementAnalysis::DataPtr data) const {
    /* XP2 assembly
    0x20efc30: push   rbp
    0x20efc31: push   r14
    0x20efc33: push   rbx
    0x20efc34: mov    rbx,rsi
    0x20efc37: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x20efc3c: mov    r14d,eax
    0x20efc3f: lea    rdx,[rip+0xd24b50]        # 2e14796 <std::__1::piecewise_construct+0x1>
    0x20efc46: mov    edi,0x10
    0x20efc4b: mov    ecx,0x3fd
    0x20efc50: mov    r8d,0x33
    0x20efc56: xor    r9d,r9d
    0x20efc59: mov    esi,r14d
    0x20efc5c: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x20efc61: mov    rbp,rax
    0x20efc64: mov    rdi,rbp
    0x20efc67: call   1e1ff50 <GameCore::AI::OpponentPromotionClassRequirement::PromotionClassData::PromotionClassData()@plt>
    0x20efc6c: add    rbx,0x8
    0x20efc70: mov    rdi,rbp
    0x20efc73: add    rdi,0x8
    0x20efc77: mov    rsi,rbx
    0x20efc7a: call   1ec8340 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x20efc7f: mov    rax,rbp
    0x20efc82: pop    rbx
    0x20efc83: pop    r14
    0x20efc85: pop    rbp
    0x20efc86: ret
    0x20efc87: mov    rbx,rax
    0x20efc8a: lea    rdx,[rip+0xd24b05]        # 2e14796 <std::__1::piecewise_construct+0x1>
    0x20efc91: mov    ecx,0x3fd
    0x20efc96: mov    r8d,0x33
    0x20efc9c: xor    r9d,r9d
    0x20efc9f: mov    rdi,rbp
    0x20efca2: mov    esi,r14d
    0x20efca5: call   1e29870 <operator delete(void*, int, char const*, int, int, int)@plt>
    0x20efcaa: mov    rdi,rbx
    0x20efcad: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x20efc30";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::OpponentPromotionClassRequirement::PromotionClassData
// XP2 pending 0x20f33c0
GameCore::AI::OpponentPromotionClassRequirement::PromotionClassData::PromotionClassData() {
    /* XP2 assembly
    0x20f33c0: push   r14
    0x20f33c2: push   rbx
    0x20f33c3: push   rax
    0x20f33c4: mov    rbx,rdi
    0x20f33c7: call   1e48480 <GameCore::AI::GameRequirementAnalysis::AnalysisData::AnalysisData()@plt>
    0x20f33cc: mov    rax,QWORD PTR [rip+0x1a282dd]        # 3b1b6b0 <vtable for GameCore::AI::OpponentPromotionClassRequirement::PromotionClassData+0x105d88>
    0x20f33d3: add    rax,0x10
    0x20f33d7: mov    QWORD PTR [rbx],rax
    0x20f33da: lea    rdi,[rbx+0x8]
    0x20f33de: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x20f33e3: add    rsp,0x8
    0x20f33e7: pop    rbx
    0x20f33e8: pop    r14
    0x20f33ea: ret
    0x20f33eb: mov    r14,rax
    0x20f33ee: mov    rdi,rbx
    0x20f33f1: call   1e244e0 <GameCore::AI::GameRequirementAnalysis::AnalysisData::~AnalysisData()@plt>
    0x20f33f6: mov    rdi,r14
    0x20f33f9: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x20f33c0";
}
// XP2 pending 0x20f3aa0
GameCore::AI::OpponentPromotionClassRequirement::PromotionClassData::~PromotionClassData() {
    /* XP2 assembly
    0x20f3aa0: push   rbx
    0x20f3aa1: mov    rbx,rdi
    0x20f3aa4: mov    rax,QWORD PTR [rip+0x1a27c05]        # 3b1b6b0 <vtable for GameCore::AI::OpponentPromotionClassRequirement::PromotionClassData+0x105d88>
    0x20f3aab: add    rax,0x10
    0x20f3aaf: mov    QWORD PTR [rbx],rax
    0x20f3ab2: lea    rdi,[rbx+0x8]
    0x20f3ab6: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x20f3abb: mov    rdi,rbx
    0x20f3abe: pop    rbx
    0x20f3abf: jmp    1e244e0 <GameCore::AI::GameRequirementAnalysis::AnalysisData::~AnalysisData()@plt>
    */
    throw "TODO: reconstruct 0x20f3aa0";
}
// XP2 pending 0x20f3ad0
GameCore::AI::OpponentPromotionClassRequirement::PromotionClassData::~PromotionClassData() {
    /* XP2 assembly
    0x20f3ad0: push   rbx
    0x20f3ad1: mov    rbx,rdi
    0x20f3ad4: call   1f49260 <GameCore::AI::OpponentPromotionClassRequirement::PromotionClassData::~PromotionClassData()@plt>
    0x20f3ad9: mov    rdi,rbx
    0x20f3adc: pop    rbx
    0x20f3add: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x20f3ad0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::OpponentUnitDomainRequirement
// XP2 pending 0x20efe70
GameCore::AI::GameRequirementAnalysis::DataPtr GameCore::AI::OpponentUnitDomainRequirement::InitializeData(const GameEffects::Arguments & arguments, const GameEffects::ArgumentList & newArguments) const {
    /* XP2 assembly
    0x20efe70: push   r15
    0x20efe72: push   r14
    0x20efe74: push   rbx
    0x20efe75: sub    rsp,0x20
    0x20efe79: mov    r14,rsi
    0x20efe7c: xorps  xmm0,xmm0
    0x20efe7f: movaps XMMWORD PTR [rsp],xmm0
    0x20efe83: mov    QWORD PTR [rsp+0x10],0x0
    0x20efe8c: lea    rbx,[rip+0xd1afae]        # 2e0ae41 <typeinfo name for GameCore::AI::GameCollectionAnalysis+0xa1>
    0x20efe93: mov    rdi,rbx
    0x20efe96: call   1efa060 <std::__1::char_traits<char>::length(char const*)@plt>
    0x20efe9b: mov    r15,rsp
    0x20efe9e: mov    rdi,r15
    0x20efea1: mov    rsi,rbx
    0x20efea4: mov    rdx,rax
    0x20efea7: call   1faa3f0 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::__init(char const*, unsigned long)@plt>
    0x20efeac: mov    rdi,r14
    0x20efeaf: mov    rsi,r15
    0x20efeb2: call   1e46080 <std::MSVC2012::Detail::_Hash<std::MSVC2012::Detail::_Umap_traits<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::MSVC2012::Detail::_Uhash_compare<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::MSVC2012::hash<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > >, std::__1::equal_to<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > > >, std::__1::allocator<std::__1::pair<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > > >, false> >::find(std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const&) const@plt>
    0x20efeb7: mov    rbx,rax
    0x20efeba: mov    rdi,rsp
    0x20efebd: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x20efec2: mov    rdi,r14
    0x20efec5: call   1f8c740 <std::MSVC2012::Detail::_Hash<std::MSVC2012::Detail::_Umap_traits<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::MSVC2012::Detail::_Uhash_compare<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::MSVC2012::hash<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > >, std::__1::equal_to<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > > >, std::__1::allocator<std::__1::pair<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > > >, false> >::end() const@plt>
    0x20efeca: cmp    rbx,rax
    0x20efecd: je     20eff14
    0x20efecf: mov    r15,rbx
    0x20efed2: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x20efed7: lea    rdx,[rip+0xd248b8]        # 2e14796 <std::__1::piecewise_construct+0x1>
    0x20efede: mov    edi,0x10
    0x20efee3: mov    ecx,0x431
    0x20efee8: mov    r8d,0x33
    0x20efeee: xor    r9d,r9d
    0x20efef1: mov    esi,eax
    0x20efef3: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x20efef8: mov    r14,rax
    0x20efefb: mov    rdi,r14
    0x20efefe: call   1ee33d0 <GameCore::AI::OpponentUnitDomainRequirement::UnitDomainData::UnitDomainData()@plt>
    0x20eff03: add    rbx,0x28
    0x20eff07: test   BYTE PTR [r15+0x28],0x1
    0x20eff0c: jne    20eff19
    0x20eff0e: add    rbx,0x1
    0x20eff12: jmp    20eff1d
    0x20eff14: xor    r14d,r14d
    0x20eff17: jmp    20eff29
    0x20eff19: mov    rbx,QWORD PTR [rbx+0x10]
    0x20eff1d: mov    rdi,rbx
    0x20eff20: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x20eff25: mov    DWORD PTR [r14+0x8],eax
    0x20eff29: mov    rax,r14
    0x20eff2c: add    rsp,0x20
    0x20eff30: pop    rbx
    0x20eff31: pop    r14
    0x20eff33: pop    r15
    0x20eff35: ret
    0x20eff36: mov    rbx,rax
    0x20eff39: mov    rdi,rsp
    0x20eff3c: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x20eff41: mov    rdi,rbx
    0x20eff44: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x20efe70";
}
// XP2 pending 0x20eff50
bool GameCore::AI::OpponentUnitDomainRequirement::MeetsRequirement(GameCore::AI::GameModifierAnalysis & analysis, GameCore::AI::GameRequirementAnalysis::DataPtr data, GameCore::AI::AiMapChanges & changes) const {
    /* XP2 assembly
    0x20eff50: push   r14
    0x20eff52: push   rbx
    0x20eff53: push   rax
    0x20eff54: mov    rbx,rdx
    0x20eff57: mov    r14,rsi
    0x20eff5a: test   rbx,rbx
    0x20eff5d: je     20eff80
    0x20eff5f: call   1e12df0 <GameCore::Definitions::GetUnitDefinitions()@plt>
    0x20eff64: mov    esi,DWORD PTR [r14+0x5c]
    0x20eff68: mov    rdi,rax
    0x20eff6b: call   1f905f0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::At(unsigned int) const@plt>
    0x20eff70: mov    rdi,rax
    0x20eff73: call   1f5fe00 <GameCore::Definition::Unit::GetDomainHash() const@plt>
    0x20eff78: cmp    eax,DWORD PTR [rbx+0x8]
    0x20eff7b: sete   al
    0x20eff7e: jmp    20eff82
    0x20eff80: xor    eax,eax
    0x20eff82: add    rsp,0x8
    0x20eff86: pop    rbx
    0x20eff87: pop    r14
    0x20eff89: ret
    */
    throw "TODO: reconstruct 0x20eff50";
}
// XP2 pending 0x20eff90
GameCore::AI::GameRequirementAnalysis::DataPtr GameCore::AI::OpponentUnitDomainRequirement::clone(GameCore::AI::GameRequirementAnalysis::DataPtr data) const {
    /* XP2 assembly
    0x20eff90: push   r14
    0x20eff92: push   rbx
    0x20eff93: push   rax
    0x20eff94: mov    r14,rsi
    0x20eff97: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x20eff9c: lea    rdx,[rip+0xd247f3]        # 2e14796 <std::__1::piecewise_construct+0x1>
    0x20effa3: mov    edi,0x10
    0x20effa8: mov    ecx,0x444
    0x20effad: mov    r8d,0x33
    0x20effb3: xor    r9d,r9d
    0x20effb6: mov    esi,eax
    0x20effb8: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x20effbd: mov    rbx,rax
    0x20effc0: mov    rdi,rbx
    0x20effc3: call   1ee33d0 <GameCore::AI::OpponentUnitDomainRequirement::UnitDomainData::UnitDomainData()@plt>
    0x20effc8: mov    eax,DWORD PTR [r14+0x8]
    0x20effcc: mov    DWORD PTR [rbx+0x8],eax
    0x20effcf: mov    rax,rbx
    0x20effd2: add    rsp,0x8
    0x20effd6: pop    rbx
    0x20effd7: pop    r14
    0x20effd9: ret
    */
    throw "TODO: reconstruct 0x20eff90";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::OpponentUnitDomainRequirement::UnitDomainData
// XP2 pending 0x20f3450
GameCore::AI::OpponentUnitDomainRequirement::UnitDomainData::UnitDomainData() {
    /* XP2 assembly
    0x20f3450: push   rbx
    0x20f3451: mov    rbx,rdi
    0x20f3454: call   1e48480 <GameCore::AI::GameRequirementAnalysis::AnalysisData::AnalysisData()@plt>
    0x20f3459: mov    rax,QWORD PTR [rip+0x1a21bb0]        # 3b15010 <vtable for GameCore::AI::OpponentUnitDomainRequirement::UnitDomainData+0xff668>
    0x20f3460: add    rax,0x10
    0x20f3464: mov    QWORD PTR [rbx],rax
    0x20f3467: pop    rbx
    0x20f3468: ret
    */
    throw "TODO: reconstruct 0x20f3450";
}
// XP2 pending 0x20f3b10
GameCore::AI::OpponentUnitDomainRequirement::UnitDomainData::~UnitDomainData() {
    /* XP2 assembly
    0x20f3b10: push   rbx
    0x20f3b11: mov    rbx,rdi
    0x20f3b14: call   1e244e0 <GameCore::AI::GameRequirementAnalysis::AnalysisData::~AnalysisData()@plt>
    0x20f3b19: mov    rdi,rbx
    0x20f3b1c: pop    rbx
    0x20f3b1d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x20f3b10";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::OpponentUnitTypeRequirement
// XP2 pending 0x20efcc0
GameCore::AI::GameRequirementAnalysis::DataPtr GameCore::AI::OpponentUnitTypeRequirement::InitializeData(const GameEffects::Arguments & arguments, const GameEffects::ArgumentList & newArguments) const {
    /* XP2 assembly
    0x20efcc0: push   r15
    0x20efcc2: push   r14
    0x20efcc4: push   r13
    0x20efcc6: push   r12
    0x20efcc8: push   rbx
    0x20efcc9: sub    rsp,0x20
    0x20efccd: mov    rbx,rsi
    0x20efcd0: xorps  xmm0,xmm0
    0x20efcd3: movaps XMMWORD PTR [rsp],xmm0
    0x20efcd7: mov    QWORD PTR [rsp+0x10],0x0
    0x20efce0: lea    r14,[rip+0xe19d93]        # 2f09a7a <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x21a>
    0x20efce7: mov    rdi,r14
    0x20efcea: call   1efa060 <std::__1::char_traits<char>::length(char const*)@plt>
    0x20efcef: mov    r15,rsp
    0x20efcf2: mov    rdi,r15
    0x20efcf5: mov    rsi,r14
    0x20efcf8: mov    rdx,rax
    0x20efcfb: call   1faa3f0 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::__init(char const*, unsigned long)@plt>
    0x20efd00: mov    rdi,rbx
    0x20efd03: mov    rsi,r15
    0x20efd06: call   1e46080 <std::MSVC2012::Detail::_Hash<std::MSVC2012::Detail::_Umap_traits<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::MSVC2012::Detail::_Uhash_compare<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::MSVC2012::hash<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > >, std::__1::equal_to<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > > >, std::__1::allocator<std::__1::pair<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > > >, false> >::find(std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const&) const@plt>
    0x20efd0b: mov    r15,rax
    0x20efd0e: mov    rdi,rsp
    0x20efd11: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x20efd16: mov    rdi,rbx
    0x20efd19: call   1f8c740 <std::MSVC2012::Detail::_Hash<std::MSVC2012::Detail::_Umap_traits<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::MSVC2012::Detail::_Uhash_compare<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::MSVC2012::hash<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > >, std::__1::equal_to<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > > >, std::__1::allocator<std::__1::pair<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > > >, false> >::end() const@plt>
    0x20efd1e: cmp    r15,rax
    0x20efd21: je     20efdcc
    0x20efd27: call   1e12df0 <GameCore::Definitions::GetUnitDefinitions()@plt>
    0x20efd2c: mov    r14,rax
    0x20efd2f: mov    rdi,r14
    0x20efd32: call   1f2fb40 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::begin() const@plt>
    0x20efd37: mov    rbx,rax
    0x20efd3a: mov    rdi,r14
    0x20efd3d: call   1fb51e0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::end() const@plt>
    0x20efd42: mov    r12,rax
    0x20efd45: mov    QWORD PTR [rsp],r15
    0x20efd49: cmp    rbx,r12
    0x20efd4c: je     20efd80
    0x20efd4e: mov    r15,rsp
    0x20efd51: lea    r13,[rsp+0x18]
    0x20efd56: cs nop WORD PTR [rax+rax*1+0x0]
    0x20efd60: mov    rax,QWORD PTR [rbx]
    0x20efd63: mov    QWORD PTR [rsp+0x18],rax
    0x20efd68: mov    rdi,r15
    0x20efd6b: mov    rsi,r13
    0x20efd6e: call   20f2e90 <GameCore::AI::OpponentUnitTypeRequirement::InitializeData(std::MSVC2012::unordered_map<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::MSVC2012::hash<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > >, std::__1::equal_to<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > >, std::__1::allocator<std::__1::pair<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > > > > const&, std::__1::vector<GameEffects::ArgumentDefinition, GameEffects::Memory::Allocator<GameEffects::ArgumentDefinition> > const&) const::$_12::operator()(GameCore::Definition::Unit const* const&) const>
    0x20efd73: test   al,al
    0x20efd75: jne    20efd80
    0x20efd77: add    rbx,0x8
    0x20efd7b: cmp    r12,rbx
    0x20efd7e: jne    20efd60
    0x20efd80: mov    rdi,r14
    0x20efd83: call   1fb51e0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::end() const@plt>
    0x20efd88: cmp    rbx,rax
    0x20efd8b: je     20efdcc
    0x20efd8d: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x20efd92: lea    rdx,[rip+0xd249fd]        # 2e14796 <std::__1::piecewise_construct+0x1>
    0x20efd99: mov    edi,0x10
    0x20efd9e: mov    ecx,0x412
    0x20efda3: mov    r8d,0x33
    0x20efda9: xor    r9d,r9d
    0x20efdac: mov    esi,eax
    0x20efdae: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x20efdb3: mov    r14,rax
    0x20efdb6: mov    rdi,r14
    0x20efdb9: call   1f56110 <GameCore::AI::OpponentUnitTypeRequirement::UnitTypeData::UnitTypeData()@plt>
    0x20efdbe: mov    rdi,QWORD PTR [rbx]
    0x20efdc1: call   1f94000 <GameCore::Definition::Unit::GetCollectionIndex() const@plt>
    0x20efdc6: mov    DWORD PTR [r14+0x8],eax
    0x20efdca: jmp    20efdcf
    0x20efdcc: xor    r14d,r14d
    0x20efdcf: mov    rax,r14
    0x20efdd2: add    rsp,0x20
    0x20efdd6: pop    rbx
    0x20efdd7: pop    r12
    0x20efdd9: pop    r13
    0x20efddb: pop    r14
    0x20efddd: pop    r15
    0x20efddf: ret
    0x20efde0: mov    rbx,rax
    0x20efde3: mov    rdi,rsp
    0x20efde6: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x20efdeb: mov    rdi,rbx
    0x20efdee: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x20efcc0";
}
// XP2 pending 0x20efe00
bool GameCore::AI::OpponentUnitTypeRequirement::MeetsRequirement(GameCore::AI::GameModifierAnalysis & analysis, GameCore::AI::GameRequirementAnalysis::DataPtr data, GameCore::AI::AiMapChanges & changes) const {
    /* XP2 assembly
    0x20efe00: test   rdx,rdx
    0x20efe03: je     20efe0f
    0x20efe05: mov    eax,DWORD PTR [rsi+0x5c]
    0x20efe08: cmp    eax,DWORD PTR [rdx+0x8]
    0x20efe0b: sete   al
    0x20efe0e: ret
    0x20efe0f: xor    eax,eax
    0x20efe11: ret
    */
    throw "TODO: reconstruct 0x20efe00";
}
// XP2 pending 0x20efe20
GameCore::AI::GameRequirementAnalysis::DataPtr GameCore::AI::OpponentUnitTypeRequirement::clone(GameCore::AI::GameRequirementAnalysis::DataPtr data) const {
    /* XP2 assembly
    0x20efe20: push   r14
    0x20efe22: push   rbx
    0x20efe23: push   rax
    0x20efe24: mov    r14,rsi
    0x20efe27: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x20efe2c: lea    rdx,[rip+0xd24963]        # 2e14796 <std::__1::piecewise_construct+0x1>
    0x20efe33: mov    edi,0x10
    0x20efe38: mov    ecx,0x425
    0x20efe3d: mov    r8d,0x33
    0x20efe43: xor    r9d,r9d
    0x20efe46: mov    esi,eax
    0x20efe48: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x20efe4d: mov    rbx,rax
    0x20efe50: mov    rdi,rbx
    0x20efe53: call   1f56110 <GameCore::AI::OpponentUnitTypeRequirement::UnitTypeData::UnitTypeData()@plt>
    0x20efe58: mov    eax,DWORD PTR [r14+0x8]
    0x20efe5c: mov    DWORD PTR [rbx+0x8],eax
    0x20efe5f: mov    rax,rbx
    0x20efe62: add    rsp,0x8
    0x20efe66: pop    rbx
    0x20efe67: pop    r14
    0x20efe69: ret
    */
    throw "TODO: reconstruct 0x20efe20";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::OpponentUnitTypeRequirement::UnitTypeData
// XP2 pending 0x20f3430
GameCore::AI::OpponentUnitTypeRequirement::UnitTypeData::UnitTypeData() {
    /* XP2 assembly
    0x20f3430: push   rbx
    0x20f3431: mov    rbx,rdi
    0x20f3434: call   1e48480 <GameCore::AI::GameRequirementAnalysis::AnalysisData::AnalysisData()@plt>
    0x20f3439: mov    rax,QWORD PTR [rip+0x1a264b8]        # 3b198f8 <vtable for GameCore::AI::OpponentUnitTypeRequirement::UnitTypeData+0x103f90>
    0x20f3440: add    rax,0x10
    0x20f3444: mov    QWORD PTR [rbx],rax
    0x20f3447: pop    rbx
    0x20f3448: ret
    */
    throw "TODO: reconstruct 0x20f3430";
}
// XP2 pending 0x20f3af0
GameCore::AI::OpponentUnitTypeRequirement::UnitTypeData::~UnitTypeData() {
    /* XP2 assembly
    0x20f3af0: push   rbx
    0x20f3af1: mov    rbx,rdi
    0x20f3af4: call   1e244e0 <GameCore::AI::GameRequirementAnalysis::AnalysisData::~AnalysisData()@plt>
    0x20f3af9: mov    rdi,rbx
    0x20f3afc: pop    rbx
    0x20f3afd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x20f3af0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::PlayerAtPeaceRequirement
// XP2 pending 0x20f0000
GameCore::AI::GameRequirementAnalysis::DataPtr GameCore::AI::PlayerAtPeaceRequirement::InitializeData(const GameEffects::Arguments & arguments, const GameEffects::ArgumentList & newArguments) const {
    /* XP2 assembly
    0x20f0000: xor    eax,eax
    0x20f0002: ret
    */
    throw "TODO: reconstruct 0x20f0000";
}
// XP2 pending 0x20f0010
bool GameCore::AI::PlayerAtPeaceRequirement::MeetsRequirement(GameCore::AI::GameModifierAnalysis & analysis, GameCore::AI::GameRequirementAnalysis::DataPtr data, GameCore::AI::AiMapChanges & changes) const {
    /* XP2 assembly
    0x20f0010: push   rbx
    0x20f0011: mov    rbx,rsi
    0x20f0014: mov    rdi,QWORD PTR [rbx+0x80]
    0x20f001b: test   rdi,rdi
    0x20f001e: je     20f003a
    0x20f0020: cmp    DWORD PTR [rbx+0x40],0xffffffff
    0x20f0024: je     20f003a
    0x20f0026: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x20f002b: mov    esi,DWORD PTR [rbx+0x40]
    0x20f002e: mov    rdi,rax
    0x20f0031: call   1fb8b98 <GameCore::Player::Diplomacy::IsAtWarWith(GameCore::PlayerTypes) const@plt>
    0x20f0036: xor    al,0x1
    0x20f0038: jmp    20f003c
    0x20f003a: xor    eax,eax
    0x20f003c: pop    rbx
    0x20f003d: ret
    */
    throw "TODO: reconstruct 0x20f0010";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::PlayerAttackingRequirement
// XP2 pending 0x20effe0
GameCore::AI::GameRequirementAnalysis::DataPtr GameCore::AI::PlayerAttackingRequirement::InitializeData(const GameEffects::Arguments & arguments, const GameEffects::ArgumentList & newArguments) const {
    /* XP2 assembly
    0x20effe0: xor    eax,eax
    0x20effe2: ret
    */
    throw "TODO: reconstruct 0x20effe0";
}
// XP2 pending 0x20efff0
bool GameCore::AI::PlayerAttackingRequirement::MeetsRequirement(GameCore::AI::GameModifierAnalysis & analysis, GameCore::AI::GameRequirementAnalysis::DataPtr data, GameCore::AI::AiMapChanges & changes) const {
    /* XP2 assembly
    0x20efff0: mov    al,0x1
    0x20efff2: ret
    */
    throw "TODO: reconstruct 0x20efff0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::PlayerGaveInfluenceRequirement
// XP2 pending 0x20f0720
GameCore::AI::GameRequirementAnalysis::DataPtr GameCore::AI::PlayerGaveInfluenceRequirement::InitializeData(const GameEffects::Arguments & arguments, const GameEffects::ArgumentList & newArguments) const {
    /* XP2 assembly
    0x20f0720: push   r15
    0x20f0722: push   r14
    0x20f0724: push   rbx
    0x20f0725: sub    rsp,0x20
    0x20f0729: mov    r14,rsi
    0x20f072c: xorps  xmm0,xmm0
    0x20f072f: movaps XMMWORD PTR [rsp],xmm0
    0x20f0733: mov    QWORD PTR [rsp+0x10],0x0
    0x20f073c: lea    rbx,[rip+0xd240e0]        # 2e14823 <std::__1::piecewise_construct+0x8e>
    0x20f0743: mov    rdi,rbx
    0x20f0746: call   1efa060 <std::__1::char_traits<char>::length(char const*)@plt>
    0x20f074b: mov    r15,rsp
    0x20f074e: mov    rdi,r15
    0x20f0751: mov    rsi,rbx
    0x20f0754: mov    rdx,rax
    0x20f0757: call   1faa3f0 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::__init(char const*, unsigned long)@plt>
    0x20f075c: mov    rdi,r14
    0x20f075f: mov    rsi,r15
    0x20f0762: call   1e46080 <std::MSVC2012::Detail::_Hash<std::MSVC2012::Detail::_Umap_traits<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::MSVC2012::Detail::_Uhash_compare<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::MSVC2012::hash<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > >, std::__1::equal_to<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > > >, std::__1::allocator<std::__1::pair<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > > >, false> >::find(std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const&) const@plt>
    0x20f0767: mov    r15,rax
    0x20f076a: mov    rdi,rsp
    0x20f076d: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x20f0772: mov    rdi,r14
    0x20f0775: call   1f8c740 <std::MSVC2012::Detail::_Hash<std::MSVC2012::Detail::_Umap_traits<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::MSVC2012::Detail::_Uhash_compare<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::MSVC2012::hash<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > >, std::__1::equal_to<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > > >, std::__1::allocator<std::__1::pair<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > > >, false> >::end() const@plt>
    0x20f077a: cmp    r15,rax
    0x20f077d: je     20f07c2
    0x20f077f: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x20f0784: lea    rdx,[rip+0xd2400b]        # 2e14796 <std::__1::piecewise_construct+0x1>
    0x20f078b: mov    edi,0x10
    0x20f0790: mov    ecx,0x4f3
    0x20f0795: mov    r8d,0x33
    0x20f079b: xor    r9d,r9d
    0x20f079e: mov    esi,eax
    0x20f07a0: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x20f07a5: mov    rbx,rax
    0x20f07a8: mov    rdi,rbx
    0x20f07ab: call   1efba10 <GameCore::AI::PlayerGaveInfluenceRequirement::InfluenceTypeData::InfluenceTypeData()@plt>
    0x20f07b0: add    r15,0x28
    0x20f07b4: lea    rsi,[rbx+0x8]
    0x20f07b8: mov    rdi,r15
    0x20f07bb: call   1e99dc0 <GameEffects::LexicalConversion::Convert(std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const&, int&)@plt>
    0x20f07c0: jmp    20f07c4
    0x20f07c2: xor    ebx,ebx
    0x20f07c4: mov    rax,rbx
    0x20f07c7: add    rsp,0x20
    0x20f07cb: pop    rbx
    0x20f07cc: pop    r14
    0x20f07ce: pop    r15
    0x20f07d0: ret
    0x20f07d1: mov    rbx,rax
    0x20f07d4: mov    rdi,rsp
    0x20f07d7: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x20f07dc: mov    rdi,rbx
    0x20f07df: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x20f0720";
}
// XP2 pending 0x20f07f0
bool GameCore::AI::PlayerGaveInfluenceRequirement::MeetsRequirement(GameCore::AI::GameModifierAnalysis & analysis, GameCore::AI::GameRequirementAnalysis::DataPtr data, GameCore::AI::AiMapChanges & changes) const {
    /* XP2 assembly
    0x20f07f0: push   rbp
    0x20f07f1: push   r14
    0x20f07f3: push   rbx
    0x20f07f4: mov    r14,rdx
    0x20f07f7: mov    rbx,rsi
    0x20f07fa: cmp    DWORD PTR [rbx+0x40],0xffffffff
    0x20f07fe: je     20f0852
    0x20f0800: xor    eax,eax
    0x20f0802: test   r14,r14
    0x20f0805: je     20f0854
    0x20f0807: mov    rcx,QWORD PTR [rbx+0x80]
    0x20f080e: test   rcx,rcx
    0x20f0811: je     20f0854
    0x20f0813: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x20f0818: mov    esi,DWORD PTR [rbx+0x40]
    0x20f081b: mov    rdi,rax
    0x20f081e: call   1e97ac0 <GameCore::Player::Manager::GetPlayer(GameCore::PlayerTypes)@plt>
    0x20f0823: mov    ebp,DWORD PTR [r14+0x8]
    0x20f0827: mov    rdi,rax
    0x20f082a: call   1e05e60 <GameCore::Player::Instance::GetInfluence() const@plt>
    0x20f082f: mov    r14,rax
    0x20f0832: mov    rdi,QWORD PTR [rbx+0x80]
    0x20f0839: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x20f083e: mov    rdi,r14
    0x20f0841: mov    esi,eax
    0x20f0843: call   1fb9078 <GameCore::Player::Influence::GetTokensReceived(GameCore::PlayerTypes) const@plt>
    0x20f0848: add    eax,DWORD PTR [rbx+0x8]
    0x20f084b: cmp    ebp,eax
    0x20f084d: setle  al
    0x20f0850: jmp    20f0854
    0x20f0852: xor    eax,eax
    0x20f0854: pop    rbx
    0x20f0855: pop    r14
    0x20f0857: pop    rbp
    0x20f0858: ret
    */
    throw "TODO: reconstruct 0x20f07f0";
}
// XP2 pending 0x20f0860
GameCore::AI::GameRequirementAnalysis::DataPtr GameCore::AI::PlayerGaveInfluenceRequirement::clone(GameCore::AI::GameRequirementAnalysis::DataPtr data) const {
    /* XP2 assembly
    0x20f0860: push   r14
    0x20f0862: push   rbx
    0x20f0863: push   rax
    0x20f0864: mov    r14,rsi
    0x20f0867: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x20f086c: lea    rdx,[rip+0xd23f23]        # 2e14796 <std::__1::piecewise_construct+0x1>
    0x20f0873: mov    edi,0x10
    0x20f0878: mov    ecx,0x506
    0x20f087d: mov    r8d,0x33
    0x20f0883: xor    r9d,r9d
    0x20f0886: mov    esi,eax
    0x20f0888: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x20f088d: mov    rbx,rax
    0x20f0890: mov    rdi,rbx
    0x20f0893: call   1efba10 <GameCore::AI::PlayerGaveInfluenceRequirement::InfluenceTypeData::InfluenceTypeData()@plt>
    0x20f0898: mov    eax,DWORD PTR [r14+0x8]
    0x20f089c: mov    DWORD PTR [rbx+0x8],eax
    0x20f089f: mov    rax,rbx
    0x20f08a2: add    rsp,0x8
    0x20f08a6: pop    rbx
    0x20f08a7: pop    r14
    0x20f08a9: ret
    */
    throw "TODO: reconstruct 0x20f0860";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::PlayerGaveInfluenceRequirement::InfluenceTypeData
// XP2 pending 0x20f34f0
GameCore::AI::PlayerGaveInfluenceRequirement::InfluenceTypeData::InfluenceTypeData() {
    /* XP2 assembly
    0x20f34f0: push   rbx
    0x20f34f1: mov    rbx,rdi
    0x20f34f4: call   1e48480 <GameCore::AI::GameRequirementAnalysis::AnalysisData::AnalysisData()@plt>
    0x20f34f9: mov    rax,QWORD PTR [rip+0x1a2b620]        # 3b1eb20 <vtable for GameCore::AI::PlayerGaveInfluenceRequirement::InfluenceTypeData+0x109078>
    0x20f3500: add    rax,0x10
    0x20f3504: mov    QWORD PTR [rbx],rax
    0x20f3507: pop    rbx
    0x20f3508: ret
    */
    throw "TODO: reconstruct 0x20f34f0";
}
// XP2 pending 0x20f3bc0
GameCore::AI::PlayerGaveInfluenceRequirement::InfluenceTypeData::~InfluenceTypeData() {
    /* XP2 assembly
    0x20f3bc0: push   rbx
    0x20f3bc1: mov    rbx,rdi
    0x20f3bc4: call   1e244e0 <GameCore::AI::GameRequirementAnalysis::AnalysisData::~AnalysisData()@plt>
    0x20f3bc9: mov    rdi,rbx
    0x20f3bcc: pop    rbx
    0x20f3bcd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x20f3bc0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::PlayerGaveMostInfluenceRequirement
// XP2 pending 0x20f08b0
GameCore::AI::GameRequirementAnalysis::DataPtr GameCore::AI::PlayerGaveMostInfluenceRequirement::InitializeData(const GameEffects::Arguments & arguments, const GameEffects::ArgumentList & newArguments) const {
    /* XP2 assembly
    0x20f08b0: xor    eax,eax
    0x20f08b2: ret
    */
    throw "TODO: reconstruct 0x20f08b0";
}
// XP2 pending 0x20f08c0
bool GameCore::AI::PlayerGaveMostInfluenceRequirement::MeetsRequirement(GameCore::AI::GameModifierAnalysis & analysis, GameCore::AI::GameRequirementAnalysis::DataPtr data, GameCore::AI::AiMapChanges & changes) const {
    /* XP2 assembly
    0x20f08c0: push   rbp
    0x20f08c1: push   r15
    0x20f08c3: push   r14
    0x20f08c5: push   rbx
    0x20f08c6: push   rax
    0x20f08c7: mov    rbx,rsi
    0x20f08ca: cmp    DWORD PTR [rbx+0x40],0xffffffff
    0x20f08ce: je     20f092c
    0x20f08d0: cmp    QWORD PTR [rbx+0x80],0x0
    0x20f08d8: je     20f092c
    0x20f08da: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x20f08df: mov    esi,DWORD PTR [rbx+0x40]
    0x20f08e2: mov    rdi,rax
    0x20f08e5: call   1e97ac0 <GameCore::Player::Manager::GetPlayer(GameCore::PlayerTypes)@plt>
    0x20f08ea: mov    r14,rax
    0x20f08ed: mov    rdi,r14
    0x20f08f0: call   1e05e60 <GameCore::Player::Instance::GetInfluence() const@plt>
    0x20f08f5: mov    rdi,rax
    0x20f08f8: call   1fb95b0 <GameCore::Player::Influence::GetMostTokensReceived() const@plt>
    0x20f08fd: mov    r15d,eax
    0x20f0900: mov    rdi,r14
    0x20f0903: call   1e05e60 <GameCore::Player::Instance::GetInfluence() const@plt>
    0x20f0908: mov    rbp,rax
    0x20f090b: mov    rdi,QWORD PTR [rbx+0x80]
    0x20f0912: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x20f0917: mov    rdi,rbp
    0x20f091a: mov    esi,eax
    0x20f091c: call   1fb9078 <GameCore::Player::Influence::GetTokensReceived(GameCore::PlayerTypes) const@plt>
    0x20f0921: add    eax,DWORD PTR [rbx+0x8]
    0x20f0924: cmp    r15d,eax
    0x20f0927: setl   al
    0x20f092a: jmp    20f092e
    0x20f092c: xor    eax,eax
    0x20f092e: add    rsp,0x8
    0x20f0932: pop    rbx
    0x20f0933: pop    r14
    0x20f0935: pop    r15
    0x20f0937: pop    rbp
    0x20f0938: ret
    */
    throw "TODO: reconstruct 0x20f08c0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::PlayerHasPantheonRequirement
// XP2 pending 0x20f09b0
GameCore::AI::GameRequirementAnalysis::DataPtr GameCore::AI::PlayerHasPantheonRequirement::InitializeData(const GameEffects::Arguments & arguments, const GameEffects::ArgumentList & newArguments) const {
    /* XP2 assembly
    0x20f09b0: xor    eax,eax
    0x20f09b2: ret
    */
    throw "TODO: reconstruct 0x20f09b0";
}
// XP2 pending 0x20f09c0
bool GameCore::AI::PlayerHasPantheonRequirement::MeetsRequirement(GameCore::AI::GameModifierAnalysis & analysis, GameCore::AI::GameRequirementAnalysis::DataPtr data, GameCore::AI::AiMapChanges & changes) const {
    /* XP2 assembly
    0x20f09c0: push   rbx
    0x20f09c1: mov    rbx,rsi
    0x20f09c4: mov    rdi,QWORD PTR [rbx+0x80]
    0x20f09cb: test   rdi,rdi
    0x20f09ce: je     20f09dd
    0x20f09d0: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x20f09d5: cmp    eax,DWORD PTR [rbx+0x40]
    0x20f09d8: sete   al
    0x20f09db: jmp    20f09df
    0x20f09dd: xor    eax,eax
    0x20f09df: pop    rbx
    0x20f09e0: ret
    */
    throw "TODO: reconstruct 0x20f09c0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::PlayerInGoldenAgeRequirement
// XP2 pending 0x20f0940
GameCore::AI::GameRequirementAnalysis::DataPtr GameCore::AI::PlayerInGoldenAgeRequirement::InitializeData(const GameEffects::Arguments & arguments, const GameEffects::ArgumentList & newArguments) const {
    /* XP2 assembly
    0x20f0940: xor    eax,eax
    0x20f0942: ret
    */
    throw "TODO: reconstruct 0x20f0940";
}
// XP2 pending 0x20f0950
bool GameCore::AI::PlayerInGoldenAgeRequirement::MeetsRequirement(GameCore::AI::GameModifierAnalysis & analysis, GameCore::AI::GameRequirementAnalysis::DataPtr data, GameCore::AI::AiMapChanges & changes) const {
    /* XP2 assembly
    0x20f0950: push   r14
    0x20f0952: push   rbx
    0x20f0953: push   rax
    0x20f0954: mov    rbx,rsi
    0x20f0957: cmp    QWORD PTR [rbx+0x80],0x0
    0x20f095f: je     20f09a4
    0x20f0961: call   1f652f0 <GameCore::Game::Eras::Get()@plt>
    0x20f0966: mov    r14,rax
    0x20f0969: mov    rdi,QWORD PTR [rbx+0x80]
    0x20f0970: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x20f0975: mov    rdi,r14
    0x20f0978: mov    esi,eax
    0x20f097a: call   1f608b0 <GameCore::Game::Eras::HasGoldenAge(GameCore::PlayerTypes) const@plt>
    0x20f097f: mov    ecx,eax
    0x20f0981: mov    al,0x1
    0x20f0983: test   cl,cl
    0x20f0985: jne    20f09a6
    0x20f0987: mov    rdi,QWORD PTR [rbx+0x80]
    0x20f098e: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x20f0993: mov    rdi,r14
    0x20f0996: mov    esi,eax
    0x20f0998: add    rsp,0x8
    0x20f099c: pop    rbx
    0x20f099d: pop    r14
    0x20f099f: jmp    1f56b60 <GameCore::Game::Eras::HasHeroicGoldenAge(GameCore::PlayerTypes) const@plt>
    0x20f09a4: xor    eax,eax
    0x20f09a6: add    rsp,0x8
    0x20f09aa: pop    rbx
    0x20f09ab: pop    r14
    0x20f09ad: ret
    */
    throw "TODO: reconstruct 0x20f0950";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::PlayerIsBarbarianRequirement
// XP2 pending 0x20f0040
GameCore::AI::GameRequirementAnalysis::DataPtr GameCore::AI::PlayerIsBarbarianRequirement::InitializeData(const GameEffects::Arguments & arguments, const GameEffects::ArgumentList & newArguments) const {
    /* XP2 assembly
    0x20f0040: xor    eax,eax
    0x20f0042: ret
    */
    throw "TODO: reconstruct 0x20f0040";
}
// XP2 pending 0x20f0050
bool GameCore::AI::PlayerIsBarbarianRequirement::MeetsRequirement(GameCore::AI::GameModifierAnalysis & analysis, GameCore::AI::GameRequirementAnalysis::DataPtr data, GameCore::AI::AiMapChanges & changes) const {
    /* XP2 assembly
    0x20f0050: mov    rdi,QWORD PTR [rsi+0x80]
    0x20f0057: test   rdi,rdi
    0x20f005a: je     20f0061
    0x20f005c: jmp    1f6ea20 <GameCore::Player::Instance::IsBarbarian() const@plt>
    0x20f0061: xor    eax,eax
    0x20f0063: ret
    */
    throw "TODO: reconstruct 0x20f0050";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::PlayerIsMinorCivRequirement
// XP2 pending 0x20f0070
GameCore::AI::GameRequirementAnalysis::DataPtr GameCore::AI::PlayerIsMinorCivRequirement::InitializeData(const GameEffects::Arguments & arguments, const GameEffects::ArgumentList & newArguments) const {
    /* XP2 assembly
    0x20f0070: xor    eax,eax
    0x20f0072: ret
    */
    throw "TODO: reconstruct 0x20f0070";
}
// XP2 pending 0x20f0080
bool GameCore::AI::PlayerIsMinorCivRequirement::MeetsRequirement(GameCore::AI::GameModifierAnalysis & analysis, GameCore::AI::GameRequirementAnalysis::DataPtr data, GameCore::AI::AiMapChanges & changes) const {
    /* XP2 assembly
    0x20f0080: push   rbx
    0x20f0081: mov    rbx,rsi
    0x20f0084: mov    rdi,QWORD PTR [rbx+0x80]
    0x20f008b: test   rdi,rdi
    0x20f008e: je     20f0099
    0x20f0090: call   1e9f910 <GameCore::Player::Instance::IsMajor() const@plt>
    0x20f0095: test   al,al
    0x20f0097: je     20f009d
    0x20f0099: xor    eax,eax
    0x20f009b: jmp    20f00ab
    0x20f009d: mov    rdi,QWORD PTR [rbx+0x80]
    0x20f00a4: call   1f6ea20 <GameCore::Player::Instance::IsBarbarian() const@plt>
    0x20f00a9: xor    al,0x1
    0x20f00ab: pop    rbx
    0x20f00ac: ret
    */
    throw "TODO: reconstruct 0x20f0080";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::PlayerIsReligionFounderRequirement
// XP2 pending 0x20f00b0
GameCore::AI::GameRequirementAnalysis::DataPtr GameCore::AI::PlayerIsReligionFounderRequirement::InitializeData(const GameEffects::Arguments & arguments, const GameEffects::ArgumentList & newArguments) const {
    /* XP2 assembly
    0x20f00b0: xor    eax,eax
    0x20f00b2: ret
    */
    throw "TODO: reconstruct 0x20f00b0";
}
// XP2 pending 0x20f00c0
bool GameCore::AI::PlayerIsReligionFounderRequirement::MeetsRequirement(GameCore::AI::GameModifierAnalysis & analysis, GameCore::AI::GameRequirementAnalysis::DataPtr data, GameCore::AI::AiMapChanges & changes) const {
    /* XP2 assembly
    0x20f00c0: push   rbp
    0x20f00c1: push   r14
    0x20f00c3: push   rbx
    0x20f00c4: mov    rbx,rsi
    0x20f00c7: cmp    DWORD PTR [rbx+0x48],0xffffffff
    0x20f00cb: je     20f0100
    0x20f00cd: mov    rdi,QWORD PTR [rbx+0x80]
    0x20f00d4: test   rdi,rdi
    0x20f00d7: je     20f0104
    0x20f00d9: call   1e76360 <GameCore::Player::Instance::GetReligion() const@plt>
    0x20f00de: mov    r14,rax
    0x20f00e1: mov    ebp,DWORD PTR [rbx+0x48]
    0x20f00e4: mov    rdi,QWORD PTR [rbx+0x80]
    0x20f00eb: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x20f00f0: mov    rdi,r14
    0x20f00f3: mov    esi,ebp
    0x20f00f5: mov    edx,eax
    0x20f00f7: pop    rbx
    0x20f00f8: pop    r14
    0x20f00fa: pop    rbp
    0x20f00fb: jmp    1f504a0 <GameCore::Player::Religion::IsReligionCreatedBy(GameCore::ReligionTypes, GameCore::PlayerTypes) const@plt>
    0x20f0100: mov    al,0x1
    0x20f0102: jmp    20f0106
    0x20f0104: xor    eax,eax
    0x20f0106: pop    rbx
    0x20f0107: pop    r14
    0x20f0109: pop    rbp
    0x20f010a: ret
    */
    throw "TODO: reconstruct 0x20f00c0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::PlotAdjacentToCoastRequirement
// XP2 pending 0x20eda20
GameCore::AI::GameRequirementAnalysis::DataPtr GameCore::AI::PlotAdjacentToCoastRequirement::InitializeData(const GameEffects::Arguments & arguments, const GameEffects::ArgumentList & newArguments) const {
    /* XP2 assembly
    0x20eda20: xor    eax,eax
    0x20eda22: ret
    */
    throw "TODO: reconstruct 0x20eda20";
}
// XP2 pending 0x20eda30
bool GameCore::AI::PlotAdjacentToCoastRequirement::MeetsRequirement(GameCore::AI::GameModifierAnalysis & analysis, GameCore::AI::GameRequirementAnalysis::DataPtr data, GameCore::AI::AiMapChanges & changes) const {
    /* XP2 assembly
    0x20eda30: push   r15
    0x20eda32: push   r14
    0x20eda34: push   rbx
    0x20eda35: sub    rsp,0x40
    0x20eda39: mov    rbx,rsi
    0x20eda3c: cmp    QWORD PTR [rbx+0x88],0x0
    0x20eda44: je     20eda92
    0x20eda46: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x20eda4b: mov    r14,rax
    0x20eda4e: mov    BYTE PTR [rsp+0xf],0x0
    0x20eda53: mov    rbx,QWORD PTR [rbx+0x88]
    0x20eda5a: lea    r15,[rsp+0x10]
    0x20eda5f: lea    rsi,[rsp+0xf]
    0x20eda64: mov    rdi,r15
    0x20eda67: call   20edac0 <std::__1::function<void (GameCore::Map::Plot::Instance const*)>::function<GameCore::AI::PlotAdjacentToCoastRequirement::MeetsRequirement(GameCore::AI::GameModifierAnalysis&, GameCore::AI::GameRequirementAnalysis::AnalysisData const*, Types::Vector<GameCore::AI::AiMapChange, Types::LinearAlloc::Default<1u, 0u> >&) const::$_2, void>(GameCore::AI::PlotAdjacentToCoastRequirement::MeetsRequirement(GameCore::AI::GameModifierAnalysis&, GameCore::AI::GameRequirementAnalysis::AnalysisData const*, Types::Vector<GameCore::AI::AiMapChange, Types::LinearAlloc::Default<1u, 0u> >&) const::$_2)>
    0x20eda6c: mov    edx,0x1
    0x20eda71: mov    rdi,r14
    0x20eda74: mov    rsi,rbx
    0x20eda77: mov    rcx,r15
    0x20eda7a: call   1e8b0a0 <GameCore::Map::IInstance::IterateRing(GameCore::Map::Plot::Instance const*, unsigned int, std::__1::function<void (GameCore::Map::Plot::Instance const*)>) const@plt>
    0x20eda7f: lea    rdi,[rsp+0x10]
    0x20eda84: call   1f04790 <std::__1::function<void (GameCore::Map::Plot::Instance const*)>::~function()@plt>
    0x20eda89: cmp    BYTE PTR [rsp+0xf],0x0
    0x20eda8e: mov    al,0x1
    0x20eda90: jne    20eda94
    0x20eda92: xor    eax,eax
    0x20eda94: add    rsp,0x40
    0x20eda98: pop    rbx
    0x20eda99: pop    r14
    0x20eda9b: pop    r15
    0x20eda9d: ret
    0x20eda9e: mov    rbx,rax
    0x20edaa1: lea    rdi,[rsp+0x10]
    0x20edaa6: call   1f04790 <std::__1::function<void (GameCore::Map::Plot::Instance const*)>::~function()@plt>
    0x20edaab: mov    rdi,rbx
    0x20edaae: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x20eda30";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::PlotAdjacentToDistrictRequirement
// XP2 pending 0x20ed790
GameCore::AI::GameRequirementAnalysis::DataPtr GameCore::AI::PlotAdjacentToDistrictRequirement::InitializeData(const GameEffects::Arguments & arguments, const GameEffects::ArgumentList & newArguments) const {
    /* XP2 assembly
    0x20ed790: push   rbp
    0x20ed791: push   r15
    0x20ed793: push   r14
    0x20ed795: push   r13
    0x20ed797: push   r12
    0x20ed799: push   rbx
    0x20ed79a: sub    rsp,0x38
    0x20ed79e: mov    rbx,rsi
    0x20ed7a1: xorps  xmm0,xmm0
    0x20ed7a4: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x20ed7a9: mov    QWORD PTR [rsp+0x20],0x0
    0x20ed7b2: lea    rbp,[rip+0xe433cf]        # 2f30b88 <Serialization::CurrentVersion+0x80>
    0x20ed7b9: mov    rdi,rbp
    0x20ed7bc: call   1efa060 <std::__1::char_traits<char>::length(char const*)@plt>
    0x20ed7c1: lea    r14,[rsp+0x10]
    0x20ed7c6: mov    rdi,r14
    0x20ed7c9: mov    rsi,rbp
    0x20ed7cc: mov    rdx,rax
    0x20ed7cf: call   1faa3f0 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::__init(char const*, unsigned long)@plt>
    0x20ed7d4: mov    rdi,rbx
    0x20ed7d7: mov    rsi,r14
    0x20ed7da: call   1e46080 <std::MSVC2012::Detail::_Hash<std::MSVC2012::Detail::_Umap_traits<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::MSVC2012::Detail::_Uhash_compare<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::MSVC2012::hash<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > >, std::__1::equal_to<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > > >, std::__1::allocator<std::__1::pair<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > > >, false> >::find(std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const&) const@plt>
    0x20ed7df: mov    QWORD PTR [rsp+0x8],rax
    0x20ed7e4: lea    rdi,[rsp+0x10]
    0x20ed7e9: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x20ed7ee: mov    rdi,rbx
    0x20ed7f1: call   1f8c740 <std::MSVC2012::Detail::_Hash<std::MSVC2012::Detail::_Umap_traits<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::MSVC2012::Detail::_Uhash_compare<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::MSVC2012::hash<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > >, std::__1::equal_to<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > > >, std::__1::allocator<std::__1::pair<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > > >, false> >::end() const@plt>
    0x20ed7f6: cmp    QWORD PTR [rsp+0x8],rax
    0x20ed7fb: je     20ed8ab
    0x20ed801: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x20ed806: lea    rdx,[rip+0xd26f89]        # 2e14796 <std::__1::piecewise_construct+0x1>
    0x20ed80d: mov    edi,0x10
    0x20ed812: mov    ecx,0x82
    0x20ed817: mov    r8d,0x33
    0x20ed81d: xor    r9d,r9d
    0x20ed820: mov    esi,eax
    0x20ed822: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x20ed827: mov    r14,rax
    0x20ed82a: mov    rdi,r14
    0x20ed82d: call   1ec9e80 <GameCore::AI::PlotAdjacentToDistrictRequirement::AdjacentDistrictData::AdjacentDistrictData()@plt>
    0x20ed832: call   1f23800 <GameCore::Definitions::GetDistrictDefinitions()@plt>
    0x20ed837: mov    r15,rax
    0x20ed83a: mov    rdi,r15
    0x20ed83d: call   1f93850 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District>::begin() const@plt>
    0x20ed842: mov    rbx,rax
    0x20ed845: mov    rdi,r15
    0x20ed848: call   1ea9e00 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District>::end() const@plt>
    0x20ed84d: mov    r12,rax
    0x20ed850: lea    rax,[rsp+0x8]
    0x20ed855: mov    QWORD PTR [rsp+0x10],rax
    0x20ed85a: cmp    rbx,r12
    0x20ed85d: je     20ed890
    0x20ed85f: lea    r13,[rsp+0x10]
    0x20ed864: lea    rbp,[rsp+0x30]
    0x20ed869: nop    DWORD PTR [rax+0x0]
    0x20ed870: mov    rax,QWORD PTR [rbx]
    0x20ed873: mov    QWORD PTR [rsp+0x30],rax
    0x20ed878: mov    rdi,r13
    0x20ed87b: mov    rsi,rbp
    0x20ed87e: call   20f2470 <GameCore::AI::PlotAdjacentToDistrictRequirement::InitializeData(std::MSVC2012::unordered_map<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::MSVC2012::hash<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > >, std::__1::equal_to<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > >, std::__1::allocator<std::__1::pair<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > > > > const&, std::__1::vector<GameEffects::ArgumentDefinition, GameEffects::Memory::Allocator<GameEffects::ArgumentDefinition> > const&) const::$_0::operator()(GameCore::Definition::District const* const&) const>
    0x20ed883: test   al,al
    0x20ed885: jne    20ed890
    0x20ed887: add    rbx,0x8
    0x20ed88b: cmp    r12,rbx
    0x20ed88e: jne    20ed870
    0x20ed890: mov    rdi,r15
    0x20ed893: call   1ea9e00 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District>::end() const@plt>
    0x20ed898: cmp    rbx,rax
    0x20ed89b: je     20ed8ae
    0x20ed89d: mov    rdi,QWORD PTR [rbx]
    0x20ed8a0: call   1f3df00 <GameCore::Definition::District::GetCollectionIndex() const@plt>
    0x20ed8a5: mov    DWORD PTR [r14+0x8],eax
    0x20ed8a9: jmp    20ed8ae
    0x20ed8ab: xor    r14d,r14d
    0x20ed8ae: mov    rax,r14
    0x20ed8b1: add    rsp,0x38
    0x20ed8b5: pop    rbx
    0x20ed8b6: pop    r12
    0x20ed8b8: pop    r13
    0x20ed8ba: pop    r14
    0x20ed8bc: pop    r15
    0x20ed8be: pop    rbp
    0x20ed8bf: ret
    0x20ed8c0: mov    rbx,rax
    0x20ed8c3: lea    rdi,[rsp+0x10]
    0x20ed8c8: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x20ed8cd: mov    rdi,rbx
    0x20ed8d0: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x20ed790";
}
// XP2 pending 0x20ed8e0
bool GameCore::AI::PlotAdjacentToDistrictRequirement::MeetsRequirement(GameCore::AI::GameModifierAnalysis & analysis, GameCore::AI::GameRequirementAnalysis::DataPtr data, GameCore::AI::AiMapChanges & changes) const {
    /* XP2 assembly
    0x20ed8e0: push   r15
    0x20ed8e2: push   r14
    0x20ed8e4: push   r12
    0x20ed8e6: push   rbx
    0x20ed8e7: sub    rsp,0x78
    0x20ed8eb: mov    r14,rcx
    0x20ed8ee: mov    rbx,rdx
    0x20ed8f1: mov    r15,rsi
    0x20ed8f4: test   rbx,rbx
    0x20ed8f7: je     20ed975
    0x20ed8f9: mov    rax,QWORD PTR [r15+0x88]
    0x20ed900: test   rax,rax
    0x20ed903: je     20ed975
    0x20ed905: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x20ed90a: mov    r12,rax
    0x20ed90d: mov    eax,DWORD PTR [rbx+0x8]
    0x20ed910: mov    BYTE PTR [rsp+0x27],0x0
    0x20ed915: mov    rbx,QWORD PTR [r15+0x88]
    0x20ed91c: lea    rcx,[rsp+0x27]
    0x20ed921: mov    QWORD PTR [rsp+0x28],rcx
    0x20ed926: mov    DWORD PTR [rsp+0x30],eax
    0x20ed92a: mov    QWORD PTR [rsp+0x38],r14
    0x20ed92f: mov    rax,QWORD PTR [rsp+0x38]
    0x20ed934: mov    QWORD PTR [rsp+0x10],rax
    0x20ed939: movups xmm0,XMMWORD PTR [rsp+0x28]
    0x20ed93e: movups XMMWORD PTR [rsp],xmm0
    0x20ed942: lea    r14,[rsp+0x40]
    0x20ed947: mov    rdi,r14
    0x20ed94a: call   20ed9a0 <std::__1::function<void (GameCore::Map::Plot::Instance const*)>::function<GameCore::AI::PlotAdjacentToDistrictRequirement::MeetsRequirement(GameCore::AI::GameModifierAnalysis&, GameCore::AI::GameRequirementAnalysis::AnalysisData const*, Types::Vector<GameCore::AI::AiMapChange, Types::LinearAlloc::Default<1u, 0u> >&) const::$_1, void>(GameCore::AI::PlotAdjacentToDistrictRequirement::MeetsRequirement(GameCore::AI::GameModifierAnalysis&, GameCore::AI::GameRequirementAnalysis::AnalysisData const*, Types::Vector<GameCore::AI::AiMapChange, Types::LinearAlloc::Default<1u, 0u> >&) const::$_1)>
    0x20ed94f: mov    edx,0x1
    0x20ed954: mov    rdi,r12
    0x20ed957: mov    rsi,rbx
    0x20ed95a: mov    rcx,r14
    0x20ed95d: call   1e8b0a0 <GameCore::Map::IInstance::IterateRing(GameCore::Map::Plot::Instance const*, unsigned int, std::__1::function<void (GameCore::Map::Plot::Instance const*)>) const@plt>
    0x20ed962: lea    rdi,[rsp+0x40]
    0x20ed967: call   1f04790 <std::__1::function<void (GameCore::Map::Plot::Instance const*)>::~function()@plt>
    0x20ed96c: cmp    BYTE PTR [rsp+0x27],0x0
    0x20ed971: mov    al,0x1
    0x20ed973: jne    20ed977
    0x20ed975: xor    eax,eax
    0x20ed977: add    rsp,0x78
    0x20ed97b: pop    rbx
    0x20ed97c: pop    r12
    0x20ed97e: pop    r14
    0x20ed980: pop    r15
    0x20ed982: ret
    0x20ed983: mov    rbx,rax
    0x20ed986: lea    rdi,[rsp+0x40]
    0x20ed98b: call   1f04790 <std::__1::function<void (GameCore::Map::Plot::Instance const*)>::~function()@plt>
    0x20ed990: mov    rdi,rbx
    0x20ed993: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x20ed8e0";
}
// XP2 pending 0x20ed9d0
GameCore::AI::GameRequirementAnalysis::DataPtr GameCore::AI::PlotAdjacentToDistrictRequirement::clone(GameCore::AI::GameRequirementAnalysis::DataPtr data) const {
    /* XP2 assembly
    0x20ed9d0: push   r14
    0x20ed9d2: push   rbx
    0x20ed9d3: push   rax
    0x20ed9d4: mov    r14,rsi
    0x20ed9d7: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x20ed9dc: lea    rdx,[rip+0xd26db3]        # 2e14796 <std::__1::piecewise_construct+0x1>
    0x20ed9e3: mov    edi,0x10
    0x20ed9e8: mov    ecx,0xa9
    0x20ed9ed: mov    r8d,0x33
    0x20ed9f3: xor    r9d,r9d
    0x20ed9f6: mov    esi,eax
    0x20ed9f8: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x20ed9fd: mov    rbx,rax
    0x20eda00: mov    rdi,rbx
    0x20eda03: call   1ec9e80 <GameCore::AI::PlotAdjacentToDistrictRequirement::AdjacentDistrictData::AdjacentDistrictData()@plt>
    0x20eda08: mov    eax,DWORD PTR [r14+0x8]
    0x20eda0c: mov    DWORD PTR [rbx+0x8],eax
    0x20eda0f: mov    rax,rbx
    0x20eda12: add    rsp,0x8
    0x20eda16: pop    rbx
    0x20eda17: pop    r14
    0x20eda19: ret
    */
    throw "TODO: reconstruct 0x20ed9d0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::PlotAdjacentToDistrictRequirement::AdjacentDistrictData
// XP2 pending 0x20f3170
GameCore::AI::PlotAdjacentToDistrictRequirement::AdjacentDistrictData::AdjacentDistrictData() {
    /* XP2 assembly
    0x20f3170: push   rbx
    0x20f3171: mov    rbx,rdi
    0x20f3174: call   1e48480 <GameCore::AI::GameRequirementAnalysis::AnalysisData::AnalysisData()@plt>
    0x20f3179: mov    rax,QWORD PTR [rip+0x1a223b0]        # 3b15530 <vtable for GameCore::AI::PlotAdjacentToDistrictRequirement::AdjacentDistrictData+0xfff38>
    0x20f3180: add    rax,0x10
    0x20f3184: mov    QWORD PTR [rbx],rax
    0x20f3187: pop    rbx
    0x20f3188: ret
    */
    throw "TODO: reconstruct 0x20f3170";
}
// XP2 pending 0x20f38c0
GameCore::AI::PlotAdjacentToDistrictRequirement::AdjacentDistrictData::~AdjacentDistrictData() {
    /* XP2 assembly
    0x20f38c0: push   rbx
    0x20f38c1: mov    rbx,rdi
    0x20f38c4: call   1e244e0 <GameCore::AI::GameRequirementAnalysis::AnalysisData::~AnalysisData()@plt>
    0x20f38c9: mov    rdi,rbx
    0x20f38cc: pop    rbx
    0x20f38cd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x20f38c0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::PlotAdjacentToFeatureRequirement
// XP2 pending 0x20edba0
GameCore::AI::GameRequirementAnalysis::DataPtr GameCore::AI::PlotAdjacentToFeatureRequirement::InitializeData(const GameEffects::Arguments & arguments, const GameEffects::ArgumentList & newArguments) const {
    /* XP2 assembly
    0x20edba0: push   r15
    0x20edba2: push   r14
    0x20edba4: push   r13
    0x20edba6: push   r12
    0x20edba8: push   rbx
    0x20edba9: sub    rsp,0x20
    0x20edbad: mov    rbx,rsi
    0x20edbb0: xorps  xmm0,xmm0
    0x20edbb3: movaps XMMWORD PTR [rsp],xmm0
    0x20edbb7: mov    QWORD PTR [rsp+0x10],0x0
    0x20edbc0: lea    r14,[rip+0xe9317a]        # 2f80d41 <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0x581>
    0x20edbc7: mov    rdi,r14
    0x20edbca: call   1efa060 <std::__1::char_traits<char>::length(char const*)@plt>
    0x20edbcf: mov    r15,rsp
    0x20edbd2: mov    rdi,r15
    0x20edbd5: mov    rsi,r14
    0x20edbd8: mov    rdx,rax
    0x20edbdb: call   1faa3f0 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::__init(char const*, unsigned long)@plt>
    0x20edbe0: mov    rdi,rbx
    0x20edbe3: mov    rsi,r15
    0x20edbe6: call   1e46080 <std::MSVC2012::Detail::_Hash<std::MSVC2012::Detail::_Umap_traits<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::MSVC2012::Detail::_Uhash_compare<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::MSVC2012::hash<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > >, std::__1::equal_to<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > > >, std::__1::allocator<std::__1::pair<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > > >, false> >::find(std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const&) const@plt>
    0x20edbeb: mov    r15,rax
    0x20edbee: mov    rdi,rsp
    0x20edbf1: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x20edbf6: mov    rdi,rbx
    0x20edbf9: call   1f8c740 <std::MSVC2012::Detail::_Hash<std::MSVC2012::Detail::_Umap_traits<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::MSVC2012::Detail::_Uhash_compare<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::MSVC2012::hash<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > >, std::__1::equal_to<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > > >, std::__1::allocator<std::__1::pair<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > > >, false> >::end() const@plt>
    0x20edbfe: cmp    r15,rax
    0x20edc01: je     20edcac
    0x20edc07: call   1e9cba0 <GameCore::Definitions::GetFeatureDefinitions()@plt>
    0x20edc0c: mov    r14,rax
    0x20edc0f: mov    rdi,r14
    0x20edc12: call   1ecbf10 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature>::begin() const@plt>
    0x20edc17: mov    rbx,rax
    0x20edc1a: mov    rdi,r14
    0x20edc1d: call   1e48860 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature>::end() const@plt>
    0x20edc22: mov    r12,rax
    0x20edc25: mov    QWORD PTR [rsp],r15
    0x20edc29: cmp    rbx,r12
    0x20edc2c: je     20edc60
    0x20edc2e: mov    r15,rsp
    0x20edc31: lea    r13,[rsp+0x18]
    0x20edc36: cs nop WORD PTR [rax+rax*1+0x0]
    0x20edc40: mov    rax,QWORD PTR [rbx]
    0x20edc43: mov    QWORD PTR [rsp+0x18],rax
    0x20edc48: mov    rdi,r15
    0x20edc4b: mov    rsi,r13
    0x20edc4e: call   20f2850 <GameCore::AI::PlotAdjacentToFeatureRequirement::InitializeData(std::MSVC2012::unordered_map<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::MSVC2012::hash<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > >, std::__1::equal_to<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > >, std::__1::allocator<std::__1::pair<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > > > > const&, std::__1::vector<GameEffects::ArgumentDefinition, GameEffects::Memory::Allocator<GameEffects::ArgumentDefinition> > const&) const::$_4::operator()(GameCore::Definition::Feature const* const&) const>
    0x20edc53: test   al,al
    0x20edc55: jne    20edc60
    0x20edc57: add    rbx,0x8
    0x20edc5b: cmp    r12,rbx
    0x20edc5e: jne    20edc40
    0x20edc60: mov    rdi,r14
    0x20edc63: call   1e48860 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature>::end() const@plt>
    0x20edc68: cmp    rbx,rax
    0x20edc6b: je     20edcac
    0x20edc6d: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x20edc72: lea    rdx,[rip+0xd26b1d]        # 2e14796 <std::__1::piecewise_construct+0x1>
    0x20edc79: mov    edi,0x10
    0x20edc7e: mov    ecx,0xed
    0x20edc83: mov    r8d,0x33
    0x20edc89: xor    r9d,r9d
    0x20edc8c: mov    esi,eax
    0x20edc8e: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x20edc93: mov    r14,rax
    0x20edc96: mov    rdi,r14
    0x20edc99: call   1f3ab50 <GameCore::AI::PlotAdjacentToFeatureRequirement::AdjacentFeatureData::AdjacentFeatureData()@plt>
    0x20edc9e: mov    rdi,QWORD PTR [rbx]
    0x20edca1: call   1f6d570 <GameCore::Definition::Feature::GetCollectionIndex() const@plt>
    0x20edca6: mov    DWORD PTR [r14+0x8],eax
    0x20edcaa: jmp    20edcaf
    0x20edcac: xor    r14d,r14d
    0x20edcaf: mov    rax,r14
    0x20edcb2: add    rsp,0x20
    0x20edcb6: pop    rbx
    0x20edcb7: pop    r12
    0x20edcb9: pop    r13
    0x20edcbb: pop    r14
    0x20edcbd: pop    r15
    0x20edcbf: ret
    0x20edcc0: mov    rbx,rax
    0x20edcc3: mov    rdi,rsp
    0x20edcc6: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x20edccb: mov    rdi,rbx
    0x20edcce: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x20edba0";
}
// XP2 pending 0x20edce0
bool GameCore::AI::PlotAdjacentToFeatureRequirement::MeetsRequirement(GameCore::AI::GameModifierAnalysis & analysis, GameCore::AI::GameRequirementAnalysis::DataPtr data, GameCore::AI::AiMapChanges & changes) const {
    /* XP2 assembly
    0x20edce0: push   rbp
    0x20edce1: push   r14
    0x20edce3: push   rbx
    0x20edce4: sub    rsp,0x50
    0x20edce8: mov    r14,rdx
    0x20edceb: mov    rbx,rsi
    0x20edcee: test   r14,r14
    0x20edcf1: je     20edd70
    0x20edcf3: mov    rdi,QWORD PTR [rbx+0x88]
    0x20edcfa: test   rdi,rdi
    0x20edcfd: je     20edd70
    0x20edcff: call   1fb8a58 <GameCore::Map::Plot::Instance::GetX() const@plt>
    0x20edd04: mov    ebp,eax
    0x20edd06: mov    rdi,QWORD PTR [rbx+0x88]
    0x20edd0d: call   1fb8910 <GameCore::Map::Plot::Instance::GetY() const@plt>
    0x20edd12: lea    rdi,[rsp+0x10]
    0x20edd17: mov    esi,ebp
    0x20edd19: mov    edx,eax
    0x20edd1b: call   1e23f30 <HEXVec_i::HEXVec_i(int, int)@plt>
    0x20edd20: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x20edd25: mov    rbp,rax
    0x20edd28: mov    edx,DWORD PTR [r14+0x8]
    0x20edd2c: mov    BYTE PTR [rsp+0xf],0x0
    0x20edd31: mov    rbx,QWORD PTR [rbx+0x88]
    0x20edd38: lea    r14,[rsp+0x20]
    0x20edd3d: lea    rsi,[rsp+0xf]
    0x20edd42: mov    rdi,r14
    0x20edd45: call   20edd90 <std::__1::function<void (GameCore::Map::Plot::Instance const*)>::function<GameCore::AI::PlotAdjacentToFeatureRequirement::MeetsRequirement(GameCore::AI::GameModifierAnalysis&, GameCore::AI::GameRequirementAnalysis::AnalysisData const*, Types::Vector<GameCore::AI::AiMapChange, Types::LinearAlloc::Default<1u, 0u> >&) const::$_5, void>(GameCore::AI::PlotAdjacentToFeatureRequirement::MeetsRequirement(GameCore::AI::GameModifierAnalysis&, GameCore::AI::GameRequirementAnalysis::AnalysisData const*, Types::Vector<GameCore::AI::AiMapChange, Types::LinearAlloc::Default<1u, 0u> >&) const::$_5)>
    0x20edd4a: mov    edx,0x1
    0x20edd4f: mov    rdi,rbp
    0x20edd52: mov    rsi,rbx
    0x20edd55: mov    rcx,r14
    0x20edd58: call   1e8b0a0 <GameCore::Map::IInstance::IterateRing(GameCore::Map::Plot::Instance const*, unsigned int, std::__1::function<void (GameCore::Map::Plot::Instance const*)>) const@plt>
    0x20edd5d: lea    rdi,[rsp+0x20]
    0x20edd62: call   1f04790 <std::__1::function<void (GameCore::Map::Plot::Instance const*)>::~function()@plt>
    0x20edd67: cmp    BYTE PTR [rsp+0xf],0x0
    0x20edd6c: mov    al,0x1
    0x20edd6e: jne    20edd72
    0x20edd70: xor    eax,eax
    0x20edd72: add    rsp,0x50
    0x20edd76: pop    rbx
    0x20edd77: pop    r14
    0x20edd79: pop    rbp
    0x20edd7a: ret
    0x20edd7b: mov    rbx,rax
    0x20edd7e: lea    rdi,[rsp+0x20]
    0x20edd83: call   1f04790 <std::__1::function<void (GameCore::Map::Plot::Instance const*)>::~function()@plt>
    0x20edd88: mov    rdi,rbx
    0x20edd8b: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x20edce0";
}
// XP2 pending 0x20eddb0
GameCore::AI::GameRequirementAnalysis::DataPtr GameCore::AI::PlotAdjacentToFeatureRequirement::clone(GameCore::AI::GameRequirementAnalysis::DataPtr data) const {
    /* XP2 assembly
    0x20eddb0: push   r14
    0x20eddb2: push   rbx
    0x20eddb3: push   rax
    0x20eddb4: mov    r14,rsi
    0x20eddb7: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x20eddbc: lea    rdx,[rip+0xd269d3]        # 2e14796 <std::__1::piecewise_construct+0x1>
    0x20eddc3: mov    edi,0x10
    0x20eddc8: mov    ecx,0x10c
    0x20eddcd: mov    r8d,0x33
    0x20eddd3: xor    r9d,r9d
    0x20eddd6: mov    esi,eax
    0x20eddd8: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x20edddd: mov    rbx,rax
    0x20edde0: mov    rdi,rbx
    0x20edde3: call   1f3ab50 <GameCore::AI::PlotAdjacentToFeatureRequirement::AdjacentFeatureData::AdjacentFeatureData()@plt>
    0x20edde8: mov    eax,DWORD PTR [r14+0x8]
    0x20eddec: mov    DWORD PTR [rbx+0x8],eax
    0x20eddef: mov    rax,rbx
    0x20eddf2: add    rsp,0x8
    0x20eddf6: pop    rbx
    0x20eddf7: pop    r14
    0x20eddf9: ret
    */
    throw "TODO: reconstruct 0x20eddb0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::PlotAdjacentToFeatureRequirement::AdjacentFeatureData
// XP2 pending 0x20f3190
GameCore::AI::PlotAdjacentToFeatureRequirement::AdjacentFeatureData::AdjacentFeatureData() {
    /* XP2 assembly
    0x20f3190: push   rbx
    0x20f3191: mov    rbx,rdi
    0x20f3194: call   1e48480 <GameCore::AI::GameRequirementAnalysis::AnalysisData::AnalysisData()@plt>
    0x20f3199: mov    rax,QWORD PTR [rip+0x1a19bd0]        # 3b0cd70 <vtable for GameCore::AI::PlotAdjacentToFeatureRequirement::AdjacentFeatureData+0xf7708>
    0x20f31a0: add    rax,0x10
    0x20f31a4: mov    QWORD PTR [rbx],rax
    0x20f31a7: pop    rbx
    0x20f31a8: ret
    */
    throw "TODO: reconstruct 0x20f3190";
}
// XP2 pending 0x20f3900
GameCore::AI::PlotAdjacentToFeatureRequirement::AdjacentFeatureData::~AdjacentFeatureData() {
    /* XP2 assembly
    0x20f3900: push   rbx
    0x20f3901: mov    rbx,rdi
    0x20f3904: call   1e244e0 <GameCore::AI::GameRequirementAnalysis::AnalysisData::~AnalysisData()@plt>
    0x20f3909: mov    rdi,rbx
    0x20f390c: pop    rbx
    0x20f390d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x20f3900";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::PlotAdjacentToImprovementRequirement
// XP2 pending 0x20ede00
GameCore::AI::GameRequirementAnalysis::DataPtr GameCore::AI::PlotAdjacentToImprovementRequirement::InitializeData(const GameEffects::Arguments & arguments, const GameEffects::ArgumentList & newArguments) const {
    /* XP2 assembly
    0x20ede00: push   r15
    0x20ede02: push   r14
    0x20ede04: push   r13
    0x20ede06: push   r12
    0x20ede08: push   rbx
    0x20ede09: sub    rsp,0x20
    0x20ede0d: mov    rbx,rsi
    0x20ede10: xorps  xmm0,xmm0
    0x20ede13: movaps XMMWORD PTR [rsp],xmm0
    0x20ede17: mov    QWORD PTR [rsp+0x10],0x0
    0x20ede20: lea    r14,[rip+0xd4e9f1]        # 2e3c818 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x6bf8>
    0x20ede27: mov    rdi,r14
    0x20ede2a: call   1efa060 <std::__1::char_traits<char>::length(char const*)@plt>
    0x20ede2f: mov    r15,rsp
    0x20ede32: mov    rdi,r15
    0x20ede35: mov    rsi,r14
    0x20ede38: mov    rdx,rax
    0x20ede3b: call   1faa3f0 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::__init(char const*, unsigned long)@plt>
    0x20ede40: mov    rdi,rbx
    0x20ede43: mov    rsi,r15
    0x20ede46: call   1e46080 <std::MSVC2012::Detail::_Hash<std::MSVC2012::Detail::_Umap_traits<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::MSVC2012::Detail::_Uhash_compare<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::MSVC2012::hash<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > >, std::__1::equal_to<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > > >, std::__1::allocator<std::__1::pair<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > > >, false> >::find(std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const&) const@plt>
    0x20ede4b: mov    r15,rax
    0x20ede4e: mov    rdi,rsp
    0x20ede51: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x20ede56: mov    rdi,rbx
    0x20ede59: call   1f8c740 <std::MSVC2012::Detail::_Hash<std::MSVC2012::Detail::_Umap_traits<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::MSVC2012::Detail::_Uhash_compare<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::MSVC2012::hash<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > >, std::__1::equal_to<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > > >, std::__1::allocator<std::__1::pair<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > > >, false> >::end() const@plt>
    0x20ede5e: cmp    r15,rax
    0x20ede61: je     20edf0c
    0x20ede67: call   1ef55e0 <GameCore::Definitions::GetImprovementDefinitions()@plt>
    0x20ede6c: mov    r14,rax
    0x20ede6f: mov    rdi,r14
    0x20ede72: call   1e7a2e0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement>::begin() const@plt>
    0x20ede77: mov    rbx,rax
    0x20ede7a: mov    rdi,r14
    0x20ede7d: call   1e4bc70 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement>::end() const@plt>
    0x20ede82: mov    r12,rax
    0x20ede85: mov    QWORD PTR [rsp],r15
    0x20ede89: cmp    rbx,r12
    0x20ede8c: je     20edec0
    0x20ede8e: mov    r15,rsp
    0x20ede91: lea    r13,[rsp+0x18]
    0x20ede96: cs nop WORD PTR [rax+rax*1+0x0]
    0x20edea0: mov    rax,QWORD PTR [rbx]
    0x20edea3: mov    QWORD PTR [rsp+0x18],rax
    0x20edea8: mov    rdi,r15
    0x20edeab: mov    rsi,r13
    0x20edeae: call   20f29c0 <GameCore::AI::PlotAdjacentToImprovementRequirement::InitializeData(std::MSVC2012::unordered_map<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::MSVC2012::hash<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > >, std::__1::equal_to<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > >, std::__1::allocator<std::__1::pair<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > > > > const&, std::__1::vector<GameEffects::ArgumentDefinition, GameEffects::Memory::Allocator<GameEffects::ArgumentDefinition> > const&) const::$_6::operator()(GameCore::Definition::Improvement const* const&) const>
    0x20edeb3: test   al,al
    0x20edeb5: jne    20edec0
    0x20edeb7: add    rbx,0x8
    0x20edebb: cmp    r12,rbx
    0x20edebe: jne    20edea0
    0x20edec0: mov    rdi,r14
    0x20edec3: call   1e4bc70 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement>::end() const@plt>
    0x20edec8: cmp    rbx,rax
    0x20edecb: je     20edf0c
    0x20edecd: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x20eded2: lea    rdx,[rip+0xd268bd]        # 2e14796 <std::__1::piecewise_construct+0x1>
    0x20eded9: mov    edi,0x10
    0x20edede: mov    ecx,0x120
    0x20edee3: mov    r8d,0x33
    0x20edee9: xor    r9d,r9d
    0x20edeec: mov    esi,eax
    0x20edeee: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x20edef3: mov    r14,rax
    0x20edef6: mov    rdi,r14
    0x20edef9: call   1efc210 <GameCore::AI::PlotAdjacentToImprovementRequirement::AdjacentImprovementData::AdjacentImprovementData()@plt>
    0x20edefe: mov    rdi,QWORD PTR [rbx]
    0x20edf01: call   1f7faa0 <GameCore::Definition::Improvement::GetCollectionIndex() const@plt>
    0x20edf06: mov    DWORD PTR [r14+0x8],eax
    0x20edf0a: jmp    20edf0f
    0x20edf0c: xor    r14d,r14d
    0x20edf0f: mov    rax,r14
    0x20edf12: add    rsp,0x20
    0x20edf16: pop    rbx
    0x20edf17: pop    r12
    0x20edf19: pop    r13
    0x20edf1b: pop    r14
    0x20edf1d: pop    r15
    0x20edf1f: ret
    0x20edf20: mov    rbx,rax
    0x20edf23: mov    rdi,rsp
    0x20edf26: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x20edf2b: mov    rdi,rbx
    0x20edf2e: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x20ede00";
}
// XP2 pending 0x20edf40
bool GameCore::AI::PlotAdjacentToImprovementRequirement::MeetsRequirement(GameCore::AI::GameModifierAnalysis & analysis, GameCore::AI::GameRequirementAnalysis::DataPtr data, GameCore::AI::AiMapChanges & changes) const {
    /* XP2 assembly
    0x20edf40: push   rbp
    0x20edf41: push   r15
    0x20edf43: push   r14
    0x20edf45: push   r12
    0x20edf47: push   rbx
    0x20edf48: sub    rsp,0x80
    0x20edf4f: mov    r14,rcx
    0x20edf52: mov    r15,rdx
    0x20edf55: mov    rbx,rsi
    0x20edf58: test   r15,r15
    0x20edf5b: je     20ee003
    0x20edf61: mov    rdi,QWORD PTR [rbx+0x88]
    0x20edf68: test   rdi,rdi
    0x20edf6b: je     20ee003
    0x20edf71: call   1fb8a58 <GameCore::Map::Plot::Instance::GetX() const@plt>
    0x20edf76: mov    ebp,eax
    0x20edf78: mov    rdi,QWORD PTR [rbx+0x88]
    0x20edf7f: call   1fb8910 <GameCore::Map::Plot::Instance::GetY() const@plt>
    0x20edf84: lea    rdi,[rsp+0x40]
    0x20edf89: mov    esi,ebp
    0x20edf8b: mov    edx,eax
    0x20edf8d: call   1e23f30 <HEXVec_i::HEXVec_i(int, int)@plt>
    0x20edf92: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x20edf97: mov    r12,rax
    0x20edf9a: mov    eax,DWORD PTR [r15+0x8]
    0x20edf9e: mov    BYTE PTR [rsp+0x27],0x0
    0x20edfa3: mov    rbx,QWORD PTR [rbx+0x88]
    0x20edfaa: lea    rcx,[rsp+0x27]
    0x20edfaf: mov    QWORD PTR [rsp+0x28],rcx
    0x20edfb4: mov    DWORD PTR [rsp+0x30],eax
    0x20edfb8: mov    QWORD PTR [rsp+0x38],r14
    0x20edfbd: mov    rax,QWORD PTR [rsp+0x38]
    0x20edfc2: mov    QWORD PTR [rsp+0x10],rax
    0x20edfc7: movups xmm0,XMMWORD PTR [rsp+0x28]
    0x20edfcc: movups XMMWORD PTR [rsp],xmm0
    0x20edfd0: lea    rbp,[rsp+0x50]
    0x20edfd5: mov    rdi,rbp
    0x20edfd8: call   20ee030 <std::__1::function<void (GameCore::Map::Plot::Instance const*)>::function<GameCore::AI::PlotAdjacentToImprovementRequirement::MeetsRequirement(GameCore::AI::GameModifierAnalysis&, GameCore::AI::GameRequirementAnalysis::AnalysisData const*, Types::Vector<GameCore::AI::AiMapChange, Types::LinearAlloc::Default<1u, 0u> >&) const::$_7, void>(GameCore::AI::PlotAdjacentToImprovementRequirement::MeetsRequirement(GameCore::AI::GameModifierAnalysis&, GameCore::AI::GameRequirementAnalysis::AnalysisData const*, Types::Vector<GameCore::AI::AiMapChange, Types::LinearAlloc::Default<1u, 0u> >&) const::$_7)>
    0x20edfdd: mov    edx,0x1
    0x20edfe2: mov    rdi,r12
    0x20edfe5: mov    rsi,rbx
    0x20edfe8: mov    rcx,rbp
    0x20edfeb: call   1e8b0a0 <GameCore::Map::IInstance::IterateRing(GameCore::Map::Plot::Instance const*, unsigned int, std::__1::function<void (GameCore::Map::Plot::Instance const*)>) const@plt>
    0x20edff0: lea    rdi,[rsp+0x50]
    0x20edff5: call   1f04790 <std::__1::function<void (GameCore::Map::Plot::Instance const*)>::~function()@plt>
    0x20edffa: cmp    BYTE PTR [rsp+0x27],0x0
    0x20edfff: mov    al,0x1
    0x20ee001: jne    20ee005
    0x20ee003: xor    eax,eax
    0x20ee005: add    rsp,0x80
    0x20ee00c: pop    rbx
    0x20ee00d: pop    r12
    0x20ee00f: pop    r14
    0x20ee011: pop    r15
    0x20ee013: pop    rbp
    0x20ee014: ret
    0x20ee015: mov    rbx,rax
    0x20ee018: lea    rdi,[rsp+0x50]
    0x20ee01d: call   1f04790 <std::__1::function<void (GameCore::Map::Plot::Instance const*)>::~function()@plt>
    0x20ee022: mov    rdi,rbx
    0x20ee025: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x20edf40";
}
// XP2 pending 0x20ee060
GameCore::AI::GameRequirementAnalysis::DataPtr GameCore::AI::PlotAdjacentToImprovementRequirement::clone(GameCore::AI::GameRequirementAnalysis::DataPtr data) const {
    /* XP2 assembly
    0x20ee060: push   r14
    0x20ee062: push   rbx
    0x20ee063: push   rax
    0x20ee064: mov    r14,rsi
    0x20ee067: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x20ee06c: lea    rdx,[rip+0xd26723]        # 2e14796 <std::__1::piecewise_construct+0x1>
    0x20ee073: mov    edi,0x10
    0x20ee078: mov    ecx,0x141
    0x20ee07d: mov    r8d,0x33
    0x20ee083: xor    r9d,r9d
    0x20ee086: mov    esi,eax
    0x20ee088: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x20ee08d: mov    rbx,rax
    0x20ee090: mov    rdi,rbx
    0x20ee093: call   1efc210 <GameCore::AI::PlotAdjacentToImprovementRequirement::AdjacentImprovementData::AdjacentImprovementData()@plt>
    0x20ee098: mov    eax,DWORD PTR [r14+0x8]
    0x20ee09c: mov    DWORD PTR [rbx+0x8],eax
    0x20ee09f: mov    rax,rbx
    0x20ee0a2: add    rsp,0x8
    0x20ee0a6: pop    rbx
    0x20ee0a7: pop    r14
    0x20ee0a9: ret
    */
    throw "TODO: reconstruct 0x20ee060";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::PlotAdjacentToImprovementRequirement::AdjacentImprovementData
// XP2 pending 0x20f31d0
GameCore::AI::PlotAdjacentToImprovementRequirement::AdjacentImprovementData::AdjacentImprovementData() {
    /* XP2 assembly
    0x20f31d0: push   rbx
    0x20f31d1: mov    rbx,rdi
    0x20f31d4: call   1e48480 <GameCore::AI::GameRequirementAnalysis::AnalysisData::AnalysisData()@plt>
    0x20f31d9: mov    rax,QWORD PTR [rip+0x1a20570]        # 3b13750 <vtable for GameCore::AI::PlotAdjacentToImprovementRequirement::AdjacentImprovementData+0xfe0a8>
    0x20f31e0: add    rax,0x10
    0x20f31e4: mov    QWORD PTR [rbx],rax
    0x20f31e7: pop    rbx
    0x20f31e8: ret
    */
    throw "TODO: reconstruct 0x20f31d0";
}
// XP2 pending 0x20f3920
GameCore::AI::PlotAdjacentToImprovementRequirement::AdjacentImprovementData::~AdjacentImprovementData() {
    /* XP2 assembly
    0x20f3920: push   rbx
    0x20f3921: mov    rbx,rdi
    0x20f3924: call   1e244e0 <GameCore::AI::GameRequirementAnalysis::AnalysisData::~AnalysisData()@plt>
    0x20f3929: mov    rdi,rbx
    0x20f392c: pop    rbx
    0x20f392d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x20f3920";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::PlotAdjacentToLakeRequirement
// XP2 pending 0x20edae0
GameCore::AI::GameRequirementAnalysis::DataPtr GameCore::AI::PlotAdjacentToLakeRequirement::InitializeData(const GameEffects::Arguments & arguments, const GameEffects::ArgumentList & newArguments) const {
    /* XP2 assembly
    0x20edae0: xor    eax,eax
    0x20edae2: ret
    */
    throw "TODO: reconstruct 0x20edae0";
}
// XP2 pending 0x20edaf0
bool GameCore::AI::PlotAdjacentToLakeRequirement::MeetsRequirement(GameCore::AI::GameModifierAnalysis & analysis, GameCore::AI::GameRequirementAnalysis::DataPtr data, GameCore::AI::AiMapChanges & changes) const {
    /* XP2 assembly
    0x20edaf0: push   r15
    0x20edaf2: push   r14
    0x20edaf4: push   rbx
    0x20edaf5: sub    rsp,0x40
    0x20edaf9: mov    rbx,rsi
    0x20edafc: cmp    QWORD PTR [rbx+0x88],0x0
    0x20edb04: je     20edb52
    0x20edb06: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x20edb0b: mov    r14,rax
    0x20edb0e: mov    BYTE PTR [rsp+0xf],0x0
    0x20edb13: mov    rbx,QWORD PTR [rbx+0x88]
    0x20edb1a: lea    r15,[rsp+0x10]
    0x20edb1f: lea    rsi,[rsp+0xf]
    0x20edb24: mov    rdi,r15
    0x20edb27: call   20edb80 <std::__1::function<void (GameCore::Map::Plot::Instance const*)>::function<GameCore::AI::PlotAdjacentToLakeRequirement::MeetsRequirement(GameCore::AI::GameModifierAnalysis&, GameCore::AI::GameRequirementAnalysis::AnalysisData const*, Types::Vector<GameCore::AI::AiMapChange, Types::LinearAlloc::Default<1u, 0u> >&) const::$_3, void>(GameCore::AI::PlotAdjacentToLakeRequirement::MeetsRequirement(GameCore::AI::GameModifierAnalysis&, GameCore::AI::GameRequirementAnalysis::AnalysisData const*, Types::Vector<GameCore::AI::AiMapChange, Types::LinearAlloc::Default<1u, 0u> >&) const::$_3)>
    0x20edb2c: mov    edx,0x1
    0x20edb31: mov    rdi,r14
    0x20edb34: mov    rsi,rbx
    0x20edb37: mov    rcx,r15
    0x20edb3a: call   1e8b0a0 <GameCore::Map::IInstance::IterateRing(GameCore::Map::Plot::Instance const*, unsigned int, std::__1::function<void (GameCore::Map::Plot::Instance const*)>) const@plt>
    0x20edb3f: lea    rdi,[rsp+0x10]
    0x20edb44: call   1f04790 <std::__1::function<void (GameCore::Map::Plot::Instance const*)>::~function()@plt>
    0x20edb49: cmp    BYTE PTR [rsp+0xf],0x0
    0x20edb4e: mov    al,0x1
    0x20edb50: jne    20edb54
    0x20edb52: xor    eax,eax
    0x20edb54: add    rsp,0x40
    0x20edb58: pop    rbx
    0x20edb59: pop    r14
    0x20edb5b: pop    r15
    0x20edb5d: ret
    0x20edb5e: mov    rbx,rax
    0x20edb61: lea    rdi,[rsp+0x10]
    0x20edb66: call   1f04790 <std::__1::function<void (GameCore::Map::Plot::Instance const*)>::~function()@plt>
    0x20edb6b: mov    rdi,rbx
    0x20edb6e: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x20edaf0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::PlotAdjacentToOwnerRequirement
// XP2 pending 0x20ee0b0
GameCore::AI::GameRequirementAnalysis::DataPtr GameCore::AI::PlotAdjacentToOwnerRequirement::InitializeData(const GameEffects::Arguments & arguments, const GameEffects::ArgumentList & newArguments) const {
    /* XP2 assembly
    0x20ee0b0: xor    eax,eax
    0x20ee0b2: ret
    */
    throw "TODO: reconstruct 0x20ee0b0";
}
// XP2 pending 0x20ee0c0
bool GameCore::AI::PlotAdjacentToOwnerRequirement::MeetsRequirement(GameCore::AI::GameModifierAnalysis & analysis, GameCore::AI::GameRequirementAnalysis::DataPtr data, GameCore::AI::AiMapChanges & changes) const {
    /* XP2 assembly
    0x20ee0c0: push   r15
    0x20ee0c2: push   r14
    0x20ee0c4: push   r12
    0x20ee0c6: push   rbx
    0x20ee0c7: sub    rsp,0x18
    0x20ee0cb: mov    r14,rsi
    0x20ee0ce: mov    rdi,QWORD PTR [r14+0x80]
    0x20ee0d5: test   rdi,rdi
    0x20ee0d8: je     20ee1ca
    0x20ee0de: cmp    QWORD PTR [r14+0x90],0x0
    0x20ee0e6: je     20ee1ca
    0x20ee0ec: cmp    DWORD PTR [r14+0x5c],0xffffffff
    0x20ee0f1: je     20ee17d
    0x20ee0f7: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x20ee0fc: mov    rbx,rax
    0x20ee0ff: mov    rdi,rbx
    0x20ee102: call   1f61d00 <GameCore::Player::Units::begin() const@plt>
    0x20ee107: mov    QWORD PTR [rsp+0x10],rax
    0x20ee10c: mov    rdi,rbx
    0x20ee10f: call   1edecd0 <GameCore::Player::Units::end() const@plt>
    0x20ee114: mov    QWORD PTR [rsp+0x8],rax
    0x20ee119: lea    rdi,[rsp+0x10]
    0x20ee11e: lea    rsi,[rsp+0x8]
    0x20ee123: call   1f5b630 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x20ee128: test   al,al
    0x20ee12a: je     20ee17d
    0x20ee12c: lea    r12,[rsp+0x10]
    0x20ee131: lea    r15,[rsp+0x8]
    0x20ee136: cs nop WORD PTR [rax+rax*1+0x0]
    0x20ee140: mov    rdi,r12
    0x20ee143: call   1ee3800 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::const_iterator::operator*() const@plt>
    0x20ee148: mov    rbx,rax
    0x20ee14b: mov    rdi,rbx
    0x20ee14e: call   1e0fc50 <GameCore::Unit::IInstance::GetType() const@plt>
    0x20ee153: cmp    eax,DWORD PTR [r14+0x5c]
    0x20ee157: jne    20ee166
    0x20ee159: mov    rdi,rbx
    0x20ee15c: call   1e0b440 <GameCore::Unit::Instance::GetAiController() const@plt>
    0x20ee161: cmp    eax,0xffffffff
    0x20ee164: je     20ee1e1
    0x20ee166: mov    rdi,r12
    0x20ee169: call   1f4f740 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::const_iterator::operator++()@plt>
    0x20ee16e: mov    rdi,r12
    0x20ee171: mov    rsi,r15
    0x20ee174: call   1f5b630 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x20ee179: test   al,al
    0x20ee17b: jne    20ee140
    0x20ee17d: mov    rdi,QWORD PTR [r14+0x90]
    0x20ee184: call   1e0b440 <GameCore::Unit::Instance::GetAiController() const@plt>
    0x20ee189: cmp    eax,0xffffffff
    0x20ee18c: je     20ee1ca
    0x20ee18e: mov    rdi,QWORD PTR [r14+0x80]
    0x20ee195: call   1e47750 <GameCore::Player::Instance::GetBehaviorTreeManager() const@plt>
    0x20ee19a: mov    rbx,rax
    0x20ee19d: mov    rdi,QWORD PTR [r14+0x90]
    0x20ee1a4: call   1e0b440 <GameCore::Unit::Instance::GetAiController() const@plt>
    0x20ee1a9: mov    rdi,rbx
    0x20ee1ac: mov    esi,eax
    0x20ee1ae: call   1f71d20 <GameCore::AI::BehaviorTree::Manager::FindById(unsigned int) const@plt>
    0x20ee1b3: test   rax,rax
    0x20ee1b6: je     20ee1ca
    0x20ee1b8: mov    rdi,rax
    0x20ee1bb: call   1e0f690 <GameCore::AI::BehaviorTree::BehaviorTree::GetOperation() const@plt>
    0x20ee1c0: mov    rcx,rax
    0x20ee1c3: mov    al,0x1
    0x20ee1c5: test   rcx,rcx
    0x20ee1c8: jne    20ee1d5
    0x20ee1ca: cmp    QWORD PTR [r14+0x80],0x0
    0x20ee1d2: setne  al
    0x20ee1d5: add    rsp,0x18
    0x20ee1d9: pop    rbx
    0x20ee1da: pop    r12
    0x20ee1dc: pop    r14
    0x20ee1de: pop    r15
    0x20ee1e0: ret
    0x20ee1e1: xor    eax,eax
    0x20ee1e3: jmp    20ee1d5
    */
    throw "TODO: reconstruct 0x20ee0c0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::PlotAdjacentToResourceRequirement
// XP2 pending 0x20ee2b0
GameCore::AI::GameRequirementAnalysis::DataPtr GameCore::AI::PlotAdjacentToResourceRequirement::InitializeData(const GameEffects::Arguments & arguments, const GameEffects::ArgumentList & newArguments) const {
    /* XP2 assembly
    0x20ee2b0: push   rbp
    0x20ee2b1: push   r14
    0x20ee2b3: push   rbx
    0x20ee2b4: sub    rsp,0x20
    0x20ee2b8: mov    rbp,rsi
    0x20ee2bb: xorps  xmm0,xmm0
    0x20ee2be: movaps XMMWORD PTR [rsp],xmm0
    0x20ee2c2: mov    QWORD PTR [rsp+0x10],0x0
    0x20ee2cb: lea    rbx,[rip+0xd2651b]        # 2e147ed <std::__1::piecewise_construct+0x58>
    0x20ee2d2: mov    rdi,rbx
    0x20ee2d5: call   1efa060 <std::__1::char_traits<char>::length(char const*)@plt>
    0x20ee2da: mov    r14,rsp
    0x20ee2dd: mov    rdi,r14
    0x20ee2e0: mov    rsi,rbx
    0x20ee2e3: mov    rdx,rax
    0x20ee2e6: call   1faa3f0 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::__init(char const*, unsigned long)@plt>
    0x20ee2eb: mov    rdi,rbp
    0x20ee2ee: mov    rsi,r14
    0x20ee2f1: call   1e46080 <std::MSVC2012::Detail::_Hash<std::MSVC2012::Detail::_Umap_traits<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::MSVC2012::Detail::_Uhash_compare<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::MSVC2012::hash<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > >, std::__1::equal_to<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > > >, std::__1::allocator<std::__1::pair<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > > >, false> >::find(std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const&) const@plt>
    0x20ee2f6: mov    rbx,rax
    0x20ee2f9: mov    rdi,rsp
    0x20ee2fc: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x20ee301: mov    rdi,rbp
    0x20ee304: call   1f8c740 <std::MSVC2012::Detail::_Hash<std::MSVC2012::Detail::_Umap_traits<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::MSVC2012::Detail::_Uhash_compare<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::MSVC2012::hash<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > >, std::__1::equal_to<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > > >, std::__1::allocator<std::__1::pair<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > > >, false> >::end() const@plt>
    0x20ee309: cmp    rbx,rax
    0x20ee30c: je     20ee354
    0x20ee30e: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x20ee313: mov    ebp,eax
    0x20ee315: lea    rdx,[rip+0xd2647a]        # 2e14796 <std::__1::piecewise_construct+0x1>
    0x20ee31c: mov    edi,0x10
    0x20ee321: mov    ecx,0x188
    0x20ee326: mov    r8d,0x33
    0x20ee32c: xor    r9d,r9d
    0x20ee32f: mov    esi,ebp
    0x20ee331: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x20ee336: mov    r14,rax
    0x20ee339: mov    rdi,r14
    0x20ee33c: call   1f63690 <GameCore::AI::PlotAdjacentToResourceRequirement::AdjacentResourceData::AdjacentResourceData()@plt>
    0x20ee341: mov    rax,rbx
    0x20ee344: add    rbx,0x28
    0x20ee348: test   BYTE PTR [rax+0x28],0x1
    0x20ee34c: jne    20ee359
    0x20ee34e: add    rbx,0x1
    0x20ee352: jmp    20ee35d
    0x20ee354: xor    r14d,r14d
    0x20ee357: jmp    20ee36c
    0x20ee359: mov    rbx,QWORD PTR [rbx+0x10]
    0x20ee35d: mov    rdi,r14
    0x20ee360: add    rdi,0x8
    0x20ee364: mov    rsi,rbx
    0x20ee367: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x20ee36c: mov    rax,r14
    0x20ee36f: add    rsp,0x20
    0x20ee373: pop    rbx
    0x20ee374: pop    r14
    0x20ee376: pop    rbp
    0x20ee377: ret
    0x20ee378: mov    rbx,rax
    0x20ee37b: lea    rdx,[rip+0xd26414]        # 2e14796 <std::__1::piecewise_construct+0x1>
    0x20ee382: mov    ecx,0x188
    0x20ee387: mov    r8d,0x33
    0x20ee38d: xor    r9d,r9d
    0x20ee390: mov    rdi,r14
    0x20ee393: mov    esi,ebp
    0x20ee395: call   1e29870 <operator delete(void*, int, char const*, int, int, int)@plt>
    0x20ee39a: mov    rdi,rbx
    0x20ee39d: call   1f76d40 <_Unwind_Resume@plt>
    0x20ee3a2: mov    rbx,rax
    0x20ee3a5: mov    rdi,rsp
    0x20ee3a8: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x20ee3ad: mov    rdi,rbx
    0x20ee3b0: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x20ee2b0";
}
// XP2 pending 0x20ee3c0
bool GameCore::AI::PlotAdjacentToResourceRequirement::MeetsRequirement(GameCore::AI::GameModifierAnalysis & analysis, GameCore::AI::GameRequirementAnalysis::DataPtr data, GameCore::AI::AiMapChanges & changes) const {
    /* XP2 assembly
    0x20ee3c0: push   rbp
    0x20ee3c1: push   r15
    0x20ee3c3: push   r14
    0x20ee3c5: push   rbx
    0x20ee3c6: sub    rsp,0x48
    0x20ee3ca: mov    r15,rdx
    0x20ee3cd: mov    rbx,rsi
    0x20ee3d0: test   r15,r15
    0x20ee3d3: je     20ee489
    0x20ee3d9: mov    rdi,QWORD PTR [rbx+0x88]
    0x20ee3e0: test   rdi,rdi
    0x20ee3e3: je     20ee489
    0x20ee3e9: call   1fb8a58 <GameCore::Map::Plot::Instance::GetX() const@plt>
    0x20ee3ee: mov    ebp,eax
    0x20ee3f0: mov    rdi,QWORD PTR [rbx+0x88]
    0x20ee3f7: call   1fb8910 <GameCore::Map::Plot::Instance::GetY() const@plt>
    0x20ee3fc: lea    rdi,[rsp+0x38]
    0x20ee401: mov    esi,ebp
    0x20ee403: mov    edx,eax
    0x20ee405: call   1e23f30 <HEXVec_i::HEXVec_i(int, int)@plt>
    0x20ee40a: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x20ee40f: mov    QWORD PTR [rsp+0x10],rax
    0x20ee414: call   1e4bf70 <GameCore::Definitions::GetResourceDefinitions()@plt>
    0x20ee419: mov    r14,rax
    0x20ee41c: add    r15,0x8
    0x20ee420: lea    rbx,[rsp+0x8]
    0x20ee425: mov    rdi,rbx
    0x20ee428: mov    rsi,r15
    0x20ee42b: call   1f8f2f0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x20ee430: mov    BYTE PTR [rsp+0x7],0x0
    0x20ee435: lea    rdi,[rsp+0x18]
    0x20ee43a: mov    rsi,rbx
    0x20ee43d: call   1f8f2f0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x20ee442: mov    QWORD PTR [rsp+0x20],r14
    0x20ee447: lea    rax,[rsp+0x10]
    0x20ee44c: mov    QWORD PTR [rsp+0x28],rax
    0x20ee451: lea    rax,[rsp+0x7]
    0x20ee456: mov    QWORD PTR [rsp+0x30],rax
    0x20ee45b: lea    rdi,[rsp+0x38]
    0x20ee460: lea    rsi,[rsp+0x18]
    0x20ee465: call   20ee4c0 <void Hex::EnumerateNeighborhood<GameCore::AI::PlotAdjacentToResourceRequirement::MeetsRequirement(GameCore::AI::GameModifierAnalysis&, GameCore::AI::GameRequirementAnalysis::AnalysisData const*, Types::Vector<GameCore::AI::AiMapChange, Types::LinearAlloc::Default<1u, 0u> >&) const::$_9>(HEXVec_i const&, unsigned int, GameCore::AI::PlotAdjacentToResourceRequirement::MeetsRequirement(GameCore::AI::GameModifierAnalysis&, GameCore::AI::GameRequirementAnalysis::AnalysisData const*, Types::Vector<GameCore::AI::AiMapChange, Types::LinearAlloc::Default<1u, 0u> >&) const::$_9&)>
    0x20ee46a: mov    bl,BYTE PTR [rsp+0x7]
    0x20ee46e: lea    rdi,[rsp+0x18]
    0x20ee473: call   20ee550 <GameCore::AI::PlotAdjacentToResourceRequirement::MeetsRequirement(GameCore::AI::GameModifierAnalysis&, GameCore::AI::GameRequirementAnalysis::AnalysisData const*, Types::Vector<GameCore::AI::AiMapChange, Types::LinearAlloc::Default<1u, 0u> >&) const::$_9::~$_9()>
    0x20ee478: lea    rdi,[rsp+0x8]
    0x20ee47d: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x20ee482: mov    al,0x1
    0x20ee484: cmp    bl,0x0
    0x20ee487: jne    20ee48b
    0x20ee489: xor    eax,eax
    0x20ee48b: add    rsp,0x48
    0x20ee48f: pop    rbx
    0x20ee490: pop    r14
    0x20ee492: pop    r15
    0x20ee494: pop    rbp
    0x20ee495: ret
    0x20ee496: mov    rbx,rax
    0x20ee499: lea    rdi,[rsp+0x18]
    0x20ee49e: call   20ee550 <GameCore::AI::PlotAdjacentToResourceRequirement::MeetsRequirement(GameCore::AI::GameModifierAnalysis&, GameCore::AI::GameRequirementAnalysis::AnalysisData const*, Types::Vector<GameCore::AI::AiMapChange, Types::LinearAlloc::Default<1u, 0u> >&) const::$_9::~$_9()>
    0x20ee4a3: jmp    20ee4a8
    0x20ee4a5: mov    rbx,rax
    0x20ee4a8: lea    rdi,[rsp+0x8]
    0x20ee4ad: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x20ee4b2: mov    rdi,rbx
    0x20ee4b5: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x20ee3c0";
}
// XP2 pending 0x20ee560
GameCore::AI::GameRequirementAnalysis::DataPtr GameCore::AI::PlotAdjacentToResourceRequirement::clone(GameCore::AI::GameRequirementAnalysis::DataPtr data) const {
    /* XP2 assembly
    0x20ee560: push   rbp
    0x20ee561: push   r14
    0x20ee563: push   rbx
    0x20ee564: mov    rbx,rsi
    0x20ee567: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x20ee56c: mov    r14d,eax
    0x20ee56f: lea    rdx,[rip+0xd26220]        # 2e14796 <std::__1::piecewise_construct+0x1>
    0x20ee576: mov    edi,0x10
    0x20ee57b: mov    ecx,0x1ad
    0x20ee580: mov    r8d,0x33
    0x20ee586: xor    r9d,r9d
    0x20ee589: mov    esi,r14d
    0x20ee58c: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x20ee591: mov    rbp,rax
    0x20ee594: mov    rdi,rbp
    0x20ee597: call   1f63690 <GameCore::AI::PlotAdjacentToResourceRequirement::AdjacentResourceData::AdjacentResourceData()@plt>
    0x20ee59c: add    rbx,0x8
    0x20ee5a0: mov    rdi,rbp
    0x20ee5a3: add    rdi,0x8
    0x20ee5a7: mov    rsi,rbx
    0x20ee5aa: call   1ec8340 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x20ee5af: mov    rax,rbp
    0x20ee5b2: pop    rbx
    0x20ee5b3: pop    r14
    0x20ee5b5: pop    rbp
    0x20ee5b6: ret
    0x20ee5b7: mov    rbx,rax
    0x20ee5ba: lea    rdx,[rip+0xd261d5]        # 2e14796 <std::__1::piecewise_construct+0x1>
    0x20ee5c1: mov    ecx,0x1ad
    0x20ee5c6: mov    r8d,0x33
    0x20ee5cc: xor    r9d,r9d
    0x20ee5cf: mov    rdi,rbp
    0x20ee5d2: mov    esi,r14d
    0x20ee5d5: call   1e29870 <operator delete(void*, int, char const*, int, int, int)@plt>
    0x20ee5da: mov    rdi,rbx
    0x20ee5dd: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x20ee560";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::PlotAdjacentToResourceRequirement::AdjacentResourceData
// XP2 pending 0x20f3200
GameCore::AI::PlotAdjacentToResourceRequirement::AdjacentResourceData::AdjacentResourceData() {
    /* XP2 assembly
    0x20f3200: push   r14
    0x20f3202: push   rbx
    0x20f3203: push   rax
    0x20f3204: mov    rbx,rdi
    0x20f3207: call   1e48480 <GameCore::AI::GameRequirementAnalysis::AnalysisData::AnalysisData()@plt>
    0x20f320c: mov    rax,QWORD PTR [rip+0x1a12fdd]        # 3b061f0 <vtable for GameCore::AI::PlotAdjacentToResourceRequirement::AdjacentResourceData+0xf0b08>
    0x20f3213: add    rax,0x10
    0x20f3217: mov    QWORD PTR [rbx],rax
    0x20f321a: lea    rdi,[rbx+0x8]
    0x20f321e: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x20f3223: add    rsp,0x8
    0x20f3227: pop    rbx
    0x20f3228: pop    r14
    0x20f322a: ret
    0x20f322b: mov    r14,rax
    0x20f322e: mov    rdi,rbx
    0x20f3231: call   1e244e0 <GameCore::AI::GameRequirementAnalysis::AnalysisData::~AnalysisData()@plt>
    0x20f3236: mov    rdi,r14
    0x20f3239: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x20f3200";
}
// XP2 pending 0x20f3940
GameCore::AI::PlotAdjacentToResourceRequirement::AdjacentResourceData::~AdjacentResourceData() {
    /* XP2 assembly
    0x20f3940: push   rbx
    0x20f3941: mov    rbx,rdi
    0x20f3944: mov    rax,QWORD PTR [rip+0x1a128a5]        # 3b061f0 <vtable for GameCore::AI::PlotAdjacentToResourceRequirement::AdjacentResourceData+0xf0b08>
    0x20f394b: add    rax,0x10
    0x20f394f: mov    QWORD PTR [rbx],rax
    0x20f3952: lea    rdi,[rbx+0x8]
    0x20f3956: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x20f395b: mov    rdi,rbx
    0x20f395e: pop    rbx
    0x20f395f: jmp    1e244e0 <GameCore::AI::GameRequirementAnalysis::AnalysisData::~AnalysisData()@plt>
    */
    throw "TODO: reconstruct 0x20f3940";
}
// XP2 pending 0x20f3970
GameCore::AI::PlotAdjacentToResourceRequirement::AdjacentResourceData::~AdjacentResourceData() {
    /* XP2 assembly
    0x20f3970: push   rbx
    0x20f3971: mov    rbx,rdi
    0x20f3974: call   1f301a0 <GameCore::AI::PlotAdjacentToResourceRequirement::AdjacentResourceData::~AdjacentResourceData()@plt>
    0x20f3979: mov    rdi,rbx
    0x20f397c: pop    rbx
    0x20f397d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x20f3970";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::PlotAdjacentToRiverRequirement
// XP2 pending 0x20ee5f0
GameCore::AI::GameRequirementAnalysis::DataPtr GameCore::AI::PlotAdjacentToRiverRequirement::InitializeData(const GameEffects::Arguments & arguments, const GameEffects::ArgumentList & newArguments) const {
    /* XP2 assembly
    0x20ee5f0: xor    eax,eax
    0x20ee5f2: ret
    */
    throw "TODO: reconstruct 0x20ee5f0";
}
// XP2 pending 0x20ee600
bool GameCore::AI::PlotAdjacentToRiverRequirement::MeetsRequirement(GameCore::AI::GameModifierAnalysis & analysis, GameCore::AI::GameRequirementAnalysis::DataPtr data, GameCore::AI::AiMapChanges & changes) const {
    /* XP2 assembly
    0x20ee600: push   rax
    0x20ee601: mov    rdi,QWORD PTR [rsi+0x88]
    0x20ee608: test   rdi,rdi
    0x20ee60b: je     20ee613
    0x20ee60d: pop    rax
    0x20ee60e: jmp    1fb8de0 <GameCore::Map::Plot::Instance::IsRiver() const@plt>
    0x20ee613: mov    rdi,QWORD PTR [rsi+0x78]
    0x20ee617: test   rdi,rdi
    0x20ee61a: je     20ee628
    0x20ee61c: call   1fa72e0 <GameCore::District::Instance::GetPlot() const@plt>
    0x20ee621: test   rax,rax
    0x20ee624: jne    20ee63b
    0x20ee626: jmp    20ee644
    0x20ee628: mov    rdi,QWORD PTR [rsi+0x70]
    0x20ee62c: test   rdi,rdi
    0x20ee62f: je     20ee644
    0x20ee631: call   1f8bf40 <GameCore::City::IInstance::GetPlot() const@plt>
    0x20ee636: test   rax,rax
    0x20ee639: je     20ee644
    0x20ee63b: mov    rdi,rax
    0x20ee63e: pop    rax
    0x20ee63f: jmp    1fb8de0 <GameCore::Map::Plot::Instance::IsRiver() const@plt>
    0x20ee644: xor    eax,eax
    0x20ee646: pop    rcx
    0x20ee647: ret
    */
    throw "TODO: reconstruct 0x20ee600";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::PlotAdjacentToWonderRequirement
// XP2 pending 0x20ee1f0
GameCore::AI::GameRequirementAnalysis::DataPtr GameCore::AI::PlotAdjacentToWonderRequirement::InitializeData(const GameEffects::Arguments & arguments, const GameEffects::ArgumentList & newArguments) const {
    /* XP2 assembly
    0x20ee1f0: xor    eax,eax
    0x20ee1f2: ret
    */
    throw "TODO: reconstruct 0x20ee1f0";
}
// XP2 pending 0x20ee200
bool GameCore::AI::PlotAdjacentToWonderRequirement::MeetsRequirement(GameCore::AI::GameModifierAnalysis & analysis, GameCore::AI::GameRequirementAnalysis::DataPtr data, GameCore::AI::AiMapChanges & changes) const {
    /* XP2 assembly
    0x20ee200: push   r15
    0x20ee202: push   r14
    0x20ee204: push   r12
    0x20ee206: push   rbx
    0x20ee207: sub    rsp,0x48
    0x20ee20b: mov    r14,rcx
    0x20ee20e: mov    rbx,rsi
    0x20ee211: cmp    QWORD PTR [rbx+0x88],0x0
    0x20ee219: je     20ee26b
    0x20ee21b: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x20ee220: mov    r15,rax
    0x20ee223: mov    BYTE PTR [rsp+0xf],0x0
    0x20ee228: mov    rbx,QWORD PTR [rbx+0x88]
    0x20ee22f: lea    r12,[rsp+0x10]
    0x20ee234: lea    rsi,[rsp+0xf]
    0x20ee239: mov    rdi,r12
    0x20ee23c: mov    rdx,r14
    0x20ee23f: call   20ee290 <std::__1::function<void (GameCore::Map::Plot::Instance const*)>::function<GameCore::AI::PlotAdjacentToWonderRequirement::MeetsRequirement(GameCore::AI::GameModifierAnalysis&, GameCore::AI::GameRequirementAnalysis::AnalysisData const*, Types::Vector<GameCore::AI::AiMapChange, Types::LinearAlloc::Default<1u, 0u> >&) const::$_8, void>(GameCore::AI::PlotAdjacentToWonderRequirement::MeetsRequirement(GameCore::AI::GameModifierAnalysis&, GameCore::AI::GameRequirementAnalysis::AnalysisData const*, Types::Vector<GameCore::AI::AiMapChange, Types::LinearAlloc::Default<1u, 0u> >&) const::$_8)>
    0x20ee244: mov    edx,0x1
    0x20ee249: mov    rdi,r15
    0x20ee24c: mov    rsi,rbx
    0x20ee24f: mov    rcx,r12
    0x20ee252: call   1e8b0a0 <GameCore::Map::IInstance::IterateRing(GameCore::Map::Plot::Instance const*, unsigned int, std::__1::function<void (GameCore::Map::Plot::Instance const*)>) const@plt>
    0x20ee257: lea    rdi,[rsp+0x10]
    0x20ee25c: call   1f04790 <std::__1::function<void (GameCore::Map::Plot::Instance const*)>::~function()@plt>
    0x20ee261: cmp    BYTE PTR [rsp+0xf],0x0
    0x20ee266: setne  al
    0x20ee269: jmp    20ee26d
    0x20ee26b: xor    eax,eax
    0x20ee26d: add    rsp,0x48
    0x20ee271: pop    rbx
    0x20ee272: pop    r12
    0x20ee274: pop    r14
    0x20ee276: pop    r15
    0x20ee278: ret
    0x20ee279: mov    rbx,rax
    0x20ee27c: lea    rdi,[rsp+0x10]
    0x20ee281: call   1f04790 <std::__1::function<void (GameCore::Map::Plot::Instance const*)>::~function()@plt>
    0x20ee286: mov    rdi,rbx
    0x20ee289: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x20ee200";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::PlotAppealBetween
// XP2 pending 0x20f0f80
GameCore::AI::GameRequirementAnalysis::DataPtr GameCore::AI::PlotAppealBetween::InitializeData(const GameEffects::Arguments & arguments, const GameEffects::ArgumentList & newArguments) const {
    /* XP2 assembly
    0x20f0f80: push   r14
    0x20f0f82: push   rbx
    0x20f0f83: sub    rsp,0x68
    0x20f0f87: mov    rbx,rdx
    0x20f0f8a: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x20f0f8f: lea    rdx,[rip+0xd23800]        # 2e14796 <std::__1::piecewise_construct+0x1>
    0x20f0f96: mov    edi,0x10
    0x20f0f9b: mov    ecx,0x5a8
    0x20f0fa0: mov    r8d,0x33
    0x20f0fa6: xor    r9d,r9d
    0x20f0fa9: mov    esi,eax
    0x20f0fab: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x20f0fb0: mov    r14,rax
    0x20f0fb3: mov    rdi,r14
    0x20f0fb6: call   1f2b8c0 <GameCore::AI::PlotAppealBetween::AppealData::AppealData()@plt>
    0x20f0fbb: xorps  xmm0,xmm0
    0x20f0fbe: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x20f0fc3: lea    rdi,[rsp+0x48]
    0x20f0fc8: lea    rdx,[rsp+0x10]
    0x20f0fcd: mov    rsi,rbx
    0x20f0fd0: call   1f46870 <GameEffects::ArgumentProcessor::ArgumentProcessor(std::__1::vector<GameEffects::ArgumentDefinition, GameEffects::Memory::Allocator<GameEffects::ArgumentDefinition> > const&, std::__1::shared_ptr<GameEffects::IModifierObject> const&)@plt>
    0x20f0fd5: lea    rdi,[rsp+0x10]
    0x20f0fda: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20f0fdf: lea    rsi,[rip+0xd2384b]        # 2e14831 <std::__1::piecewise_construct+0x9c>
    0x20f0fe6: lea    rdi,[rsp+0x38]
    0x20f0feb: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x20f0ff0: lea    rdi,[rsp+0x8]
    0x20f0ff5: mov    esi,0xfffffff6
    0x20f0ffa: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20f0fff: mov    rdx,QWORD PTR [rsp+0x38]
    0x20f1004: mov    rcx,QWORD PTR [rsp+0x40]
    0x20f1009: lea    rdi,[rsp+0x10]
    0x20f100e: lea    rsi,[rsp+0x48]
    0x20f1013: lea    r8,[rsp+0x8]
    0x20f1018: call   1ebcf80 <GameEffects::ArgumentProcessor::GetNumericValue(eastl::basic_string_view<char>, FixedPointT<8u> const&) const@plt>
    0x20f101d: lea    rdi,[rsp+0x10]
    0x20f1022: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x20f1027: mov    DWORD PTR [r14+0x8],eax
    0x20f102b: lea    rsi,[rip+0xd2380d]        # 2e1483f <std::__1::piecewise_construct+0xaa>
    0x20f1032: lea    rdi,[rsp+0x28]
    0x20f1037: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x20f103c: lea    rdi,[rsp+0x8]
    0x20f1041: mov    esi,0x64
    0x20f1046: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20f104b: mov    rdx,QWORD PTR [rsp+0x28]
    0x20f1050: mov    rcx,QWORD PTR [rsp+0x30]
    0x20f1055: lea    rdi,[rsp+0x10]
    0x20f105a: lea    rsi,[rsp+0x48]
    0x20f105f: lea    r8,[rsp+0x8]
    0x20f1064: call   1ebcf80 <GameEffects::ArgumentProcessor::GetNumericValue(eastl::basic_string_view<char>, FixedPointT<8u> const&) const@plt>
    0x20f1069: lea    rdi,[rsp+0x10]
    0x20f106e: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x20f1073: mov    DWORD PTR [r14+0xc],eax
    0x20f1077: lea    rdi,[rsp+0x48]
    0x20f107c: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20f1081: mov    rax,r14
    0x20f1084: add    rsp,0x68
    0x20f1088: pop    rbx
    0x20f1089: pop    r14
    0x20f108b: ret
    0x20f108c: jmp    20f10a7
    0x20f108e: jmp    20f10a7
    0x20f1090: mov    rbx,rax
    0x20f1093: lea    rdi,[rsp+0x10]
    0x20f1098: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20f109d: mov    rdi,rbx
    0x20f10a0: call   1f76d40 <_Unwind_Resume@plt>
    0x20f10a5: jmp    20f10a7
    0x20f10a7: mov    rbx,rax
    0x20f10aa: lea    rdi,[rsp+0x48]
    0x20f10af: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20f10b4: mov    rdi,rbx
    0x20f10b7: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x20f0f80";
}
// XP2 pending 0x20f10c0
bool GameCore::AI::PlotAppealBetween::MeetsRequirement(GameCore::AI::GameModifierAnalysis & analysis, GameCore::AI::GameRequirementAnalysis::DataPtr data, GameCore::AI::AiMapChanges & changes) const {
    /* XP2 assembly
    0x20f10c0: push   r14
    0x20f10c2: push   rbx
    0x20f10c3: push   rax
    0x20f10c4: mov    rbx,rdx
    0x20f10c7: mov    r14,rsi
    0x20f10ca: test   rbx,rbx
    0x20f10cd: je     20f10e6
    0x20f10cf: mov    rdi,QWORD PTR [r14+0x88]
    0x20f10d6: test   rdi,rdi
    0x20f10d9: je     20f10e6
    0x20f10db: mov    rax,QWORD PTR [rdi]
    0x20f10de: call   QWORD PTR [rax+0x30]
    0x20f10e1: cmp    eax,DWORD PTR [rbx+0x8]
    0x20f10e4: jge    20f10ea
    0x20f10e6: xor    eax,eax
    0x20f10e8: jmp    20f10fd
    0x20f10ea: mov    rdi,QWORD PTR [r14+0x88]
    0x20f10f1: mov    rax,QWORD PTR [rdi]
    0x20f10f4: call   QWORD PTR [rax+0x30]
    0x20f10f7: cmp    eax,DWORD PTR [rbx+0xc]
    0x20f10fa: setle  al
    0x20f10fd: add    rsp,0x8
    0x20f1101: pop    rbx
    0x20f1102: pop    r14
    0x20f1104: ret
    */
    throw "TODO: reconstruct 0x20f10c0";
}
// XP2 pending 0x20f1110
GameCore::AI::GameRequirementAnalysis::DataPtr GameCore::AI::PlotAppealBetween::clone(GameCore::AI::GameRequirementAnalysis::DataPtr data) const {
    /* XP2 assembly
    0x20f1110: push   r14
    0x20f1112: push   rbx
    0x20f1113: push   rax
    0x20f1114: mov    r14,rsi
    0x20f1117: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x20f111c: lea    rdx,[rip+0xd23673]        # 2e14796 <std::__1::piecewise_construct+0x1>
    0x20f1123: mov    edi,0x10
    0x20f1128: mov    ecx,0x5bb
    0x20f112d: mov    r8d,0x33
    0x20f1133: xor    r9d,r9d
    0x20f1136: mov    esi,eax
    0x20f1138: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x20f113d: mov    rbx,rax
    0x20f1140: mov    rdi,rbx
    0x20f1143: call   1f2b8c0 <GameCore::AI::PlotAppealBetween::AppealData::AppealData()@plt>
    0x20f1148: mov    eax,DWORD PTR [r14+0x8]
    0x20f114c: mov    DWORD PTR [rbx+0x8],eax
    0x20f114f: mov    eax,DWORD PTR [r14+0xc]
    0x20f1153: mov    DWORD PTR [rbx+0xc],eax
    0x20f1156: mov    rax,rbx
    0x20f1159: add    rsp,0x8
    0x20f115d: pop    rbx
    0x20f115e: pop    r14
    0x20f1160: ret
    */
    throw "TODO: reconstruct 0x20f1110";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::PlotAppealBetween::AppealData
// XP2 pending 0x20f35a0
GameCore::AI::PlotAppealBetween::AppealData::AppealData() {
    /* XP2 assembly
    0x20f35a0: push   rbx
    0x20f35a1: mov    rbx,rdi
    0x20f35a4: call   1e48480 <GameCore::AI::GameRequirementAnalysis::AnalysisData::AnalysisData()@plt>
    0x20f35a9: mov    rax,QWORD PTR [rip+0x1a24de8]        # 3b18398 <vtable for GameCore::AI::PlotAppealBetween::AppealData+0x102830>
    0x20f35b0: add    rax,0x10
    0x20f35b4: mov    QWORD PTR [rbx],rax
    0x20f35b7: pop    rbx
    0x20f35b8: ret
    */
    throw "TODO: reconstruct 0x20f35a0";
}
// XP2 pending 0x20f3c50
GameCore::AI::PlotAppealBetween::AppealData::~AppealData() {
    /* XP2 assembly
    0x20f3c50: push   rbx
    0x20f3c51: mov    rbx,rdi
    0x20f3c54: call   1e244e0 <GameCore::AI::GameRequirementAnalysis::AnalysisData::~AnalysisData()@plt>
    0x20f3c59: mov    rdi,rbx
    0x20f3c5c: pop    rbx
    0x20f3c5d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x20f3c50";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::PlotDistrictTagRequirement
// XP2 pending 0x20f0110
GameCore::AI::GameRequirementAnalysis::DataPtr GameCore::AI::PlotDistrictTagRequirement::InitializeData(const GameEffects::Arguments & arguments, const GameEffects::ArgumentList & newArguments) const {
    /* XP2 assembly
    0x20f0110: push   rbp
    0x20f0111: push   r14
    0x20f0113: push   rbx
    0x20f0114: sub    rsp,0x20
    0x20f0118: mov    rbp,rsi
    0x20f011b: xorps  xmm0,xmm0
    0x20f011e: movaps XMMWORD PTR [rsp],xmm0
    0x20f0122: mov    QWORD PTR [rsp+0x10],0x0
    0x20f012b: lea    rbx,[rip+0xe9905f]        # 2f89191 <GameCore::Stopwatch::Log(char const*, double)::ms_nestingOffset+0x171>
    0x20f0132: mov    rdi,rbx
    0x20f0135: call   1efa060 <std::__1::char_traits<char>::length(char const*)@plt>
    0x20f013a: mov    r14,rsp
    0x20f013d: mov    rdi,r14
    0x20f0140: mov    rsi,rbx
    0x20f0143: mov    rdx,rax
    0x20f0146: call   1faa3f0 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::__init(char const*, unsigned long)@plt>
    0x20f014b: mov    rdi,rbp
    0x20f014e: mov    rsi,r14
    0x20f0151: call   1e46080 <std::MSVC2012::Detail::_Hash<std::MSVC2012::Detail::_Umap_traits<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::MSVC2012::Detail::_Uhash_compare<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::MSVC2012::hash<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > >, std::__1::equal_to<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > > >, std::__1::allocator<std::__1::pair<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > > >, false> >::find(std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const&) const@plt>
    0x20f0156: mov    rbx,rax
    0x20f0159: mov    rdi,rsp
    0x20f015c: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x20f0161: mov    rdi,rbp
    0x20f0164: call   1f8c740 <std::MSVC2012::Detail::_Hash<std::MSVC2012::Detail::_Umap_traits<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::MSVC2012::Detail::_Uhash_compare<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::MSVC2012::hash<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > >, std::__1::equal_to<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > > >, std::__1::allocator<std::__1::pair<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > > >, false> >::end() const@plt>
    0x20f0169: cmp    rbx,rax
    0x20f016c: je     20f01b4
    0x20f016e: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x20f0173: mov    ebp,eax
    0x20f0175: lea    rdx,[rip+0xd2461a]        # 2e14796 <std::__1::piecewise_construct+0x1>
    0x20f017c: mov    edi,0x10
    0x20f0181: mov    ecx,0x486
    0x20f0186: mov    r8d,0x33
    0x20f018c: xor    r9d,r9d
    0x20f018f: mov    esi,ebp
    0x20f0191: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x20f0196: mov    r14,rax
    0x20f0199: mov    rdi,r14
    0x20f019c: call   1f08a80 <GameCore::AI::PlotDistrictTagRequirement::DistrictTagData::DistrictTagData()@plt>
    0x20f01a1: mov    rax,rbx
    0x20f01a4: add    rbx,0x28
    0x20f01a8: test   BYTE PTR [rax+0x28],0x1
    0x20f01ac: jne    20f01b9
    0x20f01ae: add    rbx,0x1
    0x20f01b2: jmp    20f01bd
    0x20f01b4: xor    r14d,r14d
    0x20f01b7: jmp    20f01cc
    0x20f01b9: mov    rbx,QWORD PTR [rbx+0x10]
    0x20f01bd: mov    rdi,r14
    0x20f01c0: add    rdi,0x8
    0x20f01c4: mov    rsi,rbx
    0x20f01c7: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x20f01cc: mov    rax,r14
    0x20f01cf: add    rsp,0x20
    0x20f01d3: pop    rbx
    0x20f01d4: pop    r14
    0x20f01d6: pop    rbp
    0x20f01d7: ret
    0x20f01d8: mov    rbx,rax
    0x20f01db: lea    rdx,[rip+0xd245b4]        # 2e14796 <std::__1::piecewise_construct+0x1>
    0x20f01e2: mov    ecx,0x486
    0x20f01e7: mov    r8d,0x33
    0x20f01ed: xor    r9d,r9d
    0x20f01f0: mov    rdi,r14
    0x20f01f3: mov    esi,ebp
    0x20f01f5: call   1e29870 <operator delete(void*, int, char const*, int, int, int)@plt>
    0x20f01fa: mov    rdi,rbx
    0x20f01fd: call   1f76d40 <_Unwind_Resume@plt>
    0x20f0202: mov    rbx,rax
    0x20f0205: mov    rdi,rsp
    0x20f0208: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x20f020d: mov    rdi,rbx
    0x20f0210: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x20f0110";
}
// XP2 pending 0x20f0220
bool GameCore::AI::PlotDistrictTagRequirement::MeetsRequirement(GameCore::AI::GameModifierAnalysis & analysis, GameCore::AI::GameRequirementAnalysis::DataPtr data, GameCore::AI::AiMapChanges & changes) const {
    /* XP2 assembly
    0x20f0220: push   rbp
    0x20f0221: push   r15
    0x20f0223: push   r14
    0x20f0225: push   rbx
    0x20f0226: push   rax
    0x20f0227: mov    r14,rdx
    0x20f022a: mov    rbx,rsi
    0x20f022d: mov    rdi,QWORD PTR [rbx+0x88]
    0x20f0234: test   rdi,rdi
    0x20f0237: je     20f02ad
    0x20f0239: mov    rax,QWORD PTR [rdi]
    0x20f023c: call   QWORD PTR [rax+0x38]
    0x20f023f: mov    rdi,rax
    0x20f0242: call   1f985f0 <GameCore::Map::Plot::CityAttributes::GetDistrictType() const@plt>
    0x20f0247: test   r14,r14
    0x20f024a: je     20f02ad
    0x20f024c: cmp    eax,0xffffffff
    0x20f024f: je     20f02ad
    0x20f0251: add    r14,0x8
    0x20f0255: call   1f23800 <GameCore::Definitions::GetDistrictDefinitions()@plt>
    0x20f025a: mov    r15,rax
    0x20f025d: mov    rdi,QWORD PTR [rbx+0x88]
    0x20f0264: mov    rax,QWORD PTR [rdi]
    0x20f0267: call   QWORD PTR [rax+0x38]
    0x20f026a: mov    rdi,rax
    0x20f026d: call   1f985f0 <GameCore::Map::Plot::CityAttributes::GetDistrictType() const@plt>
    0x20f0272: mov    rdi,r15
    0x20f0275: mov    esi,eax
    0x20f0277: call   1ecc450 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District>::At(unsigned int) const@plt>
    0x20f027c: mov    rdi,rax
    0x20f027f: call   1e8bac0 <GameCore::Definition::District::GetTypeHash() const@plt>
    0x20f0284: mov    ebp,eax
    0x20f0286: call   1e4b5b0 <GameCore::Context::Globals::GetTags()@plt>
    0x20f028b: mov    rbx,rax
    0x20f028e: mov    rdi,r14
    0x20f0291: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x20f0296: mov    rdi,rbx
    0x20f0299: mov    esi,ebp
    0x20f029b: mov    rdx,rax
    0x20f029e: add    rsp,0x8
    0x20f02a2: pop    rbx
    0x20f02a3: pop    r14
    0x20f02a5: pop    r15
    0x20f02a7: pop    rbp
    0x20f02a8: jmp    1f3be20 <GameCore::Tag::Repository::HasTag(unsigned int, char const*) const@plt>
    0x20f02ad: xor    eax,eax
    0x20f02af: add    rsp,0x8
    0x20f02b3: pop    rbx
    0x20f02b4: pop    r14
    0x20f02b6: pop    r15
    0x20f02b8: pop    rbp
    0x20f02b9: ret
    */
    throw "TODO: reconstruct 0x20f0220";
}
// XP2 pending 0x20f02c0
GameCore::AI::GameRequirementAnalysis::DataPtr GameCore::AI::PlotDistrictTagRequirement::clone(GameCore::AI::GameRequirementAnalysis::DataPtr data) const {
    /* XP2 assembly
    0x20f02c0: push   rbp
    0x20f02c1: push   r14
    0x20f02c3: push   rbx
    0x20f02c4: mov    rbx,rsi
    0x20f02c7: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x20f02cc: mov    r14d,eax
    0x20f02cf: lea    rdx,[rip+0xd244c0]        # 2e14796 <std::__1::piecewise_construct+0x1>
    0x20f02d6: mov    edi,0x10
    0x20f02db: mov    ecx,0x499
    0x20f02e0: mov    r8d,0x33
    0x20f02e6: xor    r9d,r9d
    0x20f02e9: mov    esi,r14d
    0x20f02ec: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x20f02f1: mov    rbp,rax
    0x20f02f4: mov    rdi,rbp
    0x20f02f7: call   1f08a80 <GameCore::AI::PlotDistrictTagRequirement::DistrictTagData::DistrictTagData()@plt>
    0x20f02fc: add    rbx,0x8
    0x20f0300: mov    rdi,rbp
    0x20f0303: add    rdi,0x8
    0x20f0307: mov    rsi,rbx
    0x20f030a: call   1ec8340 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x20f030f: mov    rax,rbp
    0x20f0312: pop    rbx
    0x20f0313: pop    r14
    0x20f0315: pop    rbp
    0x20f0316: ret
    0x20f0317: mov    rbx,rax
    0x20f031a: lea    rdx,[rip+0xd24475]        # 2e14796 <std::__1::piecewise_construct+0x1>
    0x20f0321: mov    ecx,0x499
    0x20f0326: mov    r8d,0x33
    0x20f032c: xor    r9d,r9d
    0x20f032f: mov    rdi,rbp
    0x20f0332: mov    esi,r14d
    0x20f0335: call   1e29870 <operator delete(void*, int, char const*, int, int, int)@plt>
    0x20f033a: mov    rdi,rbx
    0x20f033d: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x20f02c0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::PlotDistrictTagRequirement::DistrictTagData
// XP2 pending 0x20f3470
GameCore::AI::PlotDistrictTagRequirement::DistrictTagData::DistrictTagData() {
    /* XP2 assembly
    0x20f3470: push   r14
    0x20f3472: push   rbx
    0x20f3473: push   rax
    0x20f3474: mov    rbx,rdi
    0x20f3477: call   1e48480 <GameCore::AI::GameRequirementAnalysis::AnalysisData::AnalysisData()@plt>
    0x20f347c: mov    rax,QWORD PTR [rip+0x1a20e45]        # 3b142c8 <vtable for GameCore::AI::PlotDistrictTagRequirement::DistrictTagData+0xfe8e0>
    0x20f3483: add    rax,0x10
    0x20f3487: mov    QWORD PTR [rbx],rax
    0x20f348a: lea    rdi,[rbx+0x8]
    0x20f348e: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x20f3493: add    rsp,0x8
    0x20f3497: pop    rbx
    0x20f3498: pop    r14
    0x20f349a: ret
    0x20f349b: mov    r14,rax
    0x20f349e: mov    rdi,rbx
    0x20f34a1: call   1e244e0 <GameCore::AI::GameRequirementAnalysis::AnalysisData::~AnalysisData()@plt>
    0x20f34a6: mov    rdi,r14
    0x20f34a9: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x20f3470";
}
// XP2 pending 0x20f3b30
GameCore::AI::PlotDistrictTagRequirement::DistrictTagData::~DistrictTagData() {
    /* XP2 assembly
    0x20f3b30: push   rbx
    0x20f3b31: mov    rbx,rdi
    0x20f3b34: mov    rax,QWORD PTR [rip+0x1a2078d]        # 3b142c8 <vtable for GameCore::AI::PlotDistrictTagRequirement::DistrictTagData+0xfe8e0>
    0x20f3b3b: add    rax,0x10
    0x20f3b3f: mov    QWORD PTR [rbx],rax
    0x20f3b42: lea    rdi,[rbx+0x8]
    0x20f3b46: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x20f3b4b: mov    rdi,rbx
    0x20f3b4e: pop    rbx
    0x20f3b4f: jmp    1e244e0 <GameCore::AI::GameRequirementAnalysis::AnalysisData::~AnalysisData()@plt>
    */
    throw "TODO: reconstruct 0x20f3b30";
}
// XP2 pending 0x20f3b60
GameCore::AI::PlotDistrictTagRequirement::DistrictTagData::~DistrictTagData() {
    /* XP2 assembly
    0x20f3b60: push   rbx
    0x20f3b61: mov    rbx,rdi
    0x20f3b64: call   1e60100 <GameCore::AI::PlotDistrictTagRequirement::DistrictTagData::~DistrictTagData()@plt>
    0x20f3b69: mov    rdi,rbx
    0x20f3b6c: pop    rbx
    0x20f3b6d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x20f3b60";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::PlotDistrictTypeRequirement
// XP2 pending 0x20f0350
GameCore::AI::GameRequirementAnalysis::DataPtr GameCore::AI::PlotDistrictTypeRequirement::InitializeData(const GameEffects::Arguments & arguments, const GameEffects::ArgumentList & newArguments) const {
    /* XP2 assembly
    0x20f0350: push   rbp
    0x20f0351: push   r15
    0x20f0353: push   r14
    0x20f0355: push   r13
    0x20f0357: push   r12
    0x20f0359: push   rbx
    0x20f035a: sub    rsp,0x38
    0x20f035e: mov    rbx,rsi
    0x20f0361: xorps  xmm0,xmm0
    0x20f0364: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x20f0369: mov    QWORD PTR [rsp+0x20],0x0
    0x20f0372: lea    rbp,[rip+0xe4080f]        # 2f30b88 <Serialization::CurrentVersion+0x80>
    0x20f0379: mov    rdi,rbp
    0x20f037c: call   1efa060 <std::__1::char_traits<char>::length(char const*)@plt>
    0x20f0381: lea    r14,[rsp+0x10]
    0x20f0386: mov    rdi,r14
    0x20f0389: mov    rsi,rbp
    0x20f038c: mov    rdx,rax
    0x20f038f: call   1faa3f0 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::__init(char const*, unsigned long)@plt>
    0x20f0394: mov    rdi,rbx
    0x20f0397: mov    rsi,r14
    0x20f039a: call   1e46080 <std::MSVC2012::Detail::_Hash<std::MSVC2012::Detail::_Umap_traits<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::MSVC2012::Detail::_Uhash_compare<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::MSVC2012::hash<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > >, std::__1::equal_to<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > > >, std::__1::allocator<std::__1::pair<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > > >, false> >::find(std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const&) const@plt>
    0x20f039f: mov    QWORD PTR [rsp+0x8],rax
    0x20f03a4: lea    rdi,[rsp+0x10]
    0x20f03a9: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x20f03ae: mov    rdi,rbx
    0x20f03b1: call   1f8c740 <std::MSVC2012::Detail::_Hash<std::MSVC2012::Detail::_Umap_traits<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::MSVC2012::Detail::_Uhash_compare<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::MSVC2012::hash<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > >, std::__1::equal_to<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > > >, std::__1::allocator<std::__1::pair<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > > >, false> >::end() const@plt>
    0x20f03b6: cmp    QWORD PTR [rsp+0x8],rax
    0x20f03bb: je     20f046b
    0x20f03c1: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x20f03c6: lea    rdx,[rip+0xd243c9]        # 2e14796 <std::__1::piecewise_construct+0x1>
    0x20f03cd: mov    edi,0x10
    0x20f03d2: mov    ecx,0x4a5
    0x20f03d7: mov    r8d,0x33
    0x20f03dd: xor    r9d,r9d
    0x20f03e0: mov    esi,eax
    0x20f03e2: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x20f03e7: mov    r14,rax
    0x20f03ea: mov    rdi,r14
    0x20f03ed: call   1e32780 <GameCore::AI::PlotDistrictTypeRequirement::DistrictTypeData::DistrictTypeData()@plt>
    0x20f03f2: call   1f23800 <GameCore::Definitions::GetDistrictDefinitions()@plt>
    0x20f03f7: mov    r15,rax
    0x20f03fa: mov    rdi,r15
    0x20f03fd: call   1f93850 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District>::begin() const@plt>
    0x20f0402: mov    rbx,rax
    0x20f0405: mov    rdi,r15
    0x20f0408: call   1ea9e00 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District>::end() const@plt>
    0x20f040d: mov    r12,rax
    0x20f0410: lea    rax,[rsp+0x8]
    0x20f0415: mov    QWORD PTR [rsp+0x10],rax
    0x20f041a: cmp    rbx,r12
    0x20f041d: je     20f0450
    0x20f041f: lea    r13,[rsp+0x10]
    0x20f0424: lea    rbp,[rsp+0x30]
    0x20f0429: nop    DWORD PTR [rax+0x0]
    0x20f0430: mov    rax,QWORD PTR [rbx]
    0x20f0433: mov    QWORD PTR [rsp+0x30],rax
    0x20f0438: mov    rdi,r13
    0x20f043b: mov    rsi,rbp
    0x20f043e: call   20f2f00 <GameCore::AI::PlotDistrictTypeRequirement::InitializeData(std::MSVC2012::unordered_map<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::MSVC2012::hash<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > >, std::__1::equal_to<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > >, std::__1::allocator<std::__1::pair<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > > > > const&, std::__1::vector<GameEffects::ArgumentDefinition, GameEffects::Memory::Allocator<GameEffects::ArgumentDefinition> > const&) const::$_13::operator()(GameCore::Definition::District const* const&) const>
    0x20f0443: test   al,al
    0x20f0445: jne    20f0450
    0x20f0447: add    rbx,0x8
    0x20f044b: cmp    r12,rbx
    0x20f044e: jne    20f0430
    0x20f0450: mov    rdi,r15
    0x20f0453: call   1ea9e00 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District>::end() const@plt>
    0x20f0458: cmp    rbx,rax
    0x20f045b: je     20f046e
    0x20f045d: mov    rdi,QWORD PTR [rbx]
    0x20f0460: call   1f3df00 <GameCore::Definition::District::GetCollectionIndex() const@plt>
    0x20f0465: mov    DWORD PTR [r14+0x8],eax
    0x20f0469: jmp    20f046e
    0x20f046b: xor    r14d,r14d
    0x20f046e: mov    rax,r14
    0x20f0471: add    rsp,0x38
    0x20f0475: pop    rbx
    0x20f0476: pop    r12
    0x20f0478: pop    r13
    0x20f047a: pop    r14
    0x20f047c: pop    r15
    0x20f047e: pop    rbp
    0x20f047f: ret
    0x20f0480: mov    rbx,rax
    0x20f0483: lea    rdi,[rsp+0x10]
    0x20f0488: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x20f048d: mov    rdi,rbx
    0x20f0490: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x20f0350";
}
// XP2 pending 0x20f04a0
bool GameCore::AI::PlotDistrictTypeRequirement::MeetsRequirement(GameCore::AI::GameModifierAnalysis & analysis, GameCore::AI::GameRequirementAnalysis::DataPtr data, GameCore::AI::AiMapChanges & changes) const {
    /* XP2 assembly
    0x20f04a0: push   r14
    0x20f04a2: push   rbx
    0x20f04a3: push   rax
    0x20f04a4: mov    r14,rdx
    0x20f04a7: mov    rbx,rsi
    0x20f04aa: mov    rdi,QWORD PTR [rbx+0x88]
    0x20f04b1: test   rdi,rdi
    0x20f04b4: je     20f04f0
    0x20f04b6: mov    rax,QWORD PTR [rdi]
    0x20f04b9: call   QWORD PTR [rax+0x38]
    0x20f04bc: mov    rdi,rax
    0x20f04bf: call   1f985f0 <GameCore::Map::Plot::CityAttributes::GetDistrictType() const@plt>
    0x20f04c4: mov    ecx,eax
    0x20f04c6: xor    eax,eax
    0x20f04c8: test   r14,r14
    0x20f04cb: je     20f04f2
    0x20f04cd: cmp    ecx,0xffffffff
    0x20f04d0: je     20f04f2
    0x20f04d2: mov    rdi,QWORD PTR [rbx+0x88]
    0x20f04d9: mov    rax,QWORD PTR [rdi]
    0x20f04dc: call   QWORD PTR [rax+0x38]
    0x20f04df: mov    rdi,rax
    0x20f04e2: call   1f985f0 <GameCore::Map::Plot::CityAttributes::GetDistrictType() const@plt>
    0x20f04e7: cmp    eax,DWORD PTR [r14+0x8]
    0x20f04eb: sete   al
    0x20f04ee: jmp    20f04f2
    0x20f04f0: xor    eax,eax
    0x20f04f2: add    rsp,0x8
    0x20f04f6: pop    rbx
    0x20f04f7: pop    r14
    0x20f04f9: ret
    */
    throw "TODO: reconstruct 0x20f04a0";
}
// XP2 pending 0x20f0500
GameCore::AI::GameRequirementAnalysis::DataPtr GameCore::AI::PlotDistrictTypeRequirement::clone(GameCore::AI::GameRequirementAnalysis::DataPtr data) const {
    /* XP2 assembly
    0x20f0500: push   r14
    0x20f0502: push   rbx
    0x20f0503: push   rax
    0x20f0504: mov    r14,rsi
    0x20f0507: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x20f050c: lea    rdx,[rip+0xd24283]        # 2e14796 <std::__1::piecewise_construct+0x1>
    0x20f0513: mov    edi,0x10
    0x20f0518: mov    ecx,0x4c0
    0x20f051d: mov    r8d,0x33
    0x20f0523: xor    r9d,r9d
    0x20f0526: mov    esi,eax
    0x20f0528: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x20f052d: mov    rbx,rax
    0x20f0530: mov    rdi,rbx
    0x20f0533: call   1e32780 <GameCore::AI::PlotDistrictTypeRequirement::DistrictTypeData::DistrictTypeData()@plt>
    0x20f0538: mov    eax,DWORD PTR [r14+0x8]
    0x20f053c: mov    DWORD PTR [rbx+0x8],eax
    0x20f053f: mov    rax,rbx
    0x20f0542: add    rsp,0x8
    0x20f0546: pop    rbx
    0x20f0547: pop    r14
    0x20f0549: ret
    */
    throw "TODO: reconstruct 0x20f0500";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::PlotDistrictTypeRequirement::DistrictTypeData
// XP2 pending 0x20f34b0
GameCore::AI::PlotDistrictTypeRequirement::DistrictTypeData::DistrictTypeData() {
    /* XP2 assembly
    0x20f34b0: push   rbx
    0x20f34b1: mov    rbx,rdi
    0x20f34b4: call   1e48480 <GameCore::AI::GameRequirementAnalysis::AnalysisData::AnalysisData()@plt>
    0x20f34b9: mov    rax,QWORD PTR [rip+0x1a1eda0]        # 3b12260 <vtable for GameCore::AI::PlotDistrictTypeRequirement::DistrictTypeData+0xfc838>
    0x20f34c0: add    rax,0x10
    0x20f34c4: mov    QWORD PTR [rbx],rax
    0x20f34c7: pop    rbx
    0x20f34c8: ret
    */
    throw "TODO: reconstruct 0x20f34b0";
}
// XP2 pending 0x20f3b80
GameCore::AI::PlotDistrictTypeRequirement::DistrictTypeData::~DistrictTypeData() {
    /* XP2 assembly
    0x20f3b80: push   rbx
    0x20f3b81: mov    rbx,rdi
    0x20f3b84: call   1e244e0 <GameCore::AI::GameRequirementAnalysis::AnalysisData::~AnalysisData()@plt>
    0x20f3b89: mov    rdi,rbx
    0x20f3b8c: pop    rbx
    0x20f3b8d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x20f3b80";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::PlotFeatureRequirement
// XP2 pending 0x20f0550
GameCore::AI::GameRequirementAnalysis::DataPtr GameCore::AI::PlotFeatureRequirement::InitializeData(const GameEffects::Arguments & arguments, const GameEffects::ArgumentList & newArguments) const {
    /* XP2 assembly
    0x20f0550: push   r15
    0x20f0552: push   r14
    0x20f0554: push   r13
    0x20f0556: push   r12
    0x20f0558: push   rbx
    0x20f0559: sub    rsp,0x20
    0x20f055d: mov    rbx,rsi
    0x20f0560: xorps  xmm0,xmm0
    0x20f0563: movaps XMMWORD PTR [rsp],xmm0
    0x20f0567: mov    QWORD PTR [rsp+0x10],0x0
    0x20f0570: lea    r14,[rip+0xe907ca]        # 2f80d41 <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0x581>
    0x20f0577: mov    rdi,r14
    0x20f057a: call   1efa060 <std::__1::char_traits<char>::length(char const*)@plt>
    0x20f057f: mov    r15,rsp
    0x20f0582: mov    rdi,r15
    0x20f0585: mov    rsi,r14
    0x20f0588: mov    rdx,rax
    0x20f058b: call   1faa3f0 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::__init(char const*, unsigned long)@plt>
    0x20f0590: mov    rdi,rbx
    0x20f0593: mov    rsi,r15
    0x20f0596: call   1e46080 <std::MSVC2012::Detail::_Hash<std::MSVC2012::Detail::_Umap_traits<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::MSVC2012::Detail::_Uhash_compare<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::MSVC2012::hash<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > >, std::__1::equal_to<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > > >, std::__1::allocator<std::__1::pair<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > > >, false> >::find(std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const&) const@plt>
    0x20f059b: mov    r15,rax
    0x20f059e: mov    rdi,rsp
    0x20f05a1: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x20f05a6: mov    rdi,rbx
    0x20f05a9: call   1f8c740 <std::MSVC2012::Detail::_Hash<std::MSVC2012::Detail::_Umap_traits<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::MSVC2012::Detail::_Uhash_compare<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::MSVC2012::hash<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > >, std::__1::equal_to<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > > >, std::__1::allocator<std::__1::pair<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > > >, false> >::end() const@plt>
    0x20f05ae: cmp    r15,rax
    0x20f05b1: je     20f065c
    0x20f05b7: call   1e9cba0 <GameCore::Definitions::GetFeatureDefinitions()@plt>
    0x20f05bc: mov    r14,rax
    0x20f05bf: mov    rdi,r14
    0x20f05c2: call   1ecbf10 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature>::begin() const@plt>
    0x20f05c7: mov    rbx,rax
    0x20f05ca: mov    rdi,r14
    0x20f05cd: call   1e48860 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature>::end() const@plt>
    0x20f05d2: mov    r12,rax
    0x20f05d5: mov    QWORD PTR [rsp],r15
    0x20f05d9: cmp    rbx,r12
    0x20f05dc: je     20f0610
    0x20f05de: mov    r15,rsp
    0x20f05e1: lea    r13,[rsp+0x18]
    0x20f05e6: cs nop WORD PTR [rax+rax*1+0x0]
    0x20f05f0: mov    rax,QWORD PTR [rbx]
    0x20f05f3: mov    QWORD PTR [rsp+0x18],rax
    0x20f05f8: mov    rdi,r15
    0x20f05fb: mov    rsi,r13
    0x20f05fe: call   20f2f70 <GameCore::AI::PlotFeatureRequirement::InitializeData(std::MSVC2012::unordered_map<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::MSVC2012::hash<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > >, std::__1::equal_to<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > >, std::__1::allocator<std::__1::pair<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > > > > const&, std::__1::vector<GameEffects::ArgumentDefinition, GameEffects::Memory::Allocator<GameEffects::ArgumentDefinition> > const&) const::$_14::operator()(GameCore::Definition::Feature const* const&) const>
    0x20f0603: test   al,al
    0x20f0605: jne    20f0610
    0x20f0607: add    rbx,0x8
    0x20f060b: cmp    r12,rbx
    0x20f060e: jne    20f05f0
    0x20f0610: mov    rdi,r14
    0x20f0613: call   1e48860 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature>::end() const@plt>
    0x20f0618: cmp    rbx,rax
    0x20f061b: je     20f065c
    0x20f061d: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x20f0622: lea    rdx,[rip+0xd2416d]        # 2e14796 <std::__1::piecewise_construct+0x1>
    0x20f0629: mov    edi,0x10
    0x20f062e: mov    ecx,0x4d4
    0x20f0633: mov    r8d,0x33
    0x20f0639: xor    r9d,r9d
    0x20f063c: mov    esi,eax
    0x20f063e: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x20f0643: mov    r14,rax
    0x20f0646: mov    rdi,r14
    0x20f0649: call   1e5ea10 <GameCore::AI::PlotFeatureRequirement::FeatureData::FeatureData()@plt>
    0x20f064e: mov    rdi,QWORD PTR [rbx]
    0x20f0651: call   1f6d570 <GameCore::Definition::Feature::GetCollectionIndex() const@plt>
    0x20f0656: mov    DWORD PTR [r14+0x8],eax
    0x20f065a: jmp    20f065f
    0x20f065c: xor    r14d,r14d
    0x20f065f: mov    rax,r14
    0x20f0662: add    rsp,0x20
    0x20f0666: pop    rbx
    0x20f0667: pop    r12
    0x20f0669: pop    r13
    0x20f066b: pop    r14
    0x20f066d: pop    r15
    0x20f066f: ret
    0x20f0670: mov    rbx,rax
    0x20f0673: mov    rdi,rsp
    0x20f0676: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x20f067b: mov    rdi,rbx
    0x20f067e: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x20f0550";
}
// XP2 pending 0x20f0690
bool GameCore::AI::PlotFeatureRequirement::MeetsRequirement(GameCore::AI::GameModifierAnalysis & analysis, GameCore::AI::GameRequirementAnalysis::DataPtr data, GameCore::AI::AiMapChanges & changes) const {
    /* XP2 assembly
    0x20f0690: push   rbx
    0x20f0691: sub    rsp,0x10
    0x20f0695: mov    rbx,rdx
    0x20f0698: xor    eax,eax
    0x20f069a: test   rbx,rbx
    0x20f069d: je     20f06c5
    0x20f069f: mov    rdi,QWORD PTR [rsi+0x88]
    0x20f06a6: test   rdi,rdi
    0x20f06a9: je     20f06c5
    0x20f06ab: call   1e802f0 <GameCore::Map::Plot::Instance::GetFeature() const@plt>
    0x20f06b0: mov    QWORD PTR [rsp+0x8],rax
    0x20f06b5: lea    rdi,[rsp+0x8]
    0x20f06ba: call   1e375d0 <GameCore::Map::Feature::Instance::GetType() const@plt>
    0x20f06bf: cmp    eax,DWORD PTR [rbx+0x8]
    0x20f06c2: sete   al
    0x20f06c5: add    rsp,0x10
    0x20f06c9: pop    rbx
    0x20f06ca: ret
    */
    throw "TODO: reconstruct 0x20f0690";
}
// XP2 pending 0x20f06d0
GameCore::AI::GameRequirementAnalysis::DataPtr GameCore::AI::PlotFeatureRequirement::clone(GameCore::AI::GameRequirementAnalysis::DataPtr data) const {
    /* XP2 assembly
    0x20f06d0: push   r14
    0x20f06d2: push   rbx
    0x20f06d3: push   rax
    0x20f06d4: mov    r14,rsi
    0x20f06d7: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x20f06dc: lea    rdx,[rip+0xd240b3]        # 2e14796 <std::__1::piecewise_construct+0x1>
    0x20f06e3: mov    edi,0x10
    0x20f06e8: mov    ecx,0x4e7
    0x20f06ed: mov    r8d,0x33
    0x20f06f3: xor    r9d,r9d
    0x20f06f6: mov    esi,eax
    0x20f06f8: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x20f06fd: mov    rbx,rax
    0x20f0700: mov    rdi,rbx
    0x20f0703: call   1e5ea10 <GameCore::AI::PlotFeatureRequirement::FeatureData::FeatureData()@plt>
    0x20f0708: mov    eax,DWORD PTR [r14+0x8]
    0x20f070c: mov    DWORD PTR [rbx+0x8],eax
    0x20f070f: mov    rax,rbx
    0x20f0712: add    rsp,0x8
    0x20f0716: pop    rbx
    0x20f0717: pop    r14
    0x20f0719: ret
    */
    throw "TODO: reconstruct 0x20f06d0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::PlotFeatureRequirement::FeatureData
// XP2 pending 0x20f34d0
GameCore::AI::PlotFeatureRequirement::FeatureData::FeatureData() {
    /* XP2 assembly
    0x20f34d0: push   rbx
    0x20f34d1: mov    rbx,rdi
    0x20f34d4: call   1e48480 <GameCore::AI::GameRequirementAnalysis::AnalysisData::AnalysisData()@plt>
    0x20f34d9: mov    rax,QWORD PTR [rip+0x1a27568]        # 3b1aa48 <vtable for GameCore::AI::PlotFeatureRequirement::FeatureData+0x104fe0>
    0x20f34e0: add    rax,0x10
    0x20f34e4: mov    QWORD PTR [rbx],rax
    0x20f34e7: pop    rbx
    0x20f34e8: ret
    */
    throw "TODO: reconstruct 0x20f34d0";
}
// XP2 pending 0x20f3ba0
GameCore::AI::PlotFeatureRequirement::FeatureData::~FeatureData() {
    /* XP2 assembly
    0x20f3ba0: push   rbx
    0x20f3ba1: mov    rbx,rdi
    0x20f3ba4: call   1e244e0 <GameCore::AI::GameRequirementAnalysis::AnalysisData::~AnalysisData()@plt>
    0x20f3ba9: mov    rdi,rbx
    0x20f3bac: pop    rbx
    0x20f3bad: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x20f3ba0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::PlotHasDistrict
// XP2 pending 0x20f09f0
GameCore::AI::GameRequirementAnalysis::DataPtr GameCore::AI::PlotHasDistrict::InitializeData(const GameEffects::Arguments & arguments, const GameEffects::ArgumentList & newArguments) const {
    /* XP2 assembly
    0x20f09f0: xor    eax,eax
    0x20f09f2: ret
    */
    throw "TODO: reconstruct 0x20f09f0";
}
// XP2 pending 0x20f0a00
bool GameCore::AI::PlotHasDistrict::MeetsRequirement(GameCore::AI::GameModifierAnalysis & analysis, GameCore::AI::GameRequirementAnalysis::DataPtr data, GameCore::AI::AiMapChanges & changes) const {
    /* XP2 assembly
    0x20f0a00: push   rbp
    0x20f0a01: push   r15
    0x20f0a03: push   r14
    0x20f0a05: push   r13
    0x20f0a07: push   r12
    0x20f0a09: push   rbx
    0x20f0a0a: push   rax
    0x20f0a0b: mov    r15,rcx
    0x20f0a0e: mov    r14,rsi
    0x20f0a11: mov    rdi,QWORD PTR [r14+0x88]
    0x20f0a18: test   rdi,rdi
    0x20f0a1b: je     20f0a9a
    0x20f0a1d: call   1fb8d18 <GameCore::Map::Plot::Instance::GetIndex() const@plt>
    0x20f0a22: mov    ebp,eax
    0x20f0a24: mov    rdi,r15
    0x20f0a27: call   1f1c620 <Types::Vector<GameCore::AI::AiMapChange, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x20f0a2c: mov    rbx,rax
    0x20f0a2f: mov    rdi,r15
    0x20f0a32: call   1f1cc50 <Types::Vector<GameCore::AI::AiMapChange, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x20f0a37: mov    r12,rax
    0x20f0a3a: mov    DWORD PTR [rsp],ebp
    0x20f0a3d: cmp    rbx,r12
    0x20f0a40: je     20f0a68
    0x20f0a42: mov    r13,rsp
    0x20f0a45: data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x20f0a50: mov    rdi,r13
    0x20f0a53: mov    rsi,rbx
    0x20f0a56: call   20f2fe0 <GameCore::AI::PlotHasDistrict::MeetsRequirement(GameCore::AI::GameModifierAnalysis&, GameCore::AI::GameRequirementAnalysis::AnalysisData const*, Types::Vector<GameCore::AI::AiMapChange, Types::LinearAlloc::Default<1u, 0u> >&) const::$_15::operator()(GameCore::AI::AiMapChange const&) const>
    0x20f0a5b: test   al,al
    0x20f0a5d: jne    20f0a68
    0x20f0a5f: add    rbx,0x18
    0x20f0a63: cmp    r12,rbx
    0x20f0a66: jne    20f0a50
    0x20f0a68: mov    rdi,r15
    0x20f0a6b: call   1f1cc50 <Types::Vector<GameCore::AI::AiMapChange, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x20f0a70: cmp    rbx,rax
    0x20f0a73: je     20f0a7d
    0x20f0a75: mov    al,0x1
    0x20f0a77: cmp    DWORD PTR [rbx+0x10],0xffffffff
    0x20f0a7b: jne    20f0a9c
    0x20f0a7d: mov    rdi,QWORD PTR [r14+0x88]
    0x20f0a84: mov    rax,QWORD PTR [rdi]
    0x20f0a87: call   QWORD PTR [rax+0x38]
    0x20f0a8a: mov    rdi,rax
    0x20f0a8d: call   1f985f0 <GameCore::Map::Plot::CityAttributes::GetDistrictType() const@plt>
    0x20f0a92: cmp    eax,0xffffffff
    0x20f0a95: setne  al
    0x20f0a98: jmp    20f0a9c
    0x20f0a9a: xor    eax,eax
    0x20f0a9c: add    rsp,0x8
    0x20f0aa0: pop    rbx
    0x20f0aa1: pop    r12
    0x20f0aa3: pop    r13
    0x20f0aa5: pop    r14
    0x20f0aa7: pop    r15
    0x20f0aa9: pop    rbp
    0x20f0aaa: ret
    */
    throw "TODO: reconstruct 0x20f0a00";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::PlotHasImprovement
// XP2 pending 0x20f0ab0
GameCore::AI::GameRequirementAnalysis::DataPtr GameCore::AI::PlotHasImprovement::InitializeData(const GameEffects::Arguments & arguments, const GameEffects::ArgumentList & newArguments) const {
    /* XP2 assembly
    0x20f0ab0: xor    eax,eax
    0x20f0ab2: ret
    */
    throw "TODO: reconstruct 0x20f0ab0";
}
// XP2 pending 0x20f0ac0
bool GameCore::AI::PlotHasImprovement::MeetsRequirement(GameCore::AI::GameModifierAnalysis & analysis, GameCore::AI::GameRequirementAnalysis::DataPtr data, GameCore::AI::AiMapChanges & changes) const {
    /* XP2 assembly
    0x20f0ac0: push   rbp
    0x20f0ac1: push   r15
    0x20f0ac3: push   r14
    0x20f0ac5: push   r13
    0x20f0ac7: push   r12
    0x20f0ac9: push   rbx
    0x20f0aca: push   rax
    0x20f0acb: mov    r15,rcx
    0x20f0ace: mov    r14,rsi
    0x20f0ad1: mov    rdi,QWORD PTR [r14+0x88]
    0x20f0ad8: test   rdi,rdi
    0x20f0adb: je     20f0b51
    0x20f0add: call   1fb8d18 <GameCore::Map::Plot::Instance::GetIndex() const@plt>
    0x20f0ae2: mov    ebp,eax
    0x20f0ae4: mov    rdi,r15
    0x20f0ae7: call   1f1c620 <Types::Vector<GameCore::AI::AiMapChange, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x20f0aec: mov    rbx,rax
    0x20f0aef: mov    rdi,r15
    0x20f0af2: call   1f1cc50 <Types::Vector<GameCore::AI::AiMapChange, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x20f0af7: mov    r12,rax
    0x20f0afa: mov    DWORD PTR [rsp],ebp
    0x20f0afd: cmp    rbx,r12
    0x20f0b00: je     20f0b28
    0x20f0b02: mov    r13,rsp
    0x20f0b05: data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x20f0b10: mov    rdi,r13
    0x20f0b13: mov    rsi,rbx
    0x20f0b16: call   20f2ff0 <GameCore::AI::PlotHasImprovement::MeetsRequirement(GameCore::AI::GameModifierAnalysis&, GameCore::AI::GameRequirementAnalysis::AnalysisData const*, Types::Vector<GameCore::AI::AiMapChange, Types::LinearAlloc::Default<1u, 0u> >&) const::$_16::operator()(GameCore::AI::AiMapChange const&) const>
    0x20f0b1b: test   al,al
    0x20f0b1d: jne    20f0b28
    0x20f0b1f: add    rbx,0x18
    0x20f0b23: cmp    r12,rbx
    0x20f0b26: jne    20f0b10
    0x20f0b28: mov    rdi,r15
    0x20f0b2b: call   1f1cc50 <Types::Vector<GameCore::AI::AiMapChange, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x20f0b30: cmp    rbx,rax
    0x20f0b33: je     20f0b3d
    0x20f0b35: mov    al,0x1
    0x20f0b37: cmp    DWORD PTR [rbx+0x14],0xffffffff
    0x20f0b3b: jne    20f0b53
    0x20f0b3d: mov    rdi,QWORD PTR [r14+0x88]
    0x20f0b44: call   1fb8ff8 <GameCore::Map::Plot::Instance::GetImprovementType() const@plt>
    0x20f0b49: cmp    eax,0xffffffff
    0x20f0b4c: setne  al
    0x20f0b4f: jmp    20f0b53
    0x20f0b51: xor    eax,eax
    0x20f0b53: add    rsp,0x8
    0x20f0b57: pop    rbx
    0x20f0b58: pop    r12
    0x20f0b5a: pop    r13
    0x20f0b5c: pop    r14
    0x20f0b5e: pop    r15
    0x20f0b60: pop    rbp
    0x20f0b61: ret
    */
    throw "TODO: reconstruct 0x20f0ac0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::PlotImprovedResourceClassRequirement
// XP2 pending 0x20f1430
GameCore::AI::GameRequirementAnalysis::DataPtr GameCore::AI::PlotImprovedResourceClassRequirement::InitializeData(const GameEffects::Arguments & arguments, const GameEffects::ArgumentList & newArguments) const {
    /* XP2 assembly
    0x20f1430: push   rbp
    0x20f1431: push   r14
    0x20f1433: push   rbx
    0x20f1434: sub    rsp,0x20
    0x20f1438: mov    rbp,rsi
    0x20f143b: xorps  xmm0,xmm0
    0x20f143e: movaps XMMWORD PTR [rsp],xmm0
    0x20f1442: mov    QWORD PTR [rsp+0x10],0x0
    0x20f144b: lea    rbx,[rip+0xd2339b]        # 2e147ed <std::__1::piecewise_construct+0x58>
    0x20f1452: mov    rdi,rbx
    0x20f1455: call   1efa060 <std::__1::char_traits<char>::length(char const*)@plt>
    0x20f145a: mov    r14,rsp
    0x20f145d: mov    rdi,r14
    0x20f1460: mov    rsi,rbx
    0x20f1463: mov    rdx,rax
    0x20f1466: call   1faa3f0 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::__init(char const*, unsigned long)@plt>
    0x20f146b: mov    rdi,rbp
    0x20f146e: mov    rsi,r14
    0x20f1471: call   1e46080 <std::MSVC2012::Detail::_Hash<std::MSVC2012::Detail::_Umap_traits<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::MSVC2012::Detail::_Uhash_compare<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::MSVC2012::hash<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > >, std::__1::equal_to<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > > >, std::__1::allocator<std::__1::pair<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > > >, false> >::find(std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const&) const@plt>
    0x20f1476: mov    rbx,rax
    0x20f1479: mov    rdi,rsp
    0x20f147c: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x20f1481: mov    rdi,rbp
    0x20f1484: call   1f8c740 <std::MSVC2012::Detail::_Hash<std::MSVC2012::Detail::_Umap_traits<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::MSVC2012::Detail::_Uhash_compare<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::MSVC2012::hash<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > >, std::__1::equal_to<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > > >, std::__1::allocator<std::__1::pair<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > > >, false> >::end() const@plt>
    0x20f1489: cmp    rbx,rax
    0x20f148c: je     20f14d4
    0x20f148e: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x20f1493: mov    ebp,eax
    0x20f1495: lea    rdx,[rip+0xd232fa]        # 2e14796 <std::__1::piecewise_construct+0x1>
    0x20f149c: mov    edi,0x10
    0x20f14a1: mov    ecx,0x604
    0x20f14a6: mov    r8d,0x33
    0x20f14ac: xor    r9d,r9d
    0x20f14af: mov    esi,ebp
    0x20f14b1: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x20f14b6: mov    r14,rax
    0x20f14b9: mov    rdi,r14
    0x20f14bc: call   1f98210 <GameCore::AI::PlotImprovedResourceClassRequirement::ResourceClassData::ResourceClassData()@plt>
    0x20f14c1: mov    rax,rbx
    0x20f14c4: add    rbx,0x28
    0x20f14c8: test   BYTE PTR [rax+0x28],0x1
    0x20f14cc: jne    20f14d9
    0x20f14ce: add    rbx,0x1
    0x20f14d2: jmp    20f14dd
    0x20f14d4: xor    r14d,r14d
    0x20f14d7: jmp    20f14ec
    0x20f14d9: mov    rbx,QWORD PTR [rbx+0x10]
    0x20f14dd: mov    rdi,r14
    0x20f14e0: add    rdi,0x8
    0x20f14e4: mov    rsi,rbx
    0x20f14e7: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x20f14ec: mov    rax,r14
    0x20f14ef: add    rsp,0x20
    0x20f14f3: pop    rbx
    0x20f14f4: pop    r14
    0x20f14f6: pop    rbp
    0x20f14f7: ret
    0x20f14f8: mov    rbx,rax
    0x20f14fb: lea    rdx,[rip+0xd23294]        # 2e14796 <std::__1::piecewise_construct+0x1>
    0x20f1502: mov    ecx,0x604
    0x20f1507: mov    r8d,0x33
    0x20f150d: xor    r9d,r9d
    0x20f1510: mov    rdi,r14
    0x20f1513: mov    esi,ebp
    0x20f1515: call   1e29870 <operator delete(void*, int, char const*, int, int, int)@plt>
    0x20f151a: mov    rdi,rbx
    0x20f151d: call   1f76d40 <_Unwind_Resume@plt>
    0x20f1522: mov    rbx,rax
    0x20f1525: mov    rdi,rsp
    0x20f1528: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x20f152d: mov    rdi,rbx
    0x20f1530: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x20f1430";
}
// XP2 pending 0x20f1540
bool GameCore::AI::PlotImprovedResourceClassRequirement::MeetsRequirement(GameCore::AI::GameModifierAnalysis & analysis, GameCore::AI::GameRequirementAnalysis::DataPtr data, GameCore::AI::AiMapChanges & changes) const {
    /* XP2 assembly
    0x20f1540: push   rbp
    0x20f1541: push   r15
    0x20f1543: push   r14
    0x20f1545: push   rbx
    0x20f1546: push   rax
    0x20f1547: mov    r14,rdx
    0x20f154a: mov    rbx,rsi
    0x20f154d: cmp    QWORD PTR [rbx+0x88],0x0
    0x20f1555: je     20f15f3
    0x20f155b: mov    rdi,QWORD PTR [rbx+0x80]
    0x20f1562: test   rdi,rdi
    0x20f1565: je     20f15f3
    0x20f156b: call   1f32e70 <GameCore::Player::Instance::GetResources() const@plt>
    0x20f1570: mov    rbp,rax
    0x20f1573: mov    rdi,QWORD PTR [rbx+0x88]
    0x20f157a: call   1e21ae0 <GameCore::Map::Plot::Instance::GetResourceType() const@plt>
    0x20f157f: mov    rdi,rbp
    0x20f1582: mov    esi,eax
    0x20f1584: call   1e0f770 <GameCore::Player::Resources::GetVisibleResource(GameCore::ResourceTypes) const@plt>
    0x20f1589: xor    ebp,ebp
    0x20f158b: test   r14,r14
    0x20f158e: je     20f15f5
    0x20f1590: cmp    eax,0xffffffff
    0x20f1593: je     20f15f5
    0x20f1595: call   1e4bf70 <GameCore::Definitions::GetResourceDefinitions()@plt>
    0x20f159a: mov    r15,rax
    0x20f159d: add    r14,0x8
    0x20f15a1: mov    rbp,rsp
    0x20f15a4: mov    rdi,rbp
    0x20f15a7: mov    rsi,r14
    0x20f15aa: call   1f8f2f0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x20f15af: mov    rdi,rbp
    0x20f15b2: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x20f15b7: mov    r14,rax
    0x20f15ba: mov    rdi,QWORD PTR [rbx+0x88]
    0x20f15c1: call   1e21ae0 <GameCore::Map::Plot::Instance::GetResourceType() const@plt>
    0x20f15c6: mov    rdi,r15
    0x20f15c9: mov    esi,eax
    0x20f15cb: call   1e52a10 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>::At(unsigned int) const@plt>
    0x20f15d0: mov    rdi,rax
    0x20f15d3: call   1e0b9d0 <GameCore::Definition::Resource::GetResourceClassType() const@plt>
    0x20f15d8: mov    rdi,r14
    0x20f15db: mov    rsi,rax
    0x20f15de: call   1fb52f0 <strcmp@plt>
    0x20f15e3: test   eax,eax
    0x20f15e5: sete   bpl
    0x20f15e9: mov    rdi,rsp
    0x20f15ec: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x20f15f1: jmp    20f15f5
    0x20f15f3: xor    ebp,ebp
    0x20f15f5: mov    eax,ebp
    0x20f15f7: add    rsp,0x8
    0x20f15fb: pop    rbx
    0x20f15fc: pop    r14
    0x20f15fe: pop    r15
    0x20f1600: pop    rbp
    0x20f1601: ret
    0x20f1602: mov    rbx,rax
    0x20f1605: mov    rdi,rsp
    0x20f1608: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x20f160d: mov    rdi,rbx
    0x20f1610: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x20f1540";
}
// XP2 pending 0x20f1620
GameCore::AI::GameRequirementAnalysis::DataPtr GameCore::AI::PlotImprovedResourceClassRequirement::clone(GameCore::AI::GameRequirementAnalysis::DataPtr data) const {
    /* XP2 assembly
    0x20f1620: push   rbp
    0x20f1621: push   r14
    0x20f1623: push   rbx
    0x20f1624: mov    rbx,rsi
    0x20f1627: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x20f162c: mov    r14d,eax
    0x20f162f: lea    rdx,[rip+0xd23160]        # 2e14796 <std::__1::piecewise_construct+0x1>
    0x20f1636: mov    edi,0x10
    0x20f163b: mov    ecx,0x619
    0x20f1640: mov    r8d,0x33
    0x20f1646: xor    r9d,r9d
    0x20f1649: mov    esi,r14d
    0x20f164c: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x20f1651: mov    rbp,rax
    0x20f1654: mov    rdi,rbp
    0x20f1657: call   1f98210 <GameCore::AI::PlotImprovedResourceClassRequirement::ResourceClassData::ResourceClassData()@plt>
    0x20f165c: add    rbx,0x8
    0x20f1660: mov    rdi,rbp
    0x20f1663: add    rdi,0x8
    0x20f1667: mov    rsi,rbx
    0x20f166a: call   1ec8340 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x20f166f: mov    rax,rbp
    0x20f1672: pop    rbx
    0x20f1673: pop    r14
    0x20f1675: pop    rbp
    0x20f1676: ret
    0x20f1677: mov    rbx,rax
    0x20f167a: lea    rdx,[rip+0xd23115]        # 2e14796 <std::__1::piecewise_construct+0x1>
    0x20f1681: mov    ecx,0x619
    0x20f1686: mov    r8d,0x33
    0x20f168c: xor    r9d,r9d
    0x20f168f: mov    rdi,rbp
    0x20f1692: mov    esi,r14d
    0x20f1695: call   1e29870 <operator delete(void*, int, char const*, int, int, int)@plt>
    0x20f169a: mov    rdi,rbx
    0x20f169d: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x20f1620";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::PlotImprovedResourceClassRequirement::ResourceClassData
// XP2 pending 0x20f3610
GameCore::AI::PlotImprovedResourceClassRequirement::ResourceClassData::ResourceClassData() {
    /* XP2 assembly
    0x20f3610: push   r14
    0x20f3612: push   rbx
    0x20f3613: push   rax
    0x20f3614: mov    rbx,rdi
    0x20f3617: call   1e48480 <GameCore::AI::GameRequirementAnalysis::AnalysisData::AnalysisData()@plt>
    0x20f361c: mov    rax,QWORD PTR [rip+0x1a2c855]        # 3b1fe78 <vtable for GameCore::AI::PlotImprovedResourceClassRequirement::ResourceClassData+0x10a290>
    0x20f3623: add    rax,0x10
    0x20f3627: mov    QWORD PTR [rbx],rax
    0x20f362a: lea    rdi,[rbx+0x8]
    0x20f362e: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x20f3633: add    rsp,0x8
    0x20f3637: pop    rbx
    0x20f3638: pop    r14
    0x20f363a: ret
    0x20f363b: mov    r14,rax
    0x20f363e: mov    rdi,rbx
    0x20f3641: call   1e244e0 <GameCore::AI::GameRequirementAnalysis::AnalysisData::~AnalysisData()@plt>
    0x20f3646: mov    rdi,r14
    0x20f3649: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x20f3610";
}
// XP2 pending 0x20f3cc0
GameCore::AI::PlotImprovedResourceClassRequirement::ResourceClassData::~ResourceClassData() {
    /* XP2 assembly
    0x20f3cc0: push   rbx
    0x20f3cc1: mov    rbx,rdi
    0x20f3cc4: mov    rax,QWORD PTR [rip+0x1a2c1ad]        # 3b1fe78 <vtable for GameCore::AI::PlotImprovedResourceClassRequirement::ResourceClassData+0x10a290>
    0x20f3ccb: add    rax,0x10
    0x20f3ccf: mov    QWORD PTR [rbx],rax
    0x20f3cd2: lea    rdi,[rbx+0x8]
    0x20f3cd6: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x20f3cdb: mov    rdi,rbx
    0x20f3cde: pop    rbx
    0x20f3cdf: jmp    1e244e0 <GameCore::AI::GameRequirementAnalysis::AnalysisData::~AnalysisData()@plt>
    */
    throw "TODO: reconstruct 0x20f3cc0";
}
// XP2 pending 0x20f3cf0
GameCore::AI::PlotImprovedResourceClassRequirement::ResourceClassData::~ResourceClassData() {
    /* XP2 assembly
    0x20f3cf0: push   rbx
    0x20f3cf1: mov    rbx,rdi
    0x20f3cf4: call   1ecf4a0 <GameCore::AI::PlotImprovedResourceClassRequirement::ResourceClassData::~ResourceClassData()@plt>
    0x20f3cf9: mov    rdi,rbx
    0x20f3cfc: pop    rbx
    0x20f3cfd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x20f3cf0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::PlotImprovementTagRequirement
// XP2 pending 0x20f0b70
GameCore::AI::GameRequirementAnalysis::DataPtr GameCore::AI::PlotImprovementTagRequirement::InitializeData(const GameEffects::Arguments & arguments, const GameEffects::ArgumentList & newArguments) const {
    /* XP2 assembly
    0x20f0b70: push   rbp
    0x20f0b71: push   r14
    0x20f0b73: push   rbx
    0x20f0b74: sub    rsp,0x20
    0x20f0b78: mov    rbp,rsi
    0x20f0b7b: xorps  xmm0,xmm0
    0x20f0b7e: movaps XMMWORD PTR [rsp],xmm0
    0x20f0b82: mov    QWORD PTR [rsp+0x10],0x0
    0x20f0b8b: lea    rbx,[rip+0xe985ff]        # 2f89191 <GameCore::Stopwatch::Log(char const*, double)::ms_nestingOffset+0x171>
    0x20f0b92: mov    rdi,rbx
    0x20f0b95: call   1efa060 <std::__1::char_traits<char>::length(char const*)@plt>
    0x20f0b9a: mov    r14,rsp
    0x20f0b9d: mov    rdi,r14
    0x20f0ba0: mov    rsi,rbx
    0x20f0ba3: mov    rdx,rax
    0x20f0ba6: call   1faa3f0 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::__init(char const*, unsigned long)@plt>
    0x20f0bab: mov    rdi,rbp
    0x20f0bae: mov    rsi,r14
    0x20f0bb1: call   1e46080 <std::MSVC2012::Detail::_Hash<std::MSVC2012::Detail::_Umap_traits<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::MSVC2012::Detail::_Uhash_compare<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::MSVC2012::hash<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > >, std::__1::equal_to<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > > >, std::__1::allocator<std::__1::pair<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > > >, false> >::find(std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const&) const@plt>
    0x20f0bb6: mov    rbx,rax
    0x20f0bb9: mov    rdi,rsp
    0x20f0bbc: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x20f0bc1: mov    rdi,rbp
    0x20f0bc4: call   1f8c740 <std::MSVC2012::Detail::_Hash<std::MSVC2012::Detail::_Umap_traits<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::MSVC2012::Detail::_Uhash_compare<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::MSVC2012::hash<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > >, std::__1::equal_to<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > > >, std::__1::allocator<std::__1::pair<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > > >, false> >::end() const@plt>
    0x20f0bc9: cmp    rbx,rax
    0x20f0bcc: je     20f0c14
    0x20f0bce: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x20f0bd3: mov    ebp,eax
    0x20f0bd5: lea    rdx,[rip+0xd23bba]        # 2e14796 <std::__1::piecewise_construct+0x1>
    0x20f0bdc: mov    edi,0x10
    0x20f0be1: mov    ecx,0x566
    0x20f0be6: mov    r8d,0x33
    0x20f0bec: xor    r9d,r9d
    0x20f0bef: mov    esi,ebp
    0x20f0bf1: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x20f0bf6: mov    r14,rax
    0x20f0bf9: mov    rdi,r14
    0x20f0bfc: call   1e879f0 <GameCore::AI::PlotImprovementTagRequirement::ImprovementTagData::ImprovementTagData()@plt>
    0x20f0c01: mov    rax,rbx
    0x20f0c04: add    rbx,0x28
    0x20f0c08: test   BYTE PTR [rax+0x28],0x1
    0x20f0c0c: jne    20f0c19
    0x20f0c0e: add    rbx,0x1
    0x20f0c12: jmp    20f0c1d
    0x20f0c14: xor    r14d,r14d
    0x20f0c17: jmp    20f0c2c
    0x20f0c19: mov    rbx,QWORD PTR [rbx+0x10]
    0x20f0c1d: mov    rdi,r14
    0x20f0c20: add    rdi,0x8
    0x20f0c24: mov    rsi,rbx
    0x20f0c27: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x20f0c2c: mov    rax,r14
    0x20f0c2f: add    rsp,0x20
    0x20f0c33: pop    rbx
    0x20f0c34: pop    r14
    0x20f0c36: pop    rbp
    0x20f0c37: ret
    0x20f0c38: mov    rbx,rax
    0x20f0c3b: lea    rdx,[rip+0xd23b54]        # 2e14796 <std::__1::piecewise_construct+0x1>
    0x20f0c42: mov    ecx,0x566
    0x20f0c47: mov    r8d,0x33
    0x20f0c4d: xor    r9d,r9d
    0x20f0c50: mov    rdi,r14
    0x20f0c53: mov    esi,ebp
    0x20f0c55: call   1e29870 <operator delete(void*, int, char const*, int, int, int)@plt>
    0x20f0c5a: mov    rdi,rbx
    0x20f0c5d: call   1f76d40 <_Unwind_Resume@plt>
    0x20f0c62: mov    rbx,rax
    0x20f0c65: mov    rdi,rsp
    0x20f0c68: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x20f0c6d: mov    rdi,rbx
    0x20f0c70: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x20f0b70";
}
// XP2 pending 0x20f0c80
bool GameCore::AI::PlotImprovementTagRequirement::MeetsRequirement(GameCore::AI::GameModifierAnalysis & analysis, GameCore::AI::GameRequirementAnalysis::DataPtr data, GameCore::AI::AiMapChanges & changes) const {
    /* XP2 assembly
    0x20f0c80: push   rbp
    0x20f0c81: push   r15
    0x20f0c83: push   r14
    0x20f0c85: push   rbx
    0x20f0c86: push   rax
    0x20f0c87: mov    r14,rdx
    0x20f0c8a: mov    rbx,rsi
    0x20f0c8d: mov    rdi,QWORD PTR [rbx+0x88]
    0x20f0c94: test   rdi,rdi
    0x20f0c97: je     20f0cfb
    0x20f0c99: call   1fb8ff8 <GameCore::Map::Plot::Instance::GetImprovementType() const@plt>
    0x20f0c9e: test   r14,r14
    0x20f0ca1: je     20f0cfb
    0x20f0ca3: cmp    eax,0xffffffff
    0x20f0ca6: je     20f0cfb
    0x20f0ca8: add    r14,0x8
    0x20f0cac: call   1ef55e0 <GameCore::Definitions::GetImprovementDefinitions()@plt>
    0x20f0cb1: mov    r15,rax
    0x20f0cb4: mov    rdi,QWORD PTR [rbx+0x88]
    0x20f0cbb: call   1fb8ff8 <GameCore::Map::Plot::Instance::GetImprovementType() const@plt>
    0x20f0cc0: mov    rdi,r15
    0x20f0cc3: mov    esi,eax
    0x20f0cc5: call   1ea5480 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement>::At(unsigned int) const@plt>
    0x20f0cca: mov    rdi,rax
    0x20f0ccd: call   1f0d300 <GameCore::Definition::Improvement::GetTypeHash() const@plt>
    0x20f0cd2: mov    ebp,eax
    0x20f0cd4: call   1e4b5b0 <GameCore::Context::Globals::GetTags()@plt>
    0x20f0cd9: mov    rbx,rax
    0x20f0cdc: mov    rdi,r14
    0x20f0cdf: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x20f0ce4: mov    rdi,rbx
    0x20f0ce7: mov    esi,ebp
    0x20f0ce9: mov    rdx,rax
    0x20f0cec: add    rsp,0x8
    0x20f0cf0: pop    rbx
    0x20f0cf1: pop    r14
    0x20f0cf3: pop    r15
    0x20f0cf5: pop    rbp
    0x20f0cf6: jmp    1f3be20 <GameCore::Tag::Repository::HasTag(unsigned int, char const*) const@plt>
    0x20f0cfb: xor    eax,eax
    0x20f0cfd: add    rsp,0x8
    0x20f0d01: pop    rbx
    0x20f0d02: pop    r14
    0x20f0d04: pop    r15
    0x20f0d06: pop    rbp
    0x20f0d07: ret
    */
    throw "TODO: reconstruct 0x20f0c80";
}
// XP2 pending 0x20f0d10
GameCore::AI::GameRequirementAnalysis::DataPtr GameCore::AI::PlotImprovementTagRequirement::clone(GameCore::AI::GameRequirementAnalysis::DataPtr data) const {
    /* XP2 assembly
    0x20f0d10: push   rbp
    0x20f0d11: push   r14
    0x20f0d13: push   rbx
    0x20f0d14: mov    rbx,rsi
    0x20f0d17: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x20f0d1c: mov    r14d,eax
    0x20f0d1f: lea    rdx,[rip+0xd23a70]        # 2e14796 <std::__1::piecewise_construct+0x1>
    0x20f0d26: mov    edi,0x10
    0x20f0d2b: mov    ecx,0x579
    0x20f0d30: mov    r8d,0x33
    0x20f0d36: xor    r9d,r9d
    0x20f0d39: mov    esi,r14d
    0x20f0d3c: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x20f0d41: mov    rbp,rax
    0x20f0d44: mov    rdi,rbp
    0x20f0d47: call   1e879f0 <GameCore::AI::PlotImprovementTagRequirement::ImprovementTagData::ImprovementTagData()@plt>
    0x20f0d4c: add    rbx,0x8
    0x20f0d50: mov    rdi,rbp
    0x20f0d53: add    rdi,0x8
    0x20f0d57: mov    rsi,rbx
    0x20f0d5a: call   1ec8340 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x20f0d5f: mov    rax,rbp
    0x20f0d62: pop    rbx
    0x20f0d63: pop    r14
    0x20f0d65: pop    rbp
    0x20f0d66: ret
    0x20f0d67: mov    rbx,rax
    0x20f0d6a: lea    rdx,[rip+0xd23a25]        # 2e14796 <std::__1::piecewise_construct+0x1>
    0x20f0d71: mov    ecx,0x579
    0x20f0d76: mov    r8d,0x33
    0x20f0d7c: xor    r9d,r9d
    0x20f0d7f: mov    rdi,rbp
    0x20f0d82: mov    esi,r14d
    0x20f0d85: call   1e29870 <operator delete(void*, int, char const*, int, int, int)@plt>
    0x20f0d8a: mov    rdi,rbx
    0x20f0d8d: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x20f0d10";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::PlotImprovementTagRequirement::ImprovementTagData
// XP2 pending 0x20f3540
GameCore::AI::PlotImprovementTagRequirement::ImprovementTagData::ImprovementTagData() {
    /* XP2 assembly
    0x20f3540: push   r14
    0x20f3542: push   rbx
    0x20f3543: push   rax
    0x20f3544: mov    rbx,rdi
    0x20f3547: call   1e48480 <GameCore::AI::GameRequirementAnalysis::AnalysisData::AnalysisData()@plt>
    0x20f354c: mov    rax,QWORD PTR [rip+0x1a228c5]        # 3b15e18 <vtable for GameCore::AI::PlotImprovementTagRequirement::ImprovementTagData+0x100330>
    0x20f3553: add    rax,0x10
    0x20f3557: mov    QWORD PTR [rbx],rax
    0x20f355a: lea    rdi,[rbx+0x8]
    0x20f355e: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x20f3563: add    rsp,0x8
    0x20f3567: pop    rbx
    0x20f3568: pop    r14
    0x20f356a: ret
    0x20f356b: mov    r14,rax
    0x20f356e: mov    rdi,rbx
    0x20f3571: call   1e244e0 <GameCore::AI::GameRequirementAnalysis::AnalysisData::~AnalysisData()@plt>
    0x20f3576: mov    rdi,r14
    0x20f3579: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x20f3540";
}
// XP2 pending 0x20f3be0
GameCore::AI::PlotImprovementTagRequirement::ImprovementTagData::~ImprovementTagData() {
    /* XP2 assembly
    0x20f3be0: push   rbx
    0x20f3be1: mov    rbx,rdi
    0x20f3be4: mov    rax,QWORD PTR [rip+0x1a2222d]        # 3b15e18 <vtable for GameCore::AI::PlotImprovementTagRequirement::ImprovementTagData+0x100330>
    0x20f3beb: add    rax,0x10
    0x20f3bef: mov    QWORD PTR [rbx],rax
    0x20f3bf2: lea    rdi,[rbx+0x8]
    0x20f3bf6: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x20f3bfb: mov    rdi,rbx
    0x20f3bfe: pop    rbx
    0x20f3bff: jmp    1e244e0 <GameCore::AI::GameRequirementAnalysis::AnalysisData::~AnalysisData()@plt>
    */
    throw "TODO: reconstruct 0x20f3be0";
}
// XP2 pending 0x20f3c10
GameCore::AI::PlotImprovementTagRequirement::ImprovementTagData::~ImprovementTagData() {
    /* XP2 assembly
    0x20f3c10: push   rbx
    0x20f3c11: mov    rbx,rdi
    0x20f3c14: call   1e17cb0 <GameCore::AI::PlotImprovementTagRequirement::ImprovementTagData::~ImprovementTagData()@plt>
    0x20f3c19: mov    rdi,rbx
    0x20f3c1c: pop    rbx
    0x20f3c1d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x20f3c10";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::PlotImprovementTypeRequirement
// XP2 pending 0x20f0da0
GameCore::AI::GameRequirementAnalysis::DataPtr GameCore::AI::PlotImprovementTypeRequirement::InitializeData(const GameEffects::Arguments & arguments, const GameEffects::ArgumentList & newArguments) const {
    /* XP2 assembly
    0x20f0da0: push   r15
    0x20f0da2: push   r14
    0x20f0da4: push   r13
    0x20f0da6: push   r12
    0x20f0da8: push   rbx
    0x20f0da9: sub    rsp,0x20
    0x20f0dad: mov    rbx,rsi
    0x20f0db0: xorps  xmm0,xmm0
    0x20f0db3: movaps XMMWORD PTR [rsp],xmm0
    0x20f0db7: mov    QWORD PTR [rsp+0x10],0x0
    0x20f0dc0: lea    r14,[rip+0xd4ba51]        # 2e3c818 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x6bf8>
    0x20f0dc7: mov    rdi,r14
    0x20f0dca: call   1efa060 <std::__1::char_traits<char>::length(char const*)@plt>
    0x20f0dcf: mov    r15,rsp
    0x20f0dd2: mov    rdi,r15
    0x20f0dd5: mov    rsi,r14
    0x20f0dd8: mov    rdx,rax
    0x20f0ddb: call   1faa3f0 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::__init(char const*, unsigned long)@plt>
    0x20f0de0: mov    rdi,rbx
    0x20f0de3: mov    rsi,r15
    0x20f0de6: call   1e46080 <std::MSVC2012::Detail::_Hash<std::MSVC2012::Detail::_Umap_traits<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::MSVC2012::Detail::_Uhash_compare<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::MSVC2012::hash<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > >, std::__1::equal_to<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > > >, std::__1::allocator<std::__1::pair<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > > >, false> >::find(std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const&) const@plt>
    0x20f0deb: mov    r15,rax
    0x20f0dee: mov    rdi,rsp
    0x20f0df1: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x20f0df6: mov    rdi,rbx
    0x20f0df9: call   1f8c740 <std::MSVC2012::Detail::_Hash<std::MSVC2012::Detail::_Umap_traits<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::MSVC2012::Detail::_Uhash_compare<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::MSVC2012::hash<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > >, std::__1::equal_to<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > > >, std::__1::allocator<std::__1::pair<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > > >, false> >::end() const@plt>
    0x20f0dfe: cmp    r15,rax
    0x20f0e01: je     20f0eac
    0x20f0e07: call   1ef55e0 <GameCore::Definitions::GetImprovementDefinitions()@plt>
    0x20f0e0c: mov    r14,rax
    0x20f0e0f: mov    rdi,r14
    0x20f0e12: call   1e7a2e0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement>::begin() const@plt>
    0x20f0e17: mov    rbx,rax
    0x20f0e1a: mov    rdi,r14
    0x20f0e1d: call   1e4bc70 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement>::end() const@plt>
    0x20f0e22: mov    r12,rax
    0x20f0e25: mov    QWORD PTR [rsp],r15
    0x20f0e29: cmp    rbx,r12
    0x20f0e2c: je     20f0e60
    0x20f0e2e: mov    r15,rsp
    0x20f0e31: lea    r13,[rsp+0x18]
    0x20f0e36: cs nop WORD PTR [rax+rax*1+0x0]
    0x20f0e40: mov    rax,QWORD PTR [rbx]
    0x20f0e43: mov    QWORD PTR [rsp+0x18],rax
    0x20f0e48: mov    rdi,r15
    0x20f0e4b: mov    rsi,r13
    0x20f0e4e: call   20f3000 <GameCore::AI::PlotImprovementTypeRequirement::InitializeData(std::MSVC2012::unordered_map<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::MSVC2012::hash<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > >, std::__1::equal_to<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > >, std::__1::allocator<std::__1::pair<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > > > > const&, std::__1::vector<GameEffects::ArgumentDefinition, GameEffects::Memory::Allocator<GameEffects::ArgumentDefinition> > const&) const::$_17::operator()(GameCore::Definition::Improvement const* const&) const>
    0x20f0e53: test   al,al
    0x20f0e55: jne    20f0e60
    0x20f0e57: add    rbx,0x8
    0x20f0e5b: cmp    r12,rbx
    0x20f0e5e: jne    20f0e40
    0x20f0e60: mov    rdi,r14
    0x20f0e63: call   1e4bc70 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement>::end() const@plt>
    0x20f0e68: cmp    rbx,rax
    0x20f0e6b: je     20f0eac
    0x20f0e6d: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x20f0e72: lea    rdx,[rip+0xd2391d]        # 2e14796 <std::__1::piecewise_construct+0x1>
    0x20f0e79: mov    edi,0x10
    0x20f0e7e: mov    ecx,0x58d
    0x20f0e83: mov    r8d,0x33
    0x20f0e89: xor    r9d,r9d
    0x20f0e8c: mov    esi,eax
    0x20f0e8e: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x20f0e93: mov    r14,rax
    0x20f0e96: mov    rdi,r14
    0x20f0e99: call   1fa05e0 <GameCore::AI::PlotImprovementTypeRequirement::ImprovementTypeData::ImprovementTypeData()@plt>
    0x20f0e9e: mov    rdi,QWORD PTR [rbx]
    0x20f0ea1: call   1f7faa0 <GameCore::Definition::Improvement::GetCollectionIndex() const@plt>
    0x20f0ea6: mov    DWORD PTR [r14+0x8],eax
    0x20f0eaa: jmp    20f0eaf
    0x20f0eac: xor    r14d,r14d
    0x20f0eaf: mov    rax,r14
    0x20f0eb2: add    rsp,0x20
    0x20f0eb6: pop    rbx
    0x20f0eb7: pop    r12
    0x20f0eb9: pop    r13
    0x20f0ebb: pop    r14
    0x20f0ebd: pop    r15
    0x20f0ebf: ret
    0x20f0ec0: mov    rbx,rax
    0x20f0ec3: mov    rdi,rsp
    0x20f0ec6: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x20f0ecb: mov    rdi,rbx
    0x20f0ece: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x20f0da0";
}
// XP2 pending 0x20f0ee0
bool GameCore::AI::PlotImprovementTypeRequirement::MeetsRequirement(GameCore::AI::GameModifierAnalysis & analysis, GameCore::AI::GameRequirementAnalysis::DataPtr data, GameCore::AI::AiMapChanges & changes) const {
    /* XP2 assembly
    0x20f0ee0: push   r14
    0x20f0ee2: push   rbx
    0x20f0ee3: push   rax
    0x20f0ee4: mov    rbx,rdx
    0x20f0ee7: mov    r14,rsi
    0x20f0eea: test   rbx,rbx
    0x20f0eed: je     20f0f19
    0x20f0eef: mov    rdi,QWORD PTR [r14+0x88]
    0x20f0ef6: test   rdi,rdi
    0x20f0ef9: je     20f0f19
    0x20f0efb: call   1fb8ff8 <GameCore::Map::Plot::Instance::GetImprovementType() const@plt>
    0x20f0f00: cmp    eax,0xffffffff
    0x20f0f03: je     20f0f19
    0x20f0f05: mov    rdi,QWORD PTR [r14+0x88]
    0x20f0f0c: call   1fb8ff8 <GameCore::Map::Plot::Instance::GetImprovementType() const@plt>
    0x20f0f11: cmp    eax,DWORD PTR [rbx+0x8]
    0x20f0f14: sete   al
    0x20f0f17: jmp    20f0f1b
    0x20f0f19: xor    eax,eax
    0x20f0f1b: add    rsp,0x8
    0x20f0f1f: pop    rbx
    0x20f0f20: pop    r14
    0x20f0f22: ret
    */
    throw "TODO: reconstruct 0x20f0ee0";
}
// XP2 pending 0x20f0f30
GameCore::AI::GameRequirementAnalysis::DataPtr GameCore::AI::PlotImprovementTypeRequirement::clone(GameCore::AI::GameRequirementAnalysis::DataPtr data) const {
    /* XP2 assembly
    0x20f0f30: push   r14
    0x20f0f32: push   rbx
    0x20f0f33: push   rax
    0x20f0f34: mov    r14,rsi
    0x20f0f37: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x20f0f3c: lea    rdx,[rip+0xd23853]        # 2e14796 <std::__1::piecewise_construct+0x1>
    0x20f0f43: mov    edi,0x10
    0x20f0f48: mov    ecx,0x5a0
    0x20f0f4d: mov    r8d,0x33
    0x20f0f53: xor    r9d,r9d
    0x20f0f56: mov    esi,eax
    0x20f0f58: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x20f0f5d: mov    rbx,rax
    0x20f0f60: mov    rdi,rbx
    0x20f0f63: call   1fa05e0 <GameCore::AI::PlotImprovementTypeRequirement::ImprovementTypeData::ImprovementTypeData()@plt>
    0x20f0f68: mov    eax,DWORD PTR [r14+0x8]
    0x20f0f6c: mov    DWORD PTR [rbx+0x8],eax
    0x20f0f6f: mov    rax,rbx
    0x20f0f72: add    rsp,0x8
    0x20f0f76: pop    rbx
    0x20f0f77: pop    r14
    0x20f0f79: ret
    */
    throw "TODO: reconstruct 0x20f0f30";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::PlotImprovementTypeRequirement::ImprovementTypeData
// XP2 pending 0x20f3580
GameCore::AI::PlotImprovementTypeRequirement::ImprovementTypeData::ImprovementTypeData() {
    /* XP2 assembly
    0x20f3580: push   rbx
    0x20f3581: mov    rbx,rdi
    0x20f3584: call   1e48480 <GameCore::AI::GameRequirementAnalysis::AnalysisData::AnalysisData()@plt>
    0x20f3589: mov    rax,QWORD PTR [rip+0x1a2c178]        # 3b1f708 <vtable for GameCore::AI::PlotImprovementTypeRequirement::ImprovementTypeData+0x109be0>
    0x20f3590: add    rax,0x10
    0x20f3594: mov    QWORD PTR [rbx],rax
    0x20f3597: pop    rbx
    0x20f3598: ret
    */
    throw "TODO: reconstruct 0x20f3580";
}
// XP2 pending 0x20f3c30
GameCore::AI::PlotImprovementTypeRequirement::ImprovementTypeData::~ImprovementTypeData() {
    /* XP2 assembly
    0x20f3c30: push   rbx
    0x20f3c31: mov    rbx,rdi
    0x20f3c34: call   1e244e0 <GameCore::AI::GameRequirementAnalysis::AnalysisData::~AnalysisData()@plt>
    0x20f3c39: mov    rdi,rbx
    0x20f3c3c: pop    rbx
    0x20f3c3d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x20f3c30";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::PlotIsCoastRequirement
// XP2 pending 0x20f1170
GameCore::AI::GameRequirementAnalysis::DataPtr GameCore::AI::PlotIsCoastRequirement::InitializeData(const GameEffects::Arguments & arguments, const GameEffects::ArgumentList & newArguments) const {
    /* XP2 assembly
    0x20f1170: xor    eax,eax
    0x20f1172: ret
    */
    throw "TODO: reconstruct 0x20f1170";
}
// XP2 pending 0x20f1180
bool GameCore::AI::PlotIsCoastRequirement::MeetsRequirement(GameCore::AI::GameModifierAnalysis & analysis, GameCore::AI::GameRequirementAnalysis::DataPtr data, GameCore::AI::AiMapChanges & changes) const {
    /* XP2 assembly
    0x20f1180: mov    rdi,QWORD PTR [rsi+0x88]
    0x20f1187: test   rdi,rdi
    0x20f118a: je     20f1191
    0x20f118c: jmp    1fb8c80 <GameCore::Map::Plot::Instance::IsShallowWater() const@plt>
    0x20f1191: xor    eax,eax
    0x20f1193: ret
    */
    throw "TODO: reconstruct 0x20f1180";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::PlotIsHillsRequirement
// XP2 pending 0x20f11a0
GameCore::AI::GameRequirementAnalysis::DataPtr GameCore::AI::PlotIsHillsRequirement::InitializeData(const GameEffects::Arguments & arguments, const GameEffects::ArgumentList & newArguments) const {
    /* XP2 assembly
    0x20f11a0: xor    eax,eax
    0x20f11a2: ret
    */
    throw "TODO: reconstruct 0x20f11a0";
}
// XP2 pending 0x20f11b0
bool GameCore::AI::PlotIsHillsRequirement::MeetsRequirement(GameCore::AI::GameModifierAnalysis & analysis, GameCore::AI::GameRequirementAnalysis::DataPtr data, GameCore::AI::AiMapChanges & changes) const {
    /* XP2 assembly
    0x20f11b0: mov    rdi,QWORD PTR [rsi+0x88]
    0x20f11b7: test   rdi,rdi
    0x20f11ba: je     20f11c1
    0x20f11bc: jmp    1fb92f0 <GameCore::Map::Plot::Instance::IsHills() const@plt>
    0x20f11c1: xor    eax,eax
    0x20f11c3: ret
    */
    throw "TODO: reconstruct 0x20f11b0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::PlotResourceClassRequirement
// XP2 pending 0x20f11d0
GameCore::AI::GameRequirementAnalysis::DataPtr GameCore::AI::PlotResourceClassRequirement::InitializeData(const GameEffects::Arguments & arguments, const GameEffects::ArgumentList & newArguments) const {
    /* XP2 assembly
    0x20f11d0: push   rbp
    0x20f11d1: push   r14
    0x20f11d3: push   rbx
    0x20f11d4: sub    rsp,0x20
    0x20f11d8: mov    rbp,rsi
    0x20f11db: xorps  xmm0,xmm0
    0x20f11de: movaps XMMWORD PTR [rsp],xmm0
    0x20f11e2: mov    QWORD PTR [rsp+0x10],0x0
    0x20f11eb: lea    rbx,[rip+0xd235fb]        # 2e147ed <std::__1::piecewise_construct+0x58>
    0x20f11f2: mov    rdi,rbx
    0x20f11f5: call   1efa060 <std::__1::char_traits<char>::length(char const*)@plt>
    0x20f11fa: mov    r14,rsp
    0x20f11fd: mov    rdi,r14
    0x20f1200: mov    rsi,rbx
    0x20f1203: mov    rdx,rax
    0x20f1206: call   1faa3f0 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::__init(char const*, unsigned long)@plt>
    0x20f120b: mov    rdi,rbp
    0x20f120e: mov    rsi,r14
    0x20f1211: call   1e46080 <std::MSVC2012::Detail::_Hash<std::MSVC2012::Detail::_Umap_traits<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::MSVC2012::Detail::_Uhash_compare<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::MSVC2012::hash<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > >, std::__1::equal_to<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > > >, std::__1::allocator<std::__1::pair<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > > >, false> >::find(std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const&) const@plt>
    0x20f1216: mov    rbx,rax
    0x20f1219: mov    rdi,rsp
    0x20f121c: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x20f1221: mov    rdi,rbp
    0x20f1224: call   1f8c740 <std::MSVC2012::Detail::_Hash<std::MSVC2012::Detail::_Umap_traits<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::MSVC2012::Detail::_Uhash_compare<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::MSVC2012::hash<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > >, std::__1::equal_to<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > > >, std::__1::allocator<std::__1::pair<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > > >, false> >::end() const@plt>
    0x20f1229: cmp    rbx,rax
    0x20f122c: je     20f1274
    0x20f122e: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x20f1233: mov    ebp,eax
    0x20f1235: lea    rdx,[rip+0xd2355a]        # 2e14796 <std::__1::piecewise_construct+0x1>
    0x20f123c: mov    edi,0x10
    0x20f1241: mov    ecx,0x5e4
    0x20f1246: mov    r8d,0x33
    0x20f124c: xor    r9d,r9d
    0x20f124f: mov    esi,ebp
    0x20f1251: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x20f1256: mov    r14,rax
    0x20f1259: mov    rdi,r14
    0x20f125c: call   1f0f110 <GameCore::AI::PlotResourceClassRequirement::ResourceClassData::ResourceClassData()@plt>
    0x20f1261: mov    rax,rbx
    0x20f1264: add    rbx,0x28
    0x20f1268: test   BYTE PTR [rax+0x28],0x1
    0x20f126c: jne    20f1279
    0x20f126e: add    rbx,0x1
    0x20f1272: jmp    20f127d
    0x20f1274: xor    r14d,r14d
    0x20f1277: jmp    20f128c
    0x20f1279: mov    rbx,QWORD PTR [rbx+0x10]
    0x20f127d: mov    rdi,r14
    0x20f1280: add    rdi,0x8
    0x20f1284: mov    rsi,rbx
    0x20f1287: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x20f128c: mov    rax,r14
    0x20f128f: add    rsp,0x20
    0x20f1293: pop    rbx
    0x20f1294: pop    r14
    0x20f1296: pop    rbp
    0x20f1297: ret
    0x20f1298: mov    rbx,rax
    0x20f129b: lea    rdx,[rip+0xd234f4]        # 2e14796 <std::__1::piecewise_construct+0x1>
    0x20f12a2: mov    ecx,0x5e4
    0x20f12a7: mov    r8d,0x33
    0x20f12ad: xor    r9d,r9d
    0x20f12b0: mov    rdi,r14
    0x20f12b3: mov    esi,ebp
    0x20f12b5: call   1e29870 <operator delete(void*, int, char const*, int, int, int)@plt>
    0x20f12ba: mov    rdi,rbx
    0x20f12bd: call   1f76d40 <_Unwind_Resume@plt>
    0x20f12c2: mov    rbx,rax
    0x20f12c5: mov    rdi,rsp
    0x20f12c8: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x20f12cd: mov    rdi,rbx
    0x20f12d0: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x20f11d0";
}
// XP2 pending 0x20f12e0
bool GameCore::AI::PlotResourceClassRequirement::MeetsRequirement(GameCore::AI::GameModifierAnalysis & analysis, GameCore::AI::GameRequirementAnalysis::DataPtr data, GameCore::AI::AiMapChanges & changes) const {
    /* XP2 assembly
    0x20f12e0: push   rbp
    0x20f12e1: push   r15
    0x20f12e3: push   r14
    0x20f12e5: push   r12
    0x20f12e7: push   rbx
    0x20f12e8: sub    rsp,0x10
    0x20f12ec: mov    rbx,rdx
    0x20f12ef: mov    r15,rsi
    0x20f12f2: mov    rdi,QWORD PTR [r15+0x88]
    0x20f12f9: test   rdi,rdi
    0x20f12fc: je     20f1371
    0x20f12fe: call   1e21ae0 <GameCore::Map::Plot::Instance::GetResourceType() const@plt>
    0x20f1303: xor    ebp,ebp
    0x20f1305: test   rbx,rbx
    0x20f1308: je     20f1373
    0x20f130a: cmp    eax,0xffffffff
    0x20f130d: je     20f1373
    0x20f130f: call   1e4bf70 <GameCore::Definitions::GetResourceDefinitions()@plt>
    0x20f1314: mov    r12,rax
    0x20f1317: add    rbx,0x8
    0x20f131b: lea    rbp,[rsp+0x8]
    0x20f1320: mov    rdi,rbp
    0x20f1323: mov    rsi,rbx
    0x20f1326: call   1f8f2f0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x20f132b: mov    rdi,rbp
    0x20f132e: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x20f1333: mov    r14,rax
    0x20f1336: mov    rdi,QWORD PTR [r15+0x88]
    0x20f133d: call   1e21ae0 <GameCore::Map::Plot::Instance::GetResourceType() const@plt>
    0x20f1342: mov    rdi,r12
    0x20f1345: mov    esi,eax
    0x20f1347: call   1e52a10 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>::At(unsigned int) const@plt>
    0x20f134c: mov    rdi,rax
    0x20f134f: call   1e0b9d0 <GameCore::Definition::Resource::GetResourceClassType() const@plt>
    0x20f1354: mov    rdi,r14
    0x20f1357: mov    rsi,rax
    0x20f135a: call   1fb52f0 <strcmp@plt>
    0x20f135f: test   eax,eax
    0x20f1361: sete   bpl
    0x20f1365: lea    rdi,[rsp+0x8]
    0x20f136a: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x20f136f: jmp    20f1373
    0x20f1371: xor    ebp,ebp
    0x20f1373: mov    eax,ebp
    0x20f1375: add    rsp,0x10
    0x20f1379: pop    rbx
    0x20f137a: pop    r12
    0x20f137c: pop    r14
    0x20f137e: pop    r15
    0x20f1380: pop    rbp
    0x20f1381: ret
    0x20f1382: mov    rbx,rax
    0x20f1385: lea    rdi,[rsp+0x8]
    0x20f138a: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x20f138f: mov    rdi,rbx
    0x20f1392: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x20f12e0";
}
// XP2 pending 0x20f13a0
GameCore::AI::GameRequirementAnalysis::DataPtr GameCore::AI::PlotResourceClassRequirement::clone(GameCore::AI::GameRequirementAnalysis::DataPtr data) const {
    /* XP2 assembly
    0x20f13a0: push   rbp
    0x20f13a1: push   r14
    0x20f13a3: push   rbx
    0x20f13a4: mov    rbx,rsi
    0x20f13a7: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x20f13ac: mov    r14d,eax
    0x20f13af: lea    rdx,[rip+0xd233e0]        # 2e14796 <std::__1::piecewise_construct+0x1>
    0x20f13b6: mov    edi,0x10
    0x20f13bb: mov    ecx,0x5f8
    0x20f13c0: mov    r8d,0x33
    0x20f13c6: xor    r9d,r9d
    0x20f13c9: mov    esi,r14d
    0x20f13cc: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x20f13d1: mov    rbp,rax
    0x20f13d4: mov    rdi,rbp
    0x20f13d7: call   1f0f110 <GameCore::AI::PlotResourceClassRequirement::ResourceClassData::ResourceClassData()@plt>
    0x20f13dc: add    rbx,0x8
    0x20f13e0: mov    rdi,rbp
    0x20f13e3: add    rdi,0x8
    0x20f13e7: mov    rsi,rbx
    0x20f13ea: call   1ec8340 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x20f13ef: mov    rax,rbp
    0x20f13f2: pop    rbx
    0x20f13f3: pop    r14
    0x20f13f5: pop    rbp
    0x20f13f6: ret
    0x20f13f7: mov    rbx,rax
    0x20f13fa: lea    rdx,[rip+0xd23395]        # 2e14796 <std::__1::piecewise_construct+0x1>
    0x20f1401: mov    ecx,0x5f8
    0x20f1406: mov    r8d,0x33
    0x20f140c: xor    r9d,r9d
    0x20f140f: mov    rdi,rbp
    0x20f1412: mov    esi,r14d
    0x20f1415: call   1e29870 <operator delete(void*, int, char const*, int, int, int)@plt>
    0x20f141a: mov    rdi,rbx
    0x20f141d: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x20f13a0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::PlotResourceClassRequirement::ResourceClassData
// XP2 pending 0x20f35c0
GameCore::AI::PlotResourceClassRequirement::ResourceClassData::ResourceClassData() {
    /* XP2 assembly
    0x20f35c0: push   r14
    0x20f35c2: push   rbx
    0x20f35c3: push   rax
    0x20f35c4: mov    rbx,rdi
    0x20f35c7: call   1e48480 <GameCore::AI::GameRequirementAnalysis::AnalysisData::AnalysisData()@plt>
    0x20f35cc: mov    rax,QWORD PTR [rip+0x1a2d79d]        # 3b20d70 <vtable for GameCore::AI::PlotResourceClassRequirement::ResourceClassData+0x10b1c8>
    0x20f35d3: add    rax,0x10
    0x20f35d7: mov    QWORD PTR [rbx],rax
    0x20f35da: lea    rdi,[rbx+0x8]
    0x20f35de: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x20f35e3: add    rsp,0x8
    0x20f35e7: pop    rbx
    0x20f35e8: pop    r14
    0x20f35ea: ret
    0x20f35eb: mov    r14,rax
    0x20f35ee: mov    rdi,rbx
    0x20f35f1: call   1e244e0 <GameCore::AI::GameRequirementAnalysis::AnalysisData::~AnalysisData()@plt>
    0x20f35f6: mov    rdi,r14
    0x20f35f9: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x20f35c0";
}
// XP2 pending 0x20f3c70
GameCore::AI::PlotResourceClassRequirement::ResourceClassData::~ResourceClassData() {
    /* XP2 assembly
    0x20f3c70: push   rbx
    0x20f3c71: mov    rbx,rdi
    0x20f3c74: mov    rax,QWORD PTR [rip+0x1a2d0f5]        # 3b20d70 <vtable for GameCore::AI::PlotResourceClassRequirement::ResourceClassData+0x10b1c8>
    0x20f3c7b: add    rax,0x10
    0x20f3c7f: mov    QWORD PTR [rbx],rax
    0x20f3c82: lea    rdi,[rbx+0x8]
    0x20f3c86: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x20f3c8b: mov    rdi,rbx
    0x20f3c8e: pop    rbx
    0x20f3c8f: jmp    1e244e0 <GameCore::AI::GameRequirementAnalysis::AnalysisData::~AnalysisData()@plt>
    */
    throw "TODO: reconstruct 0x20f3c70";
}
// XP2 pending 0x20f3ca0
GameCore::AI::PlotResourceClassRequirement::ResourceClassData::~ResourceClassData() {
    /* XP2 assembly
    0x20f3ca0: push   rbx
    0x20f3ca1: mov    rbx,rdi
    0x20f3ca4: call   1f9ccc0 <GameCore::AI::PlotResourceClassRequirement::ResourceClassData::~ResourceClassData()@plt>
    0x20f3ca9: mov    rdi,rbx
    0x20f3cac: pop    rbx
    0x20f3cad: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x20f3ca0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::PlotResourceTagRequirement
// XP2 pending 0x20f16b0
GameCore::AI::GameRequirementAnalysis::DataPtr GameCore::AI::PlotResourceTagRequirement::InitializeData(const GameEffects::Arguments & arguments, const GameEffects::ArgumentList & newArguments) const {
    /* XP2 assembly
    0x20f16b0: push   rbp
    0x20f16b1: push   r14
    0x20f16b3: push   rbx
    0x20f16b4: sub    rsp,0x20
    0x20f16b8: mov    rbp,rsi
    0x20f16bb: xorps  xmm0,xmm0
    0x20f16be: movaps XMMWORD PTR [rsp],xmm0
    0x20f16c2: mov    QWORD PTR [rsp+0x10],0x0
    0x20f16cb: lea    rbx,[rip+0xe97abf]        # 2f89191 <GameCore::Stopwatch::Log(char const*, double)::ms_nestingOffset+0x171>
    0x20f16d2: mov    rdi,rbx
    0x20f16d5: call   1efa060 <std::__1::char_traits<char>::length(char const*)@plt>
    0x20f16da: mov    r14,rsp
    0x20f16dd: mov    rdi,r14
    0x20f16e0: mov    rsi,rbx
    0x20f16e3: mov    rdx,rax
    0x20f16e6: call   1faa3f0 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::__init(char const*, unsigned long)@plt>
    0x20f16eb: mov    rdi,rbp
    0x20f16ee: mov    rsi,r14
    0x20f16f1: call   1e46080 <std::MSVC2012::Detail::_Hash<std::MSVC2012::Detail::_Umap_traits<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::MSVC2012::Detail::_Uhash_compare<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::MSVC2012::hash<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > >, std::__1::equal_to<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > > >, std::__1::allocator<std::__1::pair<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > > >, false> >::find(std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const&) const@plt>
    0x20f16f6: mov    rbx,rax
    0x20f16f9: mov    rdi,rsp
    0x20f16fc: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x20f1701: mov    rdi,rbp
    0x20f1704: call   1f8c740 <std::MSVC2012::Detail::_Hash<std::MSVC2012::Detail::_Umap_traits<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::MSVC2012::Detail::_Uhash_compare<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::MSVC2012::hash<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > >, std::__1::equal_to<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > > >, std::__1::allocator<std::__1::pair<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > > >, false> >::end() const@plt>
    0x20f1709: cmp    rbx,rax
    0x20f170c: je     20f1754
    0x20f170e: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x20f1713: mov    ebp,eax
    0x20f1715: lea    rdx,[rip+0xd2307a]        # 2e14796 <std::__1::piecewise_construct+0x1>
    0x20f171c: mov    edi,0x10
    0x20f1721: mov    ecx,0x625
    0x20f1726: mov    r8d,0x33
    0x20f172c: xor    r9d,r9d
    0x20f172f: mov    esi,ebp
    0x20f1731: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x20f1736: mov    r14,rax
    0x20f1739: mov    rdi,r14
    0x20f173c: call   1f4eba0 <GameCore::AI::PlotResourceTagRequirement::ResourceTagData::ResourceTagData()@plt>
    0x20f1741: mov    rax,rbx
    0x20f1744: add    rbx,0x28
    0x20f1748: test   BYTE PTR [rax+0x28],0x1
    0x20f174c: jne    20f1759
    0x20f174e: add    rbx,0x1
    0x20f1752: jmp    20f175d
    0x20f1754: xor    r14d,r14d
    0x20f1757: jmp    20f176c
    0x20f1759: mov    rbx,QWORD PTR [rbx+0x10]
    0x20f175d: mov    rdi,r14
    0x20f1760: add    rdi,0x8
    0x20f1764: mov    rsi,rbx
    0x20f1767: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x20f176c: mov    rax,r14
    0x20f176f: add    rsp,0x20
    0x20f1773: pop    rbx
    0x20f1774: pop    r14
    0x20f1776: pop    rbp
    0x20f1777: ret
    0x20f1778: mov    rbx,rax
    0x20f177b: lea    rdx,[rip+0xd23014]        # 2e14796 <std::__1::piecewise_construct+0x1>
    0x20f1782: mov    ecx,0x625
    0x20f1787: mov    r8d,0x33
    0x20f178d: xor    r9d,r9d
    0x20f1790: mov    rdi,r14
    0x20f1793: mov    esi,ebp
    0x20f1795: call   1e29870 <operator delete(void*, int, char const*, int, int, int)@plt>
    0x20f179a: mov    rdi,rbx
    0x20f179d: call   1f76d40 <_Unwind_Resume@plt>
    0x20f17a2: mov    rbx,rax
    0x20f17a5: mov    rdi,rsp
    0x20f17a8: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x20f17ad: mov    rdi,rbx
    0x20f17b0: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x20f16b0";
}
// XP2 pending 0x20f17c0
bool GameCore::AI::PlotResourceTagRequirement::MeetsRequirement(GameCore::AI::GameModifierAnalysis & analysis, GameCore::AI::GameRequirementAnalysis::DataPtr data, GameCore::AI::AiMapChanges & changes) const {
    /* XP2 assembly
    0x20f17c0: push   rbp
    0x20f17c1: push   r15
    0x20f17c3: push   r14
    0x20f17c5: push   rbx
    0x20f17c6: push   rax
    0x20f17c7: mov    r14,rdx
    0x20f17ca: mov    rbx,rsi
    0x20f17cd: mov    rdi,QWORD PTR [rbx+0x88]
    0x20f17d4: test   rdi,rdi
    0x20f17d7: je     20f183b
    0x20f17d9: call   1e21ae0 <GameCore::Map::Plot::Instance::GetResourceType() const@plt>
    0x20f17de: test   r14,r14
    0x20f17e1: je     20f183b
    0x20f17e3: cmp    eax,0xffffffff
    0x20f17e6: je     20f183b
    0x20f17e8: add    r14,0x8
    0x20f17ec: call   1e4bf70 <GameCore::Definitions::GetResourceDefinitions()@plt>
    0x20f17f1: mov    r15,rax
    0x20f17f4: mov    rdi,QWORD PTR [rbx+0x88]
    0x20f17fb: call   1e21ae0 <GameCore::Map::Plot::Instance::GetResourceType() const@plt>
    0x20f1800: mov    rdi,r15
    0x20f1803: mov    esi,eax
    0x20f1805: call   1e52a10 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>::At(unsigned int) const@plt>
    0x20f180a: mov    rdi,rax
    0x20f180d: call   1ecc690 <GameCore::Definition::Resource::GetTypeHash() const@plt>
    0x20f1812: mov    ebp,eax
    0x20f1814: call   1e4b5b0 <GameCore::Context::Globals::GetTags()@plt>
    0x20f1819: mov    rbx,rax
    0x20f181c: mov    rdi,r14
    0x20f181f: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x20f1824: mov    rdi,rbx
    0x20f1827: mov    esi,ebp
    0x20f1829: mov    rdx,rax
    0x20f182c: add    rsp,0x8
    0x20f1830: pop    rbx
    0x20f1831: pop    r14
    0x20f1833: pop    r15
    0x20f1835: pop    rbp
    0x20f1836: jmp    1f3be20 <GameCore::Tag::Repository::HasTag(unsigned int, char const*) const@plt>
    0x20f183b: xor    eax,eax
    0x20f183d: add    rsp,0x8
    0x20f1841: pop    rbx
    0x20f1842: pop    r14
    0x20f1844: pop    r15
    0x20f1846: pop    rbp
    0x20f1847: ret
    */
    throw "TODO: reconstruct 0x20f17c0";
}
// XP2 pending 0x20f1850
GameCore::AI::GameRequirementAnalysis::DataPtr GameCore::AI::PlotResourceTagRequirement::clone(GameCore::AI::GameRequirementAnalysis::DataPtr data) const {
    /* XP2 assembly
    0x20f1850: push   rbp
    0x20f1851: push   r14
    0x20f1853: push   rbx
    0x20f1854: mov    rbx,rsi
    0x20f1857: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x20f185c: mov    r14d,eax
    0x20f185f: lea    rdx,[rip+0xd22f30]        # 2e14796 <std::__1::piecewise_construct+0x1>
    0x20f1866: mov    edi,0x10
    0x20f186b: mov    ecx,0x638
    0x20f1870: mov    r8d,0x33
    0x20f1876: xor    r9d,r9d
    0x20f1879: mov    esi,r14d
    0x20f187c: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x20f1881: mov    rbp,rax
    0x20f1884: mov    rdi,rbp
    0x20f1887: call   1f4eba0 <GameCore::AI::PlotResourceTagRequirement::ResourceTagData::ResourceTagData()@plt>
    0x20f188c: add    rbx,0x8
    0x20f1890: mov    rdi,rbp
    0x20f1893: add    rdi,0x8
    0x20f1897: mov    rsi,rbx
    0x20f189a: call   1ec8340 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x20f189f: mov    rax,rbp
    0x20f18a2: pop    rbx
    0x20f18a3: pop    r14
    0x20f18a5: pop    rbp
    0x20f18a6: ret
    0x20f18a7: mov    rbx,rax
    0x20f18aa: lea    rdx,[rip+0xd22ee5]        # 2e14796 <std::__1::piecewise_construct+0x1>
    0x20f18b1: mov    ecx,0x638
    0x20f18b6: mov    r8d,0x33
    0x20f18bc: xor    r9d,r9d
    0x20f18bf: mov    rdi,rbp
    0x20f18c2: mov    esi,r14d
    0x20f18c5: call   1e29870 <operator delete(void*, int, char const*, int, int, int)@plt>
    0x20f18ca: mov    rdi,rbx
    0x20f18cd: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x20f1850";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::PlotResourceTagRequirement::ResourceTagData
// XP2 pending 0x20f3650
GameCore::AI::PlotResourceTagRequirement::ResourceTagData::ResourceTagData() {
    /* XP2 assembly
    0x20f3650: push   r14
    0x20f3652: push   rbx
    0x20f3653: push   rax
    0x20f3654: mov    rbx,rdi
    0x20f3657: call   1e48480 <GameCore::AI::GameRequirementAnalysis::AnalysisData::AnalysisData()@plt>
    0x20f365c: mov    rax,QWORD PTR [rip+0x1a2d1ed]        # 3b20850 <vtable for GameCore::AI::PlotResourceTagRequirement::ResourceTagData+0x10ac28>
    0x20f3663: add    rax,0x10
    0x20f3667: mov    QWORD PTR [rbx],rax
    0x20f366a: lea    rdi,[rbx+0x8]
    0x20f366e: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x20f3673: add    rsp,0x8
    0x20f3677: pop    rbx
    0x20f3678: pop    r14
    0x20f367a: ret
    0x20f367b: mov    r14,rax
    0x20f367e: mov    rdi,rbx
    0x20f3681: call   1e244e0 <GameCore::AI::GameRequirementAnalysis::AnalysisData::~AnalysisData()@plt>
    0x20f3686: mov    rdi,r14
    0x20f3689: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x20f3650";
}
// XP2 pending 0x20f3d10
GameCore::AI::PlotResourceTagRequirement::ResourceTagData::~ResourceTagData() {
    /* XP2 assembly
    0x20f3d10: push   rbx
    0x20f3d11: mov    rbx,rdi
    0x20f3d14: mov    rax,QWORD PTR [rip+0x1a2cb35]        # 3b20850 <vtable for GameCore::AI::PlotResourceTagRequirement::ResourceTagData+0x10ac28>
    0x20f3d1b: add    rax,0x10
    0x20f3d1f: mov    QWORD PTR [rbx],rax
    0x20f3d22: lea    rdi,[rbx+0x8]
    0x20f3d26: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x20f3d2b: mov    rdi,rbx
    0x20f3d2e: pop    rbx
    0x20f3d2f: jmp    1e244e0 <GameCore::AI::GameRequirementAnalysis::AnalysisData::~AnalysisData()@plt>
    */
    throw "TODO: reconstruct 0x20f3d10";
}
// XP2 pending 0x20f3d40
GameCore::AI::PlotResourceTagRequirement::ResourceTagData::~ResourceTagData() {
    /* XP2 assembly
    0x20f3d40: push   rbx
    0x20f3d41: mov    rbx,rdi
    0x20f3d44: call   1f82ca0 <GameCore::AI::PlotResourceTagRequirement::ResourceTagData::~ResourceTagData()@plt>
    0x20f3d49: mov    rdi,rbx
    0x20f3d4c: pop    rbx
    0x20f3d4d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x20f3d40";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::PlotResourceTypeRequirement
// XP2 pending 0x20f18e0
GameCore::AI::GameRequirementAnalysis::DataPtr GameCore::AI::PlotResourceTypeRequirement::InitializeData(const GameEffects::Arguments & arguments, const GameEffects::ArgumentList & newArguments) const {
    /* XP2 assembly
    0x20f18e0: push   rbp
    0x20f18e1: push   r15
    0x20f18e3: push   r14
    0x20f18e5: push   r13
    0x20f18e7: push   r12
    0x20f18e9: push   rbx
    0x20f18ea: sub    rsp,0x28
    0x20f18ee: mov    rbx,rsi
    0x20f18f1: xorps  xmm0,xmm0
    0x20f18f4: movaps XMMWORD PTR [rsp],xmm0
    0x20f18f8: mov    QWORD PTR [rsp+0x10],0x0
    0x20f1901: lea    rbp,[rip+0xe8f3eb]        # 2f80cf3 <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0x533>
    0x20f1908: mov    rdi,rbp
    0x20f190b: call   1efa060 <std::__1::char_traits<char>::length(char const*)@plt>
    0x20f1910: mov    r14,rsp
    0x20f1913: mov    rdi,r14
    0x20f1916: mov    rsi,rbp
    0x20f1919: mov    rdx,rax
    0x20f191c: call   1faa3f0 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::__init(char const*, unsigned long)@plt>
    0x20f1921: mov    rdi,rbx
    0x20f1924: mov    rsi,r14
    0x20f1927: call   1e46080 <std::MSVC2012::Detail::_Hash<std::MSVC2012::Detail::_Umap_traits<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::MSVC2012::Detail::_Uhash_compare<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::MSVC2012::hash<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > >, std::__1::equal_to<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > > >, std::__1::allocator<std::__1::pair<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > > >, false> >::find(std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const&) const@plt>
    0x20f192c: mov    rbp,rax
    0x20f192f: mov    rdi,rsp
    0x20f1932: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x20f1937: mov    rdi,rbx
    0x20f193a: call   1f8c740 <std::MSVC2012::Detail::_Hash<std::MSVC2012::Detail::_Umap_traits<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::MSVC2012::Detail::_Uhash_compare<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::MSVC2012::hash<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > >, std::__1::equal_to<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > > >, std::__1::allocator<std::__1::pair<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > > >, false> >::end() const@plt>
    0x20f193f: cmp    rbp,rax
    0x20f1942: je     20f19eb
    0x20f1948: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x20f194d: lea    rdx,[rip+0xd22e42]        # 2e14796 <std::__1::piecewise_construct+0x1>
    0x20f1954: mov    edi,0x10
    0x20f1959: mov    ecx,0x644
    0x20f195e: mov    r8d,0x33
    0x20f1964: xor    r9d,r9d
    0x20f1967: mov    esi,eax
    0x20f1969: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x20f196e: mov    r15,rax
    0x20f1971: mov    rdi,r15
    0x20f1974: call   1ecea70 <GameCore::AI::PlotResourceTypeRequirement::ResourceTypeData::ResourceTypeData()@plt>
    0x20f1979: call   1e4bf70 <GameCore::Definitions::GetResourceDefinitions()@plt>
    0x20f197e: mov    r12,rax
    0x20f1981: mov    rdi,r12
    0x20f1984: call   1e03ba0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>::begin() const@plt>
    0x20f1989: mov    rbx,rax
    0x20f198c: mov    rdi,r12
    0x20f198f: call   1e2dd70 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>::end() const@plt>
    0x20f1994: mov    r13,rax
    0x20f1997: mov    QWORD PTR [rsp+0x18],rbp
    0x20f199c: mov    QWORD PTR [rsp],rbp
    0x20f19a0: cmp    rbx,r13
    0x20f19a3: je     20f19d0
    0x20f19a5: mov    rbp,rsp
    0x20f19a8: lea    r14,[rsp+0x20]
    0x20f19ad: nop    DWORD PTR [rax]
    0x20f19b0: mov    rax,QWORD PTR [rbx]
    0x20f19b3: mov    QWORD PTR [rsp+0x20],rax
    0x20f19b8: mov    rdi,rbp
    0x20f19bb: mov    rsi,r14
    0x20f19be: call   20f3070 <GameCore::AI::PlotResourceTypeRequirement::InitializeData(std::MSVC2012::unordered_map<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::MSVC2012::hash<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > >, std::__1::equal_to<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > >, std::__1::allocator<std::__1::pair<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > > > > const&, std::__1::vector<GameEffects::ArgumentDefinition, GameEffects::Memory::Allocator<GameEffects::ArgumentDefinition> > const&) const::$_18::operator()(GameCore::Definition::Resource const* const&) const>
    0x20f19c3: test   al,al
    0x20f19c5: jne    20f19d0
    0x20f19c7: add    rbx,0x8
    0x20f19cb: cmp    r13,rbx
    0x20f19ce: jne    20f19b0
    0x20f19d0: mov    rdi,r12
    0x20f19d3: call   1e2dd70 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>::end() const@plt>
    0x20f19d8: cmp    rbx,rax
    0x20f19db: je     20f19f0
    0x20f19dd: mov    rdi,QWORD PTR [rbx]
    0x20f19e0: call   1f90ed0 <GameCore::Definition::Resource::GetCollectionIndex() const@plt>
    0x20f19e5: mov    DWORD PTR [r15+0x8],eax
    0x20f19e9: jmp    20f1a44
    0x20f19eb: xor    r15d,r15d
    0x20f19ee: jmp    20f1a44
    0x20f19f0: mov    DWORD PTR [r15+0x8],0xffffffff
    0x20f19f8: call   1f2a370 <GameCore::Context::Globals::GetLogging()@plt>
    0x20f19fd: mov    rcx,QWORD PTR [rax]
    0x20f1a00: mov    esi,0xfb86ecbf
    0x20f1a05: mov    rdi,rax
    0x20f1a08: call   QWORD PTR [rcx+0x48]
    0x20f1a0b: mov    rcx,rax
    0x20f1a0e: test   rcx,rcx
    0x20f1a11: je     20f1a44
    0x20f1a13: mov    rax,QWORD PTR [rcx]
    0x20f1a16: mov    rbp,QWORD PTR [rax+0x10]
    0x20f1a1a: mov    rax,QWORD PTR [rsp+0x18]
    0x20f1a1f: mov    rdx,rax
    0x20f1a22: add    rdx,0x28
    0x20f1a26: test   BYTE PTR [rax+0x28],0x1
    0x20f1a2a: jne    20f1a32
    0x20f1a2c: add    rdx,0x1
    0x20f1a30: jmp    20f1a36
    0x20f1a32: mov    rdx,QWORD PTR [rdx+0x10]
    0x20f1a36: lea    rsi,[rip+0xd22e10]        # 2e1484d <std::__1::piecewise_construct+0xb8>
    0x20f1a3d: xor    eax,eax
    0x20f1a3f: mov    rdi,rcx
    0x20f1a42: call   rbp
    0x20f1a44: mov    rax,r15
    0x20f1a47: add    rsp,0x28
    0x20f1a4b: pop    rbx
    0x20f1a4c: pop    r12
    0x20f1a4e: pop    r13
    0x20f1a50: pop    r14
    0x20f1a52: pop    r15
    0x20f1a54: pop    rbp
    0x20f1a55: ret
    0x20f1a56: mov    rbx,rax
    0x20f1a59: mov    rdi,rsp
    0x20f1a5c: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x20f1a61: mov    rdi,rbx
    0x20f1a64: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x20f18e0";
}
// XP2 pending 0x20f1a70
bool GameCore::AI::PlotResourceTypeRequirement::MeetsRequirement(GameCore::AI::GameModifierAnalysis & analysis, GameCore::AI::GameRequirementAnalysis::DataPtr data, GameCore::AI::AiMapChanges & changes) const {
    /* XP2 assembly
    0x20f1a70: push   r14
    0x20f1a72: push   rbx
    0x20f1a73: push   rax
    0x20f1a74: mov    r14,rdx
    0x20f1a77: mov    rbx,rsi
    0x20f1a7a: mov    rdi,QWORD PTR [rbx+0x88]
    0x20f1a81: test   rdi,rdi
    0x20f1a84: je     20f1aae
    0x20f1a86: call   1e21ae0 <GameCore::Map::Plot::Instance::GetResourceType() const@plt>
    0x20f1a8b: mov    ecx,eax
    0x20f1a8d: xor    eax,eax
    0x20f1a8f: test   r14,r14
    0x20f1a92: je     20f1ab0
    0x20f1a94: cmp    ecx,0xffffffff
    0x20f1a97: je     20f1ab0
    0x20f1a99: mov    rdi,QWORD PTR [rbx+0x88]
    0x20f1aa0: call   1e21ae0 <GameCore::Map::Plot::Instance::GetResourceType() const@plt>
    0x20f1aa5: cmp    eax,DWORD PTR [r14+0x8]
    0x20f1aa9: sete   al
    0x20f1aac: jmp    20f1ab0
    0x20f1aae: xor    eax,eax
    0x20f1ab0: add    rsp,0x8
    0x20f1ab4: pop    rbx
    0x20f1ab5: pop    r14
    0x20f1ab7: ret
    */
    throw "TODO: reconstruct 0x20f1a70";
}
// XP2 pending 0x20f1ac0
GameCore::AI::GameRequirementAnalysis::DataPtr GameCore::AI::PlotResourceTypeRequirement::clone(GameCore::AI::GameRequirementAnalysis::DataPtr data) const {
    /* XP2 assembly
    0x20f1ac0: push   r14
    0x20f1ac2: push   rbx
    0x20f1ac3: push   rax
    0x20f1ac4: mov    r14,rsi
    0x20f1ac7: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x20f1acc: lea    rdx,[rip+0xd22cc3]        # 2e14796 <std::__1::piecewise_construct+0x1>
    0x20f1ad3: mov    edi,0x10
    0x20f1ad8: mov    ecx,0x667
    0x20f1add: mov    r8d,0x33
    0x20f1ae3: xor    r9d,r9d
    0x20f1ae6: mov    esi,eax
    0x20f1ae8: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x20f1aed: mov    rbx,rax
    0x20f1af0: mov    rdi,rbx
    0x20f1af3: call   1ecea70 <GameCore::AI::PlotResourceTypeRequirement::ResourceTypeData::ResourceTypeData()@plt>
    0x20f1af8: mov    eax,DWORD PTR [r14+0x8]
    0x20f1afc: mov    DWORD PTR [rbx+0x8],eax
    0x20f1aff: mov    rax,rbx
    0x20f1b02: add    rsp,0x8
    0x20f1b06: pop    rbx
    0x20f1b07: pop    r14
    0x20f1b09: ret
    */
    throw "TODO: reconstruct 0x20f1ac0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::PlotResourceTypeRequirement::ResourceTypeData
// XP2 pending 0x20f3690
GameCore::AI::PlotResourceTypeRequirement::ResourceTypeData::ResourceTypeData() {
    /* XP2 assembly
    0x20f3690: push   rbx
    0x20f3691: mov    rbx,rdi
    0x20f3694: call   1e48480 <GameCore::AI::GameRequirementAnalysis::AnalysisData::AnalysisData()@plt>
    0x20f3699: mov    rax,QWORD PTR [rip+0x1a2a450]        # 3b1daf0 <vtable for GameCore::AI::PlotResourceTypeRequirement::ResourceTypeData+0x107e88>
    0x20f36a0: add    rax,0x10
    0x20f36a4: mov    QWORD PTR [rbx],rax
    0x20f36a7: pop    rbx
    0x20f36a8: ret
    */
    throw "TODO: reconstruct 0x20f3690";
}
// XP2 pending 0x20f3d60
GameCore::AI::PlotResourceTypeRequirement::ResourceTypeData::~ResourceTypeData() {
    /* XP2 assembly
    0x20f3d60: push   rbx
    0x20f3d61: mov    rbx,rdi
    0x20f3d64: call   1e244e0 <GameCore::AI::GameRequirementAnalysis::AnalysisData::~AnalysisData()@plt>
    0x20f3d69: mov    rdi,rbx
    0x20f3d6c: pop    rbx
    0x20f3d6d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x20f3d60";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::PlotResourceVisibleRequirement
// XP2 pending 0x20f1b10
GameCore::AI::GameRequirementAnalysis::DataPtr GameCore::AI::PlotResourceVisibleRequirement::InitializeData(const GameEffects::Arguments & arguments, const GameEffects::ArgumentList & newArguments) const {
    /* XP2 assembly
    0x20f1b10: xor    eax,eax
    0x20f1b12: ret
    */
    throw "TODO: reconstruct 0x20f1b10";
}
// XP2 pending 0x20f1b20
bool GameCore::AI::PlotResourceVisibleRequirement::MeetsRequirement(GameCore::AI::GameModifierAnalysis & analysis, GameCore::AI::GameRequirementAnalysis::DataPtr data, GameCore::AI::AiMapChanges & changes) const {
    /* XP2 assembly
    0x20f1b20: push   rbp
    0x20f1b21: push   r14
    0x20f1b23: push   rbx
    0x20f1b24: mov    rbx,rsi
    0x20f1b27: cmp    QWORD PTR [rbx+0x88],0x0
    0x20f1b2f: je     20f1b78
    0x20f1b31: cmp    QWORD PTR [rbx+0x80],0x0
    0x20f1b39: je     20f1b78
    0x20f1b3b: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x20f1b40: mov    rdi,rax
    0x20f1b43: call   1f4b3b0 <GameCore::Map::Instance::GetPlayerVisibility() const@plt>
    0x20f1b48: mov    r14,rax
    0x20f1b4b: mov    rdi,QWORD PTR [rbx+0x80]
    0x20f1b52: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x20f1b57: mov    ebp,eax
    0x20f1b59: mov    rdi,QWORD PTR [rbx+0x88]
    0x20f1b60: call   1fb8d18 <GameCore::Map::Plot::Instance::GetIndex() const@plt>
    0x20f1b65: mov    rdi,r14
    0x20f1b68: mov    esi,ebp
    0x20f1b6a: mov    edx,eax
    0x20f1b6c: call   1ea1080 <GameCore::Map::Player::Visibility::Manager::GetRevealedResourceType(GameCore::PlayerTypes, int) const@plt>
    0x20f1b71: test   eax,eax
    0x20f1b73: setne  al
    0x20f1b76: jmp    20f1b7a
    0x20f1b78: xor    eax,eax
    0x20f1b7a: pop    rbx
    0x20f1b7b: pop    r14
    0x20f1b7d: pop    rbp
    0x20f1b7e: ret
    */
    throw "TODO: reconstruct 0x20f1b20";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::PlotTerrainMatchRequirement
// XP2 pending 0x20f1b80
GameCore::AI::GameRequirementAnalysis::DataPtr GameCore::AI::PlotTerrainMatchRequirement::InitializeData(const GameEffects::Arguments & arguments, const GameEffects::ArgumentList & newArguments) const {
    /* XP2 assembly
    0x20f1b80: push   r15
    0x20f1b82: push   r14
    0x20f1b84: push   r12
    0x20f1b86: push   rbx
    0x20f1b87: sub    rsp,0x18
    0x20f1b8b: mov    r14,rsi
    0x20f1b8e: xorps  xmm0,xmm0
    0x20f1b91: movaps XMMWORD PTR [rsp],xmm0
    0x20f1b95: mov    QWORD PTR [rsp+0x10],0x0
    0x20f1b9e: lea    rbx,[rip+0xe31616]        # 2f231bb <typeinfo name for GameCore::City::Instance::SubscribeToSignals()::$_5+0x3ab>
    0x20f1ba5: mov    rdi,rbx
    0x20f1ba8: call   1efa060 <std::__1::char_traits<char>::length(char const*)@plt>
    0x20f1bad: mov    r15,rsp
    0x20f1bb0: mov    rdi,r15
    0x20f1bb3: mov    rsi,rbx
    0x20f1bb6: mov    rdx,rax
    0x20f1bb9: call   1faa3f0 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::__init(char const*, unsigned long)@plt>
    0x20f1bbe: mov    rdi,r14
    0x20f1bc1: mov    rsi,r15
    0x20f1bc4: call   1e46080 <std::MSVC2012::Detail::_Hash<std::MSVC2012::Detail::_Umap_traits<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::MSVC2012::Detail::_Uhash_compare<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::MSVC2012::hash<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > >, std::__1::equal_to<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > > >, std::__1::allocator<std::__1::pair<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > > >, false> >::find(std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const&) const@plt>
    0x20f1bc9: mov    rbx,rax
    0x20f1bcc: mov    rdi,rsp
    0x20f1bcf: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x20f1bd4: mov    rdi,r14
    0x20f1bd7: call   1f8c740 <std::MSVC2012::Detail::_Hash<std::MSVC2012::Detail::_Umap_traits<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::MSVC2012::Detail::_Uhash_compare<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::MSVC2012::hash<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > >, std::__1::equal_to<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > > >, std::__1::allocator<std::__1::pair<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > > >, false> >::end() const@plt>
    0x20f1bdc: cmp    rbx,rax
    0x20f1bdf: je     20f1c2f
    0x20f1be1: mov    r12,rbx
    0x20f1be4: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x20f1be9: lea    rdx,[rip+0xd22ba6]        # 2e14796 <std::__1::piecewise_construct+0x1>
    0x20f1bf0: mov    edi,0x10
    0x20f1bf5: mov    ecx,0x681
    0x20f1bfa: mov    r8d,0x33
    0x20f1c00: xor    r9d,r9d
    0x20f1c03: mov    esi,eax
    0x20f1c05: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x20f1c0a: mov    r14,rax
    0x20f1c0d: mov    rdi,r14
    0x20f1c10: call   1f55640 <GameCore::AI::PlotTerrainMatchRequirement::TerrainTypeData::TerrainTypeData()@plt>
    0x20f1c15: call   1f96d00 <GameCore::Definitions::GetTerrainDefinitions()@plt>
    0x20f1c1a: mov    r15,rax
    0x20f1c1d: add    rbx,0x28
    0x20f1c21: test   BYTE PTR [r12+0x28],0x1
    0x20f1c27: jne    20f1c34
    0x20f1c29: add    rbx,0x1
    0x20f1c2d: jmp    20f1c38
    0x20f1c2f: xor    r14d,r14d
    0x20f1c32: jmp    20f1c62
    0x20f1c34: mov    rbx,QWORD PTR [rbx+0x10]
    0x20f1c38: mov    rdi,rbx
    0x20f1c3b: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x20f1c40: mov    rdi,r15
    0x20f1c43: mov    esi,eax
    0x20f1c45: call   1fb16d0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Terrain>::Find(unsigned int) const@plt>
    0x20f1c4a: test   rax,rax
    0x20f1c4d: je     20f1c59
    0x20f1c4f: mov    rdi,rax
    0x20f1c52: call   1f02b10 <GameCore::Definition::Terrain::GetCollectionIndex() const@plt>
    0x20f1c57: jmp    20f1c5e
    0x20f1c59: mov    eax,0xffffffff
    0x20f1c5e: mov    DWORD PTR [r14+0x8],eax
    0x20f1c62: mov    rax,r14
    0x20f1c65: add    rsp,0x18
    0x20f1c69: pop    rbx
    0x20f1c6a: pop    r12
    0x20f1c6c: pop    r14
    0x20f1c6e: pop    r15
    0x20f1c70: ret
    0x20f1c71: mov    rbx,rax
    0x20f1c74: mov    rdi,rsp
    0x20f1c77: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x20f1c7c: mov    rdi,rbx
    0x20f1c7f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x20f1b80";
}
// XP2 pending 0x20f1c90
bool GameCore::AI::PlotTerrainMatchRequirement::MeetsRequirement(GameCore::AI::GameModifierAnalysis & analysis, GameCore::AI::GameRequirementAnalysis::DataPtr data, GameCore::AI::AiMapChanges & changes) const {
    /* XP2 assembly
    0x20f1c90: push   rbx
    0x20f1c91: mov    rbx,rdx
    0x20f1c94: xor    eax,eax
    0x20f1c96: test   rbx,rbx
    0x20f1c99: je     20f1cb2
    0x20f1c9b: mov    rdi,QWORD PTR [rsi+0x88]
    0x20f1ca2: test   rdi,rdi
    0x20f1ca5: je     20f1cb2
    0x20f1ca7: call   1f21ed0 <GameCore::Map::Plot::Instance::GetTerrainType() const@plt>
    0x20f1cac: cmp    eax,DWORD PTR [rbx+0x8]
    0x20f1caf: sete   al
    0x20f1cb2: pop    rbx
    0x20f1cb3: ret
    */
    throw "TODO: reconstruct 0x20f1c90";
}
// XP2 pending 0x20f1cc0
GameCore::AI::GameRequirementAnalysis::DataPtr GameCore::AI::PlotTerrainMatchRequirement::clone(GameCore::AI::GameRequirementAnalysis::DataPtr data) const {
    /* XP2 assembly
    0x20f1cc0: push   r14
    0x20f1cc2: push   rbx
    0x20f1cc3: push   rax
    0x20f1cc4: mov    r14,rsi
    0x20f1cc7: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x20f1ccc: lea    rdx,[rip+0xd22ac3]        # 2e14796 <std::__1::piecewise_construct+0x1>
    0x20f1cd3: mov    edi,0x10
    0x20f1cd8: mov    ecx,0x69b
    0x20f1cdd: mov    r8d,0x33
    0x20f1ce3: xor    r9d,r9d
    0x20f1ce6: mov    esi,eax
    0x20f1ce8: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x20f1ced: mov    rbx,rax
    0x20f1cf0: mov    rdi,rbx
    0x20f1cf3: call   1f55640 <GameCore::AI::PlotTerrainMatchRequirement::TerrainTypeData::TerrainTypeData()@plt>
    0x20f1cf8: mov    eax,DWORD PTR [r14+0x8]
    0x20f1cfc: mov    DWORD PTR [rbx+0x8],eax
    0x20f1cff: mov    rax,rbx
    0x20f1d02: add    rsp,0x8
    0x20f1d06: pop    rbx
    0x20f1d07: pop    r14
    0x20f1d09: ret
    */
    throw "TODO: reconstruct 0x20f1cc0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::PlotTerrainMatchRequirement::TerrainTypeData
// XP2 pending 0x20f36b0
GameCore::AI::PlotTerrainMatchRequirement::TerrainTypeData::TerrainTypeData() {
    /* XP2 assembly
    0x20f36b0: push   rbx
    0x20f36b1: mov    rbx,rdi
    0x20f36b4: call   1e48480 <GameCore::AI::GameRequirementAnalysis::AnalysisData::AnalysisData()@plt>
    0x20f36b9: mov    rax,QWORD PTR [rip+0x1a1b948]        # 3b0f008 <vtable for GameCore::AI::PlotTerrainMatchRequirement::TerrainTypeData+0xf9360>
    0x20f36c0: add    rax,0x10
    0x20f36c4: mov    QWORD PTR [rbx],rax
    0x20f36c7: pop    rbx
    0x20f36c8: ret
    */
    throw "TODO: reconstruct 0x20f36b0";
}
// XP2 pending 0x20f3d80
GameCore::AI::PlotTerrainMatchRequirement::TerrainTypeData::~TerrainTypeData() {
    /* XP2 assembly
    0x20f3d80: push   rbx
    0x20f3d81: mov    rbx,rdi
    0x20f3d84: call   1e244e0 <GameCore::AI::GameRequirementAnalysis::AnalysisData::~AnalysisData()@plt>
    0x20f3d89: mov    rdi,rbx
    0x20f3d8c: pop    rbx
    0x20f3d8d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x20f3d80";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::SetIsMetRequirement
// XP2 pending 0x20f3890
GameCore::AI::GameRequirementAnalysis::DataPtr GameCore::AI::SetIsMetRequirement::InitializeData(const GameEffects::Arguments & arguments, const GameEffects::ArgumentList & newArguments) const {
    /* XP2 assembly
    0x20f3890: xor    eax,eax
    0x20f3892: ret
    */
    throw "TODO: reconstruct 0x20f3890";
}
// XP2 pending 0x20f38a0
bool GameCore::AI::SetIsMetRequirement::MeetsRequirement(GameCore::AI::GameModifierAnalysis & analysis, GameCore::AI::GameRequirementAnalysis::DataPtr data, GameCore::AI::AiMapChanges & changes) const {
    /* XP2 assembly
    0x20f38a0: mov    al,0x1
    0x20f38a2: ret
    */
    throw "TODO: reconstruct 0x20f38a0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::UnitPromotionClassMatchesRequirement
// XP2 pending 0x20f1e10
GameCore::AI::GameRequirementAnalysis::DataPtr GameCore::AI::UnitPromotionClassMatchesRequirement::InitializeData(const GameEffects::Arguments & arguments, const GameEffects::ArgumentList & newArguments) const {
    /* XP2 assembly
    0x20f1e10: push   rbp
    0x20f1e11: push   r14
    0x20f1e13: push   rbx
    0x20f1e14: sub    rsp,0x20
    0x20f1e18: mov    rbp,rsi
    0x20f1e1b: xorps  xmm0,xmm0
    0x20f1e1e: movaps XMMWORD PTR [rsp],xmm0
    0x20f1e22: mov    QWORD PTR [rsp+0x10],0x0
    0x20f1e2b: lea    rbx,[rip+0xd191a4]        # 2e0afd6 <typeinfo name for GameCore::AI::GameCollectionAnalysis+0x236>
    0x20f1e32: mov    rdi,rbx
    0x20f1e35: call   1efa060 <std::__1::char_traits<char>::length(char const*)@plt>
    0x20f1e3a: mov    r14,rsp
    0x20f1e3d: mov    rdi,r14
    0x20f1e40: mov    rsi,rbx
    0x20f1e43: mov    rdx,rax
    0x20f1e46: call   1faa3f0 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::__init(char const*, unsigned long)@plt>
    0x20f1e4b: mov    rdi,rbp
    0x20f1e4e: mov    rsi,r14
    0x20f1e51: call   1e46080 <std::MSVC2012::Detail::_Hash<std::MSVC2012::Detail::_Umap_traits<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::MSVC2012::Detail::_Uhash_compare<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::MSVC2012::hash<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > >, std::__1::equal_to<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > > >, std::__1::allocator<std::__1::pair<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > > >, false> >::find(std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const&) const@plt>
    0x20f1e56: mov    rbx,rax
    0x20f1e59: mov    rdi,rsp
    0x20f1e5c: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x20f1e61: mov    rdi,rbp
    0x20f1e64: call   1f8c740 <std::MSVC2012::Detail::_Hash<std::MSVC2012::Detail::_Umap_traits<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::MSVC2012::Detail::_Uhash_compare<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::MSVC2012::hash<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > >, std::__1::equal_to<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > > >, std::__1::allocator<std::__1::pair<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > > >, false> >::end() const@plt>
    0x20f1e69: cmp    rbx,rax
    0x20f1e6c: je     20f1eb4
    0x20f1e6e: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x20f1e73: mov    ebp,eax
    0x20f1e75: lea    rdx,[rip+0xd2291a]        # 2e14796 <std::__1::piecewise_construct+0x1>
    0x20f1e7c: mov    edi,0x10
    0x20f1e81: mov    ecx,0x6be
    0x20f1e86: mov    r8d,0x33
    0x20f1e8c: xor    r9d,r9d
    0x20f1e8f: mov    esi,ebp
    0x20f1e91: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x20f1e96: mov    r14,rax
    0x20f1e99: mov    rdi,r14
    0x20f1e9c: call   1ea9bf0 <GameCore::AI::UnitPromotionClassMatchesRequirement::PromotionClassData::PromotionClassData()@plt>
    0x20f1ea1: mov    rax,rbx
    0x20f1ea4: add    rbx,0x28
    0x20f1ea8: test   BYTE PTR [rax+0x28],0x1
    0x20f1eac: jne    20f1eb9
    0x20f1eae: add    rbx,0x1
    0x20f1eb2: jmp    20f1ebd
    0x20f1eb4: xor    r14d,r14d
    0x20f1eb7: jmp    20f1ecc
    0x20f1eb9: mov    rbx,QWORD PTR [rbx+0x10]
    0x20f1ebd: mov    rdi,r14
    0x20f1ec0: add    rdi,0x8
    0x20f1ec4: mov    rsi,rbx
    0x20f1ec7: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x20f1ecc: mov    rax,r14
    0x20f1ecf: add    rsp,0x20
    0x20f1ed3: pop    rbx
    0x20f1ed4: pop    r14
    0x20f1ed6: pop    rbp
    0x20f1ed7: ret
    0x20f1ed8: mov    rbx,rax
    0x20f1edb: lea    rdx,[rip+0xd228b4]        # 2e14796 <std::__1::piecewise_construct+0x1>
    0x20f1ee2: mov    ecx,0x6be
    0x20f1ee7: mov    r8d,0x33
    0x20f1eed: xor    r9d,r9d
    0x20f1ef0: mov    rdi,r14
    0x20f1ef3: mov    esi,ebp
    0x20f1ef5: call   1e29870 <operator delete(void*, int, char const*, int, int, int)@plt>
    0x20f1efa: mov    rdi,rbx
    0x20f1efd: call   1f76d40 <_Unwind_Resume@plt>
    0x20f1f02: mov    rbx,rax
    0x20f1f05: mov    rdi,rsp
    0x20f1f08: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x20f1f0d: mov    rdi,rbx
    0x20f1f10: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x20f1e10";
}
// XP2 pending 0x20f1f20
bool GameCore::AI::UnitPromotionClassMatchesRequirement::MeetsRequirement(GameCore::AI::GameModifierAnalysis & analysis, GameCore::AI::GameRequirementAnalysis::DataPtr data, GameCore::AI::AiMapChanges & changes) const {
    /* XP2 assembly
    0x20f1f20: push   r15
    0x20f1f22: push   r14
    0x20f1f24: push   rbx
    0x20f1f25: mov    r14,rdx
    0x20f1f28: mov    rbx,rsi
    0x20f1f2b: test   r14,r14
    0x20f1f2e: je     20f1f80
    0x20f1f30: mov    rax,QWORD PTR [rbx+0x90]
    0x20f1f37: test   rax,rax
    0x20f1f3a: je     20f1f80
    0x20f1f3c: call   1e12df0 <GameCore::Definitions::GetUnitDefinitions()@plt>
    0x20f1f41: mov    r15,rax
    0x20f1f44: mov    rdi,QWORD PTR [rbx+0x90]
    0x20f1f4b: call   1e0fc50 <GameCore::Unit::IInstance::GetType() const@plt>
    0x20f1f50: mov    rdi,r15
    0x20f1f53: mov    esi,eax
    0x20f1f55: call   1f905f0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::At(unsigned int) const@plt>
    0x20f1f5a: test   r14,r14
    0x20f1f5d: je     20f1f89
    0x20f1f5f: test   rax,rax
    0x20f1f62: je     20f1f89
    0x20f1f64: add    r14,0x8
    0x20f1f68: mov    rdi,rax
    0x20f1f6b: call   1f61e90 <GameCore::Definition::Unit::GetPromotionClass() const@plt>
    0x20f1f70: mov    rdi,r14
    0x20f1f73: mov    rsi,rax
    0x20f1f76: pop    rbx
    0x20f1f77: pop    r14
    0x20f1f79: pop    r15
    0x20f1f7b: jmp    1e00c30 <String::Base<(String::Encoding)0>::Equals(char const*) const@plt>
    0x20f1f80: mov    al,0x1
    0x20f1f82: cmp    QWORD PTR [rbx+0x70],0x0
    0x20f1f87: jne    20f1f8b
    0x20f1f89: xor    eax,eax
    0x20f1f8b: pop    rbx
    0x20f1f8c: pop    r14
    0x20f1f8e: pop    r15
    0x20f1f90: ret
    */
    throw "TODO: reconstruct 0x20f1f20";
}
// XP2 pending 0x20f1fa0
GameCore::AI::GameRequirementAnalysis::DataPtr GameCore::AI::UnitPromotionClassMatchesRequirement::clone(GameCore::AI::GameRequirementAnalysis::DataPtr data) const {
    /* XP2 assembly
    0x20f1fa0: push   rbp
    0x20f1fa1: push   r14
    0x20f1fa3: push   rbx
    0x20f1fa4: mov    rbx,rsi
    0x20f1fa7: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x20f1fac: mov    r14d,eax
    0x20f1faf: lea    rdx,[rip+0xd227e0]        # 2e14796 <std::__1::piecewise_construct+0x1>
    0x20f1fb6: mov    edi,0x10
    0x20f1fbb: mov    ecx,0x6db
    0x20f1fc0: mov    r8d,0x33
    0x20f1fc6: xor    r9d,r9d
    0x20f1fc9: mov    esi,r14d
    0x20f1fcc: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x20f1fd1: mov    rbp,rax
    0x20f1fd4: mov    rdi,rbp
    0x20f1fd7: call   1ea9bf0 <GameCore::AI::UnitPromotionClassMatchesRequirement::PromotionClassData::PromotionClassData()@plt>
    0x20f1fdc: add    rbx,0x8
    0x20f1fe0: mov    rdi,rbp
    0x20f1fe3: add    rdi,0x8
    0x20f1fe7: mov    rsi,rbx
    0x20f1fea: call   1ec8340 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x20f1fef: mov    rax,rbp
    0x20f1ff2: pop    rbx
    0x20f1ff3: pop    r14
    0x20f1ff5: pop    rbp
    0x20f1ff6: ret
    0x20f1ff7: mov    rbx,rax
    0x20f1ffa: lea    rdx,[rip+0xd22795]        # 2e14796 <std::__1::piecewise_construct+0x1>
    0x20f2001: mov    ecx,0x6db
    0x20f2006: mov    r8d,0x33
    0x20f200c: xor    r9d,r9d
    0x20f200f: mov    rdi,rbp
    0x20f2012: mov    esi,r14d
    0x20f2015: call   1e29870 <operator delete(void*, int, char const*, int, int, int)@plt>
    0x20f201a: mov    rdi,rbx
    0x20f201d: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x20f1fa0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::UnitPromotionClassMatchesRequirement::PromotionClassData
// XP2 pending 0x20f3760
GameCore::AI::UnitPromotionClassMatchesRequirement::PromotionClassData::PromotionClassData() {
    /* XP2 assembly
    0x20f3760: push   r14
    0x20f3762: push   rbx
    0x20f3763: push   rax
    0x20f3764: mov    rbx,rdi
    0x20f3767: call   1e48480 <GameCore::AI::GameRequirementAnalysis::AnalysisData::AnalysisData()@plt>
    0x20f376c: mov    rax,QWORD PTR [rip+0x1a26ead]        # 3b1a620 <vtable for GameCore::AI::UnitPromotionClassMatchesRequirement::PromotionClassData+0x104938>
    0x20f3773: add    rax,0x10
    0x20f3777: mov    QWORD PTR [rbx],rax
    0x20f377a: lea    rdi,[rbx+0x8]
    0x20f377e: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x20f3783: add    rsp,0x8
    0x20f3787: pop    rbx
    0x20f3788: pop    r14
    0x20f378a: ret
    0x20f378b: mov    r14,rax
    0x20f378e: mov    rdi,rbx
    0x20f3791: call   1e244e0 <GameCore::AI::GameRequirementAnalysis::AnalysisData::~AnalysisData()@plt>
    0x20f3796: mov    rdi,r14
    0x20f3799: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x20f3760";
}
// XP2 pending 0x20f3dc0
GameCore::AI::UnitPromotionClassMatchesRequirement::PromotionClassData::~PromotionClassData() {
    /* XP2 assembly
    0x20f3dc0: push   rbx
    0x20f3dc1: mov    rbx,rdi
    0x20f3dc4: mov    rax,QWORD PTR [rip+0x1a26855]        # 3b1a620 <vtable for GameCore::AI::UnitPromotionClassMatchesRequirement::PromotionClassData+0x104938>
    0x20f3dcb: add    rax,0x10
    0x20f3dcf: mov    QWORD PTR [rbx],rax
    0x20f3dd2: lea    rdi,[rbx+0x8]
    0x20f3dd6: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x20f3ddb: mov    rdi,rbx
    0x20f3dde: pop    rbx
    0x20f3ddf: jmp    1e244e0 <GameCore::AI::GameRequirementAnalysis::AnalysisData::~AnalysisData()@plt>
    */
    throw "TODO: reconstruct 0x20f3dc0";
}
// XP2 pending 0x20f3df0
GameCore::AI::UnitPromotionClassMatchesRequirement::PromotionClassData::~PromotionClassData() {
    /* XP2 assembly
    0x20f3df0: push   rbx
    0x20f3df1: mov    rbx,rdi
    0x20f3df4: call   1fb6220 <GameCore::AI::UnitPromotionClassMatchesRequirement::PromotionClassData::~PromotionClassData()@plt>
    0x20f3df9: mov    rdi,rbx
    0x20f3dfc: pop    rbx
    0x20f3dfd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x20f3df0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::UnitTagRequirement
// XP2 pending 0x20f2030
GameCore::AI::GameRequirementAnalysis::DataPtr GameCore::AI::UnitTagRequirement::InitializeData(const GameEffects::Arguments & arguments, const GameEffects::ArgumentList & newArguments) const {
    /* XP2 assembly
    0x20f2030: push   rbp
    0x20f2031: push   r14
    0x20f2033: push   rbx
    0x20f2034: sub    rsp,0x20
    0x20f2038: mov    rbp,rsi
    0x20f203b: xorps  xmm0,xmm0
    0x20f203e: movaps XMMWORD PTR [rsp],xmm0
    0x20f2042: mov    QWORD PTR [rsp+0x10],0x0
    0x20f204b: lea    rbx,[rip+0xe9713f]        # 2f89191 <GameCore::Stopwatch::Log(char const*, double)::ms_nestingOffset+0x171>
    0x20f2052: mov    rdi,rbx
    0x20f2055: call   1efa060 <std::__1::char_traits<char>::length(char const*)@plt>
    0x20f205a: mov    r14,rsp
    0x20f205d: mov    rdi,r14
    0x20f2060: mov    rsi,rbx
    0x20f2063: mov    rdx,rax
    0x20f2066: call   1faa3f0 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::__init(char const*, unsigned long)@plt>
    0x20f206b: mov    rdi,rbp
    0x20f206e: mov    rsi,r14
    0x20f2071: call   1e46080 <std::MSVC2012::Detail::_Hash<std::MSVC2012::Detail::_Umap_traits<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::MSVC2012::Detail::_Uhash_compare<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::MSVC2012::hash<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > >, std::__1::equal_to<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > > >, std::__1::allocator<std::__1::pair<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > > >, false> >::find(std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const&) const@plt>
    0x20f2076: mov    rbx,rax
    0x20f2079: mov    rdi,rsp
    0x20f207c: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x20f2081: mov    rdi,rbp
    0x20f2084: call   1f8c740 <std::MSVC2012::Detail::_Hash<std::MSVC2012::Detail::_Umap_traits<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::MSVC2012::Detail::_Uhash_compare<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::MSVC2012::hash<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > >, std::__1::equal_to<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > > >, std::__1::allocator<std::__1::pair<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > > >, false> >::end() const@plt>
    0x20f2089: cmp    rbx,rax
    0x20f208c: je     20f20d4
    0x20f208e: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x20f2093: mov    ebp,eax
    0x20f2095: lea    rdx,[rip+0xd226fa]        # 2e14796 <std::__1::piecewise_construct+0x1>
    0x20f209c: mov    edi,0x10
    0x20f20a1: mov    ecx,0x6e7
    0x20f20a6: mov    r8d,0x33
    0x20f20ac: xor    r9d,r9d
    0x20f20af: mov    esi,ebp
    0x20f20b1: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x20f20b6: mov    r14,rax
    0x20f20b9: mov    rdi,r14
    0x20f20bc: call   1e85b40 <GameCore::AI::UnitTagRequirement::UnitTagData::UnitTagData()@plt>
    0x20f20c1: mov    rax,rbx
    0x20f20c4: add    rbx,0x28
    0x20f20c8: test   BYTE PTR [rax+0x28],0x1
    0x20f20cc: jne    20f20d9
    0x20f20ce: add    rbx,0x1
    0x20f20d2: jmp    20f20dd
    0x20f20d4: xor    r14d,r14d
    0x20f20d7: jmp    20f20ec
    0x20f20d9: mov    rbx,QWORD PTR [rbx+0x10]
    0x20f20dd: mov    rdi,r14
    0x20f20e0: add    rdi,0x8
    0x20f20e4: mov    rsi,rbx
    0x20f20e7: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x20f20ec: mov    rax,r14
    0x20f20ef: add    rsp,0x20
    0x20f20f3: pop    rbx
    0x20f20f4: pop    r14
    0x20f20f6: pop    rbp
    0x20f20f7: ret
    0x20f20f8: mov    rbx,rax
    0x20f20fb: lea    rdx,[rip+0xd22694]        # 2e14796 <std::__1::piecewise_construct+0x1>
    0x20f2102: mov    ecx,0x6e7
    0x20f2107: mov    r8d,0x33
    0x20f210d: xor    r9d,r9d
    0x20f2110: mov    rdi,r14
    0x20f2113: mov    esi,ebp
    0x20f2115: call   1e29870 <operator delete(void*, int, char const*, int, int, int)@plt>
    0x20f211a: mov    rdi,rbx
    0x20f211d: call   1f76d40 <_Unwind_Resume@plt>
    0x20f2122: mov    rbx,rax
    0x20f2125: mov    rdi,rsp
    0x20f2128: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x20f212d: mov    rdi,rbx
    0x20f2130: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x20f2030";
}
// XP2 pending 0x20f2140
bool GameCore::AI::UnitTagRequirement::MeetsRequirement(GameCore::AI::GameModifierAnalysis & analysis, GameCore::AI::GameRequirementAnalysis::DataPtr data, GameCore::AI::AiMapChanges & changes) const {
    /* XP2 assembly
    0x20f2140: push   rbp
    0x20f2141: push   r15
    0x20f2143: push   r14
    0x20f2145: push   rbx
    0x20f2146: push   rax
    0x20f2147: mov    r14,rdx
    0x20f214a: mov    rbx,rsi
    0x20f214d: test   r14,r14
    0x20f2150: je     20f21b6
    0x20f2152: mov    rax,QWORD PTR [rbx+0x90]
    0x20f2159: test   rax,rax
    0x20f215c: je     20f21b6
    0x20f215e: call   1e12df0 <GameCore::Definitions::GetUnitDefinitions()@plt>
    0x20f2163: mov    r15,rax
    0x20f2166: mov    rdi,QWORD PTR [rbx+0x90]
    0x20f216d: call   1e0fc50 <GameCore::Unit::IInstance::GetType() const@plt>
    0x20f2172: mov    rdi,r15
    0x20f2175: mov    esi,eax
    0x20f2177: call   1f905f0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::At(unsigned int) const@plt>
    0x20f217c: test   rax,rax
    0x20f217f: je     20f21b6
    0x20f2181: add    r14,0x8
    0x20f2185: mov    rdi,rax
    0x20f2188: call   1ebfc00 <GameCore::Definition::Unit::GetTypeHash() const@plt>
    0x20f218d: mov    ebp,eax
    0x20f218f: call   1e4b5b0 <GameCore::Context::Globals::GetTags()@plt>
    0x20f2194: mov    rbx,rax
    0x20f2197: mov    rdi,r14
    0x20f219a: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x20f219f: mov    rdi,rbx
    0x20f21a2: mov    esi,ebp
    0x20f21a4: mov    rdx,rax
    0x20f21a7: add    rsp,0x8
    0x20f21ab: pop    rbx
    0x20f21ac: pop    r14
    0x20f21ae: pop    r15
    0x20f21b0: pop    rbp
    0x20f21b1: jmp    1f3be20 <GameCore::Tag::Repository::HasTag(unsigned int, char const*) const@plt>
    0x20f21b6: xor    eax,eax
    0x20f21b8: add    rsp,0x8
    0x20f21bc: pop    rbx
    0x20f21bd: pop    r14
    0x20f21bf: pop    r15
    0x20f21c1: pop    rbp
    0x20f21c2: ret
    */
    throw "TODO: reconstruct 0x20f2140";
}
// XP2 pending 0x20f21d0
GameCore::AI::GameRequirementAnalysis::DataPtr GameCore::AI::UnitTagRequirement::clone(GameCore::AI::GameRequirementAnalysis::DataPtr data) const {
    /* XP2 assembly
    0x20f21d0: push   rbp
    0x20f21d1: push   r14
    0x20f21d3: push   rbx
    0x20f21d4: mov    rbx,rsi
    0x20f21d7: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x20f21dc: mov    r14d,eax
    0x20f21df: lea    rdx,[rip+0xd225b0]        # 2e14796 <std::__1::piecewise_construct+0x1>
    0x20f21e6: mov    edi,0x10
    0x20f21eb: mov    ecx,0x6ff
    0x20f21f0: mov    r8d,0x33
    0x20f21f6: xor    r9d,r9d
    0x20f21f9: mov    esi,r14d
    0x20f21fc: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x20f2201: mov    rbp,rax
    0x20f2204: mov    rdi,rbp
    0x20f2207: call   1e85b40 <GameCore::AI::UnitTagRequirement::UnitTagData::UnitTagData()@plt>
    0x20f220c: add    rbx,0x8
    0x20f2210: mov    rdi,rbp
    0x20f2213: add    rdi,0x8
    0x20f2217: mov    rsi,rbx
    0x20f221a: call   1ec8340 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x20f221f: mov    rax,rbp
    0x20f2222: pop    rbx
    0x20f2223: pop    r14
    0x20f2225: pop    rbp
    0x20f2226: ret
    0x20f2227: mov    rbx,rax
    0x20f222a: lea    rdx,[rip+0xd22565]        # 2e14796 <std::__1::piecewise_construct+0x1>
    0x20f2231: mov    ecx,0x6ff
    0x20f2236: mov    r8d,0x33
    0x20f223c: xor    r9d,r9d
    0x20f223f: mov    rdi,rbp
    0x20f2242: mov    esi,r14d
    0x20f2245: call   1e29870 <operator delete(void*, int, char const*, int, int, int)@plt>
    0x20f224a: mov    rdi,rbx
    0x20f224d: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x20f21d0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::UnitTagRequirement::UnitTagData
// XP2 pending 0x20f37a0
GameCore::AI::UnitTagRequirement::UnitTagData::UnitTagData() {
    /* XP2 assembly
    0x20f37a0: push   r14
    0x20f37a2: push   rbx
    0x20f37a3: push   rax
    0x20f37a4: mov    rbx,rdi
    0x20f37a7: call   1e48480 <GameCore::AI::GameRequirementAnalysis::AnalysisData::AnalysisData()@plt>
    0x20f37ac: mov    rax,QWORD PTR [rip+0x1a2b515]        # 3b1ecc8 <vtable for GameCore::AI::UnitTagRequirement::UnitTagData+0x108fa0>
    0x20f37b3: add    rax,0x10
    0x20f37b7: mov    QWORD PTR [rbx],rax
    0x20f37ba: lea    rdi,[rbx+0x8]
    0x20f37be: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x20f37c3: add    rsp,0x8
    0x20f37c7: pop    rbx
    0x20f37c8: pop    r14
    0x20f37ca: ret
    0x20f37cb: mov    r14,rax
    0x20f37ce: mov    rdi,rbx
    0x20f37d1: call   1e244e0 <GameCore::AI::GameRequirementAnalysis::AnalysisData::~AnalysisData()@plt>
    0x20f37d6: mov    rdi,r14
    0x20f37d9: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x20f37a0";
}
// XP2 pending 0x20f3e10
GameCore::AI::UnitTagRequirement::UnitTagData::~UnitTagData() {
    /* XP2 assembly
    0x20f3e10: push   rbx
    0x20f3e11: mov    rbx,rdi
    0x20f3e14: mov    rax,QWORD PTR [rip+0x1a2aead]        # 3b1ecc8 <vtable for GameCore::AI::UnitTagRequirement::UnitTagData+0x108fa0>
    0x20f3e1b: add    rax,0x10
    0x20f3e1f: mov    QWORD PTR [rbx],rax
    0x20f3e22: lea    rdi,[rbx+0x8]
    0x20f3e26: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x20f3e2b: mov    rdi,rbx
    0x20f3e2e: pop    rbx
    0x20f3e2f: jmp    1e244e0 <GameCore::AI::GameRequirementAnalysis::AnalysisData::~AnalysisData()@plt>
    */
    throw "TODO: reconstruct 0x20f3e10";
}
// XP2 pending 0x20f3e40
GameCore::AI::UnitTagRequirement::UnitTagData::~UnitTagData() {
    /* XP2 assembly
    0x20f3e40: push   rbx
    0x20f3e41: mov    rbx,rdi
    0x20f3e44: call   1e6b820 <GameCore::AI::UnitTagRequirement::UnitTagData::~UnitTagData()@plt>
    0x20f3e49: mov    rdi,rbx
    0x20f3e4c: pop    rbx
    0x20f3e4d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x20f3e40";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::UnitTypeRequirement
// XP2 pending 0x20f2260
GameCore::AI::GameRequirementAnalysis::DataPtr GameCore::AI::UnitTypeRequirement::InitializeData(const GameEffects::Arguments & arguments, const GameEffects::ArgumentList & newArguments) const {
    /* XP2 assembly
    0x20f2260: push   rbp
    0x20f2261: push   r15
    0x20f2263: push   r14
    0x20f2265: push   r13
    0x20f2267: push   r12
    0x20f2269: push   rbx
    0x20f226a: sub    rsp,0x28
    0x20f226e: mov    rbx,rsi
    0x20f2271: xorps  xmm0,xmm0
    0x20f2274: movaps XMMWORD PTR [rsp],xmm0
    0x20f2278: mov    QWORD PTR [rsp+0x10],0x0
    0x20f2281: lea    rbp,[rip+0xe177f2]        # 2f09a7a <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x21a>
    0x20f2288: mov    rdi,rbp
    0x20f228b: call   1efa060 <std::__1::char_traits<char>::length(char const*)@plt>
    0x20f2290: mov    r14,rsp
    0x20f2293: mov    rdi,r14
    0x20f2296: mov    rsi,rbp
    0x20f2299: mov    rdx,rax
    0x20f229c: call   1faa3f0 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::__init(char const*, unsigned long)@plt>
    0x20f22a1: mov    rdi,rbx
    0x20f22a4: mov    rsi,r14
    0x20f22a7: call   1e46080 <std::MSVC2012::Detail::_Hash<std::MSVC2012::Detail::_Umap_traits<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::MSVC2012::Detail::_Uhash_compare<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::MSVC2012::hash<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > >, std::__1::equal_to<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > > >, std::__1::allocator<std::__1::pair<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > > >, false> >::find(std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const&) const@plt>
    0x20f22ac: mov    rbp,rax
    0x20f22af: mov    rdi,rsp
    0x20f22b2: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x20f22b7: mov    rdi,rbx
    0x20f22ba: call   1f8c740 <std::MSVC2012::Detail::_Hash<std::MSVC2012::Detail::_Umap_traits<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::MSVC2012::Detail::_Uhash_compare<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::MSVC2012::hash<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > >, std::__1::equal_to<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > > >, std::__1::allocator<std::__1::pair<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > > >, false> >::end() const@plt>
    0x20f22bf: cmp    rbp,rax
    0x20f22c2: je     20f236b
    0x20f22c8: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x20f22cd: lea    rdx,[rip+0xd224c2]        # 2e14796 <std::__1::piecewise_construct+0x1>
    0x20f22d4: mov    edi,0x10
    0x20f22d9: mov    ecx,0x70b
    0x20f22de: mov    r8d,0x33
    0x20f22e4: xor    r9d,r9d
    0x20f22e7: mov    esi,eax
    0x20f22e9: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x20f22ee: mov    r15,rax
    0x20f22f1: mov    rdi,r15
    0x20f22f4: call   1ee5480 <GameCore::AI::UnitTypeRequirement::UnitTypeData::UnitTypeData()@plt>
    0x20f22f9: call   1e12df0 <GameCore::Definitions::GetUnitDefinitions()@plt>
    0x20f22fe: mov    r12,rax
    0x20f2301: mov    rdi,r12
    0x20f2304: call   1f2fb40 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::begin() const@plt>
    0x20f2309: mov    rbx,rax
    0x20f230c: mov    rdi,r12
    0x20f230f: call   1fb51e0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::end() const@plt>
    0x20f2314: mov    r13,rax
    0x20f2317: mov    QWORD PTR [rsp+0x18],rbp
    0x20f231c: mov    QWORD PTR [rsp],rbp
    0x20f2320: cmp    rbx,r13
    0x20f2323: je     20f2350
    0x20f2325: mov    rbp,rsp
    0x20f2328: lea    r14,[rsp+0x20]
    0x20f232d: nop    DWORD PTR [rax]
    0x20f2330: mov    rax,QWORD PTR [rbx]
    0x20f2333: mov    QWORD PTR [rsp+0x20],rax
    0x20f2338: mov    rdi,rbp
    0x20f233b: mov    rsi,r14
    0x20f233e: call   20f30e0 <GameCore::AI::UnitTypeRequirement::InitializeData(std::MSVC2012::unordered_map<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::MSVC2012::hash<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > >, std::__1::equal_to<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > >, std::__1::allocator<std::__1::pair<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > > > > const&, std::__1::vector<GameEffects::ArgumentDefinition, GameEffects::Memory::Allocator<GameEffects::ArgumentDefinition> > const&) const::$_19::operator()(GameCore::Definition::Unit const* const&) const>
    0x20f2343: test   al,al
    0x20f2345: jne    20f2350
    0x20f2347: add    rbx,0x8
    0x20f234b: cmp    r13,rbx
    0x20f234e: jne    20f2330
    0x20f2350: mov    rdi,r12
    0x20f2353: call   1fb51e0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::end() const@plt>
    0x20f2358: cmp    rbx,rax
    0x20f235b: je     20f2370
    0x20f235d: mov    rdi,QWORD PTR [rbx]
    0x20f2360: call   1f94000 <GameCore::Definition::Unit::GetCollectionIndex() const@plt>
    0x20f2365: mov    DWORD PTR [r15+0x8],eax
    0x20f2369: jmp    20f23c4
    0x20f236b: xor    r15d,r15d
    0x20f236e: jmp    20f23c4
    0x20f2370: mov    DWORD PTR [r15+0x8],0xffffffff
    0x20f2378: call   1f2a370 <GameCore::Context::Globals::GetLogging()@plt>
    0x20f237d: mov    rcx,QWORD PTR [rax]
    0x20f2380: mov    esi,0xfb86ecbf
    0x20f2385: mov    rdi,rax
    0x20f2388: call   QWORD PTR [rcx+0x48]
    0x20f238b: mov    rcx,rax
    0x20f238e: test   rcx,rcx
    0x20f2391: je     20f23c4
    0x20f2393: mov    rax,QWORD PTR [rcx]
    0x20f2396: mov    rbp,QWORD PTR [rax+0x10]
    0x20f239a: mov    rax,QWORD PTR [rsp+0x18]
    0x20f239f: mov    rdx,rax
    0x20f23a2: add    rdx,0x28
    0x20f23a6: test   BYTE PTR [rax+0x28],0x1
    0x20f23aa: jne    20f23b2
    0x20f23ac: add    rdx,0x1
    0x20f23b0: jmp    20f23b6
    0x20f23b2: mov    rdx,QWORD PTR [rdx+0x10]
    0x20f23b6: lea    rsi,[rip+0xd224d7]        # 2e14894 <std::__1::piecewise_construct+0xff>
    0x20f23bd: xor    eax,eax
    0x20f23bf: mov    rdi,rcx
    0x20f23c2: call   rbp
    0x20f23c4: mov    rax,r15
    0x20f23c7: add    rsp,0x28
    0x20f23cb: pop    rbx
    0x20f23cc: pop    r12
    0x20f23ce: pop    r13
    0x20f23d0: pop    r14
    0x20f23d2: pop    r15
    0x20f23d4: pop    rbp
    0x20f23d5: ret
    0x20f23d6: mov    rbx,rax
    0x20f23d9: mov    rdi,rsp
    0x20f23dc: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x20f23e1: mov    rdi,rbx
    0x20f23e4: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x20f2260";
}
// XP2 pending 0x20f23f0
bool GameCore::AI::UnitTypeRequirement::MeetsRequirement(GameCore::AI::GameModifierAnalysis & analysis, GameCore::AI::GameRequirementAnalysis::DataPtr data, GameCore::AI::AiMapChanges & changes) const {
    /* XP2 assembly
    0x20f23f0: push   rbx
    0x20f23f1: mov    rbx,rdx
    0x20f23f4: xor    eax,eax
    0x20f23f6: test   rbx,rbx
    0x20f23f9: je     20f2412
    0x20f23fb: mov    rdi,QWORD PTR [rsi+0x90]
    0x20f2402: test   rdi,rdi
    0x20f2405: je     20f2412
    0x20f2407: call   1e0fc50 <GameCore::Unit::IInstance::GetType() const@plt>
    0x20f240c: cmp    eax,DWORD PTR [rbx+0x8]
    0x20f240f: sete   al
    0x20f2412: pop    rbx
    0x20f2413: ret
    */
    throw "TODO: reconstruct 0x20f23f0";
}
// XP2 pending 0x20f2420
GameCore::AI::GameRequirementAnalysis::DataPtr GameCore::AI::UnitTypeRequirement::clone(GameCore::AI::GameRequirementAnalysis::DataPtr data) const {
    /* XP2 assembly
    0x20f2420: push   r14
    0x20f2422: push   rbx
    0x20f2423: push   rax
    0x20f2424: mov    r14,rsi
    0x20f2427: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x20f242c: lea    rdx,[rip+0xd22363]        # 2e14796 <std::__1::piecewise_construct+0x1>
    0x20f2433: mov    edi,0x10
    0x20f2438: mov    ecx,0x72e
    0x20f243d: mov    r8d,0x33
    0x20f2443: xor    r9d,r9d
    0x20f2446: mov    esi,eax
    0x20f2448: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x20f244d: mov    rbx,rax
    0x20f2450: mov    rdi,rbx
    0x20f2453: call   1ee5480 <GameCore::AI::UnitTypeRequirement::UnitTypeData::UnitTypeData()@plt>
    0x20f2458: mov    eax,DWORD PTR [r14+0x8]
    0x20f245c: mov    DWORD PTR [rbx+0x8],eax
    0x20f245f: mov    rax,rbx
    0x20f2462: add    rsp,0x8
    0x20f2466: pop    rbx
    0x20f2467: pop    r14
    0x20f2469: ret
    */
    throw "TODO: reconstruct 0x20f2420";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::UnitTypeRequirement::UnitTypeData
// XP2 pending 0x20f37e0
GameCore::AI::UnitTypeRequirement::UnitTypeData::UnitTypeData() {
    /* XP2 assembly
    0x20f37e0: push   rbx
    0x20f37e1: mov    rbx,rdi
    0x20f37e4: call   1e48480 <GameCore::AI::GameRequirementAnalysis::AnalysisData::AnalysisData()@plt>
    0x20f37e9: mov    rax,QWORD PTR [rip+0x1a1caa8]        # 3b10298 <vtable for GameCore::AI::UnitTypeRequirement::UnitTypeData+0xfa530>
    0x20f37f0: add    rax,0x10
    0x20f37f4: mov    QWORD PTR [rbx],rax
    0x20f37f7: pop    rbx
    0x20f37f8: ret
    */
    throw "TODO: reconstruct 0x20f37e0";
}
// XP2 pending 0x20f3e60
GameCore::AI::UnitTypeRequirement::UnitTypeData::~UnitTypeData() {
    /* XP2 assembly
    0x20f3e60: push   rbx
    0x20f3e61: mov    rbx,rdi
    0x20f3e64: call   1e244e0 <GameCore::AI::GameRequirementAnalysis::AnalysisData::~AnalysisData()@plt>
    0x20f3e69: mov    rdi,rbx
    0x20f3e6c: pop    rbx
    0x20f3e6d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x20f3e60";
}
#endif // XP2 scaffold
