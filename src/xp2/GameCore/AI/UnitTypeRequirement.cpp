#include "xp2/GameCore/AI/UnitTypeRequirement.hpp"

namespace xp2::GameCore::AI {

// XP2 pending 0x20f2260
xp2::Type<"GameCore::AI::GameRequirementAnalysis::DataPtr"> UnitTypeRequirement::InitializeData(const GameEffects::Arguments & arguments, const GameEffects::ArgumentList & newArguments) const {
    /* XP2 assembly
    0x20f2260: push   rbp
    0x20f2261: push   r15
    0x20f2263: push   r14
    0x20f2265: push   r13
    0x20f2267: push   r12
    0x20f2269: push   rbx
    0x20f226a: sub    rsp,0x28
    0x20f226e: mov    rbx,rsi
    0x20f2271: xorps  xmm0,xmm0
    0x20f2274: movaps XMMWORD PTR [rsp],xmm0
    0x20f2278: mov    QWORD PTR [rsp+0x10],0x0
    0x20f2281: lea    rbp,[rip+0xe177f2]        # 2f09a7a <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x21a>
    0x20f2288: mov    rdi,rbp
    0x20f228b: call   1efa060 <std::__1::char_traits<char>::length(char const*)@plt>
    0x20f2290: mov    r14,rsp
    0x20f2293: mov    rdi,r14
    0x20f2296: mov    rsi,rbp
    0x20f2299: mov    rdx,rax
    0x20f229c: call   1faa3f0 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::__init(char const*, unsigned long)@plt>
    0x20f22a1: mov    rdi,rbx
    0x20f22a4: mov    rsi,r14
    0x20f22a7: call   1e46080 <std::MSVC2012::Detail::_Hash<std::MSVC2012::Detail::_Umap_traits<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::MSVC2012::Detail::_Uhash_compare<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::MSVC2012::hash<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > >, std::__1::equal_to<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > > >, std::__1::allocator<std::__1::pair<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > > >, false> >::find(std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const&) const@plt>
    0x20f22ac: mov    rbp,rax
    0x20f22af: mov    rdi,rsp
    0x20f22b2: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x20f22b7: mov    rdi,rbx
    0x20f22ba: call   1f8c740 <std::MSVC2012::Detail::_Hash<std::MSVC2012::Detail::_Umap_traits<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::MSVC2012::Detail::_Uhash_compare<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::MSVC2012::hash<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > >, std::__1::equal_to<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > > >, std::__1::allocator<std::__1::pair<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > > >, false> >::end() const@plt>
    0x20f22bf: cmp    rbp,rax
    0x20f22c2: je     20f236b
    0x20f22c8: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x20f22cd: lea    rdx,[rip+0xd224c2]        # 2e14796 <std::__1::piecewise_construct+0x1>
    0x20f22d4: mov    edi,0x10
    0x20f22d9: mov    ecx,0x70b
    0x20f22de: mov    r8d,0x33
    0x20f22e4: xor    r9d,r9d
    0x20f22e7: mov    esi,eax
    0x20f22e9: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x20f22ee: mov    r15,rax
    0x20f22f1: mov    rdi,r15
    0x20f22f4: call   1ee5480 <GameCore::AI::UnitTypeRequirement::UnitTypeData::UnitTypeData()@plt>
    0x20f22f9: call   1e12df0 <GameCore::Definitions::GetUnitDefinitions()@plt>
    0x20f22fe: mov    r12,rax
    0x20f2301: mov    rdi,r12
    0x20f2304: call   1f2fb40 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::begin() const@plt>
    0x20f2309: mov    rbx,rax
    0x20f230c: mov    rdi,r12
    0x20f230f: call   1fb51e0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::end() const@plt>
    0x20f2314: mov    r13,rax
    0x20f2317: mov    QWORD PTR [rsp+0x18],rbp
    0x20f231c: mov    QWORD PTR [rsp],rbp
    0x20f2320: cmp    rbx,r13
    0x20f2323: je     20f2350
    0x20f2325: mov    rbp,rsp
    0x20f2328: lea    r14,[rsp+0x20]
    0x20f232d: nop    DWORD PTR [rax]
    0x20f2330: mov    rax,QWORD PTR [rbx]
    0x20f2333: mov    QWORD PTR [rsp+0x20],rax
    0x20f2338: mov    rdi,rbp
    0x20f233b: mov    rsi,r14
    0x20f233e: call   20f30e0 <GameCore::AI::UnitTypeRequirement::InitializeData(std::MSVC2012::unordered_map<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::MSVC2012::hash<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > >, std::__1::equal_to<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > >, std::__1::allocator<std::__1::pair<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > > > > const&, std::__1::vector<GameEffects::ArgumentDefinition, GameEffects::Memory::Allocator<GameEffects::ArgumentDefinition> > const&) const::$_19::operator()(GameCore::Definition::Unit const* const&) const>
    0x20f2343: test   al,al
    0x20f2345: jne    20f2350
    0x20f2347: add    rbx,0x8
    0x20f234b: cmp    r13,rbx
    0x20f234e: jne    20f2330
    0x20f2350: mov    rdi,r12
    0x20f2353: call   1fb51e0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::end() const@plt>
    0x20f2358: cmp    rbx,rax
    0x20f235b: je     20f2370
    0x20f235d: mov    rdi,QWORD PTR [rbx]
    0x20f2360: call   1f94000 <GameCore::Definition::Unit::GetCollectionIndex() const@plt>
    0x20f2365: mov    DWORD PTR [r15+0x8],eax
    0x20f2369: jmp    20f23c4
    0x20f236b: xor    r15d,r15d
    0x20f236e: jmp    20f23c4
    0x20f2370: mov    DWORD PTR [r15+0x8],0xffffffff
    0x20f2378: call   1f2a370 <GameCore::Context::Globals::GetLogging()@plt>
    0x20f237d: mov    rcx,QWORD PTR [rax]
    0x20f2380: mov    esi,0xfb86ecbf
    0x20f2385: mov    rdi,rax
    0x20f2388: call   QWORD PTR [rcx+0x48]
    0x20f238b: mov    rcx,rax
    0x20f238e: test   rcx,rcx
    0x20f2391: je     20f23c4
    0x20f2393: mov    rax,QWORD PTR [rcx]
    0x20f2396: mov    rbp,QWORD PTR [rax+0x10]
    0x20f239a: mov    rax,QWORD PTR [rsp+0x18]
    0x20f239f: mov    rdx,rax
    0x20f23a2: add    rdx,0x28
    0x20f23a6: test   BYTE PTR [rax+0x28],0x1
    0x20f23aa: jne    20f23b2
    0x20f23ac: add    rdx,0x1
    0x20f23b0: jmp    20f23b6
    0x20f23b2: mov    rdx,QWORD PTR [rdx+0x10]
    0x20f23b6: lea    rsi,[rip+0xd224d7]        # 2e14894 <std::__1::piecewise_construct+0xff>
    0x20f23bd: xor    eax,eax
    0x20f23bf: mov    rdi,rcx
    0x20f23c2: call   rbp
    0x20f23c4: mov    rax,r15
    0x20f23c7: add    rsp,0x28
    0x20f23cb: pop    rbx
    0x20f23cc: pop    r12
    0x20f23ce: pop    r13
    0x20f23d0: pop    r14
    0x20f23d2: pop    r15
    0x20f23d4: pop    rbp
    0x20f23d5: ret
    0x20f23d6: mov    rbx,rax
    0x20f23d9: mov    rdi,rsp
    0x20f23dc: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x20f23e1: mov    rdi,rbx
    0x20f23e4: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x20f2260);
}

// XP2 pending 0x20f23f0
bool UnitTypeRequirement::MeetsRequirement(GameCore::AI::GameModifierAnalysis & analysis, xp2::Type<"GameCore::AI::GameRequirementAnalysis::DataPtr"> data, GameCore::AI::AiMapChanges & changes) const {
    /* XP2 assembly
    0x20f23f0: push   rbx
    0x20f23f1: mov    rbx,rdx
    0x20f23f4: xor    eax,eax
    0x20f23f6: test   rbx,rbx
    0x20f23f9: je     20f2412
    0x20f23fb: mov    rdi,QWORD PTR [rsi+0x90]
    0x20f2402: test   rdi,rdi
    0x20f2405: je     20f2412
    0x20f2407: call   1e0fc50 <GameCore::Unit::IInstance::GetType() const@plt>
    0x20f240c: cmp    eax,DWORD PTR [rbx+0x8]
    0x20f240f: sete   al
    0x20f2412: pop    rbx
    0x20f2413: ret
    */
    xp2::unimplemented(0x20f23f0);
}

// XP2 pending 0x20f2420
xp2::Type<"GameCore::AI::GameRequirementAnalysis::DataPtr"> UnitTypeRequirement::clone(xp2::Type<"GameCore::AI::GameRequirementAnalysis::DataPtr"> data) const {
    /* XP2 assembly
    0x20f2420: push   r14
    0x20f2422: push   rbx
    0x20f2423: push   rax
    0x20f2424: mov    r14,rsi
    0x20f2427: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x20f242c: lea    rdx,[rip+0xd22363]        # 2e14796 <std::__1::piecewise_construct+0x1>
    0x20f2433: mov    edi,0x10
    0x20f2438: mov    ecx,0x72e
    0x20f243d: mov    r8d,0x33
    0x20f2443: xor    r9d,r9d
    0x20f2446: mov    esi,eax
    0x20f2448: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x20f244d: mov    rbx,rax
    0x20f2450: mov    rdi,rbx
    0x20f2453: call   1ee5480 <GameCore::AI::UnitTypeRequirement::UnitTypeData::UnitTypeData()@plt>
    0x20f2458: mov    eax,DWORD PTR [r14+0x8]
    0x20f245c: mov    DWORD PTR [rbx+0x8],eax
    0x20f245f: mov    rax,rbx
    0x20f2462: add    rsp,0x8
    0x20f2466: pop    rbx
    0x20f2467: pop    r14
    0x20f2469: ret
    */
    xp2::unimplemented(0x20f2420);
}

// XP2 pending 0x20f37e0
UnitTypeRequirement::UnitTypeData::UnitTypeData() {
    /* XP2 assembly
    0x20f37e0: push   rbx
    0x20f37e1: mov    rbx,rdi
    0x20f37e4: call   1e48480 <GameCore::AI::GameRequirementAnalysis::AnalysisData::AnalysisData()@plt>
    0x20f37e9: mov    rax,QWORD PTR [rip+0x1a1caa8]        # 3b10298 <vtable for GameCore::AI::UnitTypeRequirement::UnitTypeData+0xfa530>
    0x20f37f0: add    rax,0x10
    0x20f37f4: mov    QWORD PTR [rbx],rax
    0x20f37f7: pop    rbx
    0x20f37f8: ret
    */
    xp2::unimplemented(0x20f37e0);
}

// XP2 pending 0x20f3e60
UnitTypeRequirement::UnitTypeData::~UnitTypeData() {
    /* XP2 assembly
    0x20f3e60: push   rbx
    0x20f3e61: mov    rbx,rdi
    0x20f3e64: call   1e244e0 <GameCore::AI::GameRequirementAnalysis::AnalysisData::~AnalysisData()@plt>
    0x20f3e69: mov    rdi,rbx
    0x20f3e6c: pop    rbx
    0x20f3e6d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x20f3e60);
}

} // namespace xp2::GameCore::AI
