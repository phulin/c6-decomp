#include "xp2/GameCore/Messages/UnitOperation.hpp"

namespace xp2::GameCore::Messages {

// XP2 pending 0x28079d0
// XP2 pending 0x2d28d70
UnitOperation::~UnitOperation() {
    /* XP2 assembly
    0x28079d0: push   rbx
    0x28079d1: mov    rbx,rdi
    0x28079d4: mov    rax,QWORD PTR [rip+0x130ed85]        # 3b16760 <vtable for GameCore::Messages::UnitOperation+0x22070>
    0x28079db: add    rax,0x10
    0x28079df: mov    QWORD PTR [rbx],rax
    0x28079e2: lea    rdi,[rbx+0x20]
    0x28079e6: call   1e11be0 <GameCore::Unit::Operations::Operation::~Operation()@plt>
    0x28079eb: mov    rdi,rbx
    0x28079ee: pop    rbx
    0x28079ef: jmp    1edd6d0 <GameCore::Messages::BaseMessage::~BaseMessage()@plt>
    */
    /* XP2 assembly
    0x2d28d70: push   rbx
    0x2d28d71: mov    rbx,rdi
    0x2d28d74: call   1ec85f0 <GameCore::Messages::UnitOperation::~UnitOperation()@plt>
    0x2d28d79: mov    rdi,rbx
    0x2d28d7c: pop    rbx
    0x2d28d7d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x28079d0);
}

// XP2 pending 0x2d28b30
void UnitOperation::DebugPrintBody(char * szAddendum, size_t lenAddendum) const {
    /* XP2 assembly
    0x2d28b30: push   rbp
    0x2d28b31: push   r15
    0x2d28b33: push   r14
    0x2d28b35: push   r13
    0x2d28b37: push   r12
    0x2d28b39: push   rbx
    0x2d28b3a: sub    rsp,0x48
    0x2d28b3e: mov    r14,rdx
    0x2d28b41: mov    r15,rsi
    0x2d28b44: mov    r13,rdi
    0x2d28b47: lea    r12,[rsp+0x8]
    0x2d28b4c: mov    rdi,r12
    0x2d28b4f: call   1f84b80 <eastl::basic_string<char, eastl::allocator>::basic_string()@plt>
    0x2d28b54: mov    esi,0x80
    0x2d28b59: mov    rdi,r12
    0x2d28b5c: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x2d28b61: lea    rbx,[r13+0x18]
    0x2d28b65: mov    rdi,rbx
    0x2d28b68: call   1f74f10 <GameCore::Player::ComponentID::GetID() const@plt>
    0x2d28b6d: mov    ebp,eax
    0x2d28b6f: mov    rdi,rbx
    0x2d28b72: call   1f37400 <GameCore::Player::ComponentID::GetOwner() const@plt>
    0x2d28b77: mov    ecx,eax
    0x2d28b79: mov    r8d,DWORD PTR [r13+0x40]
    0x2d28b7d: lea    rsi,[rip+0x25cc5c]        # 2f857e0 <typeinfo name for GameCore::Messages::UnitCommand+0x30>
    0x2d28b84: lea    rdi,[rsp+0x8]
    0x2d28b89: xor    eax,eax
    0x2d28b8b: mov    edx,ebp
    0x2d28b8d: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x2d28b92: add    r13,0x20
    0x2d28b96: lea    rdi,[rsp+0x28]
    0x2d28b9b: mov    rsi,r13
    0x2d28b9e: call   1e7fff0 <GameCore::Unit::Operations::Request::toString() const@plt>
    0x2d28ba3: lea    rdi,[rsp+0x28]
    0x2d28ba8: call   1f1d630 <eastl::basic_string<char, eastl::allocator>::c_str() const@plt>
    0x2d28bad: lea    rdi,[rsp+0x8]
    0x2d28bb2: mov    rsi,rax
    0x2d28bb5: call   1f84650 <eastl::basic_string<char, eastl::allocator>::append(char const*)@plt>
    0x2d28bba: lea    rdi,[rsp+0x28]
    0x2d28bbf: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2d28bc4: lea    rsi,[rip+0x16d1ef]        # 2e95dba <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x68a>
    0x2d28bcb: lea    rdi,[rsp+0x8]
    0x2d28bd0: call   1f84650 <eastl::basic_string<char, eastl::allocator>::append(char const*)@plt>
    0x2d28bd5: lea    rdi,[rsp+0x8]
    0x2d28bda: call   1f1d630 <eastl::basic_string<char, eastl::allocator>::c_str() const@plt>
    0x2d28bdf: mov    rcx,rax
    0x2d28be2: lea    rdx,[rip+0x103ba3]        # 2e2c78c <typeinfo name for GameCore::AI::Operation::OperationTeam::UpdateMovePoints()::$_14+0x32c>
    0x2d28be9: xor    eax,eax
    0x2d28beb: mov    rdi,r15
    0x2d28bee: mov    rsi,r14
    0x2d28bf1: call   1f30160 <Platform::snprintf(char*, unsigned long, char const*, ...)@plt>
    0x2d28bf6: lea    rdi,[rsp+0x8]
    0x2d28bfb: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2d28c00: add    rsp,0x48
    0x2d28c04: pop    rbx
    0x2d28c05: pop    r12
    0x2d28c07: pop    r13
    0x2d28c09: pop    r14
    0x2d28c0b: pop    r15
    0x2d28c0d: pop    rbp
    0x2d28c0e: ret
    0x2d28c0f: mov    rbx,rax
    0x2d28c12: lea    rdi,[rsp+0x28]
    0x2d28c17: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2d28c1c: jmp    2d28c23
    0x2d28c1e: jmp    2d28c20
    0x2d28c20: mov    rbx,rax
    0x2d28c23: lea    rdi,[rsp+0x8]
    0x2d28c28: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2d28c2d: mov    rdi,rbx
    0x2d28c30: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2d28b30);
}

} // namespace xp2::GameCore::Messages
