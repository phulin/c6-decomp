#include "xp2/GameCore/Definition/UnitCaptureCollectionBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x221c830
GameCore::Definition::UnitCapture * UnitCaptureCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x221c830: push   r14
    0x221c832: push   rbx
    0x221c833: push   rax
    0x221c834: mov    r14,rdi
    0x221c837: mov    edi,0x30
    0x221c83c: call   1e72570 <operator new(unsigned long)@plt>
    0x221c841: mov    rbx,rax
    0x221c844: xorps  xmm0,xmm0
    0x221c847: movaps XMMWORD PTR [rbx+0x20],xmm0
    0x221c84b: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x221c84f: movaps XMMWORD PTR [rbx],xmm0
    0x221c852: mov    rdi,rbx
    0x221c855: call   1ee07a0 <GameCore::Definition::UnitCapture::UnitCapture()@plt>
    0x221c85a: mov    rax,QWORD PTR [r14]
    0x221c85d: xor    esi,esi
    0x221c85f: mov    rdi,r14
    0x221c862: call   QWORD PTR [rax+0xf8]
    0x221c868: mov    rdi,rbx
    0x221c86b: mov    esi,eax
    0x221c86d: call   1ee1490 <GameCore::Definition::UnitCapture::SetDatabaseRowId(int)@plt>
    0x221c872: mov    rax,QWORD PTR [r14]
    0x221c875: mov    esi,0x1
    0x221c87a: mov    rdi,r14
    0x221c87d: call   QWORD PTR [rax+0xe8]
    0x221c883: mov    rdi,rbx
    0x221c886: mov    rsi,rax
    0x221c889: call   1f24780 <GameCore::Definition::UnitCapture::SetBecomesUnitType(char const*)@plt>
    0x221c88e: mov    rax,QWORD PTR [r14]
    0x221c891: mov    esi,0x2
    0x221c896: mov    rdi,r14
    0x221c899: call   QWORD PTR [rax+0xe8]
    0x221c89f: mov    rdi,rbx
    0x221c8a2: mov    rsi,rax
    0x221c8a5: call   1f954e0 <GameCore::Definition::UnitCapture::SetCapturedUnitType(char const*)@plt>
    0x221c8aa: mov    rax,rbx
    0x221c8ad: add    rsp,0x8
    0x221c8b1: pop    rbx
    0x221c8b2: pop    r14
    0x221c8b4: ret
    0x221c8b5: mov    r14,rax
    0x221c8b8: mov    rdi,rbx
    0x221c8bb: call   1e79f60 <operator delete(void*)@plt>
    0x221c8c0: mov    rdi,r14
    0x221c8c3: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x221c830);
}

// XP2 pending 0x221c8d0
const char * UnitCaptureCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x221c8d0: lea    rax,[rip+0xc2651f]        # 2e42df6 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xd1d6>
    0x221c8d7: ret
    */
    xp2::unimplemented(0x221c8d0);
}

// XP2 pending 0x221c8e0
const char * UnitCaptureCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x221c8e0: lea    rax,[rip+0xc26531]        # 2e42e18 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xd1f8>
    0x221c8e7: ret
    */
    xp2::unimplemented(0x221c8e0);
}

} // namespace xp2::GameCore::Definition
