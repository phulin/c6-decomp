#include "xp2/GameCore/AI/UnitTagRequirement.hpp"

namespace xp2::GameCore::AI {

// XP2 pending 0x20f2030
xp2::Type<"GameCore::AI::GameRequirementAnalysis::DataPtr"> UnitTagRequirement::InitializeData(const GameEffects::Arguments & arguments, const GameEffects::ArgumentList & newArguments) const {
    /* XP2 assembly
    0x20f2030: push   rbp
    0x20f2031: push   r14
    0x20f2033: push   rbx
    0x20f2034: sub    rsp,0x20
    0x20f2038: mov    rbp,rsi
    0x20f203b: xorps  xmm0,xmm0
    0x20f203e: movaps XMMWORD PTR [rsp],xmm0
    0x20f2042: mov    QWORD PTR [rsp+0x10],0x0
    0x20f204b: lea    rbx,[rip+0xe9713f]        # 2f89191 <GameCore::Stopwatch::Log(char const*, double)::ms_nestingOffset+0x171>
    0x20f2052: mov    rdi,rbx
    0x20f2055: call   1efa060 <std::__1::char_traits<char>::length(char const*)@plt>
    0x20f205a: mov    r14,rsp
    0x20f205d: mov    rdi,r14
    0x20f2060: mov    rsi,rbx
    0x20f2063: mov    rdx,rax
    0x20f2066: call   1faa3f0 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::__init(char const*, unsigned long)@plt>
    0x20f206b: mov    rdi,rbp
    0x20f206e: mov    rsi,r14
    0x20f2071: call   1e46080 <std::MSVC2012::Detail::_Hash<std::MSVC2012::Detail::_Umap_traits<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::MSVC2012::Detail::_Uhash_compare<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::MSVC2012::hash<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > >, std::__1::equal_to<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > > >, std::__1::allocator<std::__1::pair<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > > >, false> >::find(std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const&) const@plt>
    0x20f2076: mov    rbx,rax
    0x20f2079: mov    rdi,rsp
    0x20f207c: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x20f2081: mov    rdi,rbp
    0x20f2084: call   1f8c740 <std::MSVC2012::Detail::_Hash<std::MSVC2012::Detail::_Umap_traits<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::MSVC2012::Detail::_Uhash_compare<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::MSVC2012::hash<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > >, std::__1::equal_to<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > > >, std::__1::allocator<std::__1::pair<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > > >, false> >::end() const@plt>
    0x20f2089: cmp    rbx,rax
    0x20f208c: je     20f20d4
    0x20f208e: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x20f2093: mov    ebp,eax
    0x20f2095: lea    rdx,[rip+0xd226fa]        # 2e14796 <std::__1::piecewise_construct+0x1>
    0x20f209c: mov    edi,0x10
    0x20f20a1: mov    ecx,0x6e7
    0x20f20a6: mov    r8d,0x33
    0x20f20ac: xor    r9d,r9d
    0x20f20af: mov    esi,ebp
    0x20f20b1: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x20f20b6: mov    r14,rax
    0x20f20b9: mov    rdi,r14
    0x20f20bc: call   1e85b40 <GameCore::AI::UnitTagRequirement::UnitTagData::UnitTagData()@plt>
    0x20f20c1: mov    rax,rbx
    0x20f20c4: add    rbx,0x28
    0x20f20c8: test   BYTE PTR [rax+0x28],0x1
    0x20f20cc: jne    20f20d9
    0x20f20ce: add    rbx,0x1
    0x20f20d2: jmp    20f20dd
    0x20f20d4: xor    r14d,r14d
    0x20f20d7: jmp    20f20ec
    0x20f20d9: mov    rbx,QWORD PTR [rbx+0x10]
    0x20f20dd: mov    rdi,r14
    0x20f20e0: add    rdi,0x8
    0x20f20e4: mov    rsi,rbx
    0x20f20e7: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x20f20ec: mov    rax,r14
    0x20f20ef: add    rsp,0x20
    0x20f20f3: pop    rbx
    0x20f20f4: pop    r14
    0x20f20f6: pop    rbp
    0x20f20f7: ret
    0x20f20f8: mov    rbx,rax
    0x20f20fb: lea    rdx,[rip+0xd22694]        # 2e14796 <std::__1::piecewise_construct+0x1>
    0x20f2102: mov    ecx,0x6e7
    0x20f2107: mov    r8d,0x33
    0x20f210d: xor    r9d,r9d
    0x20f2110: mov    rdi,r14
    0x20f2113: mov    esi,ebp
    0x20f2115: call   1e29870 <operator delete(void*, int, char const*, int, int, int)@plt>
    0x20f211a: mov    rdi,rbx
    0x20f211d: call   1f76d40 <_Unwind_Resume@plt>
    0x20f2122: mov    rbx,rax
    0x20f2125: mov    rdi,rsp
    0x20f2128: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x20f212d: mov    rdi,rbx
    0x20f2130: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x20f2030);
}

// XP2 pending 0x20f2140
bool UnitTagRequirement::MeetsRequirement(GameCore::AI::GameModifierAnalysis & analysis, xp2::Type<"GameCore::AI::GameRequirementAnalysis::DataPtr"> data, GameCore::AI::AiMapChanges & changes) const {
    /* XP2 assembly
    0x20f2140: push   rbp
    0x20f2141: push   r15
    0x20f2143: push   r14
    0x20f2145: push   rbx
    0x20f2146: push   rax
    0x20f2147: mov    r14,rdx
    0x20f214a: mov    rbx,rsi
    0x20f214d: test   r14,r14
    0x20f2150: je     20f21b6
    0x20f2152: mov    rax,QWORD PTR [rbx+0x90]
    0x20f2159: test   rax,rax
    0x20f215c: je     20f21b6
    0x20f215e: call   1e12df0 <GameCore::Definitions::GetUnitDefinitions()@plt>
    0x20f2163: mov    r15,rax
    0x20f2166: mov    rdi,QWORD PTR [rbx+0x90]
    0x20f216d: call   1e0fc50 <GameCore::Unit::IInstance::GetType() const@plt>
    0x20f2172: mov    rdi,r15
    0x20f2175: mov    esi,eax
    0x20f2177: call   1f905f0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::At(unsigned int) const@plt>
    0x20f217c: test   rax,rax
    0x20f217f: je     20f21b6
    0x20f2181: add    r14,0x8
    0x20f2185: mov    rdi,rax
    0x20f2188: call   1ebfc00 <GameCore::Definition::Unit::GetTypeHash() const@plt>
    0x20f218d: mov    ebp,eax
    0x20f218f: call   1e4b5b0 <GameCore::Context::Globals::GetTags()@plt>
    0x20f2194: mov    rbx,rax
    0x20f2197: mov    rdi,r14
    0x20f219a: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x20f219f: mov    rdi,rbx
    0x20f21a2: mov    esi,ebp
    0x20f21a4: mov    rdx,rax
    0x20f21a7: add    rsp,0x8
    0x20f21ab: pop    rbx
    0x20f21ac: pop    r14
    0x20f21ae: pop    r15
    0x20f21b0: pop    rbp
    0x20f21b1: jmp    1f3be20 <GameCore::Tag::Repository::HasTag(unsigned int, char const*) const@plt>
    0x20f21b6: xor    eax,eax
    0x20f21b8: add    rsp,0x8
    0x20f21bc: pop    rbx
    0x20f21bd: pop    r14
    0x20f21bf: pop    r15
    0x20f21c1: pop    rbp
    0x20f21c2: ret
    */
    xp2::unimplemented(0x20f2140);
}

// XP2 pending 0x20f21d0
xp2::Type<"GameCore::AI::GameRequirementAnalysis::DataPtr"> UnitTagRequirement::clone(xp2::Type<"GameCore::AI::GameRequirementAnalysis::DataPtr"> data) const {
    /* XP2 assembly
    0x20f21d0: push   rbp
    0x20f21d1: push   r14
    0x20f21d3: push   rbx
    0x20f21d4: mov    rbx,rsi
    0x20f21d7: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x20f21dc: mov    r14d,eax
    0x20f21df: lea    rdx,[rip+0xd225b0]        # 2e14796 <std::__1::piecewise_construct+0x1>
    0x20f21e6: mov    edi,0x10
    0x20f21eb: mov    ecx,0x6ff
    0x20f21f0: mov    r8d,0x33
    0x20f21f6: xor    r9d,r9d
    0x20f21f9: mov    esi,r14d
    0x20f21fc: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x20f2201: mov    rbp,rax
    0x20f2204: mov    rdi,rbp
    0x20f2207: call   1e85b40 <GameCore::AI::UnitTagRequirement::UnitTagData::UnitTagData()@plt>
    0x20f220c: add    rbx,0x8
    0x20f2210: mov    rdi,rbp
    0x20f2213: add    rdi,0x8
    0x20f2217: mov    rsi,rbx
    0x20f221a: call   1ec8340 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x20f221f: mov    rax,rbp
    0x20f2222: pop    rbx
    0x20f2223: pop    r14
    0x20f2225: pop    rbp
    0x20f2226: ret
    0x20f2227: mov    rbx,rax
    0x20f222a: lea    rdx,[rip+0xd22565]        # 2e14796 <std::__1::piecewise_construct+0x1>
    0x20f2231: mov    ecx,0x6ff
    0x20f2236: mov    r8d,0x33
    0x20f223c: xor    r9d,r9d
    0x20f223f: mov    rdi,rbp
    0x20f2242: mov    esi,r14d
    0x20f2245: call   1e29870 <operator delete(void*, int, char const*, int, int, int)@plt>
    0x20f224a: mov    rdi,rbx
    0x20f224d: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x20f21d0);
}

// XP2 pending 0x20f37a0
UnitTagRequirement::UnitTagData::UnitTagData() {
    /* XP2 assembly
    0x20f37a0: push   r14
    0x20f37a2: push   rbx
    0x20f37a3: push   rax
    0x20f37a4: mov    rbx,rdi
    0x20f37a7: call   1e48480 <GameCore::AI::GameRequirementAnalysis::AnalysisData::AnalysisData()@plt>
    0x20f37ac: mov    rax,QWORD PTR [rip+0x1a2b515]        # 3b1ecc8 <vtable for GameCore::AI::UnitTagRequirement::UnitTagData+0x108fa0>
    0x20f37b3: add    rax,0x10
    0x20f37b7: mov    QWORD PTR [rbx],rax
    0x20f37ba: lea    rdi,[rbx+0x8]
    0x20f37be: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x20f37c3: add    rsp,0x8
    0x20f37c7: pop    rbx
    0x20f37c8: pop    r14
    0x20f37ca: ret
    0x20f37cb: mov    r14,rax
    0x20f37ce: mov    rdi,rbx
    0x20f37d1: call   1e244e0 <GameCore::AI::GameRequirementAnalysis::AnalysisData::~AnalysisData()@plt>
    0x20f37d6: mov    rdi,r14
    0x20f37d9: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x20f37a0);
}

// XP2 pending 0x20f3e10
// XP2 pending 0x20f3e40
UnitTagRequirement::UnitTagData::~UnitTagData() {
    /* XP2 assembly
    0x20f3e10: push   rbx
    0x20f3e11: mov    rbx,rdi
    0x20f3e14: mov    rax,QWORD PTR [rip+0x1a2aead]        # 3b1ecc8 <vtable for GameCore::AI::UnitTagRequirement::UnitTagData+0x108fa0>
    0x20f3e1b: add    rax,0x10
    0x20f3e1f: mov    QWORD PTR [rbx],rax
    0x20f3e22: lea    rdi,[rbx+0x8]
    0x20f3e26: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x20f3e2b: mov    rdi,rbx
    0x20f3e2e: pop    rbx
    0x20f3e2f: jmp    1e244e0 <GameCore::AI::GameRequirementAnalysis::AnalysisData::~AnalysisData()@plt>
    */
    /* XP2 assembly
    0x20f3e40: push   rbx
    0x20f3e41: mov    rbx,rdi
    0x20f3e44: call   1e6b820 <GameCore::AI::UnitTagRequirement::UnitTagData::~UnitTagData()@plt>
    0x20f3e49: mov    rdi,rbx
    0x20f3e4c: pop    rbx
    0x20f3e4d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x20f3e10);
}

} // namespace xp2::GameCore::AI
