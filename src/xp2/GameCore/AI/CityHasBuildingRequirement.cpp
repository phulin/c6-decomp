#include "xp2/GameCore/AI/CityHasBuildingRequirement.hpp"

namespace xp2::GameCore::AI {

// XP2 pending 0x20ee650
xp2::Type<"GameCore::AI::GameRequirementAnalysis::DataPtr"> CityHasBuildingRequirement::InitializeData(const GameEffects::Arguments & arguments, const GameEffects::ArgumentList & newArguments) const {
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
    xp2::unimplemented(0x20ee650);
}

// XP2 pending 0x20ee750
bool CityHasBuildingRequirement::MeetsRequirement(GameCore::AI::GameModifierAnalysis & analysis, xp2::Type<"GameCore::AI::GameRequirementAnalysis::DataPtr"> data, GameCore::AI::AiMapChanges & changes) const {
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
    xp2::unimplemented(0x20ee750);
}

// XP2 pending 0x20ee7d0
xp2::Type<"GameCore::AI::GameRequirementAnalysis::DataPtr"> CityHasBuildingRequirement::clone(xp2::Type<"GameCore::AI::GameRequirementAnalysis::DataPtr"> data) const {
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
    xp2::unimplemented(0x20ee7d0);
}

// XP2 pending 0x20f3240
CityHasBuildingRequirement::BuildingTypeData::BuildingTypeData() {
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
    xp2::unimplemented(0x20f3240);
}

// XP2 pending 0x20f3990
CityHasBuildingRequirement::BuildingTypeData::~BuildingTypeData() {
    /* XP2 assembly
    0x20f3990: push   rbx
    0x20f3991: mov    rbx,rdi
    0x20f3994: call   1e244e0 <GameCore::AI::GameRequirementAnalysis::AnalysisData::~AnalysisData()@plt>
    0x20f3999: mov    rdi,rbx
    0x20f399c: pop    rbx
    0x20f399d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x20f3990);
}

} // namespace xp2::GameCore::AI
