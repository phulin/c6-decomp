#include "xp2/GameCore/AI/PlotAdjacentToFeatureRequirement.hpp"

namespace xp2::GameCore::AI {

// XP2 pending 0x20edba0
xp2::Type<"GameCore::AI::GameRequirementAnalysis::DataPtr"> PlotAdjacentToFeatureRequirement::InitializeData(const GameEffects::Arguments & arguments, const GameEffects::ArgumentList & newArguments) const {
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
    xp2::unimplemented(0x20edba0);
}

// XP2 pending 0x20edce0
bool PlotAdjacentToFeatureRequirement::MeetsRequirement(GameCore::AI::GameModifierAnalysis & analysis, xp2::Type<"GameCore::AI::GameRequirementAnalysis::DataPtr"> data, GameCore::AI::AiMapChanges & changes) const {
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
    xp2::unimplemented(0x20edce0);
}

// XP2 pending 0x20eddb0
xp2::Type<"GameCore::AI::GameRequirementAnalysis::DataPtr"> PlotAdjacentToFeatureRequirement::clone(xp2::Type<"GameCore::AI::GameRequirementAnalysis::DataPtr"> data) const {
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
    xp2::unimplemented(0x20eddb0);
}

// XP2 pending 0x20f3190
PlotAdjacentToFeatureRequirement::AdjacentFeatureData::AdjacentFeatureData() {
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
    xp2::unimplemented(0x20f3190);
}

// XP2 pending 0x20f3900
PlotAdjacentToFeatureRequirement::AdjacentFeatureData::~AdjacentFeatureData() {
    /* XP2 assembly
    0x20f3900: push   rbx
    0x20f3901: mov    rbx,rdi
    0x20f3904: call   1e244e0 <GameCore::AI::GameRequirementAnalysis::AnalysisData::~AnalysisData()@plt>
    0x20f3909: mov    rdi,rbx
    0x20f390c: pop    rbx
    0x20f390d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x20f3900);
}

} // namespace xp2::GameCore::AI
