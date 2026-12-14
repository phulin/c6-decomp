#include "xp2/GameCore/Game/CivicNode.hpp"

namespace xp2::GameCore::Game {

// XP2 pending 0x29773f0
CivicNode::CivicNode() {
    /* XP2 assembly
    0x29773f0: push   rbx
    0x29773f1: mov    rbx,rdi
    0x29773f4: mov    DWORD PTR [rbx],0xffffffff
    0x29773fa: mov    BYTE PTR [rbx+0x4],0x1
    0x29773fe: lea    rdi,[rbx+0x8]
    0x2977402: mov    esi,0xffffffff
    0x2977407: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x297740c: add    rbx,0x10
    0x2977410: mov    rdi,rbx
    0x2977413: pop    rbx
    0x2977414: jmp    1f3afd0 <eastl::vector<GameCore::CivicTypes, eastl::allocator>::vector()@plt>
    */
    xp2::unimplemented(0x29773f0);
}

// XP2 pending 0x2977420
CivicNode::CivicNode(GameCore::CivicTypes eType, bool bActive, GameCore::FixedPoint xCost) {
    /* XP2 assembly
    0x2977420: push   rbx
    0x2977421: mov    rbx,rdi
    0x2977424: mov    DWORD PTR [rbx],esi
    0x2977426: mov    BYTE PTR [rbx+0x4],dl
    0x2977429: lea    rdi,[rbx+0x8]
    0x297742d: mov    rsi,rcx
    0x2977430: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x2977435: add    rbx,0x10
    0x2977439: mov    rdi,rbx
    0x297743c: pop    rbx
    0x297743d: jmp    1f3afd0 <eastl::vector<GameCore::CivicTypes, eastl::allocator>::vector()@plt>
    */
    xp2::unimplemented(0x2977420);
}

// XP2 pending 0x2977500
xp2::Type<"AutoVariableString"> CivicNode::toString() const {
    /* XP2 assembly
    0x2977500: push   rbp
    0x2977501: push   r15
    0x2977503: push   r14
    0x2977505: push   rbx
    0x2977506: push   rax
    0x2977507: mov    rbx,rsi
    0x297750a: mov    r14,rdi
    0x297750d: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x2977512: mov    esi,0x200
    0x2977517: mov    rdi,r14
    0x297751a: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x297751f: mov    r15d,DWORD PTR [rbx]
    0x2977522: movzx  ebp,BYTE PTR [rbx+0x4]
    0x2977526: lea    rdi,[rbx+0x8]
    0x297752a: call   1f44d60 <FixedPointT<8u>::AsFloat() const@plt>
    0x297752f: cvtss2sd xmm0,xmm0
    0x2977533: lea    rsi,[rip+0x5bfda7]        # 2f372e1 <typeinfo name for GameCore::Game::Culture+0x61>
    0x297753a: mov    al,0x1
    0x297753c: mov    rdi,r14
    0x297753f: mov    edx,r15d
    0x2977542: mov    ecx,ebp
    0x2977544: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x2977549: lea    rsi,[rip+0x5bfdbc]        # 2f3730c <typeinfo name for GameCore::Game::Culture+0x8c>
    0x2977550: mov    rdi,r14
    0x2977553: call   1e81790 <eastl::basic_string<char, eastl::allocator>::operator+=(char const*)@plt>
    0x2977558: add    rbx,0x10
    0x297755c: mov    rdi,r14
    0x297755f: mov    rsi,rbx
    0x2977562: call   1e8df30 <AutoVariableString& AutoVariable::toStringVec<eastl::vector<GameCore::CivicTypes, eastl::allocator> >(AutoVariableString&, eastl::vector<GameCore::CivicTypes, eastl::allocator> const&)@plt>
    0x2977567: mov    rax,r14
    0x297756a: add    rsp,0x8
    0x297756e: pop    rbx
    0x297756f: pop    r14
    0x2977571: pop    r15
    0x2977573: pop    rbp
    0x2977574: ret
    0x2977575: mov    rbx,rax
    0x2977578: mov    rdi,r14
    0x297757b: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2977580: mov    rdi,rbx
    0x2977583: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2977500);
}

// XP2 pending 0x297ae50
CivicNode::~CivicNode() {
    /* XP2 assembly
    0x297ae50: add    rdi,0x10
    0x297ae54: jmp    1f954c0 <eastl::vector<GameCore::CivicTypes, eastl::allocator>::~vector()@plt>
    */
    xp2::unimplemented(0x297ae50);
}

// XP2 pending 0x297b730
GameCore::Game::CivicNode & CivicNode::operator=(const GameCore::Game::CivicNode &) {
    /* XP2 assembly
    0x297b730: push   r14
    0x297b732: push   rbx
    0x297b733: push   rax
    0x297b734: mov    rbx,rsi
    0x297b737: mov    r14,rdi
    0x297b73a: mov    al,BYTE PTR [rbx+0x4]
    0x297b73d: mov    BYTE PTR [r14+0x4],al
    0x297b741: mov    eax,DWORD PTR [rbx]
    0x297b743: mov    DWORD PTR [r14],eax
    0x297b746: lea    rdi,[r14+0x8]
    0x297b74a: lea    rsi,[rbx+0x8]
    0x297b74e: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x297b753: lea    rdi,[r14+0x10]
    0x297b757: add    rbx,0x10
    0x297b75b: mov    rsi,rbx
    0x297b75e: call   1f31f80 <eastl::vector<GameCore::CivicTypes, eastl::allocator>::operator=(eastl::vector<GameCore::CivicTypes, eastl::allocator> const&)@plt>
    0x297b763: mov    rax,r14
    0x297b766: add    rsp,0x8
    0x297b76a: pop    rbx
    0x297b76b: pop    r14
    0x297b76d: ret
    */
    xp2::unimplemented(0x297b730);
}

// XP2 pending 0x297b860
CivicNode::CivicNode(const GameCore::Game::CivicNode &) {
    /* XP2 assembly
    0x297b860: push   r14
    0x297b862: push   rbx
    0x297b863: push   rax
    0x297b864: mov    r14,rsi
    0x297b867: mov    rbx,rdi
    0x297b86a: mov    al,BYTE PTR [r14+0x4]
    0x297b86e: mov    BYTE PTR [rbx+0x4],al
    0x297b871: mov    eax,DWORD PTR [r14]
    0x297b874: mov    DWORD PTR [rbx],eax
    0x297b876: lea    rdi,[rbx+0x8]
    0x297b87a: lea    rsi,[r14+0x8]
    0x297b87e: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x297b883: add    rbx,0x10
    0x297b887: add    r14,0x10
    0x297b88b: mov    rdi,rbx
    0x297b88e: mov    rsi,r14
    0x297b891: add    rsp,0x8
    0x297b895: pop    rbx
    0x297b896: pop    r14
    0x297b898: jmp    1e3a570 <eastl::vector<GameCore::CivicTypes, eastl::allocator>::vector(eastl::vector<GameCore::CivicTypes, eastl::allocator> const&)@plt>
    */
    xp2::unimplemented(0x297b860);
}

// XP2 pending 0x297bb80
CivicNode::CivicNode(GameCore::Game::CivicNode &&) {
    /* XP2 assembly
    0x297bb80: push   r14
    0x297bb82: push   rbx
    0x297bb83: push   rax
    0x297bb84: mov    r14,rsi
    0x297bb87: mov    rbx,rdi
    0x297bb8a: mov    al,BYTE PTR [r14+0x4]
    0x297bb8e: mov    BYTE PTR [rbx+0x4],al
    0x297bb91: mov    eax,DWORD PTR [r14]
    0x297bb94: mov    DWORD PTR [rbx],eax
    0x297bb96: lea    rdi,[rbx+0x8]
    0x297bb9a: lea    rsi,[r14+0x8]
    0x297bb9e: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x297bba3: add    rbx,0x10
    0x297bba7: add    r14,0x10
    0x297bbab: mov    rdi,rbx
    0x297bbae: mov    rsi,r14
    0x297bbb1: add    rsp,0x8
    0x297bbb5: pop    rbx
    0x297bbb6: pop    r14
    0x297bbb8: jmp    1f490b0 <eastl::vector<GameCore::CivicTypes, eastl::allocator>::vector(eastl::vector<GameCore::CivicTypes, eastl::allocator>&&)@plt>
    */
    xp2::unimplemented(0x297bb80);
}

// XP2 pending 0x297bcf0
GameCore::Game::CivicNode & CivicNode::operator=(GameCore::Game::CivicNode &&) {
    /* XP2 assembly
    0x297bcf0: push   r14
    0x297bcf2: push   rbx
    0x297bcf3: push   rax
    0x297bcf4: mov    rbx,rsi
    0x297bcf7: mov    r14,rdi
    0x297bcfa: mov    al,BYTE PTR [rbx+0x4]
    0x297bcfd: mov    BYTE PTR [r14+0x4],al
    0x297bd01: mov    eax,DWORD PTR [rbx]
    0x297bd03: mov    DWORD PTR [r14],eax
    0x297bd06: lea    rdi,[r14+0x8]
    0x297bd0a: lea    rsi,[rbx+0x8]
    0x297bd0e: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x297bd13: lea    rdi,[r14+0x10]
    0x297bd17: add    rbx,0x10
    0x297bd1b: mov    rsi,rbx
    0x297bd1e: call   1f40740 <eastl::vector<GameCore::CivicTypes, eastl::allocator>::operator=(eastl::vector<GameCore::CivicTypes, eastl::allocator>&&)@plt>
    0x297bd23: mov    rax,r14
    0x297bd26: add    rsp,0x8
    0x297bd2a: pop    rbx
    0x297bd2b: pop    r14
    0x297bd2d: ret
    */
    xp2::unimplemented(0x297bcf0);
}

} // namespace xp2::GameCore::Game
