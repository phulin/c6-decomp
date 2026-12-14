#include "xp2/GameCore/Definition/VictoryCollectionBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x221ed70
GameCore::Definition::Victory * VictoryCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x221ed70: push   r15
    0x221ed72: push   r14
    0x221ed74: push   rbx
    0x221ed75: sub    rsp,0x20
    0x221ed79: mov    rbx,rdi
    0x221ed7c: mov    edi,0x68
    0x221ed81: call   1e72570 <operator new(unsigned long)@plt>
    0x221ed86: mov    r14,rax
    0x221ed89: xorps  xmm0,xmm0
    0x221ed8c: movaps XMMWORD PTR [r14+0x50],xmm0
    0x221ed91: movaps XMMWORD PTR [r14+0x40],xmm0
    0x221ed96: movaps XMMWORD PTR [r14+0x30],xmm0
    0x221ed9b: movaps XMMWORD PTR [r14+0x20],xmm0
    0x221eda0: movaps XMMWORD PTR [r14+0x10],xmm0
    0x221eda5: movaps XMMWORD PTR [r14],xmm0
    0x221eda9: mov    QWORD PTR [r14+0x60],0x0
    0x221edb1: mov    rdi,r14
    0x221edb4: call   1eb64b0 <GameCore::Definition::Victory::Victory()@plt>
    0x221edb9: mov    rax,QWORD PTR [rbx]
    0x221edbc: xor    esi,esi
    0x221edbe: mov    rdi,rbx
    0x221edc1: call   QWORD PTR [rax+0xf8]
    0x221edc7: mov    rdi,r14
    0x221edca: mov    esi,eax
    0x221edcc: call   1fb1a10 <GameCore::Definition::Victory::SetDatabaseRowId(int)@plt>
    0x221edd1: mov    rax,QWORD PTR [rbx]
    0x221edd4: mov    esi,0x1
    0x221edd9: mov    rdi,rbx
    0x221eddc: call   QWORD PTR [rax+0xe8]
    0x221ede2: mov    rdi,r14
    0x221ede5: mov    rsi,rax
    0x221ede8: call   1e998c0 <GameCore::Definition::Victory::SetBlurb(char const*)@plt>
    0x221eded: mov    rax,QWORD PTR [rbx]
    0x221edf0: mov    esi,0x2
    0x221edf5: mov    rdi,rbx
    0x221edf8: call   QWORD PTR [rax+0xf8]
    0x221edfe: mov    rdi,r14
    0x221ee01: mov    esi,eax
    0x221ee03: call   1faa760 <GameCore::Definition::Victory::SetCriticalPercentage(int)@plt>
    0x221ee08: mov    rax,QWORD PTR [rbx]
    0x221ee0b: mov    esi,0x3
    0x221ee10: mov    rdi,rbx
    0x221ee13: call   QWORD PTR [rax+0xd0]
    0x221ee19: cmp    eax,0x5
    0x221ee1c: jne    221ee25
    0x221ee1e: xor    esi,esi
    0x221ee20: mov    rdi,r14
    0x221ee23: jmp    221ee3c
    0x221ee25: mov    rax,QWORD PTR [rbx]
    0x221ee28: mov    esi,0x3
    0x221ee2d: mov    rdi,rbx
    0x221ee30: call   QWORD PTR [rax+0xe8]
    0x221ee36: mov    rdi,r14
    0x221ee39: mov    rsi,rax
    0x221ee3c: call   1e73680 <GameCore::Definition::Victory::SetDescription(char const*)@plt>
    0x221ee41: mov    rax,QWORD PTR [rbx]
    0x221ee44: mov    esi,0x4
    0x221ee49: mov    rdi,rbx
    0x221ee4c: call   QWORD PTR [rax+0xf0]
    0x221ee52: movzx  esi,al
    0x221ee55: mov    rdi,r14
    0x221ee58: call   1ef6ac0 <GameCore::Definition::Victory::SetIsEnabledByDefault(bool)@plt>
    0x221ee5d: mov    rax,QWORD PTR [rbx]
    0x221ee60: mov    esi,0x5
    0x221ee65: mov    rdi,rbx
    0x221ee68: call   QWORD PTR [rax+0xd0]
    0x221ee6e: cmp    eax,0x5
    0x221ee71: jne    221ee7a
    0x221ee73: xor    esi,esi
    0x221ee75: mov    rdi,r14
    0x221ee78: jmp    221ee91
    0x221ee7a: mov    rax,QWORD PTR [rbx]
    0x221ee7d: mov    esi,0x5
    0x221ee82: mov    rdi,rbx
    0x221ee85: call   QWORD PTR [rax+0xe8]
    0x221ee8b: mov    rdi,r14
    0x221ee8e: mov    rsi,rax
    0x221ee91: call   1f810c0 <GameCore::Definition::Victory::SetIcon(char const*)@plt>
    0x221ee96: mov    rax,QWORD PTR [rbx]
    0x221ee99: mov    esi,0x6
    0x221ee9e: mov    rdi,rbx
    0x221eea1: call   QWORD PTR [rax+0xe8]
    0x221eea7: mov    rdi,r14
    0x221eeaa: mov    rsi,rax
    0x221eead: call   1e72080 <GameCore::Definition::Victory::SetName(char const*)@plt>
    0x221eeb2: mov    rax,QWORD PTR [rbx]
    0x221eeb5: mov    esi,0x7
    0x221eeba: mov    rdi,rbx
    0x221eebd: call   QWORD PTR [rax+0xd0]
    0x221eec3: cmp    eax,0x5
    0x221eec6: jne    221eee5
    0x221eec8: mov    QWORD PTR [rsp+0x18],0x0
    0x221eed1: lea    r15,[rsp+0x10]
    0x221eed6: lea    rsi,[rsp+0x18]
    0x221eedb: mov    rdi,r15
    0x221eede: call   1e68e40 <GameCore::Optional<bool>::Optional(decltype(nullptr) const&)@plt>
    0x221eee3: jmp    221ef0c
    0x221eee5: mov    rax,QWORD PTR [rbx]
    0x221eee8: mov    esi,0x7
    0x221eeed: mov    rdi,rbx
    0x221eef0: call   QWORD PTR [rax+0xf0]
    0x221eef6: mov    BYTE PTR [rsp+0x7],al
    0x221eefa: lea    r15,[rsp+0x8]
    0x221eeff: lea    rsi,[rsp+0x7]
    0x221ef04: mov    rdi,r15
    0x221ef07: call   1ec1840 <GameCore::Optional<bool>::Optional(bool const&)@plt>
    0x221ef0c: mov    rdi,r14
    0x221ef0f: mov    rsi,r15
    0x221ef12: call   1f60d30 <GameCore::Definition::Victory::SetIsOneMoreTurn(GameCore::Optional<bool> const&)@plt>
    0x221ef17: mov    rax,QWORD PTR [rbx]
    0x221ef1a: mov    esi,0x8
    0x221ef1f: mov    rdi,rbx
    0x221ef22: call   QWORD PTR [rax+0xe8]
    0x221ef28: mov    rdi,r14
    0x221ef2b: mov    rsi,rax
    0x221ef2e: call   1f3ecd0 <GameCore::Definition::Victory::SetRequirementSetId(char const*)@plt>
    0x221ef33: mov    rax,QWORD PTR [rbx]
    0x221ef36: mov    esi,0x9
    0x221ef3b: mov    rdi,rbx
    0x221ef3e: call   QWORD PTR [rax+0xf0]
    0x221ef44: movzx  esi,al
    0x221ef47: mov    rdi,r14
    0x221ef4a: call   1e36c70 <GameCore::Definition::Victory::SetIsRequiresMultipleTeams(bool)@plt>
    0x221ef4f: mov    rax,QWORD PTR [rbx]
    0x221ef52: mov    esi,0xa
    0x221ef57: mov    rdi,rbx
    0x221ef5a: call   QWORD PTR [rax+0xe8]
    0x221ef60: mov    rdi,r14
    0x221ef63: mov    rsi,rax
    0x221ef66: call   1eb0590 <GameCore::Definition::Victory::SetVictoryType(char const*)@plt>
    0x221ef6b: mov    rax,r14
    0x221ef6e: add    rsp,0x20
    0x221ef72: pop    rbx
    0x221ef73: pop    r14
    0x221ef75: pop    r15
    0x221ef77: ret
    0x221ef78: mov    rbx,rax
    0x221ef7b: mov    rdi,r14
    0x221ef7e: call   1e79f60 <operator delete(void*)@plt>
    0x221ef83: mov    rdi,rbx
    0x221ef86: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x221ed70);
}

// XP2 pending 0x221ef90
const char * VictoryCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x221ef90: lea    rax,[rip+0xc2481e]        # 2e437b5 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xdb95>
    0x221ef97: ret
    */
    xp2::unimplemented(0x221ef90);
}

// XP2 pending 0x221efa0
const char * VictoryCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x221efa0: lea    rax,[rip+0xc2482d]        # 2e437d4 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xdbb4>
    0x221efa7: ret
    */
    xp2::unimplemented(0x221efa0);
}

} // namespace xp2::GameCore::Definition
