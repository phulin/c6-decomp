#include "xp2/GameCore/AI/PlotFeatureRequirement.hpp"

namespace xp2::GameCore::AI {

// XP2 pending 0x20f0550
xp2::Type<"GameCore::AI::GameRequirementAnalysis::DataPtr"> PlotFeatureRequirement::InitializeData(const GameEffects::Arguments & arguments, const GameEffects::ArgumentList & newArguments) const {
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
    xp2::unimplemented(0x20f0550);
}

// XP2 pending 0x20f0690
bool PlotFeatureRequirement::MeetsRequirement(GameCore::AI::GameModifierAnalysis & analysis, xp2::Type<"GameCore::AI::GameRequirementAnalysis::DataPtr"> data, GameCore::AI::AiMapChanges & changes) const {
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
    xp2::unimplemented(0x20f0690);
}

// XP2 pending 0x20f06d0
xp2::Type<"GameCore::AI::GameRequirementAnalysis::DataPtr"> PlotFeatureRequirement::clone(xp2::Type<"GameCore::AI::GameRequirementAnalysis::DataPtr"> data) const {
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
    xp2::unimplemented(0x20f06d0);
}

// XP2 pending 0x20f34d0
PlotFeatureRequirement::FeatureData::FeatureData() {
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
    xp2::unimplemented(0x20f34d0);
}

// XP2 pending 0x20f3ba0
PlotFeatureRequirement::FeatureData::~FeatureData() {
    /* XP2 assembly
    0x20f3ba0: push   rbx
    0x20f3ba1: mov    rbx,rdi
    0x20f3ba4: call   1e244e0 <GameCore::AI::GameRequirementAnalysis::AnalysisData::~AnalysisData()@plt>
    0x20f3ba9: mov    rdi,rbx
    0x20f3bac: pop    rbx
    0x20f3bad: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x20f3ba0);
}

} // namespace xp2::GameCore::AI
