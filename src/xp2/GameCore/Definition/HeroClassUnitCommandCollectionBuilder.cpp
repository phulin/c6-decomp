#include "xp2/GameCore/Definition/HeroClassUnitCommandCollectionBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x21fef10
GameCore::Definition::HeroClassUnitCommand * HeroClassUnitCommandCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x21fef10: push   r15
    0x21fef12: push   r14
    0x21fef14: push   rbx
    0x21fef15: sub    rsp,0x20
    0x21fef19: mov    r14,rdi
    0x21fef1c: mov    edi,0x48
    0x21fef21: call   1e72570 <operator new(unsigned long)@plt>
    0x21fef26: mov    rbx,rax
    0x21fef29: xorps  xmm0,xmm0
    0x21fef2c: movaps XMMWORD PTR [rbx+0x30],xmm0
    0x21fef30: movaps XMMWORD PTR [rbx+0x20],xmm0
    0x21fef34: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x21fef38: movaps XMMWORD PTR [rbx],xmm0
    0x21fef3b: mov    QWORD PTR [rbx+0x40],0x0
    0x21fef43: mov    rdi,rbx
    0x21fef46: call   1e112b0 <GameCore::Definition::HeroClassUnitCommand::HeroClassUnitCommand()@plt>
    0x21fef4b: mov    rax,QWORD PTR [r14]
    0x21fef4e: xor    esi,esi
    0x21fef50: mov    rdi,r14
    0x21fef53: call   QWORD PTR [rax+0xf8]
    0x21fef59: mov    rdi,rbx
    0x21fef5c: mov    esi,eax
    0x21fef5e: call   1f10430 <GameCore::Definition::HeroClassUnitCommand::SetDatabaseRowId(int)@plt>
    0x21fef63: mov    rax,QWORD PTR [r14]
    0x21fef66: mov    esi,0x1
    0x21fef6b: mov    rdi,r14
    0x21fef6e: call   QWORD PTR [rax+0xe8]
    0x21fef74: mov    rdi,rbx
    0x21fef77: mov    rsi,rax
    0x21fef7a: call   1eab540 <GameCore::Definition::HeroClassUnitCommand::SetHeroClassType(char const*)@plt>
    0x21fef7f: mov    rax,QWORD PTR [r14]
    0x21fef82: mov    esi,0x2
    0x21fef87: mov    rdi,r14
    0x21fef8a: call   QWORD PTR [rax+0xd0]
    0x21fef90: cmp    eax,0x5
    0x21fef93: jne    21fefb2
    0x21fef95: mov    QWORD PTR [rsp+0x18],0x0
    0x21fef9e: lea    r15,[rsp+0x10]
    0x21fefa3: lea    rsi,[rsp+0x18]
    0x21fefa8: mov    rdi,r15
    0x21fefab: call   1e68e40 <GameCore::Optional<bool>::Optional(decltype(nullptr) const&)@plt>
    0x21fefb0: jmp    21fefd9
    0x21fefb2: mov    rax,QWORD PTR [r14]
    0x21fefb5: mov    esi,0x2
    0x21fefba: mov    rdi,r14
    0x21fefbd: call   QWORD PTR [rax+0xf0]
    0x21fefc3: mov    BYTE PTR [rsp+0x7],al
    0x21fefc7: lea    r15,[rsp+0x8]
    0x21fefcc: lea    rsi,[rsp+0x7]
    0x21fefd1: mov    rdi,r15
    0x21fefd4: call   1ec1840 <GameCore::Optional<bool>::Optional(bool const&)@plt>
    0x21fefd9: mov    rdi,rbx
    0x21fefdc: mov    rsi,r15
    0x21fefdf: call   1e57930 <GameCore::Definition::HeroClassUnitCommand::SetIsPassive(GameCore::Optional<bool> const&)@plt>
    0x21fefe4: mov    rax,QWORD PTR [r14]
    0x21fefe7: mov    esi,0x3
    0x21fefec: mov    rdi,r14
    0x21fefef: call   QWORD PTR [rax+0xe8]
    0x21feff5: mov    rdi,rbx
    0x21feff8: mov    rsi,rax
    0x21feffb: call   1ef10f0 <GameCore::Definition::HeroClassUnitCommand::SetUnitCommandType(char const*)@plt>
    0x21ff000: mov    rax,rbx
    0x21ff003: add    rsp,0x20
    0x21ff007: pop    rbx
    0x21ff008: pop    r14
    0x21ff00a: pop    r15
    0x21ff00c: ret
    0x21ff00d: mov    r14,rax
    0x21ff010: mov    rdi,rbx
    0x21ff013: call   1e79f60 <operator delete(void*)@plt>
    0x21ff018: mov    rdi,r14
    0x21ff01b: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x21fef10);
}

// XP2 pending 0x21ff020
const char * HeroClassUnitCommandCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x21ff020: lea    rax,[rip+0xc3dcb9]        # 2e3cce0 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x70c0>
    0x21ff027: ret
    */
    xp2::unimplemented(0x21ff020);
}

// XP2 pending 0x21ff030
const char * HeroClassUnitCommandCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x21ff030: lea    rax,[rip+0xc3dcd4]        # 2e3cd0b <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x70eb>
    0x21ff037: ret
    */
    xp2::unimplemented(0x21ff030);
}

} // namespace xp2::GameCore::Definition
