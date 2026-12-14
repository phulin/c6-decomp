#include "xp2/GameCore/Game/TechNode.hpp"

namespace xp2::GameCore::Game {

// XP2 pending 0x2a2c630
xp2::Type<"AutoVariableString"> TechNode::toString() const {
    /* XP2 assembly
    0x2a2c630: push   rbp
    0x2a2c631: push   r15
    0x2a2c633: push   r14
    0x2a2c635: push   rbx
    0x2a2c636: push   rax
    0x2a2c637: mov    rbx,rsi
    0x2a2c63a: mov    r14,rdi
    0x2a2c63d: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x2a2c642: mov    esi,0x200
    0x2a2c647: mov    rdi,r14
    0x2a2c64a: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x2a2c64f: mov    r15d,DWORD PTR [rbx]
    0x2a2c652: movzx  ebp,BYTE PTR [rbx+0x4]
    0x2a2c656: lea    rdi,[rbx+0x8]
    0x2a2c65a: call   1f44d60 <FixedPointT<8u>::AsFloat() const@plt>
    0x2a2c65f: cvtss2sd xmm0,xmm0
    0x2a2c663: lea    rsi,[rip+0x50ac77]        # 2f372e1 <typeinfo name for GameCore::Game::Culture+0x61>
    0x2a2c66a: mov    al,0x1
    0x2a2c66c: mov    rdi,r14
    0x2a2c66f: mov    edx,r15d
    0x2a2c672: mov    ecx,ebp
    0x2a2c674: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x2a2c679: lea    rsi,[rip+0x50ac8c]        # 2f3730c <typeinfo name for GameCore::Game::Culture+0x8c>
    0x2a2c680: mov    rdi,r14
    0x2a2c683: call   1e81790 <eastl::basic_string<char, eastl::allocator>::operator+=(char const*)@plt>
    0x2a2c688: add    rbx,0x10
    0x2a2c68c: mov    rdi,r14
    0x2a2c68f: mov    rsi,rbx
    0x2a2c692: call   1f5e520 <AutoVariableString& AutoVariable::toStringVec<eastl::vector<GameCore::TechTypes, eastl::allocator> >(AutoVariableString&, eastl::vector<GameCore::TechTypes, eastl::allocator> const&)@plt>
    0x2a2c697: mov    rax,r14
    0x2a2c69a: add    rsp,0x8
    0x2a2c69e: pop    rbx
    0x2a2c69f: pop    r14
    0x2a2c6a1: pop    r15
    0x2a2c6a3: pop    rbp
    0x2a2c6a4: ret
    0x2a2c6a5: mov    rbx,rax
    0x2a2c6a8: mov    rdi,r14
    0x2a2c6ab: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2a2c6b0: mov    rdi,rbx
    0x2a2c6b3: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2a2c630);
}

// XP2 pending 0x2a2e620
TechNode::~TechNode() {
    /* XP2 assembly
    0x2a2e620: add    rdi,0x10
    0x2a2e624: jmp    1f88920 <eastl::vector<GameCore::TechTypes, eastl::allocator>::~vector()@plt>
    */
    xp2::unimplemented(0x2a2e620);
}

// XP2 pending 0x2a2ed40
TechNode::TechNode(GameCore::Game::TechNode &&) {
    /* XP2 assembly
    0x2a2ed40: push   r14
    0x2a2ed42: push   rbx
    0x2a2ed43: push   rax
    0x2a2ed44: mov    r14,rsi
    0x2a2ed47: mov    rbx,rdi
    0x2a2ed4a: mov    al,BYTE PTR [r14+0x4]
    0x2a2ed4e: mov    BYTE PTR [rbx+0x4],al
    0x2a2ed51: mov    eax,DWORD PTR [r14]
    0x2a2ed54: mov    DWORD PTR [rbx],eax
    0x2a2ed56: lea    rdi,[rbx+0x8]
    0x2a2ed5a: lea    rsi,[r14+0x8]
    0x2a2ed5e: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x2a2ed63: add    rbx,0x10
    0x2a2ed67: add    r14,0x10
    0x2a2ed6b: mov    rdi,rbx
    0x2a2ed6e: mov    rsi,r14
    0x2a2ed71: add    rsp,0x8
    0x2a2ed75: pop    rbx
    0x2a2ed76: pop    r14
    0x2a2ed78: jmp    1e73d50 <eastl::vector<GameCore::TechTypes, eastl::allocator>::vector(eastl::vector<GameCore::TechTypes, eastl::allocator>&&)@plt>
    */
    xp2::unimplemented(0x2a2ed40);
}

// XP2 pending 0x2a2eec0
GameCore::Game::TechNode & TechNode::operator=(GameCore::Game::TechNode &&) {
    /* XP2 assembly
    0x2a2eec0: push   r14
    0x2a2eec2: push   rbx
    0x2a2eec3: push   rax
    0x2a2eec4: mov    rbx,rsi
    0x2a2eec7: mov    r14,rdi
    0x2a2eeca: mov    al,BYTE PTR [rbx+0x4]
    0x2a2eecd: mov    BYTE PTR [r14+0x4],al
    0x2a2eed1: mov    eax,DWORD PTR [rbx]
    0x2a2eed3: mov    DWORD PTR [r14],eax
    0x2a2eed6: lea    rdi,[r14+0x8]
    0x2a2eeda: lea    rsi,[rbx+0x8]
    0x2a2eede: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x2a2eee3: lea    rdi,[r14+0x10]
    0x2a2eee7: add    rbx,0x10
    0x2a2eeeb: mov    rsi,rbx
    0x2a2eeee: call   1f98730 <eastl::vector<GameCore::TechTypes, eastl::allocator>::operator=(eastl::vector<GameCore::TechTypes, eastl::allocator>&&)@plt>
    0x2a2eef3: mov    rax,r14
    0x2a2eef6: add    rsp,0x8
    0x2a2eefa: pop    rbx
    0x2a2eefb: pop    r14
    0x2a2eefd: ret
    */
    xp2::unimplemented(0x2a2eec0);
}

// XP2 pending 0x2a30b40
TechNode::TechNode(const GameCore::Game::TechNode &) {
    /* XP2 assembly
    0x2a30b40: push   r14
    0x2a30b42: push   rbx
    0x2a30b43: push   rax
    0x2a30b44: mov    r14,rsi
    0x2a30b47: mov    rbx,rdi
    0x2a30b4a: mov    al,BYTE PTR [r14+0x4]
    0x2a30b4e: mov    BYTE PTR [rbx+0x4],al
    0x2a30b51: mov    eax,DWORD PTR [r14]
    0x2a30b54: mov    DWORD PTR [rbx],eax
    0x2a30b56: lea    rdi,[rbx+0x8]
    0x2a30b5a: lea    rsi,[r14+0x8]
    0x2a30b5e: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x2a30b63: add    rbx,0x10
    0x2a30b67: add    r14,0x10
    0x2a30b6b: mov    rdi,rbx
    0x2a30b6e: mov    rsi,r14
    0x2a30b71: add    rsp,0x8
    0x2a30b75: pop    rbx
    0x2a30b76: pop    r14
    0x2a30b78: jmp    1e470d0 <eastl::vector<GameCore::TechTypes, eastl::allocator>::vector(eastl::vector<GameCore::TechTypes, eastl::allocator> const&)@plt>
    */
    xp2::unimplemented(0x2a30b40);
}

// XP2 pending 0x2a30ca0
GameCore::Game::TechNode & TechNode::operator=(const GameCore::Game::TechNode &) {
    /* XP2 assembly
    0x2a30ca0: push   r14
    0x2a30ca2: push   rbx
    0x2a30ca3: push   rax
    0x2a30ca4: mov    rbx,rsi
    0x2a30ca7: mov    r14,rdi
    0x2a30caa: mov    al,BYTE PTR [rbx+0x4]
    0x2a30cad: mov    BYTE PTR [r14+0x4],al
    0x2a30cb1: mov    eax,DWORD PTR [rbx]
    0x2a30cb3: mov    DWORD PTR [r14],eax
    0x2a30cb6: lea    rdi,[r14+0x8]
    0x2a30cba: lea    rsi,[rbx+0x8]
    0x2a30cbe: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x2a30cc3: lea    rdi,[r14+0x10]
    0x2a30cc7: add    rbx,0x10
    0x2a30ccb: mov    rsi,rbx
    0x2a30cce: call   1e872e0 <eastl::vector<GameCore::TechTypes, eastl::allocator>::operator=(eastl::vector<GameCore::TechTypes, eastl::allocator> const&)@plt>
    0x2a30cd3: mov    rax,r14
    0x2a30cd6: add    rsp,0x8
    0x2a30cda: pop    rbx
    0x2a30cdb: pop    r14
    0x2a30cdd: ret
    */
    xp2::unimplemented(0x2a30ca0);
}

} // namespace xp2::GameCore::Game
