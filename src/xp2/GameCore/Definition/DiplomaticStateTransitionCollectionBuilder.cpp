#include "xp2/GameCore/Definition/DiplomaticStateTransitionCollectionBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x21f38f0
GameCore::Definition::DiplomaticStateTransition * DiplomaticStateTransitionCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x21f38f0: push   r15
    0x21f38f2: push   r14
    0x21f38f4: push   rbx
    0x21f38f5: sub    rsp,0x10
    0x21f38f9: mov    rbx,rdi
    0x21f38fc: mov    edi,0x88
    0x21f3901: call   1e72570 <operator new(unsigned long)@plt>
    0x21f3906: mov    r14,rax
    0x21f3909: xorps  xmm0,xmm0
    0x21f390c: movaps XMMWORD PTR [r14+0x70],xmm0
    0x21f3911: movaps XMMWORD PTR [r14+0x60],xmm0
    0x21f3916: movaps XMMWORD PTR [r14+0x50],xmm0
    0x21f391b: movaps XMMWORD PTR [r14+0x40],xmm0
    0x21f3920: movaps XMMWORD PTR [r14+0x30],xmm0
    0x21f3925: movaps XMMWORD PTR [r14+0x20],xmm0
    0x21f392a: movaps XMMWORD PTR [r14+0x10],xmm0
    0x21f392f: movaps XMMWORD PTR [r14],xmm0
    0x21f3933: mov    QWORD PTR [r14+0x80],0x0
    0x21f393e: mov    rdi,r14
    0x21f3941: call   1f40d40 <GameCore::Definition::DiplomaticStateTransition::DiplomaticStateTransition()@plt>
    0x21f3946: mov    rax,QWORD PTR [rbx]
    0x21f3949: xor    esi,esi
    0x21f394b: mov    rdi,rbx
    0x21f394e: call   QWORD PTR [rax+0xf8]
    0x21f3954: mov    rdi,r14
    0x21f3957: mov    esi,eax
    0x21f3959: call   1ea3850 <GameCore::Definition::DiplomaticStateTransition::SetDatabaseRowId(int)@plt>
    0x21f395e: mov    rax,QWORD PTR [rbx]
    0x21f3961: mov    esi,0x1
    0x21f3966: mov    rdi,rbx
    0x21f3969: call   QWORD PTR [rax+0xd0]
    0x21f396f: cmp    eax,0x5
    0x21f3972: jne    21f397b
    0x21f3974: xor    esi,esi
    0x21f3976: mov    rdi,r14
    0x21f3979: jmp    21f3992
    0x21f397b: mov    rax,QWORD PTR [rbx]
    0x21f397e: mov    esi,0x1
    0x21f3983: mov    rdi,rbx
    0x21f3986: call   QWORD PTR [rax+0xe8]
    0x21f398c: mov    rdi,r14
    0x21f398f: mov    rsi,rax
    0x21f3992: call   1e8a9d0 <GameCore::Definition::DiplomaticStateTransition::SetAllowTransitionCheck(char const*)@plt>
    0x21f3997: mov    rax,QWORD PTR [rbx]
    0x21f399a: mov    esi,0x2
    0x21f399f: mov    rdi,rbx
    0x21f39a2: call   QWORD PTR [rax+0xd0]
    0x21f39a8: cmp    eax,0x5
    0x21f39ab: jne    21f39c7
    0x21f39ad: mov    QWORD PTR [rsp],0x0
    0x21f39b5: lea    r15,[rsp+0x8]
    0x21f39ba: mov    rsi,rsp
    0x21f39bd: mov    rdi,r15
    0x21f39c0: call   1f3f760 <GameCore::Optional<int>::Optional(decltype(nullptr) const&)@plt>
    0x21f39c5: jmp    21f39eb
    0x21f39c7: mov    rax,QWORD PTR [rbx]
    0x21f39ca: mov    esi,0x2
    0x21f39cf: mov    rdi,rbx
    0x21f39d2: call   QWORD PTR [rax+0xf8]
    0x21f39d8: mov    DWORD PTR [rsp],eax
    0x21f39db: lea    r15,[rsp+0x8]
    0x21f39e0: mov    rsi,rsp
    0x21f39e3: mov    rdi,r15
    0x21f39e6: call   1e6a160 <GameCore::Optional<int>::Optional(int const&)@plt>
    0x21f39eb: mov    rdi,r14
    0x21f39ee: mov    rsi,r15
    0x21f39f1: call   1ee5460 <GameCore::Definition::DiplomaticStateTransition::SetAllowTransitionMax(GameCore::Optional<int> const&)@plt>
    0x21f39f6: mov    rax,QWORD PTR [rbx]
    0x21f39f9: mov    esi,0x3
    0x21f39fe: mov    rdi,rbx
    0x21f3a01: call   QWORD PTR [rax+0xd0]
    0x21f3a07: cmp    eax,0x5
    0x21f3a0a: jne    21f3a26
    0x21f3a0c: mov    QWORD PTR [rsp],0x0
    0x21f3a14: lea    r15,[rsp+0x8]
    0x21f3a19: mov    rsi,rsp
    0x21f3a1c: mov    rdi,r15
    0x21f3a1f: call   1f3f760 <GameCore::Optional<int>::Optional(decltype(nullptr) const&)@plt>
    0x21f3a24: jmp    21f3a4a
    0x21f3a26: mov    rax,QWORD PTR [rbx]
    0x21f3a29: mov    esi,0x3
    0x21f3a2e: mov    rdi,rbx
    0x21f3a31: call   QWORD PTR [rax+0xf8]
    0x21f3a37: mov    DWORD PTR [rsp],eax
    0x21f3a3a: lea    r15,[rsp+0x8]
    0x21f3a3f: mov    rsi,rsp
    0x21f3a42: mov    rdi,r15
    0x21f3a45: call   1e6a160 <GameCore::Optional<int>::Optional(int const&)@plt>
    0x21f3a4a: mov    rdi,r14
    0x21f3a4d: mov    rsi,r15
    0x21f3a50: call   1f41140 <GameCore::Definition::DiplomaticStateTransition::SetAllowTransitionMin(GameCore::Optional<int> const&)@plt>
    0x21f3a55: mov    rax,QWORD PTR [rbx]
    0x21f3a58: mov    esi,0x4
    0x21f3a5d: mov    rdi,rbx
    0x21f3a60: call   QWORD PTR [rax+0xe8]
    0x21f3a66: mov    rdi,r14
    0x21f3a69: mov    rsi,rax
    0x21f3a6c: call   1eafbe0 <GameCore::Definition::DiplomaticStateTransition::SetBaseState(char const*)@plt>
    0x21f3a71: mov    rax,QWORD PTR [rbx]
    0x21f3a74: mov    esi,0x5
    0x21f3a79: mov    rdi,rbx
    0x21f3a7c: call   QWORD PTR [rax+0xd0]
    0x21f3a82: cmp    eax,0x5
    0x21f3a85: jne    21f3a8e
    0x21f3a87: xor    esi,esi
    0x21f3a89: mov    rdi,r14
    0x21f3a8c: jmp    21f3aa5
    0x21f3a8e: mov    rax,QWORD PTR [rbx]
    0x21f3a91: mov    esi,0x5
    0x21f3a96: mov    rdi,rbx
    0x21f3a99: call   QWORD PTR [rax+0xe8]
    0x21f3a9f: mov    rdi,r14
    0x21f3aa2: mov    rsi,rax
    0x21f3aa5: call   1eaa000 <GameCore::Definition::DiplomaticStateTransition::SetOnTransitionAction(char const*)@plt>
    0x21f3aaa: mov    rax,QWORD PTR [rbx]
    0x21f3aad: mov    esi,0x6
    0x21f3ab2: mov    rdi,rbx
    0x21f3ab5: call   QWORD PTR [rax+0xd0]
    0x21f3abb: cmp    eax,0x5
    0x21f3abe: jne    21f3ada
    0x21f3ac0: mov    QWORD PTR [rsp],0x0
    0x21f3ac8: lea    r15,[rsp+0x8]
    0x21f3acd: mov    rsi,rsp
    0x21f3ad0: mov    rdi,r15
    0x21f3ad3: call   1f3f760 <GameCore::Optional<int>::Optional(decltype(nullptr) const&)@plt>
    0x21f3ad8: jmp    21f3afe
    0x21f3ada: mov    rax,QWORD PTR [rbx]
    0x21f3add: mov    esi,0x6
    0x21f3ae2: mov    rdi,rbx
    0x21f3ae5: call   QWORD PTR [rax+0xf8]
    0x21f3aeb: mov    DWORD PTR [rsp],eax
    0x21f3aee: lea    r15,[rsp+0x8]
    0x21f3af3: mov    rsi,rsp
    0x21f3af6: mov    rdi,r15
    0x21f3af9: call   1e6a160 <GameCore::Optional<int>::Optional(int const&)@plt>
    0x21f3afe: mov    rdi,r14
    0x21f3b01: mov    rsi,r15
    0x21f3b04: call   1f9c3a0 <GameCore::Definition::DiplomaticStateTransition::SetRequireTransitionMax(GameCore::Optional<int> const&)@plt>
    0x21f3b09: mov    rax,QWORD PTR [rbx]
    0x21f3b0c: mov    esi,0x7
    0x21f3b11: mov    rdi,rbx
    0x21f3b14: call   QWORD PTR [rax+0xd0]
    0x21f3b1a: cmp    eax,0x5
    0x21f3b1d: jne    21f3b39
    0x21f3b1f: mov    QWORD PTR [rsp],0x0
    0x21f3b27: lea    r15,[rsp+0x8]
    0x21f3b2c: mov    rsi,rsp
    0x21f3b2f: mov    rdi,r15
    0x21f3b32: call   1f3f760 <GameCore::Optional<int>::Optional(decltype(nullptr) const&)@plt>
    0x21f3b37: jmp    21f3b5d
    0x21f3b39: mov    rax,QWORD PTR [rbx]
    0x21f3b3c: mov    esi,0x7
    0x21f3b41: mov    rdi,rbx
    0x21f3b44: call   QWORD PTR [rax+0xf8]
    0x21f3b4a: mov    DWORD PTR [rsp],eax
    0x21f3b4d: lea    r15,[rsp+0x8]
    0x21f3b52: mov    rsi,rsp
    0x21f3b55: mov    rdi,r15
    0x21f3b58: call   1e6a160 <GameCore::Optional<int>::Optional(int const&)@plt>
    0x21f3b5d: mov    rdi,r14
    0x21f3b60: mov    rsi,r15
    0x21f3b63: call   1e5c8f0 <GameCore::Definition::DiplomaticStateTransition::SetRequireTransitionMin(GameCore::Optional<int> const&)@plt>
    0x21f3b68: mov    rax,QWORD PTR [rbx]
    0x21f3b6b: mov    esi,0x8
    0x21f3b70: mov    rdi,rbx
    0x21f3b73: call   QWORD PTR [rax+0xf8]
    0x21f3b79: mov    rdi,r14
    0x21f3b7c: mov    esi,eax
    0x21f3b7e: call   1f3fe30 <GameCore::Definition::DiplomaticStateTransition::SetThrottleTurns(int)@plt>
    0x21f3b83: mov    rax,QWORD PTR [rbx]
    0x21f3b86: mov    esi,0x9
    0x21f3b8b: mov    rdi,rbx
    0x21f3b8e: call   QWORD PTR [rax+0xe8]
    0x21f3b94: mov    rdi,r14
    0x21f3b97: mov    rsi,rax
    0x21f3b9a: call   1eb5210 <GameCore::Definition::DiplomaticStateTransition::SetTransitionState(char const*)@plt>
    0x21f3b9f: mov    rax,r14
    0x21f3ba2: add    rsp,0x10
    0x21f3ba6: pop    rbx
    0x21f3ba7: pop    r14
    0x21f3ba9: pop    r15
    0x21f3bab: ret
    0x21f3bac: mov    rbx,rax
    0x21f3baf: mov    rdi,r14
    0x21f3bb2: call   1e79f60 <operator delete(void*)@plt>
    0x21f3bb7: mov    rdi,rbx
    0x21f3bba: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x21f38f0);
}

// XP2 pending 0x21f3bc0
const char * DiplomaticStateTransitionCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x21f3bc0: lea    rax,[rip+0xc457e6]        # 2e393ad <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x378d>
    0x21f3bc7: ret
    */
    xp2::unimplemented(0x21f3bc0);
}

// XP2 pending 0x21f3bd0
const char * DiplomaticStateTransitionCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x21f3bd0: lea    rax,[rip+0xc45806]        # 2e393dd <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x37bd>
    0x21f3bd7: ret
    */
    xp2::unimplemented(0x21f3bd0);
}

} // namespace xp2::GameCore::Definition
