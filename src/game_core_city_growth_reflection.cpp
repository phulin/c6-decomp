
#if 0 // XP2 scaffold
// GameCore::CityGrowth::Reflection::Variants1
// XP2 pending 0x2718080
GameCore::CityGrowth::Reflection::Variants1::Variants1() {
    /* XP2 assembly
    0x2718080: push   rbx
    0x2718081: mov    rbx,rdi
    0x2718084: lea    rdi,[rbx+0x8]
    0x2718088: call   1e4f8f0 <FixedPointT<8u>::FixedPointT()@plt>
    0x271808d: lea    rdi,[rbx+0xc]
    0x2718091: call   1e4f8f0 <FixedPointT<8u>::FixedPointT()@plt>
    0x2718096: lea    rdi,[rbx+0x10]
    0x271809a: call   1e4f8f0 <FixedPointT<8u>::FixedPointT()@plt>
    0x271809f: lea    rdi,[rbx+0x14]
    0x27180a3: call   1e4f8f0 <FixedPointT<8u>::FixedPointT()@plt>
    0x27180a8: lea    rdi,[rbx+0x18]
    0x27180ac: call   1e4f8f0 <FixedPointT<8u>::FixedPointT()@plt>
    0x27180b1: lea    rdi,[rbx+0x1c]
    0x27180b5: call   1e4f8f0 <FixedPointT<8u>::FixedPointT()@plt>
    0x27180ba: lea    rdi,[rbx+0x20]
    0x27180be: call   1e4f8f0 <FixedPointT<8u>::FixedPointT()@plt>
    0x27180c3: lea    rdi,[rbx+0x90]
    0x27180ca: call   1e4f8f0 <FixedPointT<8u>::FixedPointT()@plt>
    0x27180cf: add    rbx,0x94
    0x27180d6: mov    rdi,rbx
    0x27180d9: pop    rbx
    0x27180da: jmp    1e4f8f0 <FixedPointT<8u>::FixedPointT()@plt>
    */
    throw "TODO: reconstruct 0x2718080";
}
// XP2 pending 0x271a340
GameCore::CityGrowth::Reflection::Variants1 & GameCore::CityGrowth::Reflection::Variants1::operator=(const GameCore::CityGrowth::Reflection::Variants1 &) {
    /* XP2 assembly
    0x271a340: push   r14
    0x271a342: push   rbx
    0x271a343: push   rax
    0x271a344: mov    r14,rsi
    0x271a347: mov    rbx,rdi
    0x271a34a: mov    rax,QWORD PTR [r14]
    0x271a34d: mov    QWORD PTR [rbx],rax
    0x271a350: lea    rdi,[rbx+0x8]
    0x271a354: lea    rsi,[r14+0x8]
    0x271a358: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x271a35d: lea    rdi,[rbx+0xc]
    0x271a361: lea    rsi,[r14+0xc]
    0x271a365: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x271a36a: lea    rdi,[rbx+0x10]
    0x271a36e: lea    rsi,[r14+0x10]
    0x271a372: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x271a377: lea    rdi,[rbx+0x14]
    0x271a37b: lea    rsi,[r14+0x14]
    0x271a37f: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x271a384: lea    rdi,[rbx+0x18]
    0x271a388: lea    rsi,[r14+0x18]
    0x271a38c: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x271a391: lea    rdi,[rbx+0x1c]
    0x271a395: lea    rsi,[r14+0x1c]
    0x271a399: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x271a39e: lea    rdi,[rbx+0x20]
    0x271a3a2: lea    rsi,[r14+0x20]
    0x271a3a6: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x271a3ab: movups xmm0,XMMWORD PTR [r14+0x24]
    0x271a3b0: movups xmm1,XMMWORD PTR [r14+0x34]
    0x271a3b5: movups xmm2,XMMWORD PTR [r14+0x44]
    0x271a3ba: movups xmm3,XMMWORD PTR [r14+0x54]
    0x271a3bf: movups XMMWORD PTR [rbx+0x24],xmm0
    0x271a3c3: movups XMMWORD PTR [rbx+0x34],xmm1
    0x271a3c7: movups XMMWORD PTR [rbx+0x44],xmm2
    0x271a3cb: movups XMMWORD PTR [rbx+0x54],xmm3
    0x271a3cf: movups xmm0,XMMWORD PTR [r14+0x64]
    0x271a3d4: movups XMMWORD PTR [rbx+0x64],xmm0
    0x271a3d8: movups xmm0,XMMWORD PTR [r14+0x74]
    0x271a3dd: movups XMMWORD PTR [rbx+0x74],xmm0
    0x271a3e1: movups xmm0,XMMWORD PTR [r14+0x80]
    0x271a3e9: movups XMMWORD PTR [rbx+0x80],xmm0
    0x271a3f0: lea    rdi,[rbx+0x90]
    0x271a3f7: lea    rsi,[r14+0x90]
    0x271a3fe: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x271a403: lea    rdi,[rbx+0x94]
    0x271a40a: lea    rsi,[r14+0x94]
    0x271a411: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x271a416: mov    eax,DWORD PTR [r14+0x98]
    0x271a41d: mov    DWORD PTR [rbx+0x98],eax
    0x271a423: mov    rax,rbx
    0x271a426: add    rsp,0x8
    0x271a42a: pop    rbx
    0x271a42b: pop    r14
    0x271a42d: ret
    */
    throw "TODO: reconstruct 0x271a340";
}
#endif // XP2 scaffold
