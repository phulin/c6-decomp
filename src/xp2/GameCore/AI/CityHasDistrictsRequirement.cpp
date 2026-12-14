#include "xp2/GameCore/AI/CityHasDistrictsRequirement.hpp"

namespace xp2::GameCore::AI {

// XP2 pending 0x20eea10
xp2::Type<"GameCore::AI::GameRequirementAnalysis::DataPtr"> CityHasDistrictsRequirement::InitializeData(const GameEffects::Arguments & arguments, const GameEffects::ArgumentList & newArguments) const {
    /* XP2 assembly
    0x20eea10: push   r15
    0x20eea12: push   r14
    0x20eea14: push   rbx
    0x20eea15: sub    rsp,0x20
    0x20eea19: mov    r14,rsi
    0x20eea1c: xorps  xmm0,xmm0
    0x20eea1f: movaps XMMWORD PTR [rsp],xmm0
    0x20eea23: mov    QWORD PTR [rsp+0x10],0x0
    0x20eea2c: lea    rbx,[rip+0xdaa183]        # 2e98bb6 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3486>
    0x20eea33: mov    rdi,rbx
    0x20eea36: call   1efa060 <std::__1::char_traits<char>::length(char const*)@plt>
    0x20eea3b: mov    r15,rsp
    0x20eea3e: mov    rdi,r15
    0x20eea41: mov    rsi,rbx
    0x20eea44: mov    rdx,rax
    0x20eea47: call   1faa3f0 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::__init(char const*, unsigned long)@plt>
    0x20eea4c: mov    rdi,r14
    0x20eea4f: mov    rsi,r15
    0x20eea52: call   1e46080 <std::MSVC2012::Detail::_Hash<std::MSVC2012::Detail::_Umap_traits<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::MSVC2012::Detail::_Uhash_compare<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::MSVC2012::hash<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > >, std::__1::equal_to<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > > >, std::__1::allocator<std::__1::pair<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > > >, false> >::find(std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const&) const@plt>
    0x20eea57: mov    r15,rax
    0x20eea5a: mov    rdi,rsp
    0x20eea5d: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x20eea62: mov    rdi,r14
    0x20eea65: call   1f8c740 <std::MSVC2012::Detail::_Hash<std::MSVC2012::Detail::_Umap_traits<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::MSVC2012::Detail::_Uhash_compare<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::MSVC2012::hash<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > >, std::__1::equal_to<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > > >, std::__1::allocator<std::__1::pair<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > > >, false> >::end() const@plt>
    0x20eea6a: cmp    r15,rax
    0x20eea6d: je     20eeab2
    0x20eea6f: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x20eea74: lea    rdx,[rip+0xd25d1b]        # 2e14796 <std::__1::piecewise_construct+0x1>
    0x20eea7b: mov    edi,0x10
    0x20eea80: mov    ecx,0x227
    0x20eea85: mov    r8d,0x33
    0x20eea8b: xor    r9d,r9d
    0x20eea8e: mov    esi,eax
    0x20eea90: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x20eea95: mov    rbx,rax
    0x20eea98: mov    rdi,rbx
    0x20eea9b: call   1ed3950 <GameCore::AI::CityHasDistrictsRequirement::NumDistrictsData::NumDistrictsData()@plt>
    0x20eeaa0: add    r15,0x28
    0x20eeaa4: lea    rsi,[rbx+0x8]
    0x20eeaa8: mov    rdi,r15
    0x20eeaab: call   1e99dc0 <GameEffects::LexicalConversion::Convert(std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const&, int&)@plt>
    0x20eeab0: jmp    20eeab4
    0x20eeab2: xor    ebx,ebx
    0x20eeab4: mov    rax,rbx
    0x20eeab7: add    rsp,0x20
    0x20eeabb: pop    rbx
    0x20eeabc: pop    r14
    0x20eeabe: pop    r15
    0x20eeac0: ret
    0x20eeac1: mov    rbx,rax
    0x20eeac4: mov    rdi,rsp
    0x20eeac7: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x20eeacc: mov    rdi,rbx
    0x20eeacf: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x20eea10);
}

// XP2 pending 0x20eeae0
bool CityHasDistrictsRequirement::MeetsRequirement(GameCore::AI::GameModifierAnalysis & analysis, xp2::Type<"GameCore::AI::GameRequirementAnalysis::DataPtr"> data, GameCore::AI::AiMapChanges & changes) const {
    /* XP2 assembly
    0x20eeae0: push   rbx
    0x20eeae1: mov    rbx,rdx
    0x20eeae4: test   rbx,rbx
    0x20eeae7: je     20eeb1d
    0x20eeae9: mov    rdi,QWORD PTR [rsi+0x70]
    0x20eeaed: test   rdi,rdi
    0x20eeaf0: je     20eeb1d
    0x20eeaf2: call   1ed2630 <GameCore::City::Instance::GetDistricts() const@plt>
    0x20eeaf7: mov    esi,0x1
    0x20eeafc: mov    edx,0x1
    0x20eeb01: xor    ecx,ecx
    0x20eeb03: mov    r8d,0x1
    0x20eeb09: xor    r9d,r9d
    0x20eeb0c: mov    rdi,rax
    0x20eeb0f: call   1fb89f0 <GameCore::City::Districts::GetNumDistricts(bool, bool, bool, bool, bool) const@plt>
    0x20eeb14: mov    ecx,eax
    0x20eeb16: mov    al,0x1
    0x20eeb18: cmp    ecx,DWORD PTR [rbx+0x8]
    0x20eeb1b: jge    20eeb1f
    0x20eeb1d: xor    eax,eax
    0x20eeb1f: pop    rbx
    0x20eeb20: ret
    */
    xp2::unimplemented(0x20eeae0);
}

// XP2 pending 0x20eeb30
xp2::Type<"GameCore::AI::GameRequirementAnalysis::DataPtr"> CityHasDistrictsRequirement::clone(xp2::Type<"GameCore::AI::GameRequirementAnalysis::DataPtr"> data) const {
    /* XP2 assembly
    0x20eeb30: push   r14
    0x20eeb32: push   rbx
    0x20eeb33: push   rax
    0x20eeb34: mov    r14,rsi
    0x20eeb37: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x20eeb3c: lea    rdx,[rip+0xd25c53]        # 2e14796 <std::__1::piecewise_construct+0x1>
    0x20eeb43: mov    edi,0x10
    0x20eeb48: mov    ecx,0x23d
    0x20eeb4d: mov    r8d,0x33
    0x20eeb53: xor    r9d,r9d
    0x20eeb56: mov    esi,eax
    0x20eeb58: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x20eeb5d: mov    rbx,rax
    0x20eeb60: mov    rdi,rbx
    0x20eeb63: call   1ed3950 <GameCore::AI::CityHasDistrictsRequirement::NumDistrictsData::NumDistrictsData()@plt>
    0x20eeb68: mov    eax,DWORD PTR [r14+0x8]
    0x20eeb6c: mov    DWORD PTR [rbx+0x8],eax
    0x20eeb6f: mov    rax,rbx
    0x20eeb72: add    rsp,0x8
    0x20eeb76: pop    rbx
    0x20eeb77: pop    r14
    0x20eeb79: ret
    */
    xp2::unimplemented(0x20eeb30);
}

// XP2 pending 0x20f32c0
CityHasDistrictsRequirement::NumDistrictsData::NumDistrictsData() {
    /* XP2 assembly
    0x20f32c0: push   rbx
    0x20f32c1: mov    rbx,rdi
    0x20f32c4: call   1e48480 <GameCore::AI::GameRequirementAnalysis::AnalysisData::AnalysisData()@plt>
    0x20f32c9: mov    rax,QWORD PTR [rip+0x1a205b0]        # 3b13880 <vtable for GameCore::AI::CityHasDistrictsRequirement::NumDistrictsData+0xfe0d8>
    0x20f32d0: add    rax,0x10
    0x20f32d4: mov    QWORD PTR [rbx],rax
    0x20f32d7: pop    rbx
    0x20f32d8: ret
    */
    xp2::unimplemented(0x20f32c0);
}

// XP2 pending 0x20f39e0
CityHasDistrictsRequirement::NumDistrictsData::~NumDistrictsData() {
    /* XP2 assembly
    0x20f39e0: push   rbx
    0x20f39e1: mov    rbx,rdi
    0x20f39e4: call   1e244e0 <GameCore::AI::GameRequirementAnalysis::AnalysisData::~AnalysisData()@plt>
    0x20f39e9: mov    rdi,rbx
    0x20f39ec: pop    rbx
    0x20f39ed: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x20f39e0);
}

} // namespace xp2::GameCore::AI
