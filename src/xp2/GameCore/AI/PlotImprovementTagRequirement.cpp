#include "xp2/GameCore/AI/PlotImprovementTagRequirement.hpp"

namespace xp2::GameCore::AI {

// XP2 pending 0x20f0b70
xp2::Type<"GameCore::AI::GameRequirementAnalysis::DataPtr"> PlotImprovementTagRequirement::InitializeData(const GameEffects::Arguments & arguments, const GameEffects::ArgumentList & newArguments) const {
    /* XP2 assembly
    0x20f0b70: push   rbp
    0x20f0b71: push   r14
    0x20f0b73: push   rbx
    0x20f0b74: sub    rsp,0x20
    0x20f0b78: mov    rbp,rsi
    0x20f0b7b: xorps  xmm0,xmm0
    0x20f0b7e: movaps XMMWORD PTR [rsp],xmm0
    0x20f0b82: mov    QWORD PTR [rsp+0x10],0x0
    0x20f0b8b: lea    rbx,[rip+0xe985ff]        # 2f89191 <GameCore::Stopwatch::Log(char const*, double)::ms_nestingOffset+0x171>
    0x20f0b92: mov    rdi,rbx
    0x20f0b95: call   1efa060 <std::__1::char_traits<char>::length(char const*)@plt>
    0x20f0b9a: mov    r14,rsp
    0x20f0b9d: mov    rdi,r14
    0x20f0ba0: mov    rsi,rbx
    0x20f0ba3: mov    rdx,rax
    0x20f0ba6: call   1faa3f0 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::__init(char const*, unsigned long)@plt>
    0x20f0bab: mov    rdi,rbp
    0x20f0bae: mov    rsi,r14
    0x20f0bb1: call   1e46080 <std::MSVC2012::Detail::_Hash<std::MSVC2012::Detail::_Umap_traits<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::MSVC2012::Detail::_Uhash_compare<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::MSVC2012::hash<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > >, std::__1::equal_to<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > > >, std::__1::allocator<std::__1::pair<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > > >, false> >::find(std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const&) const@plt>
    0x20f0bb6: mov    rbx,rax
    0x20f0bb9: mov    rdi,rsp
    0x20f0bbc: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x20f0bc1: mov    rdi,rbp
    0x20f0bc4: call   1f8c740 <std::MSVC2012::Detail::_Hash<std::MSVC2012::Detail::_Umap_traits<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::MSVC2012::Detail::_Uhash_compare<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::MSVC2012::hash<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > >, std::__1::equal_to<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > > >, std::__1::allocator<std::__1::pair<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > > >, false> >::end() const@plt>
    0x20f0bc9: cmp    rbx,rax
    0x20f0bcc: je     20f0c14
    0x20f0bce: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x20f0bd3: mov    ebp,eax
    0x20f0bd5: lea    rdx,[rip+0xd23bba]        # 2e14796 <std::__1::piecewise_construct+0x1>
    0x20f0bdc: mov    edi,0x10
    0x20f0be1: mov    ecx,0x566
    0x20f0be6: mov    r8d,0x33
    0x20f0bec: xor    r9d,r9d
    0x20f0bef: mov    esi,ebp
    0x20f0bf1: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x20f0bf6: mov    r14,rax
    0x20f0bf9: mov    rdi,r14
    0x20f0bfc: call   1e879f0 <GameCore::AI::PlotImprovementTagRequirement::ImprovementTagData::ImprovementTagData()@plt>
    0x20f0c01: mov    rax,rbx
    0x20f0c04: add    rbx,0x28
    0x20f0c08: test   BYTE PTR [rax+0x28],0x1
    0x20f0c0c: jne    20f0c19
    0x20f0c0e: add    rbx,0x1
    0x20f0c12: jmp    20f0c1d
    0x20f0c14: xor    r14d,r14d
    0x20f0c17: jmp    20f0c2c
    0x20f0c19: mov    rbx,QWORD PTR [rbx+0x10]
    0x20f0c1d: mov    rdi,r14
    0x20f0c20: add    rdi,0x8
    0x20f0c24: mov    rsi,rbx
    0x20f0c27: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x20f0c2c: mov    rax,r14
    0x20f0c2f: add    rsp,0x20
    0x20f0c33: pop    rbx
    0x20f0c34: pop    r14
    0x20f0c36: pop    rbp
    0x20f0c37: ret
    0x20f0c38: mov    rbx,rax
    0x20f0c3b: lea    rdx,[rip+0xd23b54]        # 2e14796 <std::__1::piecewise_construct+0x1>
    0x20f0c42: mov    ecx,0x566
    0x20f0c47: mov    r8d,0x33
    0x20f0c4d: xor    r9d,r9d
    0x20f0c50: mov    rdi,r14
    0x20f0c53: mov    esi,ebp
    0x20f0c55: call   1e29870 <operator delete(void*, int, char const*, int, int, int)@plt>
    0x20f0c5a: mov    rdi,rbx
    0x20f0c5d: call   1f76d40 <_Unwind_Resume@plt>
    0x20f0c62: mov    rbx,rax
    0x20f0c65: mov    rdi,rsp
    0x20f0c68: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x20f0c6d: mov    rdi,rbx
    0x20f0c70: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x20f0b70);
}

// XP2 pending 0x20f0c80
bool PlotImprovementTagRequirement::MeetsRequirement(GameCore::AI::GameModifierAnalysis & analysis, xp2::Type<"GameCore::AI::GameRequirementAnalysis::DataPtr"> data, GameCore::AI::AiMapChanges & changes) const {
    /* XP2 assembly
    0x20f0c80: push   rbp
    0x20f0c81: push   r15
    0x20f0c83: push   r14
    0x20f0c85: push   rbx
    0x20f0c86: push   rax
    0x20f0c87: mov    r14,rdx
    0x20f0c8a: mov    rbx,rsi
    0x20f0c8d: mov    rdi,QWORD PTR [rbx+0x88]
    0x20f0c94: test   rdi,rdi
    0x20f0c97: je     20f0cfb
    0x20f0c99: call   1fb8ff8 <GameCore::Map::Plot::Instance::GetImprovementType() const@plt>
    0x20f0c9e: test   r14,r14
    0x20f0ca1: je     20f0cfb
    0x20f0ca3: cmp    eax,0xffffffff
    0x20f0ca6: je     20f0cfb
    0x20f0ca8: add    r14,0x8
    0x20f0cac: call   1ef55e0 <GameCore::Definitions::GetImprovementDefinitions()@plt>
    0x20f0cb1: mov    r15,rax
    0x20f0cb4: mov    rdi,QWORD PTR [rbx+0x88]
    0x20f0cbb: call   1fb8ff8 <GameCore::Map::Plot::Instance::GetImprovementType() const@plt>
    0x20f0cc0: mov    rdi,r15
    0x20f0cc3: mov    esi,eax
    0x20f0cc5: call   1ea5480 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement>::At(unsigned int) const@plt>
    0x20f0cca: mov    rdi,rax
    0x20f0ccd: call   1f0d300 <GameCore::Definition::Improvement::GetTypeHash() const@plt>
    0x20f0cd2: mov    ebp,eax
    0x20f0cd4: call   1e4b5b0 <GameCore::Context::Globals::GetTags()@plt>
    0x20f0cd9: mov    rbx,rax
    0x20f0cdc: mov    rdi,r14
    0x20f0cdf: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x20f0ce4: mov    rdi,rbx
    0x20f0ce7: mov    esi,ebp
    0x20f0ce9: mov    rdx,rax
    0x20f0cec: add    rsp,0x8
    0x20f0cf0: pop    rbx
    0x20f0cf1: pop    r14
    0x20f0cf3: pop    r15
    0x20f0cf5: pop    rbp
    0x20f0cf6: jmp    1f3be20 <GameCore::Tag::Repository::HasTag(unsigned int, char const*) const@plt>
    0x20f0cfb: xor    eax,eax
    0x20f0cfd: add    rsp,0x8
    0x20f0d01: pop    rbx
    0x20f0d02: pop    r14
    0x20f0d04: pop    r15
    0x20f0d06: pop    rbp
    0x20f0d07: ret
    */
    xp2::unimplemented(0x20f0c80);
}

// XP2 pending 0x20f0d10
xp2::Type<"GameCore::AI::GameRequirementAnalysis::DataPtr"> PlotImprovementTagRequirement::clone(xp2::Type<"GameCore::AI::GameRequirementAnalysis::DataPtr"> data) const {
    /* XP2 assembly
    0x20f0d10: push   rbp
    0x20f0d11: push   r14
    0x20f0d13: push   rbx
    0x20f0d14: mov    rbx,rsi
    0x20f0d17: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x20f0d1c: mov    r14d,eax
    0x20f0d1f: lea    rdx,[rip+0xd23a70]        # 2e14796 <std::__1::piecewise_construct+0x1>
    0x20f0d26: mov    edi,0x10
    0x20f0d2b: mov    ecx,0x579
    0x20f0d30: mov    r8d,0x33
    0x20f0d36: xor    r9d,r9d
    0x20f0d39: mov    esi,r14d
    0x20f0d3c: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x20f0d41: mov    rbp,rax
    0x20f0d44: mov    rdi,rbp
    0x20f0d47: call   1e879f0 <GameCore::AI::PlotImprovementTagRequirement::ImprovementTagData::ImprovementTagData()@plt>
    0x20f0d4c: add    rbx,0x8
    0x20f0d50: mov    rdi,rbp
    0x20f0d53: add    rdi,0x8
    0x20f0d57: mov    rsi,rbx
    0x20f0d5a: call   1ec8340 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x20f0d5f: mov    rax,rbp
    0x20f0d62: pop    rbx
    0x20f0d63: pop    r14
    0x20f0d65: pop    rbp
    0x20f0d66: ret
    0x20f0d67: mov    rbx,rax
    0x20f0d6a: lea    rdx,[rip+0xd23a25]        # 2e14796 <std::__1::piecewise_construct+0x1>
    0x20f0d71: mov    ecx,0x579
    0x20f0d76: mov    r8d,0x33
    0x20f0d7c: xor    r9d,r9d
    0x20f0d7f: mov    rdi,rbp
    0x20f0d82: mov    esi,r14d
    0x20f0d85: call   1e29870 <operator delete(void*, int, char const*, int, int, int)@plt>
    0x20f0d8a: mov    rdi,rbx
    0x20f0d8d: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x20f0d10);
}

// XP2 pending 0x20f3540
PlotImprovementTagRequirement::ImprovementTagData::ImprovementTagData() {
    /* XP2 assembly
    0x20f3540: push   r14
    0x20f3542: push   rbx
    0x20f3543: push   rax
    0x20f3544: mov    rbx,rdi
    0x20f3547: call   1e48480 <GameCore::AI::GameRequirementAnalysis::AnalysisData::AnalysisData()@plt>
    0x20f354c: mov    rax,QWORD PTR [rip+0x1a228c5]        # 3b15e18 <vtable for GameCore::AI::PlotImprovementTagRequirement::ImprovementTagData+0x100330>
    0x20f3553: add    rax,0x10
    0x20f3557: mov    QWORD PTR [rbx],rax
    0x20f355a: lea    rdi,[rbx+0x8]
    0x20f355e: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x20f3563: add    rsp,0x8
    0x20f3567: pop    rbx
    0x20f3568: pop    r14
    0x20f356a: ret
    0x20f356b: mov    r14,rax
    0x20f356e: mov    rdi,rbx
    0x20f3571: call   1e244e0 <GameCore::AI::GameRequirementAnalysis::AnalysisData::~AnalysisData()@plt>
    0x20f3576: mov    rdi,r14
    0x20f3579: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x20f3540);
}

// XP2 pending 0x20f3be0
// XP2 pending 0x20f3c10
PlotImprovementTagRequirement::ImprovementTagData::~ImprovementTagData() {
    /* XP2 assembly
    0x20f3be0: push   rbx
    0x20f3be1: mov    rbx,rdi
    0x20f3be4: mov    rax,QWORD PTR [rip+0x1a2222d]        # 3b15e18 <vtable for GameCore::AI::PlotImprovementTagRequirement::ImprovementTagData+0x100330>
    0x20f3beb: add    rax,0x10
    0x20f3bef: mov    QWORD PTR [rbx],rax
    0x20f3bf2: lea    rdi,[rbx+0x8]
    0x20f3bf6: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x20f3bfb: mov    rdi,rbx
    0x20f3bfe: pop    rbx
    0x20f3bff: jmp    1e244e0 <GameCore::AI::GameRequirementAnalysis::AnalysisData::~AnalysisData()@plt>
    */
    /* XP2 assembly
    0x20f3c10: push   rbx
    0x20f3c11: mov    rbx,rdi
    0x20f3c14: call   1e17cb0 <GameCore::AI::PlotImprovementTagRequirement::ImprovementTagData::~ImprovementTagData()@plt>
    0x20f3c19: mov    rdi,rbx
    0x20f3c1c: pop    rbx
    0x20f3c1d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x20f3be0);
}

} // namespace xp2::GameCore::AI
