#include "xp2/GameCore/AI/OpponentPromotionClassRequirement.hpp"

namespace xp2::GameCore::AI {

// XP2 pending 0x20efac0
xp2::Type<"GameCore::AI::GameRequirementAnalysis::DataPtr"> OpponentPromotionClassRequirement::InitializeData(const GameEffects::Arguments & arguments, const GameEffects::ArgumentList & newArguments) const {
    /* XP2 assembly
    0x20efac0: push   rbp
    0x20efac1: push   r14
    0x20efac3: push   rbx
    0x20efac4: sub    rsp,0x20
    0x20efac8: mov    rbp,rsi
    0x20efacb: xorps  xmm0,xmm0
    0x20eface: movaps XMMWORD PTR [rsp],xmm0
    0x20efad2: mov    QWORD PTR [rsp+0x10],0x0
    0x20efadb: lea    rbx,[rip+0xd1b4f4]        # 2e0afd6 <typeinfo name for GameCore::AI::GameCollectionAnalysis+0x236>
    0x20efae2: mov    rdi,rbx
    0x20efae5: call   1efa060 <std::__1::char_traits<char>::length(char const*)@plt>
    0x20efaea: mov    r14,rsp
    0x20efaed: mov    rdi,r14
    0x20efaf0: mov    rsi,rbx
    0x20efaf3: mov    rdx,rax
    0x20efaf6: call   1faa3f0 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::__init(char const*, unsigned long)@plt>
    0x20efafb: mov    rdi,rbp
    0x20efafe: mov    rsi,r14
    0x20efb01: call   1e46080 <std::MSVC2012::Detail::_Hash<std::MSVC2012::Detail::_Umap_traits<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::MSVC2012::Detail::_Uhash_compare<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::MSVC2012::hash<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > >, std::__1::equal_to<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > > >, std::__1::allocator<std::__1::pair<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > > >, false> >::find(std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const&) const@plt>
    0x20efb06: mov    rbx,rax
    0x20efb09: mov    rdi,rsp
    0x20efb0c: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x20efb11: mov    rdi,rbp
    0x20efb14: call   1f8c740 <std::MSVC2012::Detail::_Hash<std::MSVC2012::Detail::_Umap_traits<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::MSVC2012::Detail::_Uhash_compare<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::MSVC2012::hash<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > >, std::__1::equal_to<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > > >, std::__1::allocator<std::__1::pair<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > > >, false> >::end() const@plt>
    0x20efb19: cmp    rbx,rax
    0x20efb1c: je     20efb64
    0x20efb1e: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x20efb23: mov    ebp,eax
    0x20efb25: lea    rdx,[rip+0xd24c6a]        # 2e14796 <std::__1::piecewise_construct+0x1>
    0x20efb2c: mov    edi,0x10
    0x20efb31: mov    ecx,0x3e5
    0x20efb36: mov    r8d,0x33
    0x20efb3c: xor    r9d,r9d
    0x20efb3f: mov    esi,ebp
    0x20efb41: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x20efb46: mov    r14,rax
    0x20efb49: mov    rdi,r14
    0x20efb4c: call   1e1ff50 <GameCore::AI::OpponentPromotionClassRequirement::PromotionClassData::PromotionClassData()@plt>
    0x20efb51: mov    rax,rbx
    0x20efb54: add    rbx,0x28
    0x20efb58: test   BYTE PTR [rax+0x28],0x1
    0x20efb5c: jne    20efb69
    0x20efb5e: add    rbx,0x1
    0x20efb62: jmp    20efb6d
    0x20efb64: xor    r14d,r14d
    0x20efb67: jmp    20efb7c
    0x20efb69: mov    rbx,QWORD PTR [rbx+0x10]
    0x20efb6d: mov    rdi,r14
    0x20efb70: add    rdi,0x8
    0x20efb74: mov    rsi,rbx
    0x20efb77: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x20efb7c: mov    rax,r14
    0x20efb7f: add    rsp,0x20
    0x20efb83: pop    rbx
    0x20efb84: pop    r14
    0x20efb86: pop    rbp
    0x20efb87: ret
    0x20efb88: mov    rbx,rax
    0x20efb8b: lea    rdx,[rip+0xd24c04]        # 2e14796 <std::__1::piecewise_construct+0x1>
    0x20efb92: mov    ecx,0x3e5
    0x20efb97: mov    r8d,0x33
    0x20efb9d: xor    r9d,r9d
    0x20efba0: mov    rdi,r14
    0x20efba3: mov    esi,ebp
    0x20efba5: call   1e29870 <operator delete(void*, int, char const*, int, int, int)@plt>
    0x20efbaa: mov    rdi,rbx
    0x20efbad: call   1f76d40 <_Unwind_Resume@plt>
    0x20efbb2: mov    rbx,rax
    0x20efbb5: mov    rdi,rsp
    0x20efbb8: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x20efbbd: mov    rdi,rbx
    0x20efbc0: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x20efac0);
}

// XP2 pending 0x20efbd0
bool OpponentPromotionClassRequirement::MeetsRequirement(GameCore::AI::GameModifierAnalysis & analysis, xp2::Type<"GameCore::AI::GameRequirementAnalysis::DataPtr"> data, GameCore::AI::AiMapChanges & changes) const {
    /* XP2 assembly
    0x20efbd0: push   r14
    0x20efbd2: push   rbx
    0x20efbd3: push   rax
    0x20efbd4: mov    r14,rdx
    0x20efbd7: mov    rbx,rsi
    0x20efbda: test   r14,r14
    0x20efbdd: je     20efc18
    0x20efbdf: cmp    DWORD PTR [rbx+0x5c],0xffffffff
    0x20efbe3: je     20efc18
    0x20efbe5: call   1e12df0 <GameCore::Definitions::GetUnitDefinitions()@plt>
    0x20efbea: mov    esi,DWORD PTR [rbx+0x5c]
    0x20efbed: mov    rdi,rax
    0x20efbf0: call   1f905f0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::At(unsigned int) const@plt>
    0x20efbf5: test   rax,rax
    0x20efbf8: je     20efc18
    0x20efbfa: mov    rdi,rax
    0x20efbfd: call   1f61e90 <GameCore::Definition::Unit::GetPromotionClass() const@plt>
    0x20efc02: add    r14,0x8
    0x20efc06: mov    rdi,rax
    0x20efc09: mov    rsi,r14
    0x20efc0c: add    rsp,0x8
    0x20efc10: pop    rbx
    0x20efc11: pop    r14
    0x20efc13: jmp    1e62a70 <String::operator==(char const*, String::Base<(String::Encoding)0> const&)@plt>
    0x20efc18: xor    eax,eax
    0x20efc1a: add    rsp,0x8
    0x20efc1e: pop    rbx
    0x20efc1f: pop    r14
    0x20efc21: ret
    */
    xp2::unimplemented(0x20efbd0);
}

// XP2 pending 0x20efc30
xp2::Type<"GameCore::AI::GameRequirementAnalysis::DataPtr"> OpponentPromotionClassRequirement::clone(xp2::Type<"GameCore::AI::GameRequirementAnalysis::DataPtr"> data) const {
    /* XP2 assembly
    0x20efc30: push   rbp
    0x20efc31: push   r14
    0x20efc33: push   rbx
    0x20efc34: mov    rbx,rsi
    0x20efc37: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x20efc3c: mov    r14d,eax
    0x20efc3f: lea    rdx,[rip+0xd24b50]        # 2e14796 <std::__1::piecewise_construct+0x1>
    0x20efc46: mov    edi,0x10
    0x20efc4b: mov    ecx,0x3fd
    0x20efc50: mov    r8d,0x33
    0x20efc56: xor    r9d,r9d
    0x20efc59: mov    esi,r14d
    0x20efc5c: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x20efc61: mov    rbp,rax
    0x20efc64: mov    rdi,rbp
    0x20efc67: call   1e1ff50 <GameCore::AI::OpponentPromotionClassRequirement::PromotionClassData::PromotionClassData()@plt>
    0x20efc6c: add    rbx,0x8
    0x20efc70: mov    rdi,rbp
    0x20efc73: add    rdi,0x8
    0x20efc77: mov    rsi,rbx
    0x20efc7a: call   1ec8340 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x20efc7f: mov    rax,rbp
    0x20efc82: pop    rbx
    0x20efc83: pop    r14
    0x20efc85: pop    rbp
    0x20efc86: ret
    0x20efc87: mov    rbx,rax
    0x20efc8a: lea    rdx,[rip+0xd24b05]        # 2e14796 <std::__1::piecewise_construct+0x1>
    0x20efc91: mov    ecx,0x3fd
    0x20efc96: mov    r8d,0x33
    0x20efc9c: xor    r9d,r9d
    0x20efc9f: mov    rdi,rbp
    0x20efca2: mov    esi,r14d
    0x20efca5: call   1e29870 <operator delete(void*, int, char const*, int, int, int)@plt>
    0x20efcaa: mov    rdi,rbx
    0x20efcad: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x20efc30);
}

// XP2 pending 0x20f33c0
OpponentPromotionClassRequirement::PromotionClassData::PromotionClassData() {
    /* XP2 assembly
    0x20f33c0: push   r14
    0x20f33c2: push   rbx
    0x20f33c3: push   rax
    0x20f33c4: mov    rbx,rdi
    0x20f33c7: call   1e48480 <GameCore::AI::GameRequirementAnalysis::AnalysisData::AnalysisData()@plt>
    0x20f33cc: mov    rax,QWORD PTR [rip+0x1a282dd]        # 3b1b6b0 <vtable for GameCore::AI::OpponentPromotionClassRequirement::PromotionClassData+0x105d88>
    0x20f33d3: add    rax,0x10
    0x20f33d7: mov    QWORD PTR [rbx],rax
    0x20f33da: lea    rdi,[rbx+0x8]
    0x20f33de: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x20f33e3: add    rsp,0x8
    0x20f33e7: pop    rbx
    0x20f33e8: pop    r14
    0x20f33ea: ret
    0x20f33eb: mov    r14,rax
    0x20f33ee: mov    rdi,rbx
    0x20f33f1: call   1e244e0 <GameCore::AI::GameRequirementAnalysis::AnalysisData::~AnalysisData()@plt>
    0x20f33f6: mov    rdi,r14
    0x20f33f9: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x20f33c0);
}

// XP2 pending 0x20f3aa0
// XP2 pending 0x20f3ad0
OpponentPromotionClassRequirement::PromotionClassData::~PromotionClassData() {
    /* XP2 assembly
    0x20f3aa0: push   rbx
    0x20f3aa1: mov    rbx,rdi
    0x20f3aa4: mov    rax,QWORD PTR [rip+0x1a27c05]        # 3b1b6b0 <vtable for GameCore::AI::OpponentPromotionClassRequirement::PromotionClassData+0x105d88>
    0x20f3aab: add    rax,0x10
    0x20f3aaf: mov    QWORD PTR [rbx],rax
    0x20f3ab2: lea    rdi,[rbx+0x8]
    0x20f3ab6: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x20f3abb: mov    rdi,rbx
    0x20f3abe: pop    rbx
    0x20f3abf: jmp    1e244e0 <GameCore::AI::GameRequirementAnalysis::AnalysisData::~AnalysisData()@plt>
    */
    /* XP2 assembly
    0x20f3ad0: push   rbx
    0x20f3ad1: mov    rbx,rdi
    0x20f3ad4: call   1f49260 <GameCore::AI::OpponentPromotionClassRequirement::PromotionClassData::~PromotionClassData()@plt>
    0x20f3ad9: mov    rdi,rbx
    0x20f3adc: pop    rbx
    0x20f3add: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x20f3aa0);
}

} // namespace xp2::GameCore::AI
