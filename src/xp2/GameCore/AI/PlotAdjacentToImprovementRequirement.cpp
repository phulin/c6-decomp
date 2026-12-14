#include "xp2/GameCore/AI/PlotAdjacentToImprovementRequirement.hpp"

namespace xp2::GameCore::AI {

// XP2 pending 0x20ede00
xp2::Type<"GameCore::AI::GameRequirementAnalysis::DataPtr"> PlotAdjacentToImprovementRequirement::InitializeData(const GameEffects::Arguments & arguments, const GameEffects::ArgumentList & newArguments) const {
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
    xp2::unimplemented(0x20ede00);
}

// XP2 pending 0x20edf40
bool PlotAdjacentToImprovementRequirement::MeetsRequirement(GameCore::AI::GameModifierAnalysis & analysis, xp2::Type<"GameCore::AI::GameRequirementAnalysis::DataPtr"> data, GameCore::AI::AiMapChanges & changes) const {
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
    xp2::unimplemented(0x20edf40);
}

// XP2 pending 0x20ee060
xp2::Type<"GameCore::AI::GameRequirementAnalysis::DataPtr"> PlotAdjacentToImprovementRequirement::clone(xp2::Type<"GameCore::AI::GameRequirementAnalysis::DataPtr"> data) const {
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
    xp2::unimplemented(0x20ee060);
}

// XP2 pending 0x20f31d0
PlotAdjacentToImprovementRequirement::AdjacentImprovementData::AdjacentImprovementData() {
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
    xp2::unimplemented(0x20f31d0);
}

// XP2 pending 0x20f3920
PlotAdjacentToImprovementRequirement::AdjacentImprovementData::~AdjacentImprovementData() {
    /* XP2 assembly
    0x20f3920: push   rbx
    0x20f3921: mov    rbx,rdi
    0x20f3924: call   1e244e0 <GameCore::AI::GameRequirementAnalysis::AnalysisData::~AnalysisData()@plt>
    0x20f3929: mov    rdi,rbx
    0x20f392c: pop    rbx
    0x20f392d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x20f3920);
}

} // namespace xp2::GameCore::AI
