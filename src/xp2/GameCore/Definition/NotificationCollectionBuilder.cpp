#include "xp2/GameCore/Definition/NotificationCollectionBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2204bb0
GameCore::Definition::Notification * NotificationCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x2204bb0: push   r14
    0x2204bb2: push   rbx
    0x2204bb3: push   rax
    0x2204bb4: mov    rbx,rdi
    0x2204bb7: mov    edi,0x98
    0x2204bbc: call   1e72570 <operator new(unsigned long)@plt>
    0x2204bc1: mov    r14,rax
    0x2204bc4: xorps  xmm0,xmm0
    0x2204bc7: movaps XMMWORD PTR [r14+0x80],xmm0
    0x2204bcf: movaps XMMWORD PTR [r14+0x70],xmm0
    0x2204bd4: movaps XMMWORD PTR [r14+0x60],xmm0
    0x2204bd9: movaps XMMWORD PTR [r14+0x50],xmm0
    0x2204bde: movaps XMMWORD PTR [r14+0x40],xmm0
    0x2204be3: movaps XMMWORD PTR [r14+0x30],xmm0
    0x2204be8: movaps XMMWORD PTR [r14+0x20],xmm0
    0x2204bed: movaps XMMWORD PTR [r14+0x10],xmm0
    0x2204bf2: movaps XMMWORD PTR [r14],xmm0
    0x2204bf6: mov    QWORD PTR [r14+0x90],0x0
    0x2204c01: mov    rdi,r14
    0x2204c04: call   1ee03f0 <GameCore::Definition::Notification::Notification()@plt>
    0x2204c09: mov    rax,QWORD PTR [rbx]
    0x2204c0c: xor    esi,esi
    0x2204c0e: mov    rdi,rbx
    0x2204c11: call   QWORD PTR [rax+0xf8]
    0x2204c17: mov    rdi,r14
    0x2204c1a: mov    esi,eax
    0x2204c1c: call   1f913d0 <GameCore::Definition::Notification::SetDatabaseRowId(int)@plt>
    0x2204c21: mov    rax,QWORD PTR [rbx]
    0x2204c24: mov    esi,0x1
    0x2204c29: mov    rdi,rbx
    0x2204c2c: call   QWORD PTR [rax+0xf0]
    0x2204c32: movzx  esi,al
    0x2204c35: mov    rdi,r14
    0x2204c38: call   1f042d0 <GameCore::Definition::Notification::SetIsAutoActivate(bool)@plt>
    0x2204c3d: mov    rax,QWORD PTR [rbx]
    0x2204c40: mov    esi,0x2
    0x2204c45: mov    rdi,rbx
    0x2204c48: call   QWORD PTR [rax+0xf0]
    0x2204c4e: movzx  esi,al
    0x2204c51: mov    rdi,r14
    0x2204c54: call   1e68d60 <GameCore::Definition::Notification::SetIsAutoNotify(bool)@plt>
    0x2204c59: mov    rax,QWORD PTR [rbx]
    0x2204c5c: mov    esi,0x3
    0x2204c61: mov    rdi,rbx
    0x2204c64: call   QWORD PTR [rax+0xf0]
    0x2204c6a: movzx  esi,al
    0x2204c6d: mov    rdi,r14
    0x2204c70: call   1e8f710 <GameCore::Definition::Notification::SetIsExpiresEndOfNextTurn(bool)@plt>
    0x2204c75: mov    rax,QWORD PTR [rbx]
    0x2204c78: mov    esi,0x4
    0x2204c7d: mov    rdi,rbx
    0x2204c80: call   QWORD PTR [rax+0xf0]
    0x2204c86: movzx  esi,al
    0x2204c89: mov    rdi,r14
    0x2204c8c: call   1f2d1f0 <GameCore::Definition::Notification::SetIsExpiresEndOfTurn(bool)@plt>
    0x2204c91: mov    rax,QWORD PTR [rbx]
    0x2204c94: mov    esi,0x5
    0x2204c99: mov    rdi,rbx
    0x2204c9c: call   QWORD PTR [rax+0xd0]
    0x2204ca2: cmp    eax,0x5
    0x2204ca5: jne    2204cae
    0x2204ca7: xor    esi,esi
    0x2204ca9: mov    rdi,r14
    0x2204cac: jmp    2204cc5
    0x2204cae: mov    rax,QWORD PTR [rbx]
    0x2204cb1: mov    esi,0x5
    0x2204cb6: mov    rdi,rbx
    0x2204cb9: call   QWORD PTR [rax+0xe8]
    0x2204cbf: mov    rdi,r14
    0x2204cc2: mov    rsi,rax
    0x2204cc5: call   1eb6ce0 <GameCore::Definition::Notification::SetGroupType(char const*)@plt>
    0x2204cca: mov    rax,QWORD PTR [rbx]
    0x2204ccd: mov    esi,0x6
    0x2204cd2: mov    rdi,rbx
    0x2204cd5: call   QWORD PTR [rax+0xd0]
    0x2204cdb: cmp    eax,0x5
    0x2204cde: jne    2204ce7
    0x2204ce0: xor    esi,esi
    0x2204ce2: mov    rdi,r14
    0x2204ce5: jmp    2204cfe
    0x2204ce7: mov    rax,QWORD PTR [rbx]
    0x2204cea: mov    esi,0x6
    0x2204cef: mov    rdi,rbx
    0x2204cf2: call   QWORD PTR [rax+0xe8]
    0x2204cf8: mov    rdi,r14
    0x2204cfb: mov    rsi,rax
    0x2204cfe: call   1f41d60 <GameCore::Definition::Notification::SetIcon(char const*)@plt>
    0x2204d03: mov    rax,QWORD PTR [rbx]
    0x2204d06: mov    esi,0x7
    0x2204d0b: mov    rdi,rbx
    0x2204d0e: call   QWORD PTR [rax+0xd0]
    0x2204d14: cmp    eax,0x5
    0x2204d17: jne    2204d20
    0x2204d19: xor    esi,esi
    0x2204d1b: mov    rdi,r14
    0x2204d1e: jmp    2204d37
    0x2204d20: mov    rax,QWORD PTR [rbx]
    0x2204d23: mov    esi,0x7
    0x2204d28: mov    rdi,rbx
    0x2204d2b: call   QWORD PTR [rax+0xe8]
    0x2204d31: mov    rdi,r14
    0x2204d34: mov    rsi,rax
    0x2204d37: call   1dfe550 <GameCore::Definition::Notification::SetMessage(char const*)@plt>
    0x2204d3c: mov    rax,QWORD PTR [rbx]
    0x2204d3f: mov    esi,0x8
    0x2204d44: mov    rdi,rbx
    0x2204d47: call   QWORD PTR [rax+0xe8]
    0x2204d4d: mov    rdi,r14
    0x2204d50: mov    rsi,rax
    0x2204d53: call   1f4e000 <GameCore::Definition::Notification::SetNotificationType(char const*)@plt>
    0x2204d58: mov    rax,QWORD PTR [rbx]
    0x2204d5b: mov    esi,0x9
    0x2204d60: mov    rdi,rbx
    0x2204d63: call   QWORD PTR [rax+0xd0]
    0x2204d69: cmp    eax,0x5
    0x2204d6c: jne    2204d75
    0x2204d6e: xor    esi,esi
    0x2204d70: mov    rdi,r14
    0x2204d73: jmp    2204d8c
    0x2204d75: mov    rax,QWORD PTR [rbx]
    0x2204d78: mov    esi,0x9
    0x2204d7d: mov    rdi,rbx
    0x2204d80: call   QWORD PTR [rax+0xe8]
    0x2204d86: mov    rdi,r14
    0x2204d89: mov    rsi,rax
    0x2204d8c: call   1f7a710 <GameCore::Definition::Notification::SetSeverityType(char const*)@plt>
    0x2204d91: mov    rax,QWORD PTR [rbx]
    0x2204d94: mov    esi,0xa
    0x2204d99: mov    rdi,rbx
    0x2204d9c: call   QWORD PTR [rax+0xf0]
    0x2204da2: movzx  esi,al
    0x2204da5: mov    rdi,r14
    0x2204da8: call   1ec0440 <GameCore::Definition::Notification::SetIsShowIconSinglePlayer(bool)@plt>
    0x2204dad: mov    rax,QWORD PTR [rbx]
    0x2204db0: mov    esi,0xb
    0x2204db5: mov    rdi,rbx
    0x2204db8: call   QWORD PTR [rax+0xd0]
    0x2204dbe: cmp    eax,0x5
    0x2204dc1: jne    2204dca
    0x2204dc3: xor    esi,esi
    0x2204dc5: mov    rdi,r14
    0x2204dc8: jmp    2204de1
    0x2204dca: mov    rax,QWORD PTR [rbx]
    0x2204dcd: mov    esi,0xb
    0x2204dd2: mov    rdi,rbx
    0x2204dd5: call   QWORD PTR [rax+0xe8]
    0x2204ddb: mov    rdi,r14
    0x2204dde: mov    rsi,rax
    0x2204de1: call   1f9b750 <GameCore::Definition::Notification::SetSubType(char const*)@plt>
    0x2204de6: mov    rax,QWORD PTR [rbx]
    0x2204de9: mov    esi,0xc
    0x2204dee: mov    rdi,rbx
    0x2204df1: call   QWORD PTR [rax+0xd0]
    0x2204df7: cmp    eax,0x5
    0x2204dfa: jne    2204e03
    0x2204dfc: xor    esi,esi
    0x2204dfe: mov    rdi,r14
    0x2204e01: jmp    2204e1a
    0x2204e03: mov    rax,QWORD PTR [rbx]
    0x2204e06: mov    esi,0xc
    0x2204e0b: mov    rdi,rbx
    0x2204e0e: call   QWORD PTR [rax+0xe8]
    0x2204e14: mov    rdi,r14
    0x2204e17: mov    rsi,rax
    0x2204e1a: call   1ed2100 <GameCore::Definition::Notification::SetSummary(char const*)@plt>
    0x2204e1f: mov    rax,QWORD PTR [rbx]
    0x2204e22: mov    esi,0xd
    0x2204e27: mov    rdi,rbx
    0x2204e2a: call   QWORD PTR [rax+0xf0]
    0x2204e30: movzx  esi,al
    0x2204e33: mov    rdi,r14
    0x2204e36: call   1dff4b0 <GameCore::Definition::Notification::SetIsVisibleInUI(bool)@plt>
    0x2204e3b: mov    rax,r14
    0x2204e3e: add    rsp,0x8
    0x2204e42: pop    rbx
    0x2204e43: pop    r14
    0x2204e45: ret
    0x2204e46: mov    rbx,rax
    0x2204e49: mov    rdi,r14
    0x2204e4c: call   1e79f60 <operator delete(void*)@plt>
    0x2204e51: mov    rdi,rbx
    0x2204e54: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2204bb0);
}

// XP2 pending 0x2204e60
const char * NotificationCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x2204e60: lea    rax,[rip+0xc39d71]        # 2e3ebd8 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x8fb8>
    0x2204e67: ret
    */
    xp2::unimplemented(0x2204e60);
}

// XP2 pending 0x2204e70
const char * NotificationCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x2204e70: lea    rax,[rip+0xc39d84]        # 2e3ebfb <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x8fdb>
    0x2204e77: ret
    */
    xp2::unimplemented(0x2204e70);
}

} // namespace xp2::GameCore::Definition
