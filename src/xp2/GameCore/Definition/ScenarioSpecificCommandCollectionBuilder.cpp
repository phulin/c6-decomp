#include "xp2/GameCore/Definition/ScenarioSpecificCommandCollectionBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2217060
GameCore::Definition::ScenarioSpecificCommand * ScenarioSpecificCommandCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x2217060: push   r14
    0x2217062: push   rbx
    0x2217063: push   rax
    0x2217064: mov    r14,rdi
    0x2217067: mov    edi,0x40
    0x221706c: call   1e72570 <operator new(unsigned long)@plt>
    0x2217071: mov    rbx,rax
    0x2217074: xorps  xmm0,xmm0
    0x2217077: movaps XMMWORD PTR [rbx+0x30],xmm0
    0x221707b: movaps XMMWORD PTR [rbx+0x20],xmm0
    0x221707f: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x2217083: movaps XMMWORD PTR [rbx],xmm0
    0x2217086: mov    rdi,rbx
    0x2217089: call   1f106a0 <GameCore::Definition::ScenarioSpecificCommand::ScenarioSpecificCommand()@plt>
    0x221708e: mov    rax,QWORD PTR [r14]
    0x2217091: xor    esi,esi
    0x2217093: mov    rdi,r14
    0x2217096: call   QWORD PTR [rax+0xf8]
    0x221709c: mov    rdi,rbx
    0x221709f: mov    esi,eax
    0x22170a1: call   1f3b440 <GameCore::Definition::ScenarioSpecificCommand::SetDatabaseRowId(int)@plt>
    0x22170a6: mov    rax,QWORD PTR [r14]
    0x22170a9: mov    esi,0x1
    0x22170ae: mov    rdi,r14
    0x22170b1: call   QWORD PTR [rax+0xe8]
    0x22170b7: mov    rdi,rbx
    0x22170ba: mov    rsi,rax
    0x22170bd: call   1e297a0 <GameCore::Definition::ScenarioSpecificCommand::SetCommandName(char const*)@plt>
    0x22170c2: mov    rax,QWORD PTR [r14]
    0x22170c5: mov    esi,0x2
    0x22170ca: mov    rdi,r14
    0x22170cd: call   QWORD PTR [rax+0xd0]
    0x22170d3: cmp    eax,0x5
    0x22170d6: jne    22170df
    0x22170d8: xor    esi,esi
    0x22170da: mov    rdi,rbx
    0x22170dd: jmp    22170f6
    0x22170df: mov    rax,QWORD PTR [r14]
    0x22170e2: mov    esi,0x2
    0x22170e7: mov    rdi,r14
    0x22170ea: call   QWORD PTR [rax+0xe8]
    0x22170f0: mov    rdi,rbx
    0x22170f3: mov    rsi,rax
    0x22170f6: call   1fb8100 <GameCore::Definition::ScenarioSpecificCommand::SetTargetHeuristic(char const*)@plt>
    0x22170fb: mov    rax,QWORD PTR [r14]
    0x22170fe: mov    esi,0x3
    0x2217103: mov    rdi,r14
    0x2217106: call   QWORD PTR [rax+0xe8]
    0x221710c: mov    rdi,rbx
    0x221710f: mov    rsi,rax
    0x2217112: call   1ea9890 <GameCore::Definition::ScenarioSpecificCommand::SetTraitName(char const*)@plt>
    0x2217117: mov    rax,rbx
    0x221711a: add    rsp,0x8
    0x221711e: pop    rbx
    0x221711f: pop    r14
    0x2217121: ret
    0x2217122: mov    r14,rax
    0x2217125: mov    rdi,rbx
    0x2217128: call   1e79f60 <operator delete(void*)@plt>
    0x221712d: mov    rdi,r14
    0x2217130: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2217060);
}

// XP2 pending 0x2217140
const char * ScenarioSpecificCommandCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x2217140: lea    rax,[rip+0xc2a0d2]        # 2e41219 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xb5f9>
    0x2217147: ret
    */
    xp2::unimplemented(0x2217140);
}

// XP2 pending 0x2217150
const char * ScenarioSpecificCommandCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x2217150: lea    rax,[rip+0xc2a0ef]        # 2e41246 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xb626>
    0x2217157: ret
    */
    xp2::unimplemented(0x2217150);
}

} // namespace xp2::GameCore::Definition
