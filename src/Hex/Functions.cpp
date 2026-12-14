#include "Hex/Functions.hpp"

namespace Hex {

// XP2 pending 0x2166be0
xp2::Type<"HEXVec_i"> RoundToInt(const xp2::Type<"HEXVec"> & pIn) {
    /* XP2 assembly
    0x2166be0: push   r15
    0x2166be2: push   r14
    0x2166be4: push   rbx
    0x2166be5: sub    rsp,0x10
    0x2166be9: mov    rbx,rsi
    0x2166bec: mov    r14,rdi
    0x2166bef: mov    r15,rsp
    0x2166bf2: mov    rdi,r15
    0x2166bf5: call   1e2cbd0 <HEXVec::HEXVec()@plt>
    0x2166bfa: mov    edx,0x1
    0x2166bff: mov    rdi,r15
    0x2166c02: mov    rsi,rbx
    0x2166c05: call   1fb4ff0 <Hex::RoundArray(HEXVec*, HEXVec const*, unsigned int)@plt>
    0x2166c0a: movss  xmm0,DWORD PTR [rsp]
    0x2166c0f: call   1e147c0 <Math::float_to_int(float)@plt>
    0x2166c14: mov    ebx,eax
    0x2166c16: movss  xmm0,DWORD PTR [rsp+0x4]
    0x2166c1c: call   1e147c0 <Math::float_to_int(float)@plt>
    0x2166c21: mov    rdi,r14
    0x2166c24: mov    esi,ebx
    0x2166c26: mov    edx,eax
    0x2166c28: call   1e23f30 <HEXVec_i::HEXVec_i(int, int)@plt>
    0x2166c2d: mov    rax,r14
    0x2166c30: add    rsp,0x10
    0x2166c34: pop    rbx
    0x2166c35: pop    r14
    0x2166c37: pop    r15
    0x2166c39: ret
    */
    xp2::unimplemented(0x2166be0);
}

} // namespace Hex
