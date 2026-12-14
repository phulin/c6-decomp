#include "xp2/GameCore/Definition/EmergencyAlliance_XP2CollectionBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x21f63d0
GameCore::Definition::EmergencyAlliance_XP2 * EmergencyAlliance_XP2CollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x21f63d0: push   r14
    0x21f63d2: push   rbx
    0x21f63d3: push   rax
    0x21f63d4: mov    rbx,rdi
    0x21f63d7: mov    edi,0x90
    0x21f63dc: call   1e72570 <operator new(unsigned long)@plt>
    0x21f63e1: mov    r14,rax
    0x21f63e4: xorps  xmm0,xmm0
    0x21f63e7: movaps XMMWORD PTR [r14+0x80],xmm0
    0x21f63ef: movaps XMMWORD PTR [r14+0x70],xmm0
    0x21f63f4: movaps XMMWORD PTR [r14+0x60],xmm0
    0x21f63f9: movaps XMMWORD PTR [r14+0x50],xmm0
    0x21f63fe: movaps XMMWORD PTR [r14+0x40],xmm0
    0x21f6403: movaps XMMWORD PTR [r14+0x30],xmm0
    0x21f6408: movaps XMMWORD PTR [r14+0x20],xmm0
    0x21f640d: movaps XMMWORD PTR [r14+0x10],xmm0
    0x21f6412: movaps XMMWORD PTR [r14],xmm0
    0x21f6416: mov    rdi,r14
    0x21f6419: call   1f69ea0 <GameCore::Definition::EmergencyAlliance_XP2::EmergencyAlliance_XP2()@plt>
    0x21f641e: mov    rax,QWORD PTR [rbx]
    0x21f6421: xor    esi,esi
    0x21f6423: mov    rdi,rbx
    0x21f6426: call   QWORD PTR [rax+0xf8]
    0x21f642c: mov    rdi,r14
    0x21f642f: mov    esi,eax
    0x21f6431: call   1e37480 <GameCore::Definition::EmergencyAlliance_XP2::SetDatabaseRowId(int)@plt>
    0x21f6436: mov    rax,QWORD PTR [rbx]
    0x21f6439: mov    esi,0x1
    0x21f643e: mov    rdi,rbx
    0x21f6441: call   QWORD PTR [rax+0xd0]
    0x21f6447: cmp    eax,0x5
    0x21f644a: jne    21f6453
    0x21f644c: xor    esi,esi
    0x21f644e: mov    rdi,r14
    0x21f6451: jmp    21f646a
    0x21f6453: mov    rax,QWORD PTR [rbx]
    0x21f6456: mov    esi,0x1
    0x21f645b: mov    rdi,rbx
    0x21f645e: call   QWORD PTR [rax+0xe8]
    0x21f6464: mov    rdi,r14
    0x21f6467: mov    rsi,rax
    0x21f646a: call   1ecfe50 <GameCore::Definition::EmergencyAlliance_XP2::SetEmergencyType(char const*)@plt>
    0x21f646f: mov    rax,QWORD PTR [rbx]
    0x21f6472: mov    esi,0x2
    0x21f6477: mov    rdi,rbx
    0x21f647a: call   QWORD PTR [rax+0xf0]
    0x21f6480: movzx  esi,al
    0x21f6483: mov    rdi,r14
    0x21f6486: call   1e391a0 <GameCore::Definition::EmergencyAlliance_XP2::SetIsHostile(bool)@plt>
    0x21f648b: mov    rax,QWORD PTR [rbx]
    0x21f648e: mov    esi,0x3
    0x21f6493: mov    rdi,rbx
    0x21f6496: call   QWORD PTR [rax+0xf0]
    0x21f649c: movzx  esi,al
    0x21f649f: mov    rdi,r14
    0x21f64a2: call   1f58e00 <GameCore::Definition::EmergencyAlliance_XP2::SetIsNoCongress(bool)@plt>
    0x21f64a7: mov    rax,QWORD PTR [rbx]
    0x21f64aa: mov    esi,0x4
    0x21f64af: mov    rdi,rbx
    0x21f64b2: call   QWORD PTR [rax+0xf0]
    0x21f64b8: movzx  esi,al
    0x21f64bb: mov    rdi,r14
    0x21f64be: call   1f3a180 <GameCore::Definition::EmergencyAlliance_XP2::SetIsNoTarget(bool)@plt>
    0x21f64c3: mov    rax,QWORD PTR [rbx]
    0x21f64c6: mov    esi,0x5
    0x21f64cb: mov    rdi,rbx
    0x21f64ce: call   QWORD PTR [rax+0xd0]
    0x21f64d4: cmp    eax,0x5
    0x21f64d7: jne    21f64e0
    0x21f64d9: xor    esi,esi
    0x21f64db: mov    rdi,r14
    0x21f64de: jmp    21f64f7
    0x21f64e0: mov    rax,QWORD PTR [rbx]
    0x21f64e3: mov    esi,0x5
    0x21f64e8: mov    rdi,rbx
    0x21f64eb: call   QWORD PTR [rax+0xe8]
    0x21f64f1: mov    rdi,r14
    0x21f64f4: mov    rsi,rax
    0x21f64f7: call   1ecd130 <GameCore::Definition::EmergencyAlliance_XP2::SetUIBackgroundPrefix(char const*)@plt>
    0x21f64fc: mov    rax,QWORD PTR [rbx]
    0x21f64ff: mov    esi,0x6
    0x21f6504: mov    rdi,rbx
    0x21f6507: call   QWORD PTR [rax+0xd0]
    0x21f650d: cmp    eax,0x5
    0x21f6510: jne    21f6519
    0x21f6512: xor    esi,esi
    0x21f6514: mov    rdi,r14
    0x21f6517: jmp    21f6530
    0x21f6519: mov    rax,QWORD PTR [rbx]
    0x21f651c: mov    esi,0x6
    0x21f6521: mov    rdi,rbx
    0x21f6524: call   QWORD PTR [rax+0xe8]
    0x21f652a: mov    rdi,r14
    0x21f652d: mov    rsi,rax
    0x21f6530: call   1ecefc0 <GameCore::Definition::EmergencyAlliance_XP2::SetUIType(char const*)@plt>
    0x21f6535: mov    rax,r14
    0x21f6538: add    rsp,0x8
    0x21f653c: pop    rbx
    0x21f653d: pop    r14
    0x21f653f: ret
    0x21f6540: mov    rbx,rax
    0x21f6543: mov    rdi,r14
    0x21f6546: call   1e79f60 <operator delete(void*)@plt>
    0x21f654b: mov    rdi,rbx
    0x21f654e: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x21f63d0);
}

// XP2 pending 0x21f6560
const char * EmergencyAlliance_XP2CollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x21f6560: lea    rax,[rip+0xc43c27]        # 2e3a18e <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x456e>
    0x21f6567: ret
    */
    xp2::unimplemented(0x21f6560);
}

// XP2 pending 0x21f6570
const char * EmergencyAlliance_XP2CollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x21f6570: lea    rax,[rip+0xc43c3c]        # 2e3a1b3 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x4593>
    0x21f6577: ret
    */
    xp2::unimplemented(0x21f6570);
}

} // namespace xp2::GameCore::Definition
