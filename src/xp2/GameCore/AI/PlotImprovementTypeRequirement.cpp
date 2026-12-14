#include "xp2/GameCore/AI/PlotImprovementTypeRequirement.hpp"

namespace xp2::GameCore::AI {

// XP2 pending 0x20f0da0
xp2::Type<"GameCore::AI::GameRequirementAnalysis::DataPtr"> PlotImprovementTypeRequirement::InitializeData(const GameEffects::Arguments & arguments, const GameEffects::ArgumentList & newArguments) const {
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
    xp2::unimplemented(0x20f0da0);
}

// XP2 pending 0x20f0ee0
bool PlotImprovementTypeRequirement::MeetsRequirement(GameCore::AI::GameModifierAnalysis & analysis, xp2::Type<"GameCore::AI::GameRequirementAnalysis::DataPtr"> data, GameCore::AI::AiMapChanges & changes) const {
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
    xp2::unimplemented(0x20f0ee0);
}

// XP2 pending 0x20f0f30
xp2::Type<"GameCore::AI::GameRequirementAnalysis::DataPtr"> PlotImprovementTypeRequirement::clone(xp2::Type<"GameCore::AI::GameRequirementAnalysis::DataPtr"> data) const {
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
    xp2::unimplemented(0x20f0f30);
}

// XP2 pending 0x20f3580
PlotImprovementTypeRequirement::ImprovementTypeData::ImprovementTypeData() {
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
    xp2::unimplemented(0x20f3580);
}

// XP2 pending 0x20f3c30
PlotImprovementTypeRequirement::ImprovementTypeData::~ImprovementTypeData() {
    /* XP2 assembly
    0x20f3c30: push   rbx
    0x20f3c31: mov    rbx,rdi
    0x20f3c34: call   1e244e0 <GameCore::AI::GameRequirementAnalysis::AnalysisData::~AnalysisData()@plt>
    0x20f3c39: mov    rdi,rbx
    0x20f3c3c: pop    rbx
    0x20f3c3d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x20f3c30);
}

} // namespace xp2::GameCore::AI
