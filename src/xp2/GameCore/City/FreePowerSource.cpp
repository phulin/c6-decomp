#include "xp2/GameCore/City/FreePowerSource.hpp"

namespace xp2::GameCore::City {

// XP2 pending 0x28b6f50
GameCore::City::FreePowerSource & FreePowerSource::operator=(const GameCore::City::FreePowerSource &) {
    /* XP2 assembly
    0x28b6f50: push   r14
    0x28b6f52: push   rbx
    0x28b6f53: push   rax
    0x28b6f54: mov    r14,rsi
    0x28b6f57: mov    rbx,rdi
    0x28b6f5a: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x28b6f5f: movups xmm0,XMMWORD PTR [r14+0x4]
    0x28b6f64: movups XMMWORD PTR [rbx+0x4],xmm0
    0x28b6f68: mov    rax,rbx
    0x28b6f6b: add    rsp,0x8
    0x28b6f6f: pop    rbx
    0x28b6f70: pop    r14
    0x28b6f72: ret
    */
    xp2::unimplemented(0x28b6f50);
}

// XP2 pending 0x28b7070
FreePowerSource::FreePowerSource(const GameCore::City::FreePowerSource &) {
    /* XP2 assembly
    0x28b7070: push   r14
    0x28b7072: push   rbx
    0x28b7073: push   rax
    0x28b7074: mov    r14,rsi
    0x28b7077: mov    rbx,rdi
    0x28b707a: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x28b707f: mov    rax,QWORD PTR [r14+0x4]
    0x28b7083: mov    QWORD PTR [rbx+0x4],rax
    0x28b7087: add    rbx,0xc
    0x28b708b: add    r14,0xc
    0x28b708f: mov    rdi,rbx
    0x28b7092: mov    rsi,r14
    0x28b7095: add    rsp,0x8
    0x28b7099: pop    rbx
    0x28b709a: pop    r14
    0x28b709c: jmp    1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    */
    xp2::unimplemented(0x28b7070);
}

// XP2 pending 0x28c0500
xp2::Type<"AutoVariableString"> FreePowerSource::toString() const {
    /* XP2 assembly
    0x28c0500: push   r14
    0x28c0502: push   rbx
    0x28c0503: push   rax
    0x28c0504: mov    rbx,rsi
    0x28c0507: mov    r14,rdi
    0x28c050a: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x28c050f: mov    esi,0x80
    0x28c0514: mov    rdi,r14
    0x28c0517: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x28c051c: mov    rdi,rbx
    0x28c051f: call   1f44d60 <FixedPointT<8u>::AsFloat() const@plt>
    0x28c0524: cvtss2sd xmm0,xmm0
    0x28c0528: mov    edx,DWORD PTR [rbx+0x4]
    0x28c052b: mov    ecx,DWORD PTR [rbx+0x8]
    0x28c052e: mov    r8d,DWORD PTR [rbx+0xc]
    0x28c0532: mov    r9d,DWORD PTR [rbx+0x10]
    0x28c0536: lea    rsi,[rip+0x664314]        # 2f24851 <Serialization::CurrentVersion+0x169>
    0x28c053d: mov    al,0x1
    0x28c053f: mov    rdi,r14
    0x28c0542: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x28c0547: mov    rax,r14
    0x28c054a: add    rsp,0x8
    0x28c054e: pop    rbx
    0x28c054f: pop    r14
    0x28c0551: ret
    0x28c0552: mov    rbx,rax
    0x28c0555: mov    rdi,r14
    0x28c0558: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x28c055d: mov    rdi,rbx
    0x28c0560: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x28c0500);
}

// XP2 pending 0x28c0bd0
FreePowerSource::FreePowerSource(GameCore::City::FreePowerSource &&) {
    /* XP2 assembly
    0x28c0bd0: push   r14
    0x28c0bd2: push   rbx
    0x28c0bd3: push   rax
    0x28c0bd4: mov    r14,rsi
    0x28c0bd7: mov    rbx,rdi
    0x28c0bda: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x28c0bdf: mov    rax,QWORD PTR [r14+0x4]
    0x28c0be3: mov    QWORD PTR [rbx+0x4],rax
    0x28c0be7: add    rbx,0xc
    0x28c0beb: add    r14,0xc
    0x28c0bef: mov    rdi,rbx
    0x28c0bf2: mov    rsi,r14
    0x28c0bf5: add    rsp,0x8
    0x28c0bf9: pop    rbx
    0x28c0bfa: pop    r14
    0x28c0bfc: jmp    1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    */
    xp2::unimplemented(0x28c0bd0);
}

// XP2 pending 0x28c0c20
GameCore::City::FreePowerSource & FreePowerSource::operator=(GameCore::City::FreePowerSource &&) {
    /* XP2 assembly
    0x28c0c20: push   r14
    0x28c0c22: push   rbx
    0x28c0c23: push   rax
    0x28c0c24: mov    r14,rsi
    0x28c0c27: mov    rbx,rdi
    0x28c0c2a: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x28c0c2f: mov    rax,QWORD PTR [r14+0x4]
    0x28c0c33: mov    QWORD PTR [rbx+0x4],rax
    0x28c0c37: mov    rax,QWORD PTR [r14+0xc]
    0x28c0c3b: mov    QWORD PTR [rbx+0xc],rax
    0x28c0c3f: mov    rax,rbx
    0x28c0c42: add    rsp,0x8
    0x28c0c46: pop    rbx
    0x28c0c47: pop    r14
    0x28c0c49: ret
    */
    xp2::unimplemented(0x28c0c20);
}

} // namespace xp2::GameCore::City
