#include "xp2/GameCore/Definition/MomentDataTypeCollectionBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2203070
GameCore::Definition::MomentDataType * MomentDataTypeCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x2203070: push   r14
    0x2203072: push   rbx
    0x2203073: sub    rsp,0x18
    0x2203077: mov    rbx,rdi
    0x220307a: mov    edi,0x30
    0x220307f: call   1e72570 <operator new(unsigned long)@plt>
    0x2203084: mov    r14,rax
    0x2203087: xorps  xmm0,xmm0
    0x220308a: movaps XMMWORD PTR [r14+0x20],xmm0
    0x220308f: movaps XMMWORD PTR [r14+0x10],xmm0
    0x2203094: movaps XMMWORD PTR [r14],xmm0
    0x2203098: mov    rdi,r14
    0x220309b: call   1e2acd0 <GameCore::Definition::MomentDataType::MomentDataType()@plt>
    0x22030a0: mov    rax,QWORD PTR [rbx]
    0x22030a3: xor    esi,esi
    0x22030a5: mov    rdi,rbx
    0x22030a8: call   QWORD PTR [rax+0xf8]
    0x22030ae: mov    rdi,r14
    0x22030b1: mov    esi,eax
    0x22030b3: call   1f5c4c0 <GameCore::Definition::MomentDataType::SetDatabaseRowId(int)@plt>
    0x22030b8: mov    rax,QWORD PTR [rbx]
    0x22030bb: mov    esi,0x1
    0x22030c0: mov    rdi,rbx
    0x22030c3: call   QWORD PTR [rax+0xe8]
    0x22030c9: mov    rdi,r14
    0x22030cc: mov    rsi,rax
    0x22030cf: call   1ee10e0 <GameCore::Definition::MomentDataType::SetMomentDataType(char const*)@plt>
    0x22030d4: mov    rax,QWORD PTR [rbx]
    0x22030d7: mov    esi,0x2
    0x22030dc: mov    rdi,rbx
    0x22030df: call   QWORD PTR [rax+0xd0]
    0x22030e5: cmp    eax,0x5
    0x22030e8: jne    2203107
    0x22030ea: mov    QWORD PTR [rsp+0x8],0x0
    0x22030f3: lea    rbx,[rsp+0x10]
    0x22030f8: lea    rsi,[rsp+0x8]
    0x22030fd: mov    rdi,rbx
    0x2203100: call   1f3f760 <GameCore::Optional<int>::Optional(decltype(nullptr) const&)@plt>
    0x2203105: jmp    220312e
    0x2203107: mov    rax,QWORD PTR [rbx]
    0x220310a: mov    esi,0x2
    0x220310f: mov    rdi,rbx
    0x2203112: call   QWORD PTR [rax+0xf8]
    0x2203118: mov    DWORD PTR [rsp+0x8],eax
    0x220311c: lea    rbx,[rsp+0x10]
    0x2203121: lea    rsi,[rsp+0x8]
    0x2203126: mov    rdi,rbx
    0x2203129: call   1e6a160 <GameCore::Optional<int>::Optional(int const&)@plt>
    0x220312e: mov    rdi,r14
    0x2203131: mov    rsi,rbx
    0x2203134: call   1e9fb60 <GameCore::Definition::MomentDataType::SetName(GameCore::Optional<int> const&)@plt>
    0x2203139: mov    rax,r14
    0x220313c: add    rsp,0x18
    0x2203140: pop    rbx
    0x2203141: pop    r14
    0x2203143: ret
    0x2203144: mov    rbx,rax
    0x2203147: mov    rdi,r14
    0x220314a: call   1e79f60 <operator delete(void*)@plt>
    0x220314f: mov    rdi,rbx
    0x2203152: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2203070);
}

// XP2 pending 0x2203160
const char * MomentDataTypeCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x2203160: lea    rax,[rip+0xc3b066]        # 2e3e1cd <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x85ad>
    0x2203167: ret
    */
    xp2::unimplemented(0x2203160);
}

// XP2 pending 0x2203170
const char * MomentDataTypeCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x2203170: lea    rax,[rip+0xc3b07b]        # 2e3e1f2 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x85d2>
    0x2203177: ret
    */
    xp2::unimplemented(0x2203170);
}

} // namespace xp2::GameCore::Definition
