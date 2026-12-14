#include "xp2/GameCore/AI/PlotResourceTagRequirement.hpp"

namespace xp2::GameCore::AI {

// XP2 pending 0x20f16b0
xp2::Type<"GameCore::AI::GameRequirementAnalysis::DataPtr"> PlotResourceTagRequirement::InitializeData(const GameEffects::Arguments & arguments, const GameEffects::ArgumentList & newArguments) const {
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
    xp2::unimplemented(0x20f16b0);
}

// XP2 pending 0x20f17c0
bool PlotResourceTagRequirement::MeetsRequirement(GameCore::AI::GameModifierAnalysis & analysis, xp2::Type<"GameCore::AI::GameRequirementAnalysis::DataPtr"> data, GameCore::AI::AiMapChanges & changes) const {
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
    xp2::unimplemented(0x20f17c0);
}

// XP2 pending 0x20f1850
xp2::Type<"GameCore::AI::GameRequirementAnalysis::DataPtr"> PlotResourceTagRequirement::clone(xp2::Type<"GameCore::AI::GameRequirementAnalysis::DataPtr"> data) const {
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
    xp2::unimplemented(0x20f1850);
}

// XP2 pending 0x20f3650
PlotResourceTagRequirement::ResourceTagData::ResourceTagData() {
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
    xp2::unimplemented(0x20f3650);
}

// XP2 pending 0x20f3d10
// XP2 pending 0x20f3d40
PlotResourceTagRequirement::ResourceTagData::~ResourceTagData() {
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
    /* XP2 assembly
    0x20f3d40: push   rbx
    0x20f3d41: mov    rbx,rdi
    0x20f3d44: call   1f82ca0 <GameCore::AI::PlotResourceTagRequirement::ResourceTagData::~ResourceTagData()@plt>
    0x20f3d49: mov    rdi,rbx
    0x20f3d4c: pop    rbx
    0x20f3d4d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x20f3d10);
}

} // namespace xp2::GameCore::AI
