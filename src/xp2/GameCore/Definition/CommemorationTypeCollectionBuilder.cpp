#include "xp2/GameCore/Definition/CommemorationTypeCollectionBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x21f0810
GameCore::Definition::CommemorationType * CommemorationTypeCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x21f0810: push   r14
    0x21f0812: push   rbx
    0x21f0813: push   rax
    0x21f0814: mov    rbx,rdi
    0x21f0817: mov    edi,0xc8
    0x21f081c: call   1e72570 <operator new(unsigned long)@plt>
    0x21f0821: mov    r14,rax
    0x21f0824: xorps  xmm0,xmm0
    0x21f0827: movaps XMMWORD PTR [r14+0xb0],xmm0
    0x21f082f: movaps XMMWORD PTR [r14+0xa0],xmm0
    0x21f0837: movaps XMMWORD PTR [r14+0x90],xmm0
    0x21f083f: movaps XMMWORD PTR [r14+0x80],xmm0
    0x21f0847: movaps XMMWORD PTR [r14+0x70],xmm0
    0x21f084c: movaps XMMWORD PTR [r14+0x60],xmm0
    0x21f0851: movaps XMMWORD PTR [r14+0x50],xmm0
    0x21f0856: movaps XMMWORD PTR [r14+0x40],xmm0
    0x21f085b: movaps XMMWORD PTR [r14+0x30],xmm0
    0x21f0860: movaps XMMWORD PTR [r14+0x20],xmm0
    0x21f0865: movaps XMMWORD PTR [r14+0x10],xmm0
    0x21f086a: movaps XMMWORD PTR [r14],xmm0
    0x21f086e: mov    QWORD PTR [r14+0xc0],0x0
    0x21f0879: mov    rdi,r14
    0x21f087c: call   1f512c0 <GameCore::Definition::CommemorationType::CommemorationType()@plt>
    0x21f0881: mov    rax,QWORD PTR [rbx]
    0x21f0884: xor    esi,esi
    0x21f0886: mov    rdi,rbx
    0x21f0889: call   QWORD PTR [rax+0xf8]
    0x21f088f: mov    rdi,r14
    0x21f0892: mov    esi,eax
    0x21f0894: call   1f835f0 <GameCore::Definition::CommemorationType::SetDatabaseRowId(int)@plt>
    0x21f0899: mov    rax,QWORD PTR [rbx]
    0x21f089c: mov    esi,0x1
    0x21f08a1: mov    rdi,rbx
    0x21f08a4: call   QWORD PTR [rax+0xd0]
    0x21f08aa: cmp    eax,0x5
    0x21f08ad: jne    21f08b6
    0x21f08af: xor    esi,esi
    0x21f08b1: mov    rdi,r14
    0x21f08b4: jmp    21f08cd
    0x21f08b6: mov    rax,QWORD PTR [rbx]
    0x21f08b9: mov    esi,0x1
    0x21f08be: mov    rdi,rbx
    0x21f08c1: call   QWORD PTR [rax+0xe8]
    0x21f08c7: mov    rdi,r14
    0x21f08ca: mov    rsi,rax
    0x21f08cd: call   1e0c740 <GameCore::Definition::CommemorationType::SetCategoryDescription(char const*)@plt>
    0x21f08d2: mov    rax,QWORD PTR [rbx]
    0x21f08d5: mov    esi,0x2
    0x21f08da: mov    rdi,rbx
    0x21f08dd: call   QWORD PTR [rax+0xe8]
    0x21f08e3: mov    rdi,r14
    0x21f08e6: mov    rsi,rax
    0x21f08e9: call   1f11ea0 <GameCore::Definition::CommemorationType::SetCommemorationType(char const*)@plt>
    0x21f08ee: mov    rax,QWORD PTR [rbx]
    0x21f08f1: mov    esi,0x3
    0x21f08f6: mov    rdi,rbx
    0x21f08f9: call   QWORD PTR [rax+0xd0]
    0x21f08ff: cmp    eax,0x5
    0x21f0902: jne    21f090b
    0x21f0904: xor    esi,esi
    0x21f0906: mov    rdi,r14
    0x21f0909: jmp    21f0922
    0x21f090b: mov    rax,QWORD PTR [rbx]
    0x21f090e: mov    esi,0x3
    0x21f0913: mov    rdi,rbx
    0x21f0916: call   QWORD PTR [rax+0xe8]
    0x21f091c: mov    rdi,r14
    0x21f091f: mov    rsi,rax
    0x21f0922: call   1e87640 <GameCore::Definition::CommemorationType::SetDarkAgeBonusDescription(char const*)@plt>
    0x21f0927: mov    rax,QWORD PTR [rbx]
    0x21f092a: mov    esi,0x4
    0x21f092f: mov    rdi,rbx
    0x21f0932: call   QWORD PTR [rax+0xd0]
    0x21f0938: cmp    eax,0x5
    0x21f093b: jne    21f0944
    0x21f093d: xor    esi,esi
    0x21f093f: mov    rdi,r14
    0x21f0942: jmp    21f095b
    0x21f0944: mov    rax,QWORD PTR [rbx]
    0x21f0947: mov    esi,0x4
    0x21f094c: mov    rdi,rbx
    0x21f094f: call   QWORD PTR [rax+0xe8]
    0x21f0955: mov    rdi,r14
    0x21f0958: mov    rsi,rax
    0x21f095b: call   1ef6e00 <GameCore::Definition::CommemorationType::SetGoldenAgeBonusDescription(char const*)@plt>
    0x21f0960: mov    rax,QWORD PTR [rbx]
    0x21f0963: mov    esi,0x5
    0x21f0968: mov    rdi,rbx
    0x21f096b: call   QWORD PTR [rax+0xd0]
    0x21f0971: cmp    eax,0x5
    0x21f0974: jne    21f097d
    0x21f0976: xor    esi,esi
    0x21f0978: mov    rdi,r14
    0x21f097b: jmp    21f0994
    0x21f097d: mov    rax,QWORD PTR [rbx]
    0x21f0980: mov    esi,0x5
    0x21f0985: mov    rdi,rbx
    0x21f0988: call   QWORD PTR [rax+0xe8]
    0x21f098e: mov    rdi,r14
    0x21f0991: mov    rsi,rax
    0x21f0994: call   1e32f30 <GameCore::Definition::CommemorationType::SetMaximumGameEra(char const*)@plt>
    0x21f0999: mov    rax,QWORD PTR [rbx]
    0x21f099c: mov    esi,0x6
    0x21f09a1: mov    rdi,rbx
    0x21f09a4: call   QWORD PTR [rax+0xd0]
    0x21f09aa: cmp    eax,0x5
    0x21f09ad: jne    21f09b6
    0x21f09af: xor    esi,esi
    0x21f09b1: mov    rdi,r14
    0x21f09b4: jmp    21f09cd
    0x21f09b6: mov    rax,QWORD PTR [rbx]
    0x21f09b9: mov    esi,0x6
    0x21f09be: mov    rdi,rbx
    0x21f09c1: call   QWORD PTR [rax+0xe8]
    0x21f09c7: mov    rdi,r14
    0x21f09ca: mov    rsi,rax
    0x21f09cd: call   1e72910 <GameCore::Definition::CommemorationType::SetMinimumGameEra(char const*)@plt>
    0x21f09d2: mov    rax,QWORD PTR [rbx]
    0x21f09d5: mov    esi,0x7
    0x21f09da: mov    rdi,rbx
    0x21f09dd: call   QWORD PTR [rax+0xd0]
    0x21f09e3: cmp    eax,0x5
    0x21f09e6: jne    21f09ef
    0x21f09e8: xor    esi,esi
    0x21f09ea: mov    rdi,r14
    0x21f09ed: jmp    21f0a06
    0x21f09ef: mov    rax,QWORD PTR [rbx]
    0x21f09f2: mov    esi,0x7
    0x21f09f7: mov    rdi,rbx
    0x21f09fa: call   QWORD PTR [rax+0xe8]
    0x21f0a00: mov    rdi,r14
    0x21f0a03: mov    rsi,rax
    0x21f0a06: call   1e7b0b0 <GameCore::Definition::CommemorationType::SetNormalAgeBonusDescription(char const*)@plt>
    0x21f0a0b: mov    rax,r14
    0x21f0a0e: add    rsp,0x8
    0x21f0a12: pop    rbx
    0x21f0a13: pop    r14
    0x21f0a15: ret
    0x21f0a16: mov    rbx,rax
    0x21f0a19: mov    rdi,r14
    0x21f0a1c: call   1e79f60 <operator delete(void*)@plt>
    0x21f0a21: mov    rdi,rbx
    0x21f0a24: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x21f0810);
}

// XP2 pending 0x21f0a30
const char * CommemorationTypeCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x21f0a30: lea    rax,[rip+0xc47b33]        # 2e3856a <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x294a>
    0x21f0a37: ret
    */
    xp2::unimplemented(0x21f0a30);
}

// XP2 pending 0x21f0a40
const char * CommemorationTypeCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x21f0a40: lea    rax,[rip+0xc47b4b]        # 2e38592 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x2972>
    0x21f0a47: ret
    */
    xp2::unimplemented(0x21f0a40);
}

} // namespace xp2::GameCore::Definition
