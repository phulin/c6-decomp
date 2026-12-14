#include "xp2/GameCore/Definition/Project_GreatPersonPointCollectionBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2206a20
GameCore::Definition::Project_GreatPersonPoint * Project_GreatPersonPointCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x2206a20: push   r14
    0x2206a22: push   rbx
    0x2206a23: push   rax
    0x2206a24: mov    r14,rdi
    0x2206a27: mov    edi,0x50
    0x2206a2c: call   1e72570 <operator new(unsigned long)@plt>
    0x2206a31: mov    rbx,rax
    0x2206a34: xorps  xmm0,xmm0
    0x2206a37: movaps XMMWORD PTR [rbx+0x40],xmm0
    0x2206a3b: movaps XMMWORD PTR [rbx+0x30],xmm0
    0x2206a3f: movaps XMMWORD PTR [rbx+0x20],xmm0
    0x2206a43: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x2206a47: movaps XMMWORD PTR [rbx],xmm0
    0x2206a4a: mov    rdi,rbx
    0x2206a4d: call   1fb58b0 <GameCore::Definition::Project_GreatPersonPoint::Project_GreatPersonPoint()@plt>
    0x2206a52: mov    rax,QWORD PTR [r14]
    0x2206a55: xor    esi,esi
    0x2206a57: mov    rdi,r14
    0x2206a5a: call   QWORD PTR [rax+0xf8]
    0x2206a60: mov    rdi,rbx
    0x2206a63: mov    esi,eax
    0x2206a65: call   1f99bf0 <GameCore::Definition::Project_GreatPersonPoint::SetDatabaseRowId(int)@plt>
    0x2206a6a: mov    rax,QWORD PTR [r14]
    0x2206a6d: mov    esi,0x1
    0x2206a72: mov    rdi,r14
    0x2206a75: call   QWORD PTR [rax+0xe8]
    0x2206a7b: mov    rdi,rbx
    0x2206a7e: mov    rsi,rax
    0x2206a81: call   1ef3f80 <GameCore::Definition::Project_GreatPersonPoint::SetGreatPersonClassType(char const*)@plt>
    0x2206a86: mov    rax,QWORD PTR [r14]
    0x2206a89: mov    esi,0x2
    0x2206a8e: mov    rdi,r14
    0x2206a91: call   QWORD PTR [rax+0xe8]
    0x2206a97: mov    rdi,rbx
    0x2206a9a: mov    rsi,rax
    0x2206a9d: call   1ef0e50 <GameCore::Definition::Project_GreatPersonPoint::SetPointProgressionModel(char const*)@plt>
    0x2206aa2: mov    rax,QWORD PTR [r14]
    0x2206aa5: mov    esi,0x3
    0x2206aaa: mov    rdi,r14
    0x2206aad: call   QWORD PTR [rax+0xf8]
    0x2206ab3: mov    rdi,rbx
    0x2206ab6: mov    esi,eax
    0x2206ab8: call   1eb42c0 <GameCore::Definition::Project_GreatPersonPoint::SetPointProgressionParam1(int)@plt>
    0x2206abd: mov    rax,QWORD PTR [r14]
    0x2206ac0: mov    esi,0x4
    0x2206ac5: mov    rdi,r14
    0x2206ac8: call   QWORD PTR [rax+0xf8]
    0x2206ace: mov    rdi,rbx
    0x2206ad1: mov    esi,eax
    0x2206ad3: call   1ed54d0 <GameCore::Definition::Project_GreatPersonPoint::SetPoints(int)@plt>
    0x2206ad8: mov    rax,QWORD PTR [r14]
    0x2206adb: mov    esi,0x5
    0x2206ae0: mov    rdi,r14
    0x2206ae3: call   QWORD PTR [rax+0xe8]
    0x2206ae9: mov    rdi,rbx
    0x2206aec: mov    rsi,rax
    0x2206aef: call   1f2dc10 <GameCore::Definition::Project_GreatPersonPoint::SetProjectType(char const*)@plt>
    0x2206af4: mov    rax,rbx
    0x2206af7: add    rsp,0x8
    0x2206afb: pop    rbx
    0x2206afc: pop    r14
    0x2206afe: ret
    0x2206aff: mov    r14,rax
    0x2206b02: mov    rdi,rbx
    0x2206b05: call   1e79f60 <operator delete(void*)@plt>
    0x2206b0a: mov    rdi,r14
    0x2206b0d: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2206a20);
}

// XP2 pending 0x2206b20
const char * Project_GreatPersonPointCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x2206b20: lea    rax,[rip+0xc38875]        # 2e3f39c <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x977c>
    0x2206b27: ret
    */
    xp2::unimplemented(0x2206b20);
}

// XP2 pending 0x2206b30
const char * Project_GreatPersonPointCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x2206b30: lea    rax,[rip+0xc38894]        # 2e3f3cb <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x97ab>
    0x2206b37: ret
    */
    xp2::unimplemented(0x2206b30);
}

} // namespace xp2::GameCore::Definition
