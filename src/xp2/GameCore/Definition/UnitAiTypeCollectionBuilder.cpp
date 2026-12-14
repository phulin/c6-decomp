#include "xp2/GameCore/Definition/UnitAiTypeCollectionBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x221c680
GameCore::Definition::UnitAiType * UnitAiTypeCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x221c680: push   r15
    0x221c682: push   r14
    0x221c684: push   rbx
    0x221c685: sub    rsp,0x10
    0x221c689: mov    rbx,rdi
    0x221c68c: mov    edi,0x38
    0x221c691: call   1e72570 <operator new(unsigned long)@plt>
    0x221c696: mov    r14,rax
    0x221c699: xorps  xmm0,xmm0
    0x221c69c: movaps XMMWORD PTR [r14+0x20],xmm0
    0x221c6a1: movaps XMMWORD PTR [r14+0x10],xmm0
    0x221c6a6: movaps XMMWORD PTR [r14],xmm0
    0x221c6aa: mov    QWORD PTR [r14+0x30],0x0
    0x221c6b2: mov    rdi,r14
    0x221c6b5: call   1e27ef0 <GameCore::Definition::UnitAiType::UnitAiType()@plt>
    0x221c6ba: mov    rax,QWORD PTR [rbx]
    0x221c6bd: xor    esi,esi
    0x221c6bf: mov    rdi,rbx
    0x221c6c2: call   QWORD PTR [rax+0xf8]
    0x221c6c8: mov    rdi,r14
    0x221c6cb: mov    esi,eax
    0x221c6cd: call   1ed7aa0 <GameCore::Definition::UnitAiType::SetDatabaseRowId(int)@plt>
    0x221c6d2: mov    rax,QWORD PTR [rbx]
    0x221c6d5: mov    esi,0x1
    0x221c6da: mov    rdi,rbx
    0x221c6dd: call   QWORD PTR [rax+0xe8]
    0x221c6e3: mov    rdi,r14
    0x221c6e6: mov    rsi,rax
    0x221c6e9: call   1e4aed0 <GameCore::Definition::UnitAiType::SetAiType(char const*)@plt>
    0x221c6ee: mov    rax,QWORD PTR [rbx]
    0x221c6f1: mov    esi,0x2
    0x221c6f6: mov    rdi,rbx
    0x221c6f9: call   QWORD PTR [rax+0xd0]
    0x221c6ff: cmp    eax,0x5
    0x221c702: jne    221c71f
    0x221c704: mov    QWORD PTR [rsp+0x8],0x0
    0x221c70d: mov    r15,rsp
    0x221c710: lea    rsi,[rsp+0x8]
    0x221c715: mov    rdi,r15
    0x221c718: call   1e68e40 <GameCore::Optional<bool>::Optional(decltype(nullptr) const&)@plt>
    0x221c71d: jmp    221c743
    0x221c71f: mov    rax,QWORD PTR [rbx]
    0x221c722: mov    esi,0x2
    0x221c727: mov    rdi,rbx
    0x221c72a: call   QWORD PTR [rax+0xf0]
    0x221c730: mov    BYTE PTR [rsp],al
    0x221c733: lea    r15,[rsp+0x8]
    0x221c738: mov    rsi,rsp
    0x221c73b: mov    rdi,r15
    0x221c73e: call   1ec1840 <GameCore::Optional<bool>::Optional(bool const&)@plt>
    0x221c743: mov    rdi,r14
    0x221c746: mov    rsi,r15
    0x221c749: call   1f7b290 <GameCore::Definition::UnitAiType::SetIsPriority(GameCore::Optional<bool> const&)@plt>
    0x221c74e: mov    rax,QWORD PTR [rbx]
    0x221c751: mov    esi,0x3
    0x221c756: mov    rdi,rbx
    0x221c759: call   QWORD PTR [rax+0xd0]
    0x221c75f: cmp    eax,0x5
    0x221c762: jne    221c77e
    0x221c764: mov    QWORD PTR [rsp],0x0
    0x221c76c: lea    rbx,[rsp+0x8]
    0x221c771: mov    rsi,rsp
    0x221c774: mov    rdi,rbx
    0x221c777: call   1f3f760 <GameCore::Optional<int>::Optional(decltype(nullptr) const&)@plt>
    0x221c77c: jmp    221c7a2
    0x221c77e: mov    rax,QWORD PTR [rbx]
    0x221c781: mov    esi,0x3
    0x221c786: mov    rdi,rbx
    0x221c789: call   QWORD PTR [rax+0xf8]
    0x221c78f: mov    DWORD PTR [rsp],eax
    0x221c792: lea    rbx,[rsp+0x8]
    0x221c797: mov    rsi,rsp
    0x221c79a: mov    rdi,rbx
    0x221c79d: call   1e6a160 <GameCore::Optional<int>::Optional(int const&)@plt>
    0x221c7a2: mov    rdi,r14
    0x221c7a5: mov    rsi,rbx
    0x221c7a8: call   1e3f1a0 <GameCore::Definition::UnitAiType::SetTypeValue(GameCore::Optional<int> const&)@plt>
    0x221c7ad: mov    rax,r14
    0x221c7b0: add    rsp,0x10
    0x221c7b4: pop    rbx
    0x221c7b5: pop    r14
    0x221c7b7: pop    r15
    0x221c7b9: ret
    0x221c7ba: mov    rbx,rax
    0x221c7bd: mov    rdi,r14
    0x221c7c0: call   1e79f60 <operator delete(void*)@plt>
    0x221c7c5: mov    rdi,rbx
    0x221c7c8: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x221c680);
}

// XP2 pending 0x221c7d0
const char * UnitAiTypeCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x221c7d0: lea    rax,[rip+0xc265b4]        # 2e42d8b <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xd16b>
    0x221c7d7: ret
    */
    xp2::unimplemented(0x221c7d0);
}

// XP2 pending 0x221c7e0
const char * UnitAiTypeCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x221c7e0: lea    rax,[rip+0xc265c5]        # 2e42dac <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xd18c>
    0x221c7e7: ret
    */
    xp2::unimplemented(0x221c7e0);
}

} // namespace xp2::GameCore::Definition
