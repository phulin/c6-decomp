#include "xp2/GameCore/AI/PlotResourceTypeRequirement.hpp"

namespace xp2::GameCore::AI {

// XP2 pending 0x20f18e0
xp2::Type<"GameCore::AI::GameRequirementAnalysis::DataPtr"> PlotResourceTypeRequirement::InitializeData(const GameEffects::Arguments & arguments, const GameEffects::ArgumentList & newArguments) const {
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
    xp2::unimplemented(0x20f18e0);
}

// XP2 pending 0x20f1a70
bool PlotResourceTypeRequirement::MeetsRequirement(GameCore::AI::GameModifierAnalysis & analysis, xp2::Type<"GameCore::AI::GameRequirementAnalysis::DataPtr"> data, GameCore::AI::AiMapChanges & changes) const {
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
    xp2::unimplemented(0x20f1a70);
}

// XP2 pending 0x20f1ac0
xp2::Type<"GameCore::AI::GameRequirementAnalysis::DataPtr"> PlotResourceTypeRequirement::clone(xp2::Type<"GameCore::AI::GameRequirementAnalysis::DataPtr"> data) const {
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
    xp2::unimplemented(0x20f1ac0);
}

// XP2 pending 0x20f3690
PlotResourceTypeRequirement::ResourceTypeData::ResourceTypeData() {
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
    xp2::unimplemented(0x20f3690);
}

// XP2 pending 0x20f3d60
PlotResourceTypeRequirement::ResourceTypeData::~ResourceTypeData() {
    /* XP2 assembly
    0x20f3d60: push   rbx
    0x20f3d61: mov    rbx,rdi
    0x20f3d64: call   1e244e0 <GameCore::AI::GameRequirementAnalysis::AnalysisData::~AnalysisData()@plt>
    0x20f3d69: mov    rdi,rbx
    0x20f3d6c: pop    rbx
    0x20f3d6d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x20f3d60);
}

} // namespace xp2::GameCore::AI
