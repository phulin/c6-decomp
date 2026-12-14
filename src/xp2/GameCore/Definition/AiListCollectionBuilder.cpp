#include "xp2/GameCore/Definition/AiListCollectionBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x21e8a10
GameCore::Definition::AiList * AiListCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x21e8a10: push   r14
    0x21e8a12: push   rbx
    0x21e8a13: push   rax
    0x21e8a14: mov    rbx,rdi
    0x21e8a17: mov    edi,0x78
    0x21e8a1c: call   1e72570 <operator new(unsigned long)@plt>
    0x21e8a21: mov    r14,rax
    0x21e8a24: xorps  xmm0,xmm0
    0x21e8a27: movaps XMMWORD PTR [r14+0x60],xmm0
    0x21e8a2c: movaps XMMWORD PTR [r14+0x50],xmm0
    0x21e8a31: movaps XMMWORD PTR [r14+0x40],xmm0
    0x21e8a36: movaps XMMWORD PTR [r14+0x30],xmm0
    0x21e8a3b: movaps XMMWORD PTR [r14+0x20],xmm0
    0x21e8a40: movaps XMMWORD PTR [r14+0x10],xmm0
    0x21e8a45: movaps XMMWORD PTR [r14],xmm0
    0x21e8a49: mov    QWORD PTR [r14+0x70],0x0
    0x21e8a51: mov    rdi,r14
    0x21e8a54: call   1ea5d00 <GameCore::Definition::AiList::AiList()@plt>
    0x21e8a59: mov    rax,QWORD PTR [rbx]
    0x21e8a5c: xor    esi,esi
    0x21e8a5e: mov    rdi,rbx
    0x21e8a61: call   QWORD PTR [rax+0xf8]
    0x21e8a67: mov    rdi,r14
    0x21e8a6a: mov    esi,eax
    0x21e8a6c: call   1f7e010 <GameCore::Definition::AiList::SetDatabaseRowId(int)@plt>
    0x21e8a71: mov    rax,QWORD PTR [rbx]
    0x21e8a74: mov    esi,0x1
    0x21e8a79: mov    rdi,rbx
    0x21e8a7c: call   QWORD PTR [rax+0xd0]
    0x21e8a82: cmp    eax,0x5
    0x21e8a85: jne    21e8a8e
    0x21e8a87: xor    esi,esi
    0x21e8a89: mov    rdi,r14
    0x21e8a8c: jmp    21e8aa5
    0x21e8a8e: mov    rax,QWORD PTR [rbx]
    0x21e8a91: mov    esi,0x1
    0x21e8a96: mov    rdi,rbx
    0x21e8a99: call   QWORD PTR [rax+0xe8]
    0x21e8a9f: mov    rdi,r14
    0x21e8aa2: mov    rsi,rax
    0x21e8aa5: call   1f44600 <GameCore::Definition::AiList::SetAgendaType(char const*)@plt>
    0x21e8aaa: mov    rax,QWORD PTR [rbx]
    0x21e8aad: mov    esi,0x2
    0x21e8ab2: mov    rdi,rbx
    0x21e8ab5: call   QWORD PTR [rax+0xd0]
    0x21e8abb: cmp    eax,0x5
    0x21e8abe: jne    21e8ac7
    0x21e8ac0: xor    esi,esi
    0x21e8ac2: mov    rdi,r14
    0x21e8ac5: jmp    21e8ade
    0x21e8ac7: mov    rax,QWORD PTR [rbx]
    0x21e8aca: mov    esi,0x2
    0x21e8acf: mov    rdi,rbx
    0x21e8ad2: call   QWORD PTR [rax+0xe8]
    0x21e8ad8: mov    rdi,r14
    0x21e8adb: mov    rsi,rax
    0x21e8ade: call   1f31ce0 <GameCore::Definition::AiList::SetLeaderType(char const*)@plt>
    0x21e8ae3: mov    rax,QWORD PTR [rbx]
    0x21e8ae6: mov    esi,0x3
    0x21e8aeb: mov    rdi,rbx
    0x21e8aee: call   QWORD PTR [rax+0xe8]
    0x21e8af4: mov    rdi,r14
    0x21e8af7: mov    rsi,rax
    0x21e8afa: call   1ed2d10 <GameCore::Definition::AiList::SetListType(char const*)@plt>
    0x21e8aff: mov    rax,QWORD PTR [rbx]
    0x21e8b02: mov    esi,0x4
    0x21e8b07: mov    rdi,rbx
    0x21e8b0a: call   QWORD PTR [rax+0xd0]
    0x21e8b10: cmp    eax,0x5
    0x21e8b13: jne    21e8b1c
    0x21e8b15: xor    esi,esi
    0x21e8b17: mov    rdi,r14
    0x21e8b1a: jmp    21e8b33
    0x21e8b1c: mov    rax,QWORD PTR [rbx]
    0x21e8b1f: mov    esi,0x4
    0x21e8b24: mov    rdi,rbx
    0x21e8b27: call   QWORD PTR [rax+0xe8]
    0x21e8b2d: mov    rdi,r14
    0x21e8b30: mov    rsi,rax
    0x21e8b33: call   1f4fef0 <GameCore::Definition::AiList::SetMaxDifficulty(char const*)@plt>
    0x21e8b38: mov    rax,QWORD PTR [rbx]
    0x21e8b3b: mov    esi,0x5
    0x21e8b40: mov    rdi,rbx
    0x21e8b43: call   QWORD PTR [rax+0xd0]
    0x21e8b49: cmp    eax,0x5
    0x21e8b4c: jne    21e8b55
    0x21e8b4e: xor    esi,esi
    0x21e8b50: mov    rdi,r14
    0x21e8b53: jmp    21e8b6c
    0x21e8b55: mov    rax,QWORD PTR [rbx]
    0x21e8b58: mov    esi,0x5
    0x21e8b5d: mov    rdi,rbx
    0x21e8b60: call   QWORD PTR [rax+0xe8]
    0x21e8b66: mov    rdi,r14
    0x21e8b69: mov    rsi,rax
    0x21e8b6c: call   1e1d600 <GameCore::Definition::AiList::SetMinDifficulty(char const*)@plt>
    0x21e8b71: mov    rax,QWORD PTR [rbx]
    0x21e8b74: mov    esi,0x6
    0x21e8b79: mov    rdi,rbx
    0x21e8b7c: call   QWORD PTR [rax+0xe8]
    0x21e8b82: mov    rdi,r14
    0x21e8b85: mov    rsi,rax
    0x21e8b88: call   1f6b2f0 <GameCore::Definition::AiList::SetSystem(char const*)@plt>
    0x21e8b8d: mov    rax,r14
    0x21e8b90: add    rsp,0x8
    0x21e8b94: pop    rbx
    0x21e8b95: pop    r14
    0x21e8b97: ret
    0x21e8b98: mov    rbx,rax
    0x21e8b9b: mov    rdi,r14
    0x21e8b9e: call   1e79f60 <operator delete(void*)@plt>
    0x21e8ba3: mov    rdi,rbx
    0x21e8ba6: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x21e8a10);
}

// XP2 pending 0x21e8bb0
const char * AiListCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x21e8bb0: lea    rax,[rip+0xc4d657]        # 2e3620e <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x5ee>
    0x21e8bb7: ret
    */
    xp2::unimplemented(0x21e8bb0);
}

// XP2 pending 0x21e8bc0
const char * AiListCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x21e8bc0: lea    rax,[rip+0xc4d664]        # 2e3622b <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x60b>
    0x21e8bc7: ret
    */
    xp2::unimplemented(0x21e8bc0);
}

} // namespace xp2::GameCore::Definition
