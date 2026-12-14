#include "xp2/GameCore/Definition/ResourceCollectionBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x22152e0
GameCore::Definition::Resource * ResourceCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x22152e0: push   r14
    0x22152e2: push   rbx
    0x22152e3: push   rax
    0x22152e4: mov    rbx,rdi
    0x22152e7: mov    edi,0x160
    0x22152ec: call   1e72570 <operator new(unsigned long)@plt>
    0x22152f1: mov    r14,rax
    0x22152f4: xor    esi,esi
    0x22152f6: mov    edx,0x160
    0x22152fb: mov    rdi,r14
    0x22152fe: call   1f59c70 <memset@plt>
    0x2215303: mov    rdi,r14
    0x2215306: call   1f79a80 <GameCore::Definition::Resource::Resource()@plt>
    0x221530b: mov    rax,QWORD PTR [rbx]
    0x221530e: xor    esi,esi
    0x2215310: mov    rdi,rbx
    0x2215313: call   QWORD PTR [rax+0xf8]
    0x2215319: mov    rdi,r14
    0x221531c: mov    esi,eax
    0x221531e: call   1eed680 <GameCore::Definition::Resource::SetDatabaseRowId(int)@plt>
    0x2215323: mov    rax,QWORD PTR [rbx]
    0x2215326: mov    esi,0x1
    0x221532b: mov    rdi,rbx
    0x221532e: call   QWORD PTR [rax+0xf0]
    0x2215334: movzx  esi,al
    0x2215337: mov    rdi,r14
    0x221533a: call   1faa560 <GameCore::Definition::Resource::SetIsAdjacentToLand(bool)@plt>
    0x221533f: mov    rax,QWORD PTR [rbx]
    0x2215342: mov    esi,0x2
    0x2215347: mov    rdi,rbx
    0x221534a: call   QWORD PTR [rax+0xf0]
    0x2215350: movzx  esi,al
    0x2215353: mov    rdi,r14
    0x2215356: call   1f75140 <GameCore::Definition::Resource::SetIsClumped(bool)@plt>
    0x221535b: mov    rax,QWORD PTR [rbx]
    0x221535e: mov    esi,0x3
    0x2215363: mov    rdi,rbx
    0x2215366: call   QWORD PTR [rax+0xf8]
    0x221536c: mov    rdi,r14
    0x221536f: mov    esi,eax
    0x2215371: call   1eb7130 <GameCore::Definition::Resource::SetFrequency(int)@plt>
    0x2215376: mov    rax,QWORD PTR [rbx]
    0x2215379: mov    esi,0x4
    0x221537e: mov    rdi,rbx
    0x2215381: call   QWORD PTR [rax+0xf8]
    0x2215387: mov    rdi,r14
    0x221538a: mov    esi,eax
    0x221538c: call   1f2c1e0 <GameCore::Definition::Resource::SetHappiness(int)@plt>
    0x2215391: mov    rax,QWORD PTR [rbx]
    0x2215394: mov    esi,0x5
    0x2215399: mov    rdi,rbx
    0x221539c: call   QWORD PTR [rax+0xf0]
    0x22153a2: movzx  esi,al
    0x22153a5: mov    rdi,r14
    0x22153a8: call   1f95960 <GameCore::Definition::Resource::SetIsLakeEligible(bool)@plt>
    0x22153ad: mov    rax,QWORD PTR [rbx]
    0x22153b0: mov    esi,0x6
    0x22153b5: mov    rdi,rbx
    0x22153b8: call   QWORD PTR [rax+0xe8]
    0x22153be: mov    rdi,r14
    0x22153c1: mov    rsi,rax
    0x22153c4: call   1ef3770 <GameCore::Definition::Resource::SetName(char const*)@plt>
    0x22153c9: mov    rax,QWORD PTR [rbx]
    0x22153cc: mov    esi,0x7
    0x22153d1: mov    rdi,rbx
    0x22153d4: call   QWORD PTR [rax+0xf0]
    0x22153da: movzx  esi,al
    0x22153dd: mov    rdi,r14
    0x22153e0: call   1e77610 <GameCore::Definition::Resource::SetIsNoRiver(bool)@plt>
    0x22153e5: mov    rax,QWORD PTR [rbx]
    0x22153e8: mov    esi,0x8
    0x22153ed: mov    rdi,rbx
    0x22153f0: call   QWORD PTR [rax+0xe8]
    0x22153f6: mov    rdi,r14
    0x22153f9: mov    rsi,rax
    0x22153fc: call   1e4b6d0 <GameCore::Definition::Resource::SetPeakEra(char const*)@plt>
    0x2215401: mov    rax,QWORD PTR [rbx]
    0x2215404: mov    esi,0x9
    0x2215409: mov    rdi,rbx
    0x221540c: call   QWORD PTR [rax+0xd0]
    0x2215412: cmp    eax,0x5
    0x2215415: jne    221541e
    0x2215417: xor    esi,esi
    0x2215419: mov    rdi,r14
    0x221541c: jmp    2215435
    0x221541e: mov    rax,QWORD PTR [rbx]
    0x2215421: mov    esi,0x9
    0x2215426: mov    rdi,rbx
    0x2215429: call   QWORD PTR [rax+0xe8]
    0x221542f: mov    rdi,r14
    0x2215432: mov    rsi,rax
    0x2215435: call   1f70e60 <GameCore::Definition::Resource::SetPrereqCivic(char const*)@plt>
    0x221543a: mov    rax,QWORD PTR [rbx]
    0x221543d: mov    esi,0xa
    0x2215442: mov    rdi,rbx
    0x2215445: call   QWORD PTR [rax+0xd0]
    0x221544b: cmp    eax,0x5
    0x221544e: jne    2215457
    0x2215450: xor    esi,esi
    0x2215452: mov    rdi,r14
    0x2215455: jmp    221546e
    0x2215457: mov    rax,QWORD PTR [rbx]
    0x221545a: mov    esi,0xa
    0x221545f: mov    rdi,rbx
    0x2215462: call   QWORD PTR [rax+0xe8]
    0x2215468: mov    rdi,r14
    0x221546b: mov    rsi,rax
    0x221546e: call   1f31a20 <GameCore::Definition::Resource::SetPrereqTech(char const*)@plt>
    0x2215473: mov    rax,QWORD PTR [rbx]
    0x2215476: mov    esi,0xb
    0x221547b: mov    rdi,rbx
    0x221547e: call   QWORD PTR [rax+0xf0]
    0x2215484: movzx  esi,al
    0x2215487: mov    rdi,r14
    0x221548a: call   1f92600 <GameCore::Definition::Resource::SetIsRequiresRiver(bool)@plt>
    0x221548f: mov    rax,QWORD PTR [rbx]
    0x2215492: mov    esi,0xc
    0x2215497: mov    rdi,rbx
    0x221549a: call   QWORD PTR [rax+0xe8]
    0x22154a0: mov    rdi,r14
    0x22154a3: mov    rsi,rax
    0x22154a6: call   1f8bd00 <GameCore::Definition::Resource::SetResourceClassType(char const*)@plt>
    0x22154ab: mov    rax,QWORD PTR [rbx]
    0x22154ae: mov    esi,0xd
    0x22154b3: mov    rdi,rbx
    0x22154b6: call   QWORD PTR [rax+0xe8]
    0x22154bc: mov    rdi,r14
    0x22154bf: mov    rsi,rax
    0x22154c2: call   1f05570 <GameCore::Definition::Resource::SetResourceType(char const*)@plt>
    0x22154c7: mov    rax,QWORD PTR [rbx]
    0x22154ca: mov    esi,0xe
    0x22154cf: mov    rdi,rbx
    0x22154d2: call   QWORD PTR [rax+0xf8]
    0x22154d8: mov    rdi,r14
    0x22154db: mov    esi,eax
    0x22154dd: call   1e8e0a0 <GameCore::Definition::Resource::SetRevealedEra(int)@plt>
    0x22154e2: mov    rax,QWORD PTR [rbx]
    0x22154e5: mov    esi,0xf
    0x22154ea: mov    rdi,rbx
    0x22154ed: call   QWORD PTR [rax+0xf8]
    0x22154f3: mov    rdi,r14
    0x22154f6: mov    esi,eax
    0x22154f8: call   1f4cf80 <GameCore::Definition::Resource::SetSeaFrequency(int)@plt>
    0x22154fd: mov    rax,r14
    0x2215500: add    rsp,0x8
    0x2215504: pop    rbx
    0x2215505: pop    r14
    0x2215507: ret
    0x2215508: mov    rbx,rax
    0x221550b: mov    rdi,r14
    0x221550e: call   1e79f60 <operator delete(void*)@plt>
    0x2215513: mov    rdi,rbx
    0x2215516: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x22152e0);
}

// XP2 pending 0x2215520
const char * ResourceCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x2215520: lea    rax,[rip+0xc2b2c8]        # 2e407ef <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xabcf>
    0x2215527: ret
    */
    xp2::unimplemented(0x2215520);
}

// XP2 pending 0x2215530
const char * ResourceCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x2215530: lea    rax,[rip+0xc2b2d7]        # 2e4080e <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xabee>
    0x2215537: ret
    */
    xp2::unimplemented(0x2215530);
}

} // namespace xp2::GameCore::Definition
