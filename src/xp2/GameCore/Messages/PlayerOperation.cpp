#include "xp2/GameCore/Messages/PlayerOperation.hpp"

namespace xp2::GameCore::Messages {

// XP2 pending 0x203b5f0
// XP2 pending 0x2d26f10
PlayerOperation::~PlayerOperation() {
    /* XP2 assembly
    0x203b5f0: push   rbx
    0x203b5f1: mov    rbx,rdi
    0x203b5f4: mov    rax,QWORD PTR [rip+0x1ae44d5]        # 3b1fad0 <vtable for GameCore::Messages::PlayerOperation+0x2b6f0>
    0x203b5fb: add    rax,0x10
    0x203b5ff: mov    QWORD PTR [rbx],rax
    0x203b602: lea    rdi,[rbx+0x20]
    0x203b606: call   1f561a0 <GameCore::Player::Operations::Request::~Request()@plt>
    0x203b60b: mov    rdi,rbx
    0x203b60e: pop    rbx
    0x203b60f: jmp    1edd6d0 <GameCore::Messages::BaseMessage::~BaseMessage()@plt>
    */
    /* XP2 assembly
    0x2d26f10: push   rbx
    0x2d26f11: mov    rbx,rdi
    0x2d26f14: call   1ef1460 <GameCore::Messages::PlayerOperation::~PlayerOperation()@plt>
    0x2d26f19: mov    rdi,rbx
    0x2d26f1c: pop    rbx
    0x2d26f1d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x203b5f0);
}

// XP2 pending 0x2d26de0
void PlayerOperation::DebugPrintBody(char * szAddendum, size_t lenAddendum) const {
    /* XP2 assembly
    0x2d26de0: push   rbp
    0x2d26de1: push   r15
    0x2d26de3: push   r14
    0x2d26de5: push   rbx
    0x2d26de6: sub    rsp,0x28
    0x2d26dea: mov    r14,rdx
    0x2d26ded: mov    r15,rsi
    0x2d26df0: mov    ebp,DWORD PTR [rdi+0x18]
    0x2d26df3: lea    rsi,[rdi+0x20]
    0x2d26df7: lea    rbx,[rsp+0x8]
    0x2d26dfc: mov    rdi,rbx
    0x2d26dff: call   1f36640 <GameCore::Player::Operations::Manager::toString(GameCore::Player::Operations::Request const&)@plt>
    0x2d26e04: mov    rdi,rbx
    0x2d26e07: call   1f1d630 <eastl::basic_string<char, eastl::allocator>::c_str() const@plt>
    0x2d26e0c: mov    rbx,rax
    0x2d26e0f: lea    rdx,[rip+0x25e2d7]        # 2f850ed <typeinfo name for GameCore::Messages::PlayerConnectionChange+0x3d>
    0x2d26e16: xor    eax,eax
    0x2d26e18: mov    rdi,r15
    0x2d26e1b: mov    rsi,r14
    0x2d26e1e: mov    ecx,ebp
    0x2d26e20: mov    r8,rbx
    0x2d26e23: call   1f30160 <Platform::snprintf(char*, unsigned long, char const*, ...)@plt>
    0x2d26e28: lea    rdi,[rsp+0x8]
    0x2d26e2d: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2d26e32: add    rsp,0x28
    0x2d26e36: pop    rbx
    0x2d26e37: pop    r14
    0x2d26e39: pop    r15
    0x2d26e3b: pop    rbp
    0x2d26e3c: ret
    0x2d26e3d: mov    rbx,rax
    0x2d26e40: lea    rdi,[rsp+0x8]
    0x2d26e45: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2d26e4a: mov    rdi,rbx
    0x2d26e4d: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2d26de0);
}

} // namespace xp2::GameCore::Messages
