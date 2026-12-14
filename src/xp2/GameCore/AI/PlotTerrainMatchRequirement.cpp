#include "xp2/GameCore/AI/PlotTerrainMatchRequirement.hpp"

namespace xp2::GameCore::AI {

// XP2 pending 0x20f1b80
xp2::Type<"GameCore::AI::GameRequirementAnalysis::DataPtr"> PlotTerrainMatchRequirement::InitializeData(const GameEffects::Arguments & arguments, const GameEffects::ArgumentList & newArguments) const {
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
    xp2::unimplemented(0x20f1b80);
}

// XP2 pending 0x20f1c90
bool PlotTerrainMatchRequirement::MeetsRequirement(GameCore::AI::GameModifierAnalysis & analysis, xp2::Type<"GameCore::AI::GameRequirementAnalysis::DataPtr"> data, GameCore::AI::AiMapChanges & changes) const {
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
    xp2::unimplemented(0x20f1c90);
}

// XP2 pending 0x20f1cc0
xp2::Type<"GameCore::AI::GameRequirementAnalysis::DataPtr"> PlotTerrainMatchRequirement::clone(xp2::Type<"GameCore::AI::GameRequirementAnalysis::DataPtr"> data) const {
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
    xp2::unimplemented(0x20f1cc0);
}

// XP2 pending 0x20f36b0
PlotTerrainMatchRequirement::TerrainTypeData::TerrainTypeData() {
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
    xp2::unimplemented(0x20f36b0);
}

// XP2 pending 0x20f3d80
PlotTerrainMatchRequirement::TerrainTypeData::~TerrainTypeData() {
    /* XP2 assembly
    0x20f3d80: push   rbx
    0x20f3d81: mov    rbx,rdi
    0x20f3d84: call   1e244e0 <GameCore::AI::GameRequirementAnalysis::AnalysisData::~AnalysisData()@plt>
    0x20f3d89: mov    rdi,rbx
    0x20f3d8c: pop    rbx
    0x20f3d8d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x20f3d80);
}

} // namespace xp2::GameCore::AI
