#include "xp2/GameCore/Definition/BeliefCollectionBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x21eb0a0
GameCore::Definition::Belief * BeliefCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x21eb0a0: push   r14
    0x21eb0a2: push   rbx
    0x21eb0a3: push   rax
    0x21eb0a4: mov    r14,rdi
    0x21eb0a7: mov    edi,0x48
    0x21eb0ac: call   1e72570 <operator new(unsigned long)@plt>
    0x21eb0b1: mov    rbx,rax
    0x21eb0b4: xorps  xmm0,xmm0
    0x21eb0b7: movaps XMMWORD PTR [rbx+0x30],xmm0
    0x21eb0bb: movaps XMMWORD PTR [rbx+0x20],xmm0
    0x21eb0bf: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x21eb0c3: movaps XMMWORD PTR [rbx],xmm0
    0x21eb0c6: mov    QWORD PTR [rbx+0x40],0x0
    0x21eb0ce: mov    rdi,rbx
    0x21eb0d1: call   1f7e940 <GameCore::Definition::Belief::Belief()@plt>
    0x21eb0d6: mov    rax,QWORD PTR [r14]
    0x21eb0d9: xor    esi,esi
    0x21eb0db: mov    rdi,r14
    0x21eb0de: call   QWORD PTR [rax+0xf8]
    0x21eb0e4: mov    rdi,rbx
    0x21eb0e7: mov    esi,eax
    0x21eb0e9: call   1e910c0 <GameCore::Definition::Belief::SetDatabaseRowId(int)@plt>
    0x21eb0ee: mov    rax,QWORD PTR [r14]
    0x21eb0f1: mov    esi,0x1
    0x21eb0f6: mov    rdi,r14
    0x21eb0f9: call   QWORD PTR [rax+0xe8]
    0x21eb0ff: mov    rdi,rbx
    0x21eb102: mov    rsi,rax
    0x21eb105: call   1f7ae10 <GameCore::Definition::Belief::SetBeliefClassType(char const*)@plt>
    0x21eb10a: mov    rax,QWORD PTR [r14]
    0x21eb10d: mov    esi,0x2
    0x21eb112: mov    rdi,r14
    0x21eb115: call   QWORD PTR [rax+0xe8]
    0x21eb11b: mov    rdi,rbx
    0x21eb11e: mov    rsi,rax
    0x21eb121: call   1e90880 <GameCore::Definition::Belief::SetBeliefType(char const*)@plt>
    0x21eb126: mov    rax,QWORD PTR [r14]
    0x21eb129: mov    esi,0x3
    0x21eb12e: mov    rdi,r14
    0x21eb131: call   QWORD PTR [rax+0xe8]
    0x21eb137: mov    rdi,rbx
    0x21eb13a: mov    rsi,rax
    0x21eb13d: call   1ec1290 <GameCore::Definition::Belief::SetDescription(char const*)@plt>
    0x21eb142: mov    rax,QWORD PTR [r14]
    0x21eb145: mov    esi,0x4
    0x21eb14a: mov    rdi,r14
    0x21eb14d: call   QWORD PTR [rax+0xe8]
    0x21eb153: mov    rdi,rbx
    0x21eb156: mov    rsi,rax
    0x21eb159: call   1f173b0 <GameCore::Definition::Belief::SetName(char const*)@plt>
    0x21eb15e: mov    rax,rbx
    0x21eb161: add    rsp,0x8
    0x21eb165: pop    rbx
    0x21eb166: pop    r14
    0x21eb168: ret
    0x21eb169: mov    r14,rax
    0x21eb16c: mov    rdi,rbx
    0x21eb16f: call   1e79f60 <operator delete(void*)@plt>
    0x21eb174: mov    rdi,r14
    0x21eb177: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x21eb0a0);
}

// XP2 pending 0x21eb180
const char * BeliefCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x21eb180: lea    rax,[rip+0xc4bae5]        # 2e36c6c <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x104c>
    0x21eb187: ret
    */
    xp2::unimplemented(0x21eb180);
}

// XP2 pending 0x21eb190
const char * BeliefCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x21eb190: lea    rax,[rip+0xc4baf2]        # 2e36c89 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x1069>
    0x21eb197: ret
    */
    xp2::unimplemented(0x21eb190);
}

} // namespace xp2::GameCore::Definition
