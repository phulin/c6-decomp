#include "xp2/GameCore/AI/PlotDistrictTagRequirement.hpp"

namespace xp2::GameCore::AI {

// XP2 pending 0x20f0110
xp2::Type<"GameCore::AI::GameRequirementAnalysis::DataPtr"> PlotDistrictTagRequirement::InitializeData(const GameEffects::Arguments & arguments, const GameEffects::ArgumentList & newArguments) const {
    /* XP2 assembly
    0x20f0110: push   rbp
    0x20f0111: push   r14
    0x20f0113: push   rbx
    0x20f0114: sub    rsp,0x20
    0x20f0118: mov    rbp,rsi
    0x20f011b: xorps  xmm0,xmm0
    0x20f011e: movaps XMMWORD PTR [rsp],xmm0
    0x20f0122: mov    QWORD PTR [rsp+0x10],0x0
    0x20f012b: lea    rbx,[rip+0xe9905f]        # 2f89191 <GameCore::Stopwatch::Log(char const*, double)::ms_nestingOffset+0x171>
    0x20f0132: mov    rdi,rbx
    0x20f0135: call   1efa060 <std::__1::char_traits<char>::length(char const*)@plt>
    0x20f013a: mov    r14,rsp
    0x20f013d: mov    rdi,r14
    0x20f0140: mov    rsi,rbx
    0x20f0143: mov    rdx,rax
    0x20f0146: call   1faa3f0 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::__init(char const*, unsigned long)@plt>
    0x20f014b: mov    rdi,rbp
    0x20f014e: mov    rsi,r14
    0x20f0151: call   1e46080 <std::MSVC2012::Detail::_Hash<std::MSVC2012::Detail::_Umap_traits<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::MSVC2012::Detail::_Uhash_compare<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::MSVC2012::hash<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > >, std::__1::equal_to<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > > >, std::__1::allocator<std::__1::pair<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > > >, false> >::find(std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const&) const@plt>
    0x20f0156: mov    rbx,rax
    0x20f0159: mov    rdi,rsp
    0x20f015c: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x20f0161: mov    rdi,rbp
    0x20f0164: call   1f8c740 <std::MSVC2012::Detail::_Hash<std::MSVC2012::Detail::_Umap_traits<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::MSVC2012::Detail::_Uhash_compare<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::MSVC2012::hash<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > >, std::__1::equal_to<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > > >, std::__1::allocator<std::__1::pair<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > > >, false> >::end() const@plt>
    0x20f0169: cmp    rbx,rax
    0x20f016c: je     20f01b4
    0x20f016e: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x20f0173: mov    ebp,eax
    0x20f0175: lea    rdx,[rip+0xd2461a]        # 2e14796 <std::__1::piecewise_construct+0x1>
    0x20f017c: mov    edi,0x10
    0x20f0181: mov    ecx,0x486
    0x20f0186: mov    r8d,0x33
    0x20f018c: xor    r9d,r9d
    0x20f018f: mov    esi,ebp
    0x20f0191: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x20f0196: mov    r14,rax
    0x20f0199: mov    rdi,r14
    0x20f019c: call   1f08a80 <GameCore::AI::PlotDistrictTagRequirement::DistrictTagData::DistrictTagData()@plt>
    0x20f01a1: mov    rax,rbx
    0x20f01a4: add    rbx,0x28
    0x20f01a8: test   BYTE PTR [rax+0x28],0x1
    0x20f01ac: jne    20f01b9
    0x20f01ae: add    rbx,0x1
    0x20f01b2: jmp    20f01bd
    0x20f01b4: xor    r14d,r14d
    0x20f01b7: jmp    20f01cc
    0x20f01b9: mov    rbx,QWORD PTR [rbx+0x10]
    0x20f01bd: mov    rdi,r14
    0x20f01c0: add    rdi,0x8
    0x20f01c4: mov    rsi,rbx
    0x20f01c7: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x20f01cc: mov    rax,r14
    0x20f01cf: add    rsp,0x20
    0x20f01d3: pop    rbx
    0x20f01d4: pop    r14
    0x20f01d6: pop    rbp
    0x20f01d7: ret
    0x20f01d8: mov    rbx,rax
    0x20f01db: lea    rdx,[rip+0xd245b4]        # 2e14796 <std::__1::piecewise_construct+0x1>
    0x20f01e2: mov    ecx,0x486
    0x20f01e7: mov    r8d,0x33
    0x20f01ed: xor    r9d,r9d
    0x20f01f0: mov    rdi,r14
    0x20f01f3: mov    esi,ebp
    0x20f01f5: call   1e29870 <operator delete(void*, int, char const*, int, int, int)@plt>
    0x20f01fa: mov    rdi,rbx
    0x20f01fd: call   1f76d40 <_Unwind_Resume@plt>
    0x20f0202: mov    rbx,rax
    0x20f0205: mov    rdi,rsp
    0x20f0208: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x20f020d: mov    rdi,rbx
    0x20f0210: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x20f0110);
}

// XP2 pending 0x20f0220
bool PlotDistrictTagRequirement::MeetsRequirement(GameCore::AI::GameModifierAnalysis & analysis, xp2::Type<"GameCore::AI::GameRequirementAnalysis::DataPtr"> data, GameCore::AI::AiMapChanges & changes) const {
    /* XP2 assembly
    0x20f0220: push   rbp
    0x20f0221: push   r15
    0x20f0223: push   r14
    0x20f0225: push   rbx
    0x20f0226: push   rax
    0x20f0227: mov    r14,rdx
    0x20f022a: mov    rbx,rsi
    0x20f022d: mov    rdi,QWORD PTR [rbx+0x88]
    0x20f0234: test   rdi,rdi
    0x20f0237: je     20f02ad
    0x20f0239: mov    rax,QWORD PTR [rdi]
    0x20f023c: call   QWORD PTR [rax+0x38]
    0x20f023f: mov    rdi,rax
    0x20f0242: call   1f985f0 <GameCore::Map::Plot::CityAttributes::GetDistrictType() const@plt>
    0x20f0247: test   r14,r14
    0x20f024a: je     20f02ad
    0x20f024c: cmp    eax,0xffffffff
    0x20f024f: je     20f02ad
    0x20f0251: add    r14,0x8
    0x20f0255: call   1f23800 <GameCore::Definitions::GetDistrictDefinitions()@plt>
    0x20f025a: mov    r15,rax
    0x20f025d: mov    rdi,QWORD PTR [rbx+0x88]
    0x20f0264: mov    rax,QWORD PTR [rdi]
    0x20f0267: call   QWORD PTR [rax+0x38]
    0x20f026a: mov    rdi,rax
    0x20f026d: call   1f985f0 <GameCore::Map::Plot::CityAttributes::GetDistrictType() const@plt>
    0x20f0272: mov    rdi,r15
    0x20f0275: mov    esi,eax
    0x20f0277: call   1ecc450 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District>::At(unsigned int) const@plt>
    0x20f027c: mov    rdi,rax
    0x20f027f: call   1e8bac0 <GameCore::Definition::District::GetTypeHash() const@plt>
    0x20f0284: mov    ebp,eax
    0x20f0286: call   1e4b5b0 <GameCore::Context::Globals::GetTags()@plt>
    0x20f028b: mov    rbx,rax
    0x20f028e: mov    rdi,r14
    0x20f0291: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x20f0296: mov    rdi,rbx
    0x20f0299: mov    esi,ebp
    0x20f029b: mov    rdx,rax
    0x20f029e: add    rsp,0x8
    0x20f02a2: pop    rbx
    0x20f02a3: pop    r14
    0x20f02a5: pop    r15
    0x20f02a7: pop    rbp
    0x20f02a8: jmp    1f3be20 <GameCore::Tag::Repository::HasTag(unsigned int, char const*) const@plt>
    0x20f02ad: xor    eax,eax
    0x20f02af: add    rsp,0x8
    0x20f02b3: pop    rbx
    0x20f02b4: pop    r14
    0x20f02b6: pop    r15
    0x20f02b8: pop    rbp
    0x20f02b9: ret
    */
    xp2::unimplemented(0x20f0220);
}

// XP2 pending 0x20f02c0
xp2::Type<"GameCore::AI::GameRequirementAnalysis::DataPtr"> PlotDistrictTagRequirement::clone(xp2::Type<"GameCore::AI::GameRequirementAnalysis::DataPtr"> data) const {
    /* XP2 assembly
    0x20f02c0: push   rbp
    0x20f02c1: push   r14
    0x20f02c3: push   rbx
    0x20f02c4: mov    rbx,rsi
    0x20f02c7: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x20f02cc: mov    r14d,eax
    0x20f02cf: lea    rdx,[rip+0xd244c0]        # 2e14796 <std::__1::piecewise_construct+0x1>
    0x20f02d6: mov    edi,0x10
    0x20f02db: mov    ecx,0x499
    0x20f02e0: mov    r8d,0x33
    0x20f02e6: xor    r9d,r9d
    0x20f02e9: mov    esi,r14d
    0x20f02ec: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x20f02f1: mov    rbp,rax
    0x20f02f4: mov    rdi,rbp
    0x20f02f7: call   1f08a80 <GameCore::AI::PlotDistrictTagRequirement::DistrictTagData::DistrictTagData()@plt>
    0x20f02fc: add    rbx,0x8
    0x20f0300: mov    rdi,rbp
    0x20f0303: add    rdi,0x8
    0x20f0307: mov    rsi,rbx
    0x20f030a: call   1ec8340 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x20f030f: mov    rax,rbp
    0x20f0312: pop    rbx
    0x20f0313: pop    r14
    0x20f0315: pop    rbp
    0x20f0316: ret
    0x20f0317: mov    rbx,rax
    0x20f031a: lea    rdx,[rip+0xd24475]        # 2e14796 <std::__1::piecewise_construct+0x1>
    0x20f0321: mov    ecx,0x499
    0x20f0326: mov    r8d,0x33
    0x20f032c: xor    r9d,r9d
    0x20f032f: mov    rdi,rbp
    0x20f0332: mov    esi,r14d
    0x20f0335: call   1e29870 <operator delete(void*, int, char const*, int, int, int)@plt>
    0x20f033a: mov    rdi,rbx
    0x20f033d: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x20f02c0);
}

// XP2 pending 0x20f3470
PlotDistrictTagRequirement::DistrictTagData::DistrictTagData() {
    /* XP2 assembly
    0x20f3470: push   r14
    0x20f3472: push   rbx
    0x20f3473: push   rax
    0x20f3474: mov    rbx,rdi
    0x20f3477: call   1e48480 <GameCore::AI::GameRequirementAnalysis::AnalysisData::AnalysisData()@plt>
    0x20f347c: mov    rax,QWORD PTR [rip+0x1a20e45]        # 3b142c8 <vtable for GameCore::AI::PlotDistrictTagRequirement::DistrictTagData+0xfe8e0>
    0x20f3483: add    rax,0x10
    0x20f3487: mov    QWORD PTR [rbx],rax
    0x20f348a: lea    rdi,[rbx+0x8]
    0x20f348e: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x20f3493: add    rsp,0x8
    0x20f3497: pop    rbx
    0x20f3498: pop    r14
    0x20f349a: ret
    0x20f349b: mov    r14,rax
    0x20f349e: mov    rdi,rbx
    0x20f34a1: call   1e244e0 <GameCore::AI::GameRequirementAnalysis::AnalysisData::~AnalysisData()@plt>
    0x20f34a6: mov    rdi,r14
    0x20f34a9: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x20f3470);
}

// XP2 pending 0x20f3b30
// XP2 pending 0x20f3b60
PlotDistrictTagRequirement::DistrictTagData::~DistrictTagData() {
    /* XP2 assembly
    0x20f3b30: push   rbx
    0x20f3b31: mov    rbx,rdi
    0x20f3b34: mov    rax,QWORD PTR [rip+0x1a2078d]        # 3b142c8 <vtable for GameCore::AI::PlotDistrictTagRequirement::DistrictTagData+0xfe8e0>
    0x20f3b3b: add    rax,0x10
    0x20f3b3f: mov    QWORD PTR [rbx],rax
    0x20f3b42: lea    rdi,[rbx+0x8]
    0x20f3b46: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x20f3b4b: mov    rdi,rbx
    0x20f3b4e: pop    rbx
    0x20f3b4f: jmp    1e244e0 <GameCore::AI::GameRequirementAnalysis::AnalysisData::~AnalysisData()@plt>
    */
    /* XP2 assembly
    0x20f3b60: push   rbx
    0x20f3b61: mov    rbx,rdi
    0x20f3b64: call   1e60100 <GameCore::AI::PlotDistrictTagRequirement::DistrictTagData::~DistrictTagData()@plt>
    0x20f3b69: mov    rdi,rbx
    0x20f3b6c: pop    rbx
    0x20f3b6d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x20f3b30);
}

} // namespace xp2::GameCore::AI
