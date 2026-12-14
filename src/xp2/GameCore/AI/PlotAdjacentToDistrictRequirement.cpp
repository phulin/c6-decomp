#include "xp2/GameCore/AI/PlotAdjacentToDistrictRequirement.hpp"

namespace xp2::GameCore::AI {

// XP2 pending 0x20ed790
xp2::Type<"GameCore::AI::GameRequirementAnalysis::DataPtr"> PlotAdjacentToDistrictRequirement::InitializeData(const GameEffects::Arguments & arguments, const GameEffects::ArgumentList & newArguments) const {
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
    xp2::unimplemented(0x20ed790);
}

// XP2 pending 0x20ed8e0
bool PlotAdjacentToDistrictRequirement::MeetsRequirement(GameCore::AI::GameModifierAnalysis & analysis, xp2::Type<"GameCore::AI::GameRequirementAnalysis::DataPtr"> data, GameCore::AI::AiMapChanges & changes) const {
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
    xp2::unimplemented(0x20ed8e0);
}

// XP2 pending 0x20ed9d0
xp2::Type<"GameCore::AI::GameRequirementAnalysis::DataPtr"> PlotAdjacentToDistrictRequirement::clone(xp2::Type<"GameCore::AI::GameRequirementAnalysis::DataPtr"> data) const {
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
    xp2::unimplemented(0x20ed9d0);
}

// XP2 pending 0x20f3170
PlotAdjacentToDistrictRequirement::AdjacentDistrictData::AdjacentDistrictData() {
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
    xp2::unimplemented(0x20f3170);
}

// XP2 pending 0x20f38c0
PlotAdjacentToDistrictRequirement::AdjacentDistrictData::~AdjacentDistrictData() {
    /* XP2 assembly
    0x20f38c0: push   rbx
    0x20f38c1: mov    rbx,rdi
    0x20f38c4: call   1e244e0 <GameCore::AI::GameRequirementAnalysis::AnalysisData::~AnalysisData()@plt>
    0x20f38c9: mov    rdi,rbx
    0x20f38cc: pop    rbx
    0x20f38cd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x20f38c0);
}

} // namespace xp2::GameCore::AI
