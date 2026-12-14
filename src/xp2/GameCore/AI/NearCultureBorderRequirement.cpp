#include "xp2/GameCore/AI/NearCultureBorderRequirement.hpp"

namespace xp2::GameCore::AI {

// XP2 pending 0x20ef590
xp2::Type<"GameCore::AI::GameRequirementAnalysis::DataPtr"> NearCultureBorderRequirement::InitializeData(const GameEffects::Arguments & arguments, const GameEffects::ArgumentList & newArguments) const {
    /* XP2 assembly
    0x20ef590: push   r15
    0x20ef592: push   r14
    0x20ef594: push   r13
    0x20ef596: push   r12
    0x20ef598: push   rbx
    0x20ef599: sub    rsp,0x20
    0x20ef59d: mov    rbx,rsi
    0x20ef5a0: xorps  xmm0,xmm0
    0x20ef5a3: movaps XMMWORD PTR [rsp],xmm0
    0x20ef5a7: mov    QWORD PTR [rsp+0x10],0x0
    0x20ef5b0: lea    r14,[rip+0xd25253]        # 2e1480a <std::__1::piecewise_construct+0x75>
    0x20ef5b7: mov    rdi,r14
    0x20ef5ba: call   1efa060 <std::__1::char_traits<char>::length(char const*)@plt>
    0x20ef5bf: mov    r15,rsp
    0x20ef5c2: mov    rdi,r15
    0x20ef5c5: mov    rsi,r14
    0x20ef5c8: mov    rdx,rax
    0x20ef5cb: call   1faa3f0 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::__init(char const*, unsigned long)@plt>
    0x20ef5d0: mov    rdi,rbx
    0x20ef5d3: mov    rsi,r15
    0x20ef5d6: call   1e46080 <std::MSVC2012::Detail::_Hash<std::MSVC2012::Detail::_Umap_traits<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::MSVC2012::Detail::_Uhash_compare<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::MSVC2012::hash<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > >, std::__1::equal_to<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > > >, std::__1::allocator<std::__1::pair<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > > >, false> >::find(std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const&) const@plt>
    0x20ef5db: mov    r12,rax
    0x20ef5de: mov    rdi,rsp
    0x20ef5e1: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x20ef5e6: xorps  xmm0,xmm0
    0x20ef5e9: movaps XMMWORD PTR [rsp],xmm0
    0x20ef5ed: mov    QWORD PTR [rsp+0x10],0x0
    0x20ef5f6: lea    r14,[rip+0xd2521d]        # 2e1481a <std::__1::piecewise_construct+0x85>
    0x20ef5fd: mov    rdi,r14
    0x20ef600: call   1efa060 <std::__1::char_traits<char>::length(char const*)@plt>
    0x20ef605: mov    r15,rsp
    0x20ef608: mov    rdi,r15
    0x20ef60b: mov    rsi,r14
    0x20ef60e: mov    rdx,rax
    0x20ef611: call   1faa3f0 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::__init(char const*, unsigned long)@plt>
    0x20ef616: mov    rdi,rbx
    0x20ef619: mov    rsi,r15
    0x20ef61c: call   1e46080 <std::MSVC2012::Detail::_Hash<std::MSVC2012::Detail::_Umap_traits<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::MSVC2012::Detail::_Uhash_compare<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::MSVC2012::hash<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > >, std::__1::equal_to<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > > >, std::__1::allocator<std::__1::pair<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > > >, false> >::find(std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const&) const@plt>
    0x20ef621: mov    r14,rax
    0x20ef624: mov    rdi,rsp
    0x20ef627: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x20ef62c: mov    rdi,rbx
    0x20ef62f: call   1f8c740 <std::MSVC2012::Detail::_Hash<std::MSVC2012::Detail::_Umap_traits<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::MSVC2012::Detail::_Uhash_compare<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::MSVC2012::hash<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > >, std::__1::equal_to<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > > >, std::__1::allocator<std::__1::pair<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > > >, false> >::end() const@plt>
    0x20ef634: cmp    r12,rax
    0x20ef637: je     20ef68d
    0x20ef639: mov    rdi,rbx
    0x20ef63c: call   1f8c740 <std::MSVC2012::Detail::_Hash<std::MSVC2012::Detail::_Umap_traits<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::MSVC2012::Detail::_Uhash_compare<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::MSVC2012::hash<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > >, std::__1::equal_to<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > > >, std::__1::allocator<std::__1::pair<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > > >, false> >::end() const@plt>
    0x20ef641: cmp    r14,rax
    0x20ef644: je     20ef68d
    0x20ef646: mov    rbx,r12
    0x20ef649: mov    r13,r14
    0x20ef64c: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x20ef651: lea    rdx,[rip+0xd2513e]        # 2e14796 <std::__1::piecewise_construct+0x1>
    0x20ef658: mov    edi,0x10
    0x20ef65d: mov    ecx,0x389
    0x20ef662: mov    r8d,0x33
    0x20ef668: xor    r9d,r9d
    0x20ef66b: mov    esi,eax
    0x20ef66d: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x20ef672: mov    r15,rax
    0x20ef675: mov    rdi,r15
    0x20ef678: call   1f7b5e0 <GameCore::AI::NearCultureBorderRequirement::CultureBorderData::CultureBorderData()@plt>
    0x20ef67d: add    r12,0x28
    0x20ef681: test   BYTE PTR [rbx+0x28],0x1
    0x20ef685: jne    20ef692
    0x20ef687: add    r12,0x1
    0x20ef68b: jmp    20ef697
    0x20ef68d: xor    r15d,r15d
    0x20ef690: jmp    20ef6d2
    0x20ef692: mov    r12,QWORD PTR [r12+0x10]
    0x20ef697: xor    esi,esi
    0x20ef699: mov    edx,0xa
    0x20ef69e: mov    rdi,r12
    0x20ef6a1: call   1f3d7d0 <Platform::strtol(char const*, char**, int)@plt>
    0x20ef6a6: mov    DWORD PTR [r15+0x8],eax
    0x20ef6aa: add    r14,0x28
    0x20ef6ae: test   BYTE PTR [r13+0x28],0x1
    0x20ef6b3: jne    20ef6bb
    0x20ef6b5: add    r14,0x1
    0x20ef6b9: jmp    20ef6bf
    0x20ef6bb: mov    r14,QWORD PTR [r14+0x10]
    0x20ef6bf: xor    esi,esi
    0x20ef6c1: mov    edx,0xa
    0x20ef6c6: mov    rdi,r14
    0x20ef6c9: call   1f3d7d0 <Platform::strtol(char const*, char**, int)@plt>
    0x20ef6ce: mov    DWORD PTR [r15+0xc],eax
    0x20ef6d2: mov    rax,r15
    0x20ef6d5: add    rsp,0x20
    0x20ef6d9: pop    rbx
    0x20ef6da: pop    r12
    0x20ef6dc: pop    r13
    0x20ef6de: pop    r14
    0x20ef6e0: pop    r15
    0x20ef6e2: ret
    0x20ef6e3: jmp    20ef6e5
    0x20ef6e5: mov    rbx,rax
    0x20ef6e8: mov    rdi,rsp
    0x20ef6eb: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x20ef6f0: mov    rdi,rbx
    0x20ef6f3: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x20ef590);
}

// XP2 pending 0x20ef700
bool NearCultureBorderRequirement::MeetsRequirement(GameCore::AI::GameModifierAnalysis & analysis, xp2::Type<"GameCore::AI::GameRequirementAnalysis::DataPtr"> data, GameCore::AI::AiMapChanges & changes) const {
    /* XP2 assembly
    0x20ef700: push   rbp
    0x20ef701: push   r15
    0x20ef703: push   r14
    0x20ef705: push   r13
    0x20ef707: push   r12
    0x20ef709: push   rbx
    0x20ef70a: sub    rsp,0x48
    0x20ef70e: mov    QWORD PTR [rsp+0x8],rdx
    0x20ef713: mov    rbx,rsi
    0x20ef716: cmp    QWORD PTR [rbx+0x80],0x0
    0x20ef71e: je     20ef83a
    0x20ef724: cmp    QWORD PTR [rsp+0x8],0x0
    0x20ef72a: je     20ef83a
    0x20ef730: cmp    DWORD PTR [rbx+0x40],0xffffffff
    0x20ef734: je     20ef83a
    0x20ef73a: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x20ef73f: mov    QWORD PTR [rsp+0x18],rax
    0x20ef744: mov    rdi,QWORD PTR [rbx+0x80]
    0x20ef74b: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x20ef750: mov    r13d,eax
    0x20ef753: mov    rdi,QWORD PTR [rbx+0x80]
    0x20ef75a: call   1e1c4f0 <GameCore::Player::Instance::GetTargets() const@plt>
    0x20ef75f: mov    rdi,rax
    0x20ef762: call   1ef03a0 <GameCore::AI::Targets::GetKnowledgeBase() const@plt>
    0x20ef767: mov    esi,DWORD PTR [rbx+0x40]
    0x20ef76a: mov    rdi,rax
    0x20ef76d: call   1e32040 <GameCore::AI::CivKnowledge::GetArmyKnowledge(GameCore::PlayerTypes) const@plt>
    0x20ef772: mov    rbp,rax
    0x20ef775: mov    rdi,rbp
    0x20ef778: call   1e9fc80 <GameCore::AI::ArmyKnowledge::begin() const@plt>
    0x20ef77d: mov    rbx,rax
    0x20ef780: mov    rdi,rbp
    0x20ef783: call   1e25620 <GameCore::AI::ArmyKnowledge::end() const@plt>
    0x20ef788: mov    QWORD PTR [rsp+0x10],rax
    0x20ef78d: xor    r15d,r15d
    0x20ef790: cmp    rbx,rax
    0x20ef793: je     20ef82d
    0x20ef799: lea    rbp,[rsp+0x38]
    0x20ef79e: xchg   ax,ax
    0x20ef7a0: mov    rdi,rbx
    0x20ef7a3: call   1e55300 <Types::Vector<GameCore::AI::UnitInfo, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x20ef7a8: mov    r12,rax
    0x20ef7ab: mov    rdi,rbx
    0x20ef7ae: call   1e047d0 <Types::Vector<GameCore::AI::UnitInfo, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x20ef7b3: mov    r14,rax
    0x20ef7b6: cmp    r12,r14
    0x20ef7b9: je     20ef81e
    0x20ef7bb: nop    DWORD PTR [rax+rax*1+0x0]
    0x20ef7c0: cmp    DWORD PTR [r12+0xc],0x2
    0x20ef7c6: ja     20ef815
    0x20ef7c8: mov    esi,DWORD PTR [r12+0x10]
    0x20ef7cd: mov    edx,DWORD PTR [r12+0x14]
    0x20ef7d2: mov    rdi,rbp
    0x20ef7d5: call   1e23f30 <HEXVec_i::HEXVec_i(int, int)@plt>
    0x20ef7da: mov    BYTE PTR [rsp+0x7],0x0
    0x20ef7df: lea    rax,[rsp+0x7]
    0x20ef7e4: mov    QWORD PTR [rsp+0x20],rax
    0x20ef7e9: mov    rax,QWORD PTR [rsp+0x18]
    0x20ef7ee: mov    QWORD PTR [rsp+0x28],rax
    0x20ef7f3: mov    DWORD PTR [rsp+0x30],r13d
    0x20ef7f8: mov    rax,QWORD PTR [rsp+0x8]
    0x20ef7fd: mov    esi,DWORD PTR [rax+0x8]
    0x20ef800: mov    rdi,rbp
    0x20ef803: lea    rdx,[rsp+0x20]
    0x20ef808: call   20ef850 <void Hex::EnumerateNeighborhood<GameCore::AI::NearCultureBorderRequirement::MeetsRequirement(GameCore::AI::GameModifierAnalysis&, GameCore::AI::GameRequirementAnalysis::AnalysisData const*, Types::Vector<GameCore::AI::AiMapChange, Types::LinearAlloc::Default<1u, 0u> >&) const::$_11>(HEXVec_i const&, unsigned int, GameCore::AI::NearCultureBorderRequirement::MeetsRequirement(GameCore::AI::GameModifierAnalysis&, GameCore::AI::GameRequirementAnalysis::AnalysisData const*, Types::Vector<GameCore::AI::AiMapChange, Types::LinearAlloc::Default<1u, 0u> >&) const::$_11&)>
    0x20ef80d: movzx  eax,BYTE PTR [rsp+0x7]
    0x20ef812: add    r15d,eax
    0x20ef815: add    r12,0x20
    0x20ef819: cmp    r14,r12
    0x20ef81c: jne    20ef7c0
    0x20ef81e: add    rbx,0x18
    0x20ef822: cmp    rbx,QWORD PTR [rsp+0x10]
    0x20ef827: jne    20ef7a0
    0x20ef82d: mov    al,0x1
    0x20ef82f: mov    rcx,QWORD PTR [rsp+0x8]
    0x20ef834: cmp    r15d,DWORD PTR [rcx+0xc]
    0x20ef838: jge    20ef83c
    0x20ef83a: xor    eax,eax
    0x20ef83c: add    rsp,0x48
    0x20ef840: pop    rbx
    0x20ef841: pop    r12
    0x20ef843: pop    r13
    0x20ef845: pop    r14
    0x20ef847: pop    r15
    0x20ef849: pop    rbp
    0x20ef84a: ret
    */
    xp2::unimplemented(0x20ef700);
}

// XP2 pending 0x20ef9e0
xp2::Type<"GameCore::AI::GameRequirementAnalysis::DataPtr"> NearCultureBorderRequirement::clone(xp2::Type<"GameCore::AI::GameRequirementAnalysis::DataPtr"> data) const {
    /* XP2 assembly
    0x20ef9e0: push   r14
    0x20ef9e2: push   rbx
    0x20ef9e3: push   rax
    0x20ef9e4: mov    r14,rsi
    0x20ef9e7: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x20ef9ec: lea    rdx,[rip+0xd24da3]        # 2e14796 <std::__1::piecewise_construct+0x1>
    0x20ef9f3: mov    edi,0x10
    0x20ef9f8: mov    ecx,0x3ba
    0x20ef9fd: mov    r8d,0x33
    0x20efa03: xor    r9d,r9d
    0x20efa06: mov    esi,eax
    0x20efa08: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x20efa0d: mov    rbx,rax
    0x20efa10: mov    rdi,rbx
    0x20efa13: call   1f7b5e0 <GameCore::AI::NearCultureBorderRequirement::CultureBorderData::CultureBorderData()@plt>
    0x20efa18: mov    eax,DWORD PTR [r14+0x8]
    0x20efa1c: mov    DWORD PTR [rbx+0x8],eax
    0x20efa1f: mov    eax,DWORD PTR [r14+0xc]
    0x20efa23: mov    DWORD PTR [rbx+0xc],eax
    0x20efa26: mov    rax,rbx
    0x20efa29: add    rsp,0x8
    0x20efa2d: pop    rbx
    0x20efa2e: pop    r14
    0x20efa30: ret
    */
    xp2::unimplemented(0x20ef9e0);
}

// XP2 pending 0x20f3370
NearCultureBorderRequirement::CultureBorderData::CultureBorderData() {
    /* XP2 assembly
    0x20f3370: push   rbx
    0x20f3371: mov    rbx,rdi
    0x20f3374: call   1e48480 <GameCore::AI::GameRequirementAnalysis::AnalysisData::AnalysisData()@plt>
    0x20f3379: mov    rax,QWORD PTR [rip+0x1a166c0]        # 3b09a40 <vtable for GameCore::AI::NearCultureBorderRequirement::CultureBorderData+0xf4158>
    0x20f3380: add    rax,0x10
    0x20f3384: mov    QWORD PTR [rbx],rax
    0x20f3387: pop    rbx
    0x20f3388: ret
    */
    xp2::unimplemented(0x20f3370);
}

// XP2 pending 0x20f3a80
NearCultureBorderRequirement::CultureBorderData::~CultureBorderData() {
    /* XP2 assembly
    0x20f3a80: push   rbx
    0x20f3a81: mov    rbx,rdi
    0x20f3a84: call   1e244e0 <GameCore::AI::GameRequirementAnalysis::AnalysisData::~AnalysisData()@plt>
    0x20f3a89: mov    rdi,rbx
    0x20f3a8c: pop    rbx
    0x20f3a8d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x20f3a80);
}

} // namespace xp2::GameCore::AI
