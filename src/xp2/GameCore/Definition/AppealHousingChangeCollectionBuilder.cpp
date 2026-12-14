#include "xp2/GameCore/Definition/AppealHousingChangeCollectionBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x21e9310
GameCore::Definition::AppealHousingChange * AppealHousingChangeCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x21e9310: push   r14
    0x21e9312: push   rbx
    0x21e9313: push   rax
    0x21e9314: mov    rbx,rdi
    0x21e9317: mov    edi,0x30
    0x21e931c: call   1e72570 <operator new(unsigned long)@plt>
    0x21e9321: mov    r14,rax
    0x21e9324: xorps  xmm0,xmm0
    0x21e9327: movaps XMMWORD PTR [r14+0x20],xmm0
    0x21e932c: movaps XMMWORD PTR [r14+0x10],xmm0
    0x21e9331: movaps XMMWORD PTR [r14],xmm0
    0x21e9335: mov    rdi,r14
    0x21e9338: call   1f306e0 <GameCore::Definition::AppealHousingChange::AppealHousingChange()@plt>
    0x21e933d: mov    rax,QWORD PTR [rbx]
    0x21e9340: xor    esi,esi
    0x21e9342: mov    rdi,rbx
    0x21e9345: call   QWORD PTR [rax+0xf8]
    0x21e934b: mov    rdi,r14
    0x21e934e: mov    esi,eax
    0x21e9350: call   1edbf70 <GameCore::Definition::AppealHousingChange::SetDatabaseRowId(int)@plt>
    0x21e9355: mov    rax,QWORD PTR [rbx]
    0x21e9358: mov    esi,0x1
    0x21e935d: mov    rdi,rbx
    0x21e9360: call   QWORD PTR [rax+0xf8]
    0x21e9366: mov    rdi,r14
    0x21e9369: mov    esi,eax
    0x21e936b: call   1e90f70 <GameCore::Definition::AppealHousingChange::SetAppealChange(int)@plt>
    0x21e9370: mov    rax,QWORD PTR [rbx]
    0x21e9373: mov    esi,0x2
    0x21e9378: mov    rdi,rbx
    0x21e937b: call   QWORD PTR [rax+0xe8]
    0x21e9381: mov    rdi,r14
    0x21e9384: mov    rsi,rax
    0x21e9387: call   1e11130 <GameCore::Definition::AppealHousingChange::SetDescription(char const*)@plt>
    0x21e938c: mov    rax,QWORD PTR [rbx]
    0x21e938f: mov    esi,0x3
    0x21e9394: mov    rdi,rbx
    0x21e9397: call   QWORD PTR [rax+0xe8]
    0x21e939d: mov    rdi,r14
    0x21e93a0: mov    rsi,rax
    0x21e93a3: call   1facb90 <GameCore::Definition::AppealHousingChange::SetDistrictType(char const*)@plt>
    0x21e93a8: mov    rax,QWORD PTR [rbx]
    0x21e93ab: mov    esi,0x4
    0x21e93b0: mov    rdi,rbx
    0x21e93b3: call   QWORD PTR [rax+0xf8]
    0x21e93b9: mov    rdi,r14
    0x21e93bc: mov    esi,eax
    0x21e93be: call   1fad4d0 <GameCore::Definition::AppealHousingChange::SetMinimumValue(int)@plt>
    0x21e93c3: mov    rax,r14
    0x21e93c6: add    rsp,0x8
    0x21e93ca: pop    rbx
    0x21e93cb: pop    r14
    0x21e93cd: ret
    0x21e93ce: mov    rbx,rax
    0x21e93d1: mov    rdi,r14
    0x21e93d4: call   1e79f60 <operator delete(void*)@plt>
    0x21e93d9: mov    rdi,rbx
    0x21e93dc: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x21e9310);
}

// XP2 pending 0x21e93f0
const char * AppealHousingChangeCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x21e93f0: lea    rax,[rip+0xc4d0dc]        # 2e364d3 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x8b3>
    0x21e93f7: ret
    */
    xp2::unimplemented(0x21e93f0);
}

// XP2 pending 0x21e9400
const char * AppealHousingChangeCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x21e9400: lea    rax,[rip+0xc4d0f6]        # 2e364fd <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x8dd>
    0x21e9407: ret
    */
    xp2::unimplemented(0x21e9400);
}

} // namespace xp2::GameCore::Definition
