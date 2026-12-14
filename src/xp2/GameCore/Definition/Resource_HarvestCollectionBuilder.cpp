#include "xp2/GameCore/Definition/Resource_HarvestCollectionBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2215e80
GameCore::Definition::Resource_Harvest * Resource_HarvestCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x2215e80: push   r14
    0x2215e82: push   rbx
    0x2215e83: push   rax
    0x2215e84: mov    r14,rdi
    0x2215e87: mov    edi,0x50
    0x2215e8c: call   1e72570 <operator new(unsigned long)@plt>
    0x2215e91: mov    rbx,rax
    0x2215e94: xorps  xmm0,xmm0
    0x2215e97: movaps XMMWORD PTR [rbx+0x40],xmm0
    0x2215e9b: movaps XMMWORD PTR [rbx+0x30],xmm0
    0x2215e9f: movaps XMMWORD PTR [rbx+0x20],xmm0
    0x2215ea3: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x2215ea7: movaps XMMWORD PTR [rbx],xmm0
    0x2215eaa: mov    rdi,rbx
    0x2215ead: call   1ee1550 <GameCore::Definition::Resource_Harvest::Resource_Harvest()@plt>
    0x2215eb2: mov    rax,QWORD PTR [r14]
    0x2215eb5: xor    esi,esi
    0x2215eb7: mov    rdi,r14
    0x2215eba: call   QWORD PTR [rax+0xf8]
    0x2215ec0: mov    rdi,rbx
    0x2215ec3: mov    esi,eax
    0x2215ec5: call   1e34ef0 <GameCore::Definition::Resource_Harvest::SetDatabaseRowId(int)@plt>
    0x2215eca: mov    rax,QWORD PTR [r14]
    0x2215ecd: mov    esi,0x1
    0x2215ed2: mov    rdi,r14
    0x2215ed5: call   QWORD PTR [rax+0xf8]
    0x2215edb: mov    rdi,rbx
    0x2215ede: mov    esi,eax
    0x2215ee0: call   1e9cf90 <GameCore::Definition::Resource_Harvest::SetAmount(int)@plt>
    0x2215ee5: mov    rax,QWORD PTR [r14]
    0x2215ee8: mov    esi,0x2
    0x2215eed: mov    rdi,r14
    0x2215ef0: call   QWORD PTR [rax+0xd0]
    0x2215ef6: cmp    eax,0x5
    0x2215ef9: jne    2215f02
    0x2215efb: xor    esi,esi
    0x2215efd: mov    rdi,rbx
    0x2215f00: jmp    2215f19
    0x2215f02: mov    rax,QWORD PTR [r14]
    0x2215f05: mov    esi,0x2
    0x2215f0a: mov    rdi,r14
    0x2215f0d: call   QWORD PTR [rax+0xe8]
    0x2215f13: mov    rdi,rbx
    0x2215f16: mov    rsi,rax
    0x2215f19: call   1eae0a0 <GameCore::Definition::Resource_Harvest::SetPrereqTech(char const*)@plt>
    0x2215f1e: mov    rax,QWORD PTR [r14]
    0x2215f21: mov    esi,0x3
    0x2215f26: mov    rdi,r14
    0x2215f29: call   QWORD PTR [rax+0xe8]
    0x2215f2f: mov    rdi,rbx
    0x2215f32: mov    rsi,rax
    0x2215f35: call   1e355f0 <GameCore::Definition::Resource_Harvest::SetResourceType(char const*)@plt>
    0x2215f3a: mov    rax,QWORD PTR [r14]
    0x2215f3d: mov    esi,0x4
    0x2215f42: mov    rdi,r14
    0x2215f45: call   QWORD PTR [rax+0xe8]
    0x2215f4b: mov    rdi,rbx
    0x2215f4e: mov    rsi,rax
    0x2215f51: call   1e16120 <GameCore::Definition::Resource_Harvest::SetYieldType(char const*)@plt>
    0x2215f56: mov    rax,rbx
    0x2215f59: add    rsp,0x8
    0x2215f5d: pop    rbx
    0x2215f5e: pop    r14
    0x2215f60: ret
    0x2215f61: mov    r14,rax
    0x2215f64: mov    rdi,rbx
    0x2215f67: call   1e79f60 <operator delete(void*)@plt>
    0x2215f6c: mov    rdi,r14
    0x2215f6f: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2215e80);
}

// XP2 pending 0x2215f80
const char * Resource_HarvestCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x2215f80: lea    rax,[rip+0xc2ac81]        # 2e40c08 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xafe8>
    0x2215f87: ret
    */
    xp2::unimplemented(0x2215f80);
}

// XP2 pending 0x2215f90
const char * Resource_HarvestCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x2215f90: lea    rax,[rip+0xc2ac98]        # 2e40c2f <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xb00f>
    0x2215f97: ret
    */
    xp2::unimplemented(0x2215f90);
}

} // namespace xp2::GameCore::Definition
