#include "xp2/Hex/SquareGridPolicyX_OptionalWrapX.hpp"

namespace xp2::Hex {

// XP2 pending 0x2d073c0
void SquareGridPolicyX_OptionalWrapX::SetWrapX(bool bWrapX) {
    /* XP2 assembly
    0x2d073c0: mov    BYTE PTR [rdi+0x8],sil
    0x2d073c4: ret
    */
    xp2::unimplemented(0x2d073c0);
}

// XP2 pending 0x2d074d0
SquareGridPolicyX_OptionalWrapX::SquareGridPolicyX_OptionalWrapX() {
    /* XP2 assembly
    0x2d074d0: push   rbx
    0x2d074d1: mov    rbx,rdi
    0x2d074d4: call   1f475c0 <Hex::GridPolicy_Base::GridPolicy_Base()@plt>
    0x2d074d9: mov    BYTE PTR [rbx+0x8],0x0
    0x2d074dd: pop    rbx
    0x2d074de: ret
    */
    xp2::unimplemented(0x2d074d0);
}

// XP2 pending 0x2d083a0
xp2::Type<"HEXVec_i"> SquareGridPolicyX_OptionalWrapX::ToHexFromGrid(xp2::Type<"FGXInt2"> i2Pos) const {
    /* XP2 assembly
    0x2d083a0: push   rbx
    0x2d083a1: sub    rsp,0x10
    0x2d083a5: mov    rbx,rdi
    0x2d083a8: mov    rax,rdx
    0x2d083ab: shr    rax,0x20
    0x2d083af: mov    rcx,rdx
    0x2d083b2: sar    rcx,0x21
    0x2d083b6: sub    edx,ecx
    0x2d083b8: mov    rdi,rsp
    0x2d083bb: mov    esi,edx
    0x2d083bd: mov    edx,eax
    0x2d083bf: call   1e23f30 <HEXVec_i::HEXVec_i(int, int)@plt>
    0x2d083c4: mov    esi,DWORD PTR [rsp]
    0x2d083c7: mov    edx,DWORD PTR [rsp+0x4]
    0x2d083cb: mov    rdi,rbx
    0x2d083ce: call   1e23f30 <HEXVec_i::HEXVec_i(int, int)@plt>
    0x2d083d3: mov    rax,rbx
    0x2d083d6: add    rsp,0x10
    0x2d083da: pop    rbx
    0x2d083db: ret
    */
    xp2::unimplemented(0x2d083a0);
}

// XP2 pending 0x2d08410
xp2::Type<"FGXInt2"> SquareGridPolicyX_OptionalWrapX::ToIndexFromGrid(xp2::Type<"FGXInt2"> i2Grid) const {
    /* XP2 assembly
    0x2d08410: movabs r8,0xffffffff00000000
    0x2d0841a: and    r8,rsi
    0x2d0841d: cmp    BYTE PTR [rdi+0x8],0x0
    0x2d08421: je     2d08442
    0x2d08423: mov    ecx,DWORD PTR [rdi]
    0x2d08425: test   esi,esi
    0x2d08427: jns    2d0843b
    0x2d08429: mov    eax,DWORD PTR [rdi]
    0x2d0842b: nop    DWORD PTR [rax+rax*1+0x0]
    0x2d08430: shl    ecx,0x4
    0x2d08433: add    esi,ecx
    0x2d08435: mov    ecx,eax
    0x2d08437: js     2d08430
    0x2d08439: mov    ecx,eax
    0x2d0843b: mov    eax,esi
    0x2d0843d: cdq
    0x2d0843e: idiv   ecx
    0x2d08440: mov    esi,edx
    0x2d08442: mov    eax,esi
    0x2d08444: or     r8,rax
    0x2d08447: mov    rax,r8
    0x2d0844a: ret
    */
    xp2::unimplemented(0x2d08410);
}

// XP2 pending 0x2d08480
xp2::Type<"FGXInt2"> SquareGridPolicyX_OptionalWrapX::ToIndexFromHex(const xp2::Type<"HEXVec_i"> hiPos) const {
    /* XP2 assembly
    0x2d08480: push   r14
    0x2d08482: push   rbx
    0x2d08483: sub    rsp,0x18
    0x2d08487: mov    rbx,rdi
    0x2d0848a: lea    r14,[rsp+0x8]
    0x2d0848f: mov    rdi,r14
    0x2d08492: call   1e6fd40 <HEXVec_i::HEXVec_i(HEXVec_i const&)@plt>
    0x2d08497: mov    rdi,rbx
    0x2d0849a: mov    rsi,r14
    0x2d0849d: call   1e7c680 <Hex::SquareGridPolicyX_OptionalWrapX::ToGridFromHex(HEXVec_i) const@plt>
    0x2d084a2: mov    rdi,rbx
    0x2d084a5: mov    rsi,rax
    0x2d084a8: call   1f13e30 <Hex::SquareGridPolicyX_OptionalWrapX::ToIndexFromGrid(TFGXInt2<int>) const@plt>
    0x2d084ad: add    rsp,0x18
    0x2d084b1: pop    rbx
    0x2d084b2: pop    r14
    0x2d084b4: ret
    */
    xp2::unimplemented(0x2d08480);
}

// XP2 pending 0x2d084c0
bool SquareGridPolicyX_OptionalWrapX::IsPositionValid(const xp2::Type<"FGXInt2"> & i2Pos) const {
    /* XP2 assembly
    0x2d084c0: push   rbx
    0x2d084c1: sub    rsp,0x10
    0x2d084c5: mov    rbx,rdi
    0x2d084c8: mov    rsi,QWORD PTR [rsi]
    0x2d084cb: call   1f13e30 <Hex::SquareGridPolicyX_OptionalWrapX::ToIndexFromGrid(TFGXInt2<int>) const@plt>
    0x2d084d0: mov    QWORD PTR [rsp+0x8],rax
    0x2d084d5: lea    rsi,[rsp+0x8]
    0x2d084da: mov    rdi,rbx
    0x2d084dd: call   1e71210 <Hex::GridPolicy_Base::IsIndexValid(TFGXInt2<int> const&) const@plt>
    0x2d084e2: add    rsp,0x10
    0x2d084e6: pop    rbx
    0x2d084e7: ret
    */
    xp2::unimplemented(0x2d084c0);
}

// XP2 pending 0x2d08540
xp2::Type<"FGXInt2"> SquareGridPolicyX_OptionalWrapX::ToGridFromHex(const xp2::Type<"HEXVec_i"> hiPos) const {
    /* XP2 assembly
    0x2d08540: sub    rsp,0x18
    0x2d08544: mov    rdi,rsp
    0x2d08547: call   1e6fd40 <HEXVec_i::HEXVec_i(HEXVec_i const&)@plt>
    0x2d0854c: mov    edx,DWORD PTR [rsp+0x4]
    0x2d08550: mov    esi,edx
    0x2d08552: sar    esi,1
    0x2d08554: add    esi,DWORD PTR [rsp]
    0x2d08557: mov    DWORD PTR [rsp],esi
    0x2d0855a: lea    rdi,[rsp+0x10]
    0x2d0855f: call   1e39df0 <TFGXInt2<int>::TFGXInt2(int, int)@plt>
    0x2d08564: mov    rax,QWORD PTR [rsp+0x10]
    0x2d08569: add    rsp,0x18
    0x2d0856d: ret
    */
    xp2::unimplemented(0x2d08540);
}

// XP2 pending 0x2d09260
bool SquareGridPolicyX_OptionalWrapX::IsPositionValid(const xp2::Type<"HEXVec_i"> & hiPos) const {
    /* XP2 assembly
    0x2d09260: push   r14
    0x2d09262: push   rbx
    0x2d09263: sub    rsp,0x18
    0x2d09267: mov    rbx,rdi
    0x2d0926a: lea    r14,[rsp+0x8]
    0x2d0926f: mov    rdi,r14
    0x2d09272: call   1e6fd40 <HEXVec_i::HEXVec_i(HEXVec_i const&)@plt>
    0x2d09277: mov    rdi,rbx
    0x2d0927a: mov    rsi,r14
    0x2d0927d: call   1eb5ad0 <Hex::SquareGridPolicyX_OptionalWrapX::ToIndexFromHex(HEXVec_i) const@plt>
    0x2d09282: mov    QWORD PTR [rsp],rax
    0x2d09286: mov    rsi,rsp
    0x2d09289: mov    rdi,rbx
    0x2d0928c: call   1e71210 <Hex::GridPolicy_Base::IsIndexValid(TFGXInt2<int> const&) const@plt>
    0x2d09291: add    rsp,0x18
    0x2d09295: pop    rbx
    0x2d09296: pop    r14
    0x2d09298: ret
    */
    xp2::unimplemented(0x2d09260);
}

} // namespace xp2::Hex
