#include "xp2/GameCore/AI/PlayerGaveInfluenceRequirement.hpp"

namespace xp2::GameCore::AI {

// XP2 pending 0x20f0720
xp2::Type<"GameCore::AI::GameRequirementAnalysis::DataPtr"> PlayerGaveInfluenceRequirement::InitializeData(const GameEffects::Arguments & arguments, const GameEffects::ArgumentList & newArguments) const {
    /* XP2 assembly
    0x20f0720: push   r15
    0x20f0722: push   r14
    0x20f0724: push   rbx
    0x20f0725: sub    rsp,0x20
    0x20f0729: mov    r14,rsi
    0x20f072c: xorps  xmm0,xmm0
    0x20f072f: movaps XMMWORD PTR [rsp],xmm0
    0x20f0733: mov    QWORD PTR [rsp+0x10],0x0
    0x20f073c: lea    rbx,[rip+0xd240e0]        # 2e14823 <std::__1::piecewise_construct+0x8e>
    0x20f0743: mov    rdi,rbx
    0x20f0746: call   1efa060 <std::__1::char_traits<char>::length(char const*)@plt>
    0x20f074b: mov    r15,rsp
    0x20f074e: mov    rdi,r15
    0x20f0751: mov    rsi,rbx
    0x20f0754: mov    rdx,rax
    0x20f0757: call   1faa3f0 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::__init(char const*, unsigned long)@plt>
    0x20f075c: mov    rdi,r14
    0x20f075f: mov    rsi,r15
    0x20f0762: call   1e46080 <std::MSVC2012::Detail::_Hash<std::MSVC2012::Detail::_Umap_traits<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::MSVC2012::Detail::_Uhash_compare<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::MSVC2012::hash<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > >, std::__1::equal_to<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > > >, std::__1::allocator<std::__1::pair<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > > >, false> >::find(std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const&) const@plt>
    0x20f0767: mov    r15,rax
    0x20f076a: mov    rdi,rsp
    0x20f076d: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x20f0772: mov    rdi,r14
    0x20f0775: call   1f8c740 <std::MSVC2012::Detail::_Hash<std::MSVC2012::Detail::_Umap_traits<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::MSVC2012::Detail::_Uhash_compare<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::MSVC2012::hash<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > >, std::__1::equal_to<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > > >, std::__1::allocator<std::__1::pair<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > > >, false> >::end() const@plt>
    0x20f077a: cmp    r15,rax
    0x20f077d: je     20f07c2
    0x20f077f: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x20f0784: lea    rdx,[rip+0xd2400b]        # 2e14796 <std::__1::piecewise_construct+0x1>
    0x20f078b: mov    edi,0x10
    0x20f0790: mov    ecx,0x4f3
    0x20f0795: mov    r8d,0x33
    0x20f079b: xor    r9d,r9d
    0x20f079e: mov    esi,eax
    0x20f07a0: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x20f07a5: mov    rbx,rax
    0x20f07a8: mov    rdi,rbx
    0x20f07ab: call   1efba10 <GameCore::AI::PlayerGaveInfluenceRequirement::InfluenceTypeData::InfluenceTypeData()@plt>
    0x20f07b0: add    r15,0x28
    0x20f07b4: lea    rsi,[rbx+0x8]
    0x20f07b8: mov    rdi,r15
    0x20f07bb: call   1e99dc0 <GameEffects::LexicalConversion::Convert(std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const&, int&)@plt>
    0x20f07c0: jmp    20f07c4
    0x20f07c2: xor    ebx,ebx
    0x20f07c4: mov    rax,rbx
    0x20f07c7: add    rsp,0x20
    0x20f07cb: pop    rbx
    0x20f07cc: pop    r14
    0x20f07ce: pop    r15
    0x20f07d0: ret
    0x20f07d1: mov    rbx,rax
    0x20f07d4: mov    rdi,rsp
    0x20f07d7: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x20f07dc: mov    rdi,rbx
    0x20f07df: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x20f0720);
}

// XP2 pending 0x20f07f0
bool PlayerGaveInfluenceRequirement::MeetsRequirement(GameCore::AI::GameModifierAnalysis & analysis, xp2::Type<"GameCore::AI::GameRequirementAnalysis::DataPtr"> data, GameCore::AI::AiMapChanges & changes) const {
    /* XP2 assembly
    0x20f07f0: push   rbp
    0x20f07f1: push   r14
    0x20f07f3: push   rbx
    0x20f07f4: mov    r14,rdx
    0x20f07f7: mov    rbx,rsi
    0x20f07fa: cmp    DWORD PTR [rbx+0x40],0xffffffff
    0x20f07fe: je     20f0852
    0x20f0800: xor    eax,eax
    0x20f0802: test   r14,r14
    0x20f0805: je     20f0854
    0x20f0807: mov    rcx,QWORD PTR [rbx+0x80]
    0x20f080e: test   rcx,rcx
    0x20f0811: je     20f0854
    0x20f0813: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x20f0818: mov    esi,DWORD PTR [rbx+0x40]
    0x20f081b: mov    rdi,rax
    0x20f081e: call   1e97ac0 <GameCore::Player::Manager::GetPlayer(GameCore::PlayerTypes)@plt>
    0x20f0823: mov    ebp,DWORD PTR [r14+0x8]
    0x20f0827: mov    rdi,rax
    0x20f082a: call   1e05e60 <GameCore::Player::Instance::GetInfluence() const@plt>
    0x20f082f: mov    r14,rax
    0x20f0832: mov    rdi,QWORD PTR [rbx+0x80]
    0x20f0839: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x20f083e: mov    rdi,r14
    0x20f0841: mov    esi,eax
    0x20f0843: call   1fb9078 <GameCore::Player::Influence::GetTokensReceived(GameCore::PlayerTypes) const@plt>
    0x20f0848: add    eax,DWORD PTR [rbx+0x8]
    0x20f084b: cmp    ebp,eax
    0x20f084d: setle  al
    0x20f0850: jmp    20f0854
    0x20f0852: xor    eax,eax
    0x20f0854: pop    rbx
    0x20f0855: pop    r14
    0x20f0857: pop    rbp
    0x20f0858: ret
    */
    xp2::unimplemented(0x20f07f0);
}

// XP2 pending 0x20f0860
xp2::Type<"GameCore::AI::GameRequirementAnalysis::DataPtr"> PlayerGaveInfluenceRequirement::clone(xp2::Type<"GameCore::AI::GameRequirementAnalysis::DataPtr"> data) const {
    /* XP2 assembly
    0x20f0860: push   r14
    0x20f0862: push   rbx
    0x20f0863: push   rax
    0x20f0864: mov    r14,rsi
    0x20f0867: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x20f086c: lea    rdx,[rip+0xd23f23]        # 2e14796 <std::__1::piecewise_construct+0x1>
    0x20f0873: mov    edi,0x10
    0x20f0878: mov    ecx,0x506
    0x20f087d: mov    r8d,0x33
    0x20f0883: xor    r9d,r9d
    0x20f0886: mov    esi,eax
    0x20f0888: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x20f088d: mov    rbx,rax
    0x20f0890: mov    rdi,rbx
    0x20f0893: call   1efba10 <GameCore::AI::PlayerGaveInfluenceRequirement::InfluenceTypeData::InfluenceTypeData()@plt>
    0x20f0898: mov    eax,DWORD PTR [r14+0x8]
    0x20f089c: mov    DWORD PTR [rbx+0x8],eax
    0x20f089f: mov    rax,rbx
    0x20f08a2: add    rsp,0x8
    0x20f08a6: pop    rbx
    0x20f08a7: pop    r14
    0x20f08a9: ret
    */
    xp2::unimplemented(0x20f0860);
}

// XP2 pending 0x20f34f0
PlayerGaveInfluenceRequirement::InfluenceTypeData::InfluenceTypeData() {
    /* XP2 assembly
    0x20f34f0: push   rbx
    0x20f34f1: mov    rbx,rdi
    0x20f34f4: call   1e48480 <GameCore::AI::GameRequirementAnalysis::AnalysisData::AnalysisData()@plt>
    0x20f34f9: mov    rax,QWORD PTR [rip+0x1a2b620]        # 3b1eb20 <vtable for GameCore::AI::PlayerGaveInfluenceRequirement::InfluenceTypeData+0x109078>
    0x20f3500: add    rax,0x10
    0x20f3504: mov    QWORD PTR [rbx],rax
    0x20f3507: pop    rbx
    0x20f3508: ret
    */
    xp2::unimplemented(0x20f34f0);
}

// XP2 pending 0x20f3bc0
PlayerGaveInfluenceRequirement::InfluenceTypeData::~InfluenceTypeData() {
    /* XP2 assembly
    0x20f3bc0: push   rbx
    0x20f3bc1: mov    rbx,rdi
    0x20f3bc4: call   1e244e0 <GameCore::AI::GameRequirementAnalysis::AnalysisData::~AnalysisData()@plt>
    0x20f3bc9: mov    rdi,rbx
    0x20f3bcc: pop    rbx
    0x20f3bcd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x20f3bc0);
}

} // namespace xp2::GameCore::AI
