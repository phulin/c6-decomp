#include "xp2/GameCore/Definition/AgendaPreferredLeaderCollectionBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x21e8220
GameCore::Definition::AgendaPreferredLeader * AgendaPreferredLeaderCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x21e8220: push   r14
    0x21e8222: push   rbx
    0x21e8223: push   rax
    0x21e8224: mov    r14,rdi
    0x21e8227: mov    edi,0x40
    0x21e822c: call   1e72570 <operator new(unsigned long)@plt>
    0x21e8231: mov    rbx,rax
    0x21e8234: xorps  xmm0,xmm0
    0x21e8237: movaps XMMWORD PTR [rbx+0x30],xmm0
    0x21e823b: movaps XMMWORD PTR [rbx+0x20],xmm0
    0x21e823f: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x21e8243: movaps XMMWORD PTR [rbx],xmm0
    0x21e8246: mov    rdi,rbx
    0x21e8249: call   1e414c0 <GameCore::Definition::AgendaPreferredLeader::AgendaPreferredLeader()@plt>
    0x21e824e: mov    rax,QWORD PTR [r14]
    0x21e8251: xor    esi,esi
    0x21e8253: mov    rdi,r14
    0x21e8256: call   QWORD PTR [rax+0xf8]
    0x21e825c: mov    rdi,rbx
    0x21e825f: mov    esi,eax
    0x21e8261: call   1f30450 <GameCore::Definition::AgendaPreferredLeader::SetDatabaseRowId(int)@plt>
    0x21e8266: mov    rax,QWORD PTR [r14]
    0x21e8269: mov    esi,0x1
    0x21e826e: mov    rdi,r14
    0x21e8271: call   QWORD PTR [rax+0xe8]
    0x21e8277: mov    rdi,rbx
    0x21e827a: mov    rsi,rax
    0x21e827d: call   1e194b0 <GameCore::Definition::AgendaPreferredLeader::SetAgendaType(char const*)@plt>
    0x21e8282: mov    rax,QWORD PTR [r14]
    0x21e8285: mov    esi,0x2
    0x21e828a: mov    rdi,r14
    0x21e828d: call   QWORD PTR [rax+0xe8]
    0x21e8293: mov    rdi,rbx
    0x21e8296: mov    rsi,rax
    0x21e8299: call   1e4ac60 <GameCore::Definition::AgendaPreferredLeader::SetLeaderType(char const*)@plt>
    0x21e829e: mov    rax,QWORD PTR [r14]
    0x21e82a1: mov    esi,0x3
    0x21e82a6: mov    rdi,r14
    0x21e82a9: call   QWORD PTR [rax+0xf8]
    0x21e82af: mov    rdi,rbx
    0x21e82b2: mov    esi,eax
    0x21e82b4: call   1e6a930 <GameCore::Definition::AgendaPreferredLeader::SetPercentageChance(int)@plt>
    0x21e82b9: mov    rax,rbx
    0x21e82bc: add    rsp,0x8
    0x21e82c0: pop    rbx
    0x21e82c1: pop    r14
    0x21e82c3: ret
    0x21e82c4: mov    r14,rax
    0x21e82c7: mov    rdi,rbx
    0x21e82ca: call   1e79f60 <operator delete(void*)@plt>
    0x21e82cf: mov    rdi,r14
    0x21e82d2: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x21e8220);
}

// XP2 pending 0x21e82e0
const char * AgendaPreferredLeaderCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x21e82e0: lea    rax,[rip+0xc4dc8c]        # 2e35f73 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x353>
    0x21e82e7: ret
    */
    xp2::unimplemented(0x21e82e0);
}

// XP2 pending 0x21e82f0
const char * AgendaPreferredLeaderCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x21e82f0: lea    rax,[rip+0xc4dca8]        # 2e35f9f <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x37f>
    0x21e82f7: ret
    */
    xp2::unimplemented(0x21e82f0);
}

} // namespace xp2::GameCore::Definition
