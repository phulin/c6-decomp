#include "xp2/GameCore/Game/GlobalParameters.hpp"

namespace xp2::GameCore::Game {

// XP2 pending 0x1fe4cc0
int GlobalParameters::AI_CURRENT_TASK_BIAS() const {
    /* XP2 assembly
    0x1fe4cc0: mov    eax,DWORD PTR [rdi+0xc]
    0x1fe4cc3: ret
    */
    xp2::unimplemented(0x1fe4cc0);
}

// XP2 pending 0x206de20
int GlobalParameters::AI_TRADE_VALUE_FOR_AID() const {
    /* XP2 assembly
    0x206de20: mov    eax,DWORD PTR [rdi+0x18]
    0x206de23: ret
    */
    xp2::unimplemented(0x206de20);
}

// XP2 pending 0x208e8e0
int GlobalParameters::AI_TURNS_BETWEEN_FRIENDSHIP_OFFERS() const {
    /* XP2 assembly
    0x208e8e0: mov    eax,DWORD PTR [rdi+0x1c]
    0x208e8e3: ret
    */
    xp2::unimplemented(0x208e8e0);
}

// XP2 pending 0x208ea50
int GlobalParameters::AI_TURNS_BETWEEN_PEACE_OFFERS() const {
    /* XP2 assembly
    0x208ea50: mov    eax,DWORD PTR [rdi+0x20]
    0x208ea53: ret
    */
    xp2::unimplemented(0x208ea50);
}

// XP2 pending 0x208ebf0
int GlobalParameters::AI_TURNS_BETWEEN_TRADES() const {
    /* XP2 assembly
    0x208ebf0: mov    eax,DWORD PTR [rdi+0x24]
    0x208ebf3: ret
    */
    xp2::unimplemented(0x208ebf0);
}

// XP2 pending 0x20df1a0
float GlobalParameters::AI_ZONE_OF_CONTROL_DISCOUNT() const {
    /* XP2 assembly
    0x20df1a0: movss  xmm0,DWORD PTR [rdi+0x28]
    0x20df1a5: ret
    */
    xp2::unimplemented(0x20df1a0);
}

// XP2 pending 0x2101ba0
float GlobalParameters::AI_DISCOUNT_RATE() const {
    /* XP2 assembly
    0x2101ba0: movss  xmm0,DWORD PTR [rdi+0x10]
    0x2101ba5: ret
    */
    xp2::unimplemented(0x2101ba0);
}

// XP2 pending 0x2127c50
int GlobalParameters::AI_ISLAND_COAST_PERCENTAGE() const {
    /* XP2 assembly
    0x2127c50: mov    eax,DWORD PTR [rdi+0x14]
    0x2127c53: ret
    */
    xp2::unimplemented(0x2127c50);
}

// XP2 pending 0x29b0e20
float GlobalParameters::GetFloat(Database::IDatabaseQuery1 * pQuery, const char * szName) const {
    /* XP2 assembly
    0x29b0e20: push   rbx
    0x29b0e21: sub    rsp,0x10
    0x29b0e25: mov    rbx,rsi
    0x29b0e28: mov    rax,QWORD PTR [rbx]
    0x29b0e2b: mov    esi,0x1
    0x29b0e30: mov    ecx,0xffffffff
    0x29b0e35: mov    rdi,rbx
    0x29b0e38: call   QWORD PTR [rax+0x90]
    0x29b0e3e: mov    rax,QWORD PTR [rbx]
    0x29b0e41: mov    rdi,rbx
    0x29b0e44: call   QWORD PTR [rax+0x20]
    0x29b0e47: xorps  xmm0,xmm0
    0x29b0e4a: test   al,al
    0x29b0e4c: je     29b0e60
    0x29b0e4e: mov    rax,QWORD PTR [rbx]
    0x29b0e51: xor    esi,esi
    0x29b0e53: mov    rdi,rbx
    0x29b0e56: call   QWORD PTR [rax+0x108]
    0x29b0e5c: cvtsd2ss xmm0,xmm0
    0x29b0e60: movss  DWORD PTR [rsp+0xc],xmm0
    0x29b0e66: mov    rax,QWORD PTR [rbx]
    0x29b0e69: mov    rdi,rbx
    0x29b0e6c: call   QWORD PTR [rax+0x38]
    0x29b0e6f: movss  xmm0,DWORD PTR [rsp+0xc]
    0x29b0e75: add    rsp,0x10
    0x29b0e79: pop    rbx
    0x29b0e7a: ret
    */
    xp2::unimplemented(0x29b0e20);
}

// XP2 pending 0x29b0e80
bool GlobalParameters::GetBool(Database::IDatabaseQuery1 * pQuery, const char * szName) const {
    /* XP2 assembly
    0x29b0e80: push   rbp
    0x29b0e81: push   rbx
    0x29b0e82: push   rax
    0x29b0e83: mov    rbx,rsi
    0x29b0e86: mov    rax,QWORD PTR [rbx]
    0x29b0e89: mov    esi,0x1
    0x29b0e8e: mov    ecx,0xffffffff
    0x29b0e93: mov    rdi,rbx
    0x29b0e96: call   QWORD PTR [rax+0x90]
    0x29b0e9c: mov    rax,QWORD PTR [rbx]
    0x29b0e9f: mov    rdi,rbx
    0x29b0ea2: call   QWORD PTR [rax+0x20]
    0x29b0ea5: test   al,al
    0x29b0ea7: je     29b0ebb
    0x29b0ea9: mov    rax,QWORD PTR [rbx]
    0x29b0eac: xor    esi,esi
    0x29b0eae: mov    rdi,rbx
    0x29b0eb1: call   QWORD PTR [rax+0xf0]
    0x29b0eb7: mov    ebp,eax
    0x29b0eb9: jmp    29b0ebd
    0x29b0ebb: xor    ebp,ebp
    0x29b0ebd: mov    rax,QWORD PTR [rbx]
    0x29b0ec0: mov    rdi,rbx
    0x29b0ec3: call   QWORD PTR [rax+0x38]
    0x29b0ec6: mov    eax,ebp
    0x29b0ec8: add    rsp,0x8
    0x29b0ecc: pop    rbx
    0x29b0ecd: pop    rbp
    0x29b0ece: ret
    */
    xp2::unimplemented(0x29b0e80);
}

// XP2 pending 0x29b0ed0
int GlobalParameters::GetInt(Database::IDatabaseQuery1 * pQuery, const char * szName) const {
    /* XP2 assembly
    0x29b0ed0: push   rbp
    0x29b0ed1: push   rbx
    0x29b0ed2: push   rax
    0x29b0ed3: mov    rbx,rsi
    0x29b0ed6: mov    rax,QWORD PTR [rbx]
    0x29b0ed9: mov    esi,0x1
    0x29b0ede: mov    ecx,0xffffffff
    0x29b0ee3: mov    rdi,rbx
    0x29b0ee6: call   QWORD PTR [rax+0x90]
    0x29b0eec: mov    rax,QWORD PTR [rbx]
    0x29b0eef: mov    rdi,rbx
    0x29b0ef2: call   QWORD PTR [rax+0x20]
    0x29b0ef5: xor    ebp,ebp
    0x29b0ef7: test   al,al
    0x29b0ef9: je     29b0f0b
    0x29b0efb: mov    rax,QWORD PTR [rbx]
    0x29b0efe: xor    esi,esi
    0x29b0f00: mov    rdi,rbx
    0x29b0f03: call   QWORD PTR [rax+0xf8]
    0x29b0f09: mov    ebp,eax
    0x29b0f0b: mov    rax,QWORD PTR [rbx]
    0x29b0f0e: mov    rdi,rbx
    0x29b0f11: call   QWORD PTR [rax+0x38]
    0x29b0f14: mov    eax,ebp
    0x29b0f16: add    rsp,0x8
    0x29b0f1a: pop    rbx
    0x29b0f1b: pop    rbp
    0x29b0f1c: ret
    */
    xp2::unimplemented(0x29b0ed0);
}

// XP2 pending 0x29b0f20
bool GlobalParameters::Get(Database::IDatabaseQuery1 * pQuery, const char * szName, GameCore::FixedPoint * pkValue, GameCore::FixedPoint xDefault) const {
    /* XP2 assembly
    0x29b0f20: push   rbp
    0x29b0f21: push   r15
    0x29b0f23: push   r14
    0x29b0f25: push   rbx
    0x29b0f26: push   rax
    0x29b0f27: mov    r15,r8
    0x29b0f2a: mov    r14,rcx
    0x29b0f2d: mov    rbx,rsi
    0x29b0f30: test   r14,r14
    0x29b0f33: je     29b0f83
    0x29b0f35: test   rbx,rbx
    0x29b0f38: je     29b0f78
    0x29b0f3a: mov    rax,QWORD PTR [rbx]
    0x29b0f3d: mov    esi,0x1
    0x29b0f42: mov    ecx,0xffffffff
    0x29b0f47: mov    rdi,rbx
    0x29b0f4a: call   QWORD PTR [rax+0x90]
    0x29b0f50: mov    rax,QWORD PTR [rbx]
    0x29b0f53: mov    rdi,rbx
    0x29b0f56: call   QWORD PTR [rax+0x20]
    0x29b0f59: test   al,al
    0x29b0f5b: je     29b0f87
    0x29b0f5d: mov    rax,QWORD PTR [rbx]
    0x29b0f60: xor    esi,esi
    0x29b0f62: mov    rdi,rbx
    0x29b0f65: call   QWORD PTR [rax+0x118]
    0x29b0f6b: mov    rdi,r14
    0x29b0f6e: call   1f49130 <FixedPointT<8u>::operator=(float)@plt>
    0x29b0f73: mov    bpl,0x1
    0x29b0f76: jmp    29b0f94
    0x29b0f78: mov    rdi,r14
    0x29b0f7b: mov    rsi,r15
    0x29b0f7e: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x29b0f83: xor    ebp,ebp
    0x29b0f85: jmp    29b0f9d
    0x29b0f87: mov    rdi,r14
    0x29b0f8a: mov    rsi,r15
    0x29b0f8d: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x29b0f92: xor    ebp,ebp
    0x29b0f94: mov    rax,QWORD PTR [rbx]
    0x29b0f97: mov    rdi,rbx
    0x29b0f9a: call   QWORD PTR [rax+0x38]
    0x29b0f9d: mov    eax,ebp
    0x29b0f9f: add    rsp,0x8
    0x29b0fa3: pop    rbx
    0x29b0fa4: pop    r14
    0x29b0fa6: pop    r15
    0x29b0fa8: pop    rbp
    0x29b0fa9: ret
    */
    xp2::unimplemented(0x29b0f20);
}

} // namespace xp2::GameCore::Game
