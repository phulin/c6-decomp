#include "xp2/GameCore/AI/UnitPromotionClassMatchesRequirement.hpp"

namespace xp2::GameCore::AI {

// XP2 pending 0x20f1e10
xp2::Type<"GameCore::AI::GameRequirementAnalysis::DataPtr"> UnitPromotionClassMatchesRequirement::InitializeData(const GameEffects::Arguments & arguments, const GameEffects::ArgumentList & newArguments) const {
    /* XP2 assembly
    0x20f1e10: push   rbp
    0x20f1e11: push   r14
    0x20f1e13: push   rbx
    0x20f1e14: sub    rsp,0x20
    0x20f1e18: mov    rbp,rsi
    0x20f1e1b: xorps  xmm0,xmm0
    0x20f1e1e: movaps XMMWORD PTR [rsp],xmm0
    0x20f1e22: mov    QWORD PTR [rsp+0x10],0x0
    0x20f1e2b: lea    rbx,[rip+0xd191a4]        # 2e0afd6 <typeinfo name for GameCore::AI::GameCollectionAnalysis+0x236>
    0x20f1e32: mov    rdi,rbx
    0x20f1e35: call   1efa060 <std::__1::char_traits<char>::length(char const*)@plt>
    0x20f1e3a: mov    r14,rsp
    0x20f1e3d: mov    rdi,r14
    0x20f1e40: mov    rsi,rbx
    0x20f1e43: mov    rdx,rax
    0x20f1e46: call   1faa3f0 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::__init(char const*, unsigned long)@plt>
    0x20f1e4b: mov    rdi,rbp
    0x20f1e4e: mov    rsi,r14
    0x20f1e51: call   1e46080 <std::MSVC2012::Detail::_Hash<std::MSVC2012::Detail::_Umap_traits<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::MSVC2012::Detail::_Uhash_compare<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::MSVC2012::hash<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > >, std::__1::equal_to<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > > >, std::__1::allocator<std::__1::pair<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > > >, false> >::find(std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const&) const@plt>
    0x20f1e56: mov    rbx,rax
    0x20f1e59: mov    rdi,rsp
    0x20f1e5c: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x20f1e61: mov    rdi,rbp
    0x20f1e64: call   1f8c740 <std::MSVC2012::Detail::_Hash<std::MSVC2012::Detail::_Umap_traits<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::MSVC2012::Detail::_Uhash_compare<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::MSVC2012::hash<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > >, std::__1::equal_to<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > > >, std::__1::allocator<std::__1::pair<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > > >, false> >::end() const@plt>
    0x20f1e69: cmp    rbx,rax
    0x20f1e6c: je     20f1eb4
    0x20f1e6e: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x20f1e73: mov    ebp,eax
    0x20f1e75: lea    rdx,[rip+0xd2291a]        # 2e14796 <std::__1::piecewise_construct+0x1>
    0x20f1e7c: mov    edi,0x10
    0x20f1e81: mov    ecx,0x6be
    0x20f1e86: mov    r8d,0x33
    0x20f1e8c: xor    r9d,r9d
    0x20f1e8f: mov    esi,ebp
    0x20f1e91: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x20f1e96: mov    r14,rax
    0x20f1e99: mov    rdi,r14
    0x20f1e9c: call   1ea9bf0 <GameCore::AI::UnitPromotionClassMatchesRequirement::PromotionClassData::PromotionClassData()@plt>
    0x20f1ea1: mov    rax,rbx
    0x20f1ea4: add    rbx,0x28
    0x20f1ea8: test   BYTE PTR [rax+0x28],0x1
    0x20f1eac: jne    20f1eb9
    0x20f1eae: add    rbx,0x1
    0x20f1eb2: jmp    20f1ebd
    0x20f1eb4: xor    r14d,r14d
    0x20f1eb7: jmp    20f1ecc
    0x20f1eb9: mov    rbx,QWORD PTR [rbx+0x10]
    0x20f1ebd: mov    rdi,r14
    0x20f1ec0: add    rdi,0x8
    0x20f1ec4: mov    rsi,rbx
    0x20f1ec7: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x20f1ecc: mov    rax,r14
    0x20f1ecf: add    rsp,0x20
    0x20f1ed3: pop    rbx
    0x20f1ed4: pop    r14
    0x20f1ed6: pop    rbp
    0x20f1ed7: ret
    0x20f1ed8: mov    rbx,rax
    0x20f1edb: lea    rdx,[rip+0xd228b4]        # 2e14796 <std::__1::piecewise_construct+0x1>
    0x20f1ee2: mov    ecx,0x6be
    0x20f1ee7: mov    r8d,0x33
    0x20f1eed: xor    r9d,r9d
    0x20f1ef0: mov    rdi,r14
    0x20f1ef3: mov    esi,ebp
    0x20f1ef5: call   1e29870 <operator delete(void*, int, char const*, int, int, int)@plt>
    0x20f1efa: mov    rdi,rbx
    0x20f1efd: call   1f76d40 <_Unwind_Resume@plt>
    0x20f1f02: mov    rbx,rax
    0x20f1f05: mov    rdi,rsp
    0x20f1f08: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x20f1f0d: mov    rdi,rbx
    0x20f1f10: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x20f1e10);
}

// XP2 pending 0x20f1f20
bool UnitPromotionClassMatchesRequirement::MeetsRequirement(GameCore::AI::GameModifierAnalysis & analysis, xp2::Type<"GameCore::AI::GameRequirementAnalysis::DataPtr"> data, GameCore::AI::AiMapChanges & changes) const {
    /* XP2 assembly
    0x20f1f20: push   r15
    0x20f1f22: push   r14
    0x20f1f24: push   rbx
    0x20f1f25: mov    r14,rdx
    0x20f1f28: mov    rbx,rsi
    0x20f1f2b: test   r14,r14
    0x20f1f2e: je     20f1f80
    0x20f1f30: mov    rax,QWORD PTR [rbx+0x90]
    0x20f1f37: test   rax,rax
    0x20f1f3a: je     20f1f80
    0x20f1f3c: call   1e12df0 <GameCore::Definitions::GetUnitDefinitions()@plt>
    0x20f1f41: mov    r15,rax
    0x20f1f44: mov    rdi,QWORD PTR [rbx+0x90]
    0x20f1f4b: call   1e0fc50 <GameCore::Unit::IInstance::GetType() const@plt>
    0x20f1f50: mov    rdi,r15
    0x20f1f53: mov    esi,eax
    0x20f1f55: call   1f905f0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::At(unsigned int) const@plt>
    0x20f1f5a: test   r14,r14
    0x20f1f5d: je     20f1f89
    0x20f1f5f: test   rax,rax
    0x20f1f62: je     20f1f89
    0x20f1f64: add    r14,0x8
    0x20f1f68: mov    rdi,rax
    0x20f1f6b: call   1f61e90 <GameCore::Definition::Unit::GetPromotionClass() const@plt>
    0x20f1f70: mov    rdi,r14
    0x20f1f73: mov    rsi,rax
    0x20f1f76: pop    rbx
    0x20f1f77: pop    r14
    0x20f1f79: pop    r15
    0x20f1f7b: jmp    1e00c30 <String::Base<(String::Encoding)0>::Equals(char const*) const@plt>
    0x20f1f80: mov    al,0x1
    0x20f1f82: cmp    QWORD PTR [rbx+0x70],0x0
    0x20f1f87: jne    20f1f8b
    0x20f1f89: xor    eax,eax
    0x20f1f8b: pop    rbx
    0x20f1f8c: pop    r14
    0x20f1f8e: pop    r15
    0x20f1f90: ret
    */
    xp2::unimplemented(0x20f1f20);
}

// XP2 pending 0x20f1fa0
xp2::Type<"GameCore::AI::GameRequirementAnalysis::DataPtr"> UnitPromotionClassMatchesRequirement::clone(xp2::Type<"GameCore::AI::GameRequirementAnalysis::DataPtr"> data) const {
    /* XP2 assembly
    0x20f1fa0: push   rbp
    0x20f1fa1: push   r14
    0x20f1fa3: push   rbx
    0x20f1fa4: mov    rbx,rsi
    0x20f1fa7: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x20f1fac: mov    r14d,eax
    0x20f1faf: lea    rdx,[rip+0xd227e0]        # 2e14796 <std::__1::piecewise_construct+0x1>
    0x20f1fb6: mov    edi,0x10
    0x20f1fbb: mov    ecx,0x6db
    0x20f1fc0: mov    r8d,0x33
    0x20f1fc6: xor    r9d,r9d
    0x20f1fc9: mov    esi,r14d
    0x20f1fcc: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x20f1fd1: mov    rbp,rax
    0x20f1fd4: mov    rdi,rbp
    0x20f1fd7: call   1ea9bf0 <GameCore::AI::UnitPromotionClassMatchesRequirement::PromotionClassData::PromotionClassData()@plt>
    0x20f1fdc: add    rbx,0x8
    0x20f1fe0: mov    rdi,rbp
    0x20f1fe3: add    rdi,0x8
    0x20f1fe7: mov    rsi,rbx
    0x20f1fea: call   1ec8340 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x20f1fef: mov    rax,rbp
    0x20f1ff2: pop    rbx
    0x20f1ff3: pop    r14
    0x20f1ff5: pop    rbp
    0x20f1ff6: ret
    0x20f1ff7: mov    rbx,rax
    0x20f1ffa: lea    rdx,[rip+0xd22795]        # 2e14796 <std::__1::piecewise_construct+0x1>
    0x20f2001: mov    ecx,0x6db
    0x20f2006: mov    r8d,0x33
    0x20f200c: xor    r9d,r9d
    0x20f200f: mov    rdi,rbp
    0x20f2012: mov    esi,r14d
    0x20f2015: call   1e29870 <operator delete(void*, int, char const*, int, int, int)@plt>
    0x20f201a: mov    rdi,rbx
    0x20f201d: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x20f1fa0);
}

// XP2 pending 0x20f3760
UnitPromotionClassMatchesRequirement::PromotionClassData::PromotionClassData() {
    /* XP2 assembly
    0x20f3760: push   r14
    0x20f3762: push   rbx
    0x20f3763: push   rax
    0x20f3764: mov    rbx,rdi
    0x20f3767: call   1e48480 <GameCore::AI::GameRequirementAnalysis::AnalysisData::AnalysisData()@plt>
    0x20f376c: mov    rax,QWORD PTR [rip+0x1a26ead]        # 3b1a620 <vtable for GameCore::AI::UnitPromotionClassMatchesRequirement::PromotionClassData+0x104938>
    0x20f3773: add    rax,0x10
    0x20f3777: mov    QWORD PTR [rbx],rax
    0x20f377a: lea    rdi,[rbx+0x8]
    0x20f377e: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x20f3783: add    rsp,0x8
    0x20f3787: pop    rbx
    0x20f3788: pop    r14
    0x20f378a: ret
    0x20f378b: mov    r14,rax
    0x20f378e: mov    rdi,rbx
    0x20f3791: call   1e244e0 <GameCore::AI::GameRequirementAnalysis::AnalysisData::~AnalysisData()@plt>
    0x20f3796: mov    rdi,r14
    0x20f3799: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x20f3760);
}

// XP2 pending 0x20f3dc0
// XP2 pending 0x20f3df0
UnitPromotionClassMatchesRequirement::PromotionClassData::~PromotionClassData() {
    /* XP2 assembly
    0x20f3dc0: push   rbx
    0x20f3dc1: mov    rbx,rdi
    0x20f3dc4: mov    rax,QWORD PTR [rip+0x1a26855]        # 3b1a620 <vtable for GameCore::AI::UnitPromotionClassMatchesRequirement::PromotionClassData+0x104938>
    0x20f3dcb: add    rax,0x10
    0x20f3dcf: mov    QWORD PTR [rbx],rax
    0x20f3dd2: lea    rdi,[rbx+0x8]
    0x20f3dd6: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x20f3ddb: mov    rdi,rbx
    0x20f3dde: pop    rbx
    0x20f3ddf: jmp    1e244e0 <GameCore::AI::GameRequirementAnalysis::AnalysisData::~AnalysisData()@plt>
    */
    /* XP2 assembly
    0x20f3df0: push   rbx
    0x20f3df1: mov    rbx,rdi
    0x20f3df4: call   1fb6220 <GameCore::AI::UnitPromotionClassMatchesRequirement::PromotionClassData::~PromotionClassData()@plt>
    0x20f3df9: mov    rdi,rbx
    0x20f3dfc: pop    rbx
    0x20f3dfd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x20f3dc0);
}

} // namespace xp2::GameCore::AI
