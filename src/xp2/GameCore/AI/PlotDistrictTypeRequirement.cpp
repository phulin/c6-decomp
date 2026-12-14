#include "xp2/GameCore/AI/PlotDistrictTypeRequirement.hpp"

namespace xp2::GameCore::AI {

// XP2 pending 0x20f0350
xp2::Type<"GameCore::AI::GameRequirementAnalysis::DataPtr"> PlotDistrictTypeRequirement::InitializeData(const GameEffects::Arguments & arguments, const GameEffects::ArgumentList & newArguments) const {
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
    xp2::unimplemented(0x20f0350);
}

// XP2 pending 0x20f04a0
bool PlotDistrictTypeRequirement::MeetsRequirement(GameCore::AI::GameModifierAnalysis & analysis, xp2::Type<"GameCore::AI::GameRequirementAnalysis::DataPtr"> data, GameCore::AI::AiMapChanges & changes) const {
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
    xp2::unimplemented(0x20f04a0);
}

// XP2 pending 0x20f0500
xp2::Type<"GameCore::AI::GameRequirementAnalysis::DataPtr"> PlotDistrictTypeRequirement::clone(xp2::Type<"GameCore::AI::GameRequirementAnalysis::DataPtr"> data) const {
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
    xp2::unimplemented(0x20f0500);
}

// XP2 pending 0x20f34b0
PlotDistrictTypeRequirement::DistrictTypeData::DistrictTypeData() {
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
    xp2::unimplemented(0x20f34b0);
}

// XP2 pending 0x20f3b80
PlotDistrictTypeRequirement::DistrictTypeData::~DistrictTypeData() {
    /* XP2 assembly
    0x20f3b80: push   rbx
    0x20f3b81: mov    rbx,rdi
    0x20f3b84: call   1e244e0 <GameCore::AI::GameRequirementAnalysis::AnalysisData::~AnalysisData()@plt>
    0x20f3b89: mov    rdi,rbx
    0x20f3b8c: pop    rbx
    0x20f3b8d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x20f3b80);
}

} // namespace xp2::GameCore::AI
