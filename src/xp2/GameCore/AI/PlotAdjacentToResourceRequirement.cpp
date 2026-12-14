#include "xp2/GameCore/AI/PlotAdjacentToResourceRequirement.hpp"

namespace xp2::GameCore::AI {

// XP2 pending 0x20ee2b0
xp2::Type<"GameCore::AI::GameRequirementAnalysis::DataPtr"> PlotAdjacentToResourceRequirement::InitializeData(const GameEffects::Arguments & arguments, const GameEffects::ArgumentList & newArguments) const {
    /* XP2 assembly
    0x20ee2b0: push   rbp
    0x20ee2b1: push   r14
    0x20ee2b3: push   rbx
    0x20ee2b4: sub    rsp,0x20
    0x20ee2b8: mov    rbp,rsi
    0x20ee2bb: xorps  xmm0,xmm0
    0x20ee2be: movaps XMMWORD PTR [rsp],xmm0
    0x20ee2c2: mov    QWORD PTR [rsp+0x10],0x0
    0x20ee2cb: lea    rbx,[rip+0xd2651b]        # 2e147ed <std::__1::piecewise_construct+0x58>
    0x20ee2d2: mov    rdi,rbx
    0x20ee2d5: call   1efa060 <std::__1::char_traits<char>::length(char const*)@plt>
    0x20ee2da: mov    r14,rsp
    0x20ee2dd: mov    rdi,r14
    0x20ee2e0: mov    rsi,rbx
    0x20ee2e3: mov    rdx,rax
    0x20ee2e6: call   1faa3f0 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::__init(char const*, unsigned long)@plt>
    0x20ee2eb: mov    rdi,rbp
    0x20ee2ee: mov    rsi,r14
    0x20ee2f1: call   1e46080 <std::MSVC2012::Detail::_Hash<std::MSVC2012::Detail::_Umap_traits<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::MSVC2012::Detail::_Uhash_compare<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::MSVC2012::hash<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > >, std::__1::equal_to<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > > >, std::__1::allocator<std::__1::pair<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > > >, false> >::find(std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const&) const@plt>
    0x20ee2f6: mov    rbx,rax
    0x20ee2f9: mov    rdi,rsp
    0x20ee2fc: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x20ee301: mov    rdi,rbp
    0x20ee304: call   1f8c740 <std::MSVC2012::Detail::_Hash<std::MSVC2012::Detail::_Umap_traits<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::MSVC2012::Detail::_Uhash_compare<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::MSVC2012::hash<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > >, std::__1::equal_to<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > > >, std::__1::allocator<std::__1::pair<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > > >, false> >::end() const@plt>
    0x20ee309: cmp    rbx,rax
    0x20ee30c: je     20ee354
    0x20ee30e: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x20ee313: mov    ebp,eax
    0x20ee315: lea    rdx,[rip+0xd2647a]        # 2e14796 <std::__1::piecewise_construct+0x1>
    0x20ee31c: mov    edi,0x10
    0x20ee321: mov    ecx,0x188
    0x20ee326: mov    r8d,0x33
    0x20ee32c: xor    r9d,r9d
    0x20ee32f: mov    esi,ebp
    0x20ee331: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x20ee336: mov    r14,rax
    0x20ee339: mov    rdi,r14
    0x20ee33c: call   1f63690 <GameCore::AI::PlotAdjacentToResourceRequirement::AdjacentResourceData::AdjacentResourceData()@plt>
    0x20ee341: mov    rax,rbx
    0x20ee344: add    rbx,0x28
    0x20ee348: test   BYTE PTR [rax+0x28],0x1
    0x20ee34c: jne    20ee359
    0x20ee34e: add    rbx,0x1
    0x20ee352: jmp    20ee35d
    0x20ee354: xor    r14d,r14d
    0x20ee357: jmp    20ee36c
    0x20ee359: mov    rbx,QWORD PTR [rbx+0x10]
    0x20ee35d: mov    rdi,r14
    0x20ee360: add    rdi,0x8
    0x20ee364: mov    rsi,rbx
    0x20ee367: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x20ee36c: mov    rax,r14
    0x20ee36f: add    rsp,0x20
    0x20ee373: pop    rbx
    0x20ee374: pop    r14
    0x20ee376: pop    rbp
    0x20ee377: ret
    0x20ee378: mov    rbx,rax
    0x20ee37b: lea    rdx,[rip+0xd26414]        # 2e14796 <std::__1::piecewise_construct+0x1>
    0x20ee382: mov    ecx,0x188
    0x20ee387: mov    r8d,0x33
    0x20ee38d: xor    r9d,r9d
    0x20ee390: mov    rdi,r14
    0x20ee393: mov    esi,ebp
    0x20ee395: call   1e29870 <operator delete(void*, int, char const*, int, int, int)@plt>
    0x20ee39a: mov    rdi,rbx
    0x20ee39d: call   1f76d40 <_Unwind_Resume@plt>
    0x20ee3a2: mov    rbx,rax
    0x20ee3a5: mov    rdi,rsp
    0x20ee3a8: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x20ee3ad: mov    rdi,rbx
    0x20ee3b0: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x20ee2b0);
}

// XP2 pending 0x20ee3c0
bool PlotAdjacentToResourceRequirement::MeetsRequirement(GameCore::AI::GameModifierAnalysis & analysis, xp2::Type<"GameCore::AI::GameRequirementAnalysis::DataPtr"> data, GameCore::AI::AiMapChanges & changes) const {
    /* XP2 assembly
    0x20ee3c0: push   rbp
    0x20ee3c1: push   r15
    0x20ee3c3: push   r14
    0x20ee3c5: push   rbx
    0x20ee3c6: sub    rsp,0x48
    0x20ee3ca: mov    r15,rdx
    0x20ee3cd: mov    rbx,rsi
    0x20ee3d0: test   r15,r15
    0x20ee3d3: je     20ee489
    0x20ee3d9: mov    rdi,QWORD PTR [rbx+0x88]
    0x20ee3e0: test   rdi,rdi
    0x20ee3e3: je     20ee489
    0x20ee3e9: call   1fb8a58 <GameCore::Map::Plot::Instance::GetX() const@plt>
    0x20ee3ee: mov    ebp,eax
    0x20ee3f0: mov    rdi,QWORD PTR [rbx+0x88]
    0x20ee3f7: call   1fb8910 <GameCore::Map::Plot::Instance::GetY() const@plt>
    0x20ee3fc: lea    rdi,[rsp+0x38]
    0x20ee401: mov    esi,ebp
    0x20ee403: mov    edx,eax
    0x20ee405: call   1e23f30 <HEXVec_i::HEXVec_i(int, int)@plt>
    0x20ee40a: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x20ee40f: mov    QWORD PTR [rsp+0x10],rax
    0x20ee414: call   1e4bf70 <GameCore::Definitions::GetResourceDefinitions()@plt>
    0x20ee419: mov    r14,rax
    0x20ee41c: add    r15,0x8
    0x20ee420: lea    rbx,[rsp+0x8]
    0x20ee425: mov    rdi,rbx
    0x20ee428: mov    rsi,r15
    0x20ee42b: call   1f8f2f0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x20ee430: mov    BYTE PTR [rsp+0x7],0x0
    0x20ee435: lea    rdi,[rsp+0x18]
    0x20ee43a: mov    rsi,rbx
    0x20ee43d: call   1f8f2f0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x20ee442: mov    QWORD PTR [rsp+0x20],r14
    0x20ee447: lea    rax,[rsp+0x10]
    0x20ee44c: mov    QWORD PTR [rsp+0x28],rax
    0x20ee451: lea    rax,[rsp+0x7]
    0x20ee456: mov    QWORD PTR [rsp+0x30],rax
    0x20ee45b: lea    rdi,[rsp+0x38]
    0x20ee460: lea    rsi,[rsp+0x18]
    0x20ee465: call   20ee4c0 <void Hex::EnumerateNeighborhood<GameCore::AI::PlotAdjacentToResourceRequirement::MeetsRequirement(GameCore::AI::GameModifierAnalysis&, GameCore::AI::GameRequirementAnalysis::AnalysisData const*, Types::Vector<GameCore::AI::AiMapChange, Types::LinearAlloc::Default<1u, 0u> >&) const::$_9>(HEXVec_i const&, unsigned int, GameCore::AI::PlotAdjacentToResourceRequirement::MeetsRequirement(GameCore::AI::GameModifierAnalysis&, GameCore::AI::GameRequirementAnalysis::AnalysisData const*, Types::Vector<GameCore::AI::AiMapChange, Types::LinearAlloc::Default<1u, 0u> >&) const::$_9&)>
    0x20ee46a: mov    bl,BYTE PTR [rsp+0x7]
    0x20ee46e: lea    rdi,[rsp+0x18]
    0x20ee473: call   20ee550 <GameCore::AI::PlotAdjacentToResourceRequirement::MeetsRequirement(GameCore::AI::GameModifierAnalysis&, GameCore::AI::GameRequirementAnalysis::AnalysisData const*, Types::Vector<GameCore::AI::AiMapChange, Types::LinearAlloc::Default<1u, 0u> >&) const::$_9::~$_9()>
    0x20ee478: lea    rdi,[rsp+0x8]
    0x20ee47d: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x20ee482: mov    al,0x1
    0x20ee484: cmp    bl,0x0
    0x20ee487: jne    20ee48b
    0x20ee489: xor    eax,eax
    0x20ee48b: add    rsp,0x48
    0x20ee48f: pop    rbx
    0x20ee490: pop    r14
    0x20ee492: pop    r15
    0x20ee494: pop    rbp
    0x20ee495: ret
    0x20ee496: mov    rbx,rax
    0x20ee499: lea    rdi,[rsp+0x18]
    0x20ee49e: call   20ee550 <GameCore::AI::PlotAdjacentToResourceRequirement::MeetsRequirement(GameCore::AI::GameModifierAnalysis&, GameCore::AI::GameRequirementAnalysis::AnalysisData const*, Types::Vector<GameCore::AI::AiMapChange, Types::LinearAlloc::Default<1u, 0u> >&) const::$_9::~$_9()>
    0x20ee4a3: jmp    20ee4a8
    0x20ee4a5: mov    rbx,rax
    0x20ee4a8: lea    rdi,[rsp+0x8]
    0x20ee4ad: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x20ee4b2: mov    rdi,rbx
    0x20ee4b5: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x20ee3c0);
}

// XP2 pending 0x20ee560
xp2::Type<"GameCore::AI::GameRequirementAnalysis::DataPtr"> PlotAdjacentToResourceRequirement::clone(xp2::Type<"GameCore::AI::GameRequirementAnalysis::DataPtr"> data) const {
    /* XP2 assembly
    0x20ee560: push   rbp
    0x20ee561: push   r14
    0x20ee563: push   rbx
    0x20ee564: mov    rbx,rsi
    0x20ee567: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x20ee56c: mov    r14d,eax
    0x20ee56f: lea    rdx,[rip+0xd26220]        # 2e14796 <std::__1::piecewise_construct+0x1>
    0x20ee576: mov    edi,0x10
    0x20ee57b: mov    ecx,0x1ad
    0x20ee580: mov    r8d,0x33
    0x20ee586: xor    r9d,r9d
    0x20ee589: mov    esi,r14d
    0x20ee58c: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x20ee591: mov    rbp,rax
    0x20ee594: mov    rdi,rbp
    0x20ee597: call   1f63690 <GameCore::AI::PlotAdjacentToResourceRequirement::AdjacentResourceData::AdjacentResourceData()@plt>
    0x20ee59c: add    rbx,0x8
    0x20ee5a0: mov    rdi,rbp
    0x20ee5a3: add    rdi,0x8
    0x20ee5a7: mov    rsi,rbx
    0x20ee5aa: call   1ec8340 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x20ee5af: mov    rax,rbp
    0x20ee5b2: pop    rbx
    0x20ee5b3: pop    r14
    0x20ee5b5: pop    rbp
    0x20ee5b6: ret
    0x20ee5b7: mov    rbx,rax
    0x20ee5ba: lea    rdx,[rip+0xd261d5]        # 2e14796 <std::__1::piecewise_construct+0x1>
    0x20ee5c1: mov    ecx,0x1ad
    0x20ee5c6: mov    r8d,0x33
    0x20ee5cc: xor    r9d,r9d
    0x20ee5cf: mov    rdi,rbp
    0x20ee5d2: mov    esi,r14d
    0x20ee5d5: call   1e29870 <operator delete(void*, int, char const*, int, int, int)@plt>
    0x20ee5da: mov    rdi,rbx
    0x20ee5dd: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x20ee560);
}

// XP2 pending 0x20f3200
PlotAdjacentToResourceRequirement::AdjacentResourceData::AdjacentResourceData() {
    /* XP2 assembly
    0x20f3200: push   r14
    0x20f3202: push   rbx
    0x20f3203: push   rax
    0x20f3204: mov    rbx,rdi
    0x20f3207: call   1e48480 <GameCore::AI::GameRequirementAnalysis::AnalysisData::AnalysisData()@plt>
    0x20f320c: mov    rax,QWORD PTR [rip+0x1a12fdd]        # 3b061f0 <vtable for GameCore::AI::PlotAdjacentToResourceRequirement::AdjacentResourceData+0xf0b08>
    0x20f3213: add    rax,0x10
    0x20f3217: mov    QWORD PTR [rbx],rax
    0x20f321a: lea    rdi,[rbx+0x8]
    0x20f321e: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x20f3223: add    rsp,0x8
    0x20f3227: pop    rbx
    0x20f3228: pop    r14
    0x20f322a: ret
    0x20f322b: mov    r14,rax
    0x20f322e: mov    rdi,rbx
    0x20f3231: call   1e244e0 <GameCore::AI::GameRequirementAnalysis::AnalysisData::~AnalysisData()@plt>
    0x20f3236: mov    rdi,r14
    0x20f3239: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x20f3200);
}

// XP2 pending 0x20f3940
// XP2 pending 0x20f3970
PlotAdjacentToResourceRequirement::AdjacentResourceData::~AdjacentResourceData() {
    /* XP2 assembly
    0x20f3940: push   rbx
    0x20f3941: mov    rbx,rdi
    0x20f3944: mov    rax,QWORD PTR [rip+0x1a128a5]        # 3b061f0 <vtable for GameCore::AI::PlotAdjacentToResourceRequirement::AdjacentResourceData+0xf0b08>
    0x20f394b: add    rax,0x10
    0x20f394f: mov    QWORD PTR [rbx],rax
    0x20f3952: lea    rdi,[rbx+0x8]
    0x20f3956: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x20f395b: mov    rdi,rbx
    0x20f395e: pop    rbx
    0x20f395f: jmp    1e244e0 <GameCore::AI::GameRequirementAnalysis::AnalysisData::~AnalysisData()@plt>
    */
    /* XP2 assembly
    0x20f3970: push   rbx
    0x20f3971: mov    rbx,rdi
    0x20f3974: call   1f301a0 <GameCore::AI::PlotAdjacentToResourceRequirement::AdjacentResourceData::~AdjacentResourceData()@plt>
    0x20f3979: mov    rdi,rbx
    0x20f397c: pop    rbx
    0x20f397d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x20f3940);
}

} // namespace xp2::GameCore::AI
