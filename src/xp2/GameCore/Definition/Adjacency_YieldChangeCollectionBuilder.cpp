#include "xp2/GameCore/Definition/Adjacency_YieldChangeCollectionBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x21e7900
GameCore::Definition::Adjacency_YieldChange * Adjacency_YieldChangeCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x21e7900: push   r14
    0x21e7902: push   rbx
    0x21e7903: push   rax
    0x21e7904: mov    rbx,rdi
    0x21e7907: mov    edi,0x110
    0x21e790c: call   1e72570 <operator new(unsigned long)@plt>
    0x21e7911: mov    r14,rax
    0x21e7914: xor    esi,esi
    0x21e7916: mov    edx,0x110
    0x21e791b: mov    rdi,r14
    0x21e791e: call   1f59c70 <memset@plt>
    0x21e7923: mov    rdi,r14
    0x21e7926: call   1e810d0 <GameCore::Definition::Adjacency_YieldChange::Adjacency_YieldChange()@plt>
    0x21e792b: mov    rax,QWORD PTR [rbx]
    0x21e792e: xor    esi,esi
    0x21e7930: mov    rdi,rbx
    0x21e7933: call   QWORD PTR [rax+0xf8]
    0x21e7939: mov    rdi,r14
    0x21e793c: mov    esi,eax
    0x21e793e: call   1e77df0 <GameCore::Definition::Adjacency_YieldChange::SetDatabaseRowId(int)@plt>
    0x21e7943: mov    rax,QWORD PTR [rbx]
    0x21e7946: mov    esi,0x1
    0x21e794b: mov    rdi,rbx
    0x21e794e: call   QWORD PTR [rax+0xd0]
    0x21e7954: cmp    eax,0x5
    0x21e7957: jne    21e7960
    0x21e7959: xor    esi,esi
    0x21e795b: mov    rdi,r14
    0x21e795e: jmp    21e7977
    0x21e7960: mov    rax,QWORD PTR [rbx]
    0x21e7963: mov    esi,0x1
    0x21e7968: mov    rdi,rbx
    0x21e796b: call   QWORD PTR [rax+0xe8]
    0x21e7971: mov    rdi,r14
    0x21e7974: mov    rsi,rax
    0x21e7977: call   1f30be0 <GameCore::Definition::Adjacency_YieldChange::SetAdjacentDistrict(char const*)@plt>
    0x21e797c: mov    rax,QWORD PTR [rbx]
    0x21e797f: mov    esi,0x2
    0x21e7984: mov    rdi,rbx
    0x21e7987: call   QWORD PTR [rax+0xd0]
    0x21e798d: cmp    eax,0x5
    0x21e7990: jne    21e7999
    0x21e7992: xor    esi,esi
    0x21e7994: mov    rdi,r14
    0x21e7997: jmp    21e79b0
    0x21e7999: mov    rax,QWORD PTR [rbx]
    0x21e799c: mov    esi,0x2
    0x21e79a1: mov    rdi,rbx
    0x21e79a4: call   QWORD PTR [rax+0xe8]
    0x21e79aa: mov    rdi,r14
    0x21e79ad: mov    rsi,rax
    0x21e79b0: call   1f0afb0 <GameCore::Definition::Adjacency_YieldChange::SetAdjacentFeature(char const*)@plt>
    0x21e79b5: mov    rax,QWORD PTR [rbx]
    0x21e79b8: mov    esi,0x3
    0x21e79bd: mov    rdi,rbx
    0x21e79c0: call   QWORD PTR [rax+0xd0]
    0x21e79c6: cmp    eax,0x5
    0x21e79c9: jne    21e79d2
    0x21e79cb: xor    esi,esi
    0x21e79cd: mov    rdi,r14
    0x21e79d0: jmp    21e79e9
    0x21e79d2: mov    rax,QWORD PTR [rbx]
    0x21e79d5: mov    esi,0x3
    0x21e79da: mov    rdi,rbx
    0x21e79dd: call   QWORD PTR [rax+0xe8]
    0x21e79e3: mov    rdi,r14
    0x21e79e6: mov    rsi,rax
    0x21e79e9: call   1e40340 <GameCore::Definition::Adjacency_YieldChange::SetAdjacentImprovement(char const*)@plt>
    0x21e79ee: mov    rax,QWORD PTR [rbx]
    0x21e79f1: mov    esi,0x4
    0x21e79f6: mov    rdi,rbx
    0x21e79f9: call   QWORD PTR [rax+0xf0]
    0x21e79ff: movzx  esi,al
    0x21e7a02: mov    rdi,r14
    0x21e7a05: call   1faebc0 <GameCore::Definition::Adjacency_YieldChange::SetIsAdjacentNaturalWonder(bool)@plt>
    0x21e7a0a: mov    rax,QWORD PTR [rbx]
    0x21e7a0d: mov    esi,0x5
    0x21e7a12: mov    rdi,rbx
    0x21e7a15: call   QWORD PTR [rax+0xf0]
    0x21e7a1b: movzx  esi,al
    0x21e7a1e: mov    rdi,r14
    0x21e7a21: call   1e06910 <GameCore::Definition::Adjacency_YieldChange::SetIsAdjacentResource(bool)@plt>
    0x21e7a26: mov    rax,QWORD PTR [rbx]
    0x21e7a29: mov    esi,0x6
    0x21e7a2e: mov    rdi,rbx
    0x21e7a31: call   QWORD PTR [rax+0xe8]
    0x21e7a37: mov    rdi,r14
    0x21e7a3a: mov    rsi,rax
    0x21e7a3d: call   1ed1f80 <GameCore::Definition::Adjacency_YieldChange::SetAdjacentResourceClass(char const*)@plt>
    0x21e7a42: mov    rax,QWORD PTR [rbx]
    0x21e7a45: mov    esi,0x7
    0x21e7a4a: mov    rdi,rbx
    0x21e7a4d: call   QWORD PTR [rax+0xf0]
    0x21e7a53: movzx  esi,al
    0x21e7a56: mov    rdi,r14
    0x21e7a59: call   1ed5710 <GameCore::Definition::Adjacency_YieldChange::SetIsAdjacentRiver(bool)@plt>
    0x21e7a5e: mov    rax,QWORD PTR [rbx]
    0x21e7a61: mov    esi,0x8
    0x21e7a66: mov    rdi,rbx
    0x21e7a69: call   QWORD PTR [rax+0xf0]
    0x21e7a6f: movzx  esi,al
    0x21e7a72: mov    rdi,r14
    0x21e7a75: call   1f58660 <GameCore::Definition::Adjacency_YieldChange::SetIsAdjacentSeaResource(bool)@plt>
    0x21e7a7a: mov    rax,QWORD PTR [rbx]
    0x21e7a7d: mov    esi,0x9
    0x21e7a82: mov    rdi,rbx
    0x21e7a85: call   QWORD PTR [rax+0xd0]
    0x21e7a8b: cmp    eax,0x5
    0x21e7a8e: jne    21e7a97
    0x21e7a90: xor    esi,esi
    0x21e7a92: mov    rdi,r14
    0x21e7a95: jmp    21e7aae
    0x21e7a97: mov    rax,QWORD PTR [rbx]
    0x21e7a9a: mov    esi,0x9
    0x21e7a9f: mov    rdi,rbx
    0x21e7aa2: call   QWORD PTR [rax+0xe8]
    0x21e7aa8: mov    rdi,r14
    0x21e7aab: mov    rsi,rax
    0x21e7aae: call   1e15eb0 <GameCore::Definition::Adjacency_YieldChange::SetAdjacentTerrain(char const*)@plt>
    0x21e7ab3: mov    rax,QWORD PTR [rbx]
    0x21e7ab6: mov    esi,0xa
    0x21e7abb: mov    rdi,rbx
    0x21e7abe: call   QWORD PTR [rax+0xf0]
    0x21e7ac4: movzx  esi,al
    0x21e7ac7: mov    rdi,r14
    0x21e7aca: call   1f5e190 <GameCore::Definition::Adjacency_YieldChange::SetIsAdjacentWonder(bool)@plt>
    0x21e7acf: mov    rax,QWORD PTR [rbx]
    0x21e7ad2: mov    esi,0xb
    0x21e7ad7: mov    rdi,rbx
    0x21e7ada: call   QWORD PTR [rax+0xe8]
    0x21e7ae0: mov    rdi,r14
    0x21e7ae3: mov    rsi,rax
    0x21e7ae6: call   1f3a690 <GameCore::Definition::Adjacency_YieldChange::SetDescription(char const*)@plt>
    0x21e7aeb: mov    rax,QWORD PTR [rbx]
    0x21e7aee: mov    esi,0xc
    0x21e7af3: mov    rdi,rbx
    0x21e7af6: call   QWORD PTR [rax+0xe8]
    0x21e7afc: mov    rdi,r14
    0x21e7aff: mov    rsi,rax
    0x21e7b02: call   1eaf670 <GameCore::Definition::Adjacency_YieldChange::SetID(char const*)@plt>
    0x21e7b07: mov    rax,QWORD PTR [rbx]
    0x21e7b0a: mov    esi,0xd
    0x21e7b0f: mov    rdi,rbx
    0x21e7b12: call   QWORD PTR [rax+0xd0]
    0x21e7b18: cmp    eax,0x5
    0x21e7b1b: jne    21e7b24
    0x21e7b1d: xor    esi,esi
    0x21e7b1f: mov    rdi,r14
    0x21e7b22: jmp    21e7b3b
    0x21e7b24: mov    rax,QWORD PTR [rbx]
    0x21e7b27: mov    esi,0xd
    0x21e7b2c: mov    rdi,rbx
    0x21e7b2f: call   QWORD PTR [rax+0xe8]
    0x21e7b35: mov    rdi,r14
    0x21e7b38: mov    rsi,rax
    0x21e7b3b: call   1eb8720 <GameCore::Definition::Adjacency_YieldChange::SetObsoleteCivic(char const*)@plt>
    0x21e7b40: mov    rax,QWORD PTR [rbx]
    0x21e7b43: mov    esi,0xe
    0x21e7b48: mov    rdi,rbx
    0x21e7b4b: call   QWORD PTR [rax+0xd0]
    0x21e7b51: cmp    eax,0x5
    0x21e7b54: jne    21e7b5d
    0x21e7b56: xor    esi,esi
    0x21e7b58: mov    rdi,r14
    0x21e7b5b: jmp    21e7b74
    0x21e7b5d: mov    rax,QWORD PTR [rbx]
    0x21e7b60: mov    esi,0xe
    0x21e7b65: mov    rdi,rbx
    0x21e7b68: call   QWORD PTR [rax+0xe8]
    0x21e7b6e: mov    rdi,r14
    0x21e7b71: mov    rsi,rax
    0x21e7b74: call   1e73c30 <GameCore::Definition::Adjacency_YieldChange::SetObsoleteTech(char const*)@plt>
    0x21e7b79: mov    rax,QWORD PTR [rbx]
    0x21e7b7c: mov    esi,0xf
    0x21e7b81: mov    rdi,rbx
    0x21e7b84: call   QWORD PTR [rax+0xf0]
    0x21e7b8a: movzx  esi,al
    0x21e7b8d: mov    rdi,r14
    0x21e7b90: call   1e5a630 <GameCore::Definition::Adjacency_YieldChange::SetIsOtherDistrictAdjacent(bool)@plt>
    0x21e7b95: mov    rax,QWORD PTR [rbx]
    0x21e7b98: mov    esi,0x10
    0x21e7b9d: mov    rdi,rbx
    0x21e7ba0: call   QWORD PTR [rax+0xd0]
    0x21e7ba6: cmp    eax,0x5
    0x21e7ba9: jne    21e7bb2
    0x21e7bab: xor    esi,esi
    0x21e7bad: mov    rdi,r14
    0x21e7bb0: jmp    21e7bc9
    0x21e7bb2: mov    rax,QWORD PTR [rbx]
    0x21e7bb5: mov    esi,0x10
    0x21e7bba: mov    rdi,rbx
    0x21e7bbd: call   QWORD PTR [rax+0xe8]
    0x21e7bc3: mov    rdi,r14
    0x21e7bc6: mov    rsi,rax
    0x21e7bc9: call   1ee5aa0 <GameCore::Definition::Adjacency_YieldChange::SetPrereqCivic(char const*)@plt>
    0x21e7bce: mov    rax,QWORD PTR [rbx]
    0x21e7bd1: mov    esi,0x11
    0x21e7bd6: mov    rdi,rbx
    0x21e7bd9: call   QWORD PTR [rax+0xd0]
    0x21e7bdf: cmp    eax,0x5
    0x21e7be2: jne    21e7beb
    0x21e7be4: xor    esi,esi
    0x21e7be6: mov    rdi,r14
    0x21e7be9: jmp    21e7c02
    0x21e7beb: mov    rax,QWORD PTR [rbx]
    0x21e7bee: mov    esi,0x11
    0x21e7bf3: mov    rdi,rbx
    0x21e7bf6: call   QWORD PTR [rax+0xe8]
    0x21e7bfc: mov    rdi,r14
    0x21e7bff: mov    rsi,rax
    0x21e7c02: call   1f2e8f0 <GameCore::Definition::Adjacency_YieldChange::SetPrereqTech(char const*)@plt>
    0x21e7c07: mov    rax,QWORD PTR [rbx]
    0x21e7c0a: mov    esi,0x12
    0x21e7c0f: mov    rdi,rbx
    0x21e7c12: call   QWORD PTR [rax+0xf0]
    0x21e7c18: movzx  esi,al
    0x21e7c1b: mov    rdi,r14
    0x21e7c1e: call   1ed3c30 <GameCore::Definition::Adjacency_YieldChange::SetIsSelf(bool)@plt>
    0x21e7c23: mov    rax,QWORD PTR [rbx]
    0x21e7c26: mov    esi,0x13
    0x21e7c2b: mov    rdi,rbx
    0x21e7c2e: call   QWORD PTR [rax+0xf8]
    0x21e7c34: mov    rdi,r14
    0x21e7c37: mov    esi,eax
    0x21e7c39: call   1e7c140 <GameCore::Definition::Adjacency_YieldChange::SetTilesRequired(int)@plt>
    0x21e7c3e: mov    rax,QWORD PTR [rbx]
    0x21e7c41: mov    esi,0x14
    0x21e7c46: mov    rdi,rbx
    0x21e7c49: call   QWORD PTR [rax+0xf8]
    0x21e7c4f: mov    rdi,r14
    0x21e7c52: mov    esi,eax
    0x21e7c54: call   1ee9820 <GameCore::Definition::Adjacency_YieldChange::SetYieldChange(int)@plt>
    0x21e7c59: mov    rax,QWORD PTR [rbx]
    0x21e7c5c: mov    esi,0x15
    0x21e7c61: mov    rdi,rbx
    0x21e7c64: call   QWORD PTR [rax+0xe8]
    0x21e7c6a: mov    rdi,r14
    0x21e7c6d: mov    rsi,rax
    0x21e7c70: call   1f00590 <GameCore::Definition::Adjacency_YieldChange::SetYieldType(char const*)@plt>
    0x21e7c75: mov    rax,r14
    0x21e7c78: add    rsp,0x8
    0x21e7c7c: pop    rbx
    0x21e7c7d: pop    r14
    0x21e7c7f: ret
    0x21e7c80: mov    rbx,rax
    0x21e7c83: mov    rdi,r14
    0x21e7c86: call   1e79f60 <operator delete(void*)@plt>
    0x21e7c8b: mov    rdi,rbx
    0x21e7c8e: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x21e7900);
}

// XP2 pending 0x21e7ca0
const char * Adjacency_YieldChangeCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x21e7ca0: lea    rax,[rip+0xc4dfd5]        # 2e35c7c <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x5c>
    0x21e7ca7: ret
    */
    xp2::unimplemented(0x21e7ca0);
}

// XP2 pending 0x21e7cb0
const char * Adjacency_YieldChangeCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x21e7cb0: lea    rax,[rip+0xc4dff1]        # 2e35ca8 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x88>
    0x21e7cb7: ret
    */
    xp2::unimplemented(0x21e7cb0);
}

} // namespace xp2::GameCore::Definition
